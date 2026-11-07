"""The little web server behind the GUI.

Only the Python standard library is used, so nothing has to be installed.  The
server binds to ``127.0.0.1`` - the loopback interface, which is the machine
talking to itself - so the editor is not reachable from the network at all, and
it never reaches out either: the pages in ``web/`` reference no external file.

It serves the files in ``web/`` and answers the JSON calls of
:class:`~pl_gui.api.Api` under ``/api/<name>``.
"""

from __future__ import annotations

import hashlib
import json
import os
import socket
import subprocess
import sys
import tempfile
import threading
import time
import urllib.error
import urllib.request
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from typing import Callable, Dict, List, Optional

from pl_codegen import __tool_name__, __version__
from pl_codegen.app_home import APP_DIR, VAR_DIR, is_bundled
from pl_codegen.errors import CodeGeneratorError
from pl_codegen.logging_utils import get_logger

from .api import Api
from .browser import app_window_command, find_browser
from .workspace import Workspace

WEB_DIRECTORY = Path(__file__).resolve().parent / "web"

CONTENT_TYPES = {
    ".html": "text/html; charset=utf-8",
    ".css": "text/css; charset=utf-8",
    ".js": "text/javascript; charset=utf-8",
    ".svg": "image/svg+xml",
    ".png": "image/png",
    ".ico": "image/x-icon",
}


#: The first port the editor tries.  When something else holds it, the next
#: free one of :data:`PORT_TRIES` is taken.
DEFAULT_PORT = 8765

#: How many ports, from the one asked for, are tried before giving up.
PORT_TRIES = 20

#: How long the server waits, once its last page has gone, before it stops.
#: Reloading a page closes it and opens it again within a second, so the wait
#: is what tells a reload from a window that was closed.
CLOSE_GRACE_SECONDS = 8.0

#: The browser profile of the editor's windows - kept, and used by every start
#: (see GuiServer._profile_folder).
BROWSER_PROFILE = VAR_DIR / "browser"

#: How long a window the server started may take for its page to connect.
#: A browser's first start on a fresh profile, on a slow machine, is seconds.
WINDOW_START_SECONDS = 30.0

#: How long, after the browser process the server started has ended, a page
#: may still connect - from the process the browser relaunched itself as, or
#: handed the window to.  Nothing by then: the browser could not start.
WINDOW_RELAUNCH_SECONDS = 8.0

#: How long, after a window it started has ended, the server waits for that
#: window's page to say goodbye before it counts what is still open.
WINDOW_GOODBYE_SECONDS = 1.0

#: How often an open page says it is still there (app.js uses the same), how
#: long a page may be silent before it counts as gone, and how often that is
#: looked at.  A tab in the background may be held to one timer a minute, so
#: "gone" waits for two and a half.
PAGE_PING_SECONDS = 30.0
PAGE_SILENT_SECONDS = 150.0
PAGE_CHECK_SECONDS = 30.0

#: The actions the server answers itself, before the Api sees the request.
#: The leading underscore keeps them apart from every Api action.
HELLO = "_hello"
SHOW = "_show"
PAGE_OPEN = "_page_open"
PAGE_ALIVE = "_page_alive"
PAGE_CLOSED = "_page_closed"
QUIT = "_quit"


class _ExclusiveServer(ThreadingHTTPServer):
    """A ThreadingHTTPServer that a second server cannot share its port with.

    http.server turns SO_REUSEADDR on, and on Windows that lets a SECOND
    server bind the very port the first one listens on - with no error, while
    every request still goes to the first.  A second editor then showed and
    changed the first one's project.  (Found in the 2026-10-28 review.)
    Elsewhere SO_REUSEADDR only spares a wait after a restart, so it stays.
    """

    allow_reuse_address = not sys.platform.startswith("win")
    daemon_threads = True


class GuiServer:
    """Serves the GUI on ``http://127.0.0.1:<port>``."""

    def __init__(self, project: Optional[Path] = None, host: str = "127.0.0.1",
                 port: int = DEFAULT_PORT) -> None:
        """*project* is the project file to open at startup, or ``None``.

        None is a normal state, not a failure: the editor starts on its start
        screen, offering the recent projects and the two buttons that make or
        open one.  That is what a machine with a freshly copied app has.
        """
        self.host = host
        self.port = port
        self.workspace = Workspace()
        if project is not None:
            self.workspace.open(project)
        # The installed ParamGen (a package) shows the developers' drop-down
        # lists and does not let them be changed; run.bat in a checkout does.
        self.api = Api(self.workspace, lists_editable=not is_bundled())
        self._httpd: Optional[ThreadingHTTPServer] = None
        self.lifetime: Optional[_Lifetime] = None
        self._app_window = True
        self._profiles: List[tempfile.TemporaryDirectory] = []
        #: set by every page that opens - how a window the server started is
        #: known to be there (see _open_app_window)
        self._page_seen = threading.Event()

    @property
    def url(self) -> str:
        return f"http://{self.host}:{self.port}/"

    def bind(self) -> None:
        """Take the port, or raise OSError when something else already has it."""
        if self._httpd is None:
            self._httpd = _ExclusiveServer((self.host, self.port),
                                           _make_handler(self.api, self))

    def serve_forever(self, open_browser: bool = True, app_window: bool = True,
                      close_with_window: Optional[bool] = None) -> None:
        """Serve until stopped.

        *close_with_window* - the default whenever a window is opened - stops
        the server once the last window or tab showing the editor is closed,
        so closing the editor closes the program.  It used to keep running in
        its console until somebody closed that too, and started from a
        shortcut there is no console to close.  (Asked for.)
        """
        self.bind()
        if close_with_window is None:
            close_with_window = open_browser
        self._app_window = app_window
        if close_with_window:
            self.lifetime = _Lifetime(self.stop)

        logger = get_logger()
        logger.info("GUI running at %s (loopback only - no network access)", self.url)
        if self.workspace.is_open:
            config = self.workspace.require().config
            logger.info("project: %s  (%s)", config.project.name, config.path)
        else:
            logger.info("no project open - choose one in the editor")
        logger.info("closing the editor's window stops it" if close_with_window
                    else "press Ctrl+C to stop")

        if open_browser:
            threading.Timer(0.6, self.show).start()
        try:
            self._httpd.serve_forever()
        except KeyboardInterrupt:
            logger.info("stopping")
        finally:
            self._httpd.server_close()
            if self.lifetime is not None:
                self.lifetime.end_windows()
            for profile in self._profiles:
                profile.cleanup()

    def show(self) -> None:
        """Open one more window (or tab) on this editor.

        A second start of the editor, while this one runs, ends up here: it
        asks this server for a window instead of starting a server of its own
        on the same lists.
        """
        self._open(self._app_window, self._profile_folder())

    def _profile_folder(self) -> str:
        """The browser profile the editor's windows use: one folder, kept and reused.

        Every start used to make a throw-away profile in the system's temp
        folder and remove it at the end - while the browser still held it, so
        it was never removed: 41 of them, 110 MB, had piled up on one machine.
        One folder of the app's own (var/browser) is used again by every start
        and removed with the program; the browser keeps the window's size and
        place in it too.  Only where the app folder cannot be written to is a
        throw-away one still used.
        """
        try:
            BROWSER_PROFILE.mkdir(parents=True, exist_ok=True)
            return str(BROWSER_PROFILE)
        except OSError:
            profile = tempfile.TemporaryDirectory(prefix="pl_editor_",
                                                  ignore_cleanup_errors=True)
            self._profiles.append(profile)
            return profile.name

    def _open(self, app_window: bool, profile_directory: str) -> None:
        """Show the editor: as its own window if possible, else as a browser tab."""
        logger = get_logger()

        if app_window and self._open_app_window(profile_directory):
            return

        # webbrowser.open says whether it started anything.  Ignoring that made a
        # machine with no browser at all - no desktop, WSL - say "opened in the
        # default browser" and then sit there with nothing on the screen and
        # nothing to say what to do instead.
        if webbrowser.open(self.url):
            logger.info("opened in the default browser")
            return
        logger.warning("no browser could be started on this machine - open %s "
                       "in a browser yourself", self.url)

    def _open_app_window(self, profile_directory: str) -> bool:
        """Try the borderless window.  ``False`` means "use the normal browser"."""
        logger = get_logger()
        browser = find_browser()
        if browser is None:
            return False

        command = app_window_command(browser, self.url, profile_directory)
        # The browser's error output goes to a FILE, not a pipe.  Nothing reads
        # it once the window is up, and a pipe nobody reads fills up - 64 KB on
        # Linux, where Chrome writes to stderr freely - after which the browser
        # blocks on its next write and the editor's window hangs with it.  A file
        # never fills; it is read only when the browser dies at once, to say why.
        # Closing it here is fine: the browser keeps a handle of its own.
        with tempfile.TemporaryFile() as errors:
            self._page_seen.clear()
            try:
                process = subprocess.Popen(command,
                                           stdout=subprocess.DEVNULL,
                                           stderr=errors)
            except OSError as error:
                logger.warning("could not start %s (%s)", Path(browser).name, error)
                return False

            # The window is there when its page connects - not when the process
            # started here stays.  Edge may relaunch itself to finish an update,
            # or hand the window to another of its processes; the process
            # started here then ends at once while the window is fine.  Taking
            # that for a failure opened the default browser as well, and a
            # window closed within its first two seconds did the same.
            started = time.monotonic()
            ended: Optional[float] = None
            while not self._page_seen.wait(0.25):
                now = time.monotonic()
                if ended is None and process.poll() is not None:
                    ended = now
                if ended is not None and now - ended > WINDOW_RELAUNCH_SECONDS:
                    break                       # it ended, and nothing came instead
                if ended is None and now - started > WINDOW_START_SECONDS:
                    logger.warning("%s runs, but its page has not connected yet",
                                   Path(browser).name)
                    break

            if self._page_seen.is_set() or process.poll() is None:
                logger.info("opened in a separate window (%s)", Path(browser).name)
                if self.lifetime is not None and process.poll() is None:
                    self.lifetime.watch(process)
                return True

            errors.seek(0)
            reason = errors.read().decode("utf-8", "replace").strip()
        logger.warning("%s exited straight away%s", Path(browser).name,
                       f": {reason.splitlines()[-1]}" if reason else "")
        return False

    def stop(self) -> None:
        if self._httpd is not None:
            # shutdown() waits for serve_forever() to return, and may be
            # called from a request of this very server: never block on it.
            threading.Thread(target=self._httpd.shutdown, daemon=True).start()

    def answer(self, action: str, request: dict) -> Optional[dict]:
        """The server's own actions (see :data:`HELLO`), or ``None`` for an Api one."""
        if action == HELLO:
            return {"ok": True, "tool": __tool_name__, "version": __version__,
                    "app": _app_key(getattr(self, "app_dir", APP_DIR)),
                    "pid": os.getpid(),
                    "closesWithWindow": self.lifetime is not None}
        if action == SHOW:
            threading.Thread(target=self.show, daemon=True).start()
            return {"ok": True}
        if action in (PAGE_OPEN, PAGE_ALIVE, PAGE_CLOSED):
            page = str(request.get("page") or "")
            if action == PAGE_OPEN:
                self._page_seen.set()
            if self.lifetime is not None and page:
                {PAGE_OPEN: self.lifetime.page_opened, PAGE_ALIVE: self.lifetime.page_alive,
                 PAGE_CLOSED: self.lifetime.page_closed}[action](page)
            return {"ok": True, "closesWithWindow": self.lifetime is not None}
        if action == QUIT:
            # What the setup and the uninstaller ask, before they replace or
            # remove the files this editor runs from: close - unless that
            # would throw unsaved changes away; then the person is told.
            if self._unsaved():
                return {"ok": False, "unsaved": True}
            get_logger().info("asked to close (setup or uninstall)")
            self.stop()
            return {"ok": True}
        return None

    def _unsaved(self) -> bool:
        """Whether the open sublist has changes not saved yet."""
        workspace = getattr(self, "workspace", None)
        return bool(workspace is not None and workspace.is_open
                    and workspace.require().dirty)


class _Lifetime:
    """Decides when the editor is closed, and stops the server then.

    Two things say so, because neither does on its own:

    * every page tells the server when it opens and when it goes away
      (``_page_open`` / ``_page_closed``, the second sent as the page is
      unloaded).  The last page gone, and no new one within
      :data:`CLOSE_GRACE_SECONDS` - a reload comes straight back - the editor
      was closed.  This is what works for a tab of somebody's own browser.
    * a window the server started itself is a process it can watch.  Once
      every one of them has ended, the editor was closed even if a page never
      managed to say goodbye (the browser was killed, the machine slept).
    """

    def __init__(self, stop: Callable[[], None]) -> None:
        self._stop = stop
        self._lock = threading.Lock()
        #: page -> when it was last heard from (time.monotonic)
        self._pages: Dict[str, float] = {}
        self._seen_page = False
        self._windows: List[subprocess.Popen] = []
        self._timer: Optional[threading.Timer] = None
        self._stopped = False
        threading.Thread(target=self._forget_silent_pages, daemon=True).start()

    def page_opened(self, page: str) -> None:
        with self._lock:
            self._pages[page] = time.monotonic()
            self._seen_page = True
            if self._timer is not None:
                self._timer.cancel()
                self._timer = None

    def page_alive(self, page: str) -> None:
        """A page that is still open says so, every PAGE_PING_SECONDS."""
        with self._lock:
            if page in self._pages:
                self._pages[page] = time.monotonic()
                return
        self.page_opened(page)          # one the server had given up on comes back

    def page_closed(self, page: str) -> None:
        with self._lock:
            self._pages.pop(page, None)
            if not self._pages and self._timer is None:
                self._timer = threading.Timer(CLOSE_GRACE_SECONDS, self._check)
                self._timer.daemon = True
                self._timer.start()

    def _forget_silent_pages(self) -> None:
        """A page not heard from for PAGE_SILENT_SECONDS has gone without a goodbye.

        A window that crashed, a tab closed from outside, a browser killed: the
        goodbye never came, and the editor ran on for ever - holding its files,
        so an uninstall left its folder behind.  While a window this server
        started is open, nothing is forgotten: that window is the editor.
        """
        while not self._stopped:
            time.sleep(PAGE_CHECK_SECONDS)
            with self._lock:
                if any(window.poll() is None for window in self._windows):
                    continue
                now = time.monotonic()
                silent = [page for page, heard in self._pages.items()
                          if now - heard > PAGE_SILENT_SECONDS]
            for page in silent:
                get_logger().info("a page went without a goodbye")
                self.page_closed(page)

    def watch(self, process: subprocess.Popen) -> None:
        """Keep an eye on a window this server started."""
        with self._lock:
            self._windows.append(process)
        threading.Thread(target=self._wait_for, args=(process,), daemon=True).start()

    def _wait_for(self, process: subprocess.Popen) -> None:
        process.wait()
        # the page's goodbye may still be on its way
        time.sleep(WINDOW_GOODBYE_SECONDS)
        with self._lock:
            if any(window.poll() is None for window in self._windows):
                return
            # A page still open is in a window this server did not start - one
            # the browser relaunched itself as, or a tab - and stopping would
            # take it away.  The page's own goodbye decides then.
            if self._pages:
                return
        get_logger().info("the editor's window was closed")
        self._finish()

    def _check(self) -> None:
        with self._lock:
            self._timer = None
            if self._pages or not self._seen_page:
                return
        get_logger().info("the editor was closed")
        self._finish()

    def _finish(self) -> None:
        with self._lock:
            if self._stopped:
                return
            self._stopped = True
        self._stop()

    def end_windows(self) -> None:
        """Ask every window this server started to go, once it has stopped.

        A browser that kept running without its window - some do, in the
        background - would otherwise hold its throw-away profile folder open.
        """
        with self._lock:
            windows = list(self._windows)
        for window in windows:
            if window.poll() is None:
                try:
                    window.terminate()
                    window.wait(timeout=5)
                except (OSError, subprocess.TimeoutExpired):
                    pass


#: What :func:`probe` finds on a port.
FREE, EDITOR, OTHER = "free", "editor", "other"


def port_is_free(port: int, host: str = "127.0.0.1") -> bool:
    """Whether nothing listens on *port* - found by taking it for a moment.

    Asking is no way to find out on Windows: a connection to a port nobody
    listens on takes two seconds there to be refused.
    """
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as test:
        if sys.platform.startswith("win"):
            test.setsockopt(socket.SOL_SOCKET, socket.SO_EXCLUSIVEADDRUSE, 1)
        try:
            test.bind((host, port))
        except OSError:
            return False
    return True


#: The name of the lock that makes one editor per Windows session.
def _app_key(folder: Path) -> str:
    """One copy of the app, as a name: its folder, spelled one way."""
    return os.path.normcase(os.path.abspath(str(folder)))


#: The lock is per COPY of the app.  The installed ParamGen and a checkout of
#: the repository (run.bat, a developer trying a change) are two programs: one
#: of each may run at once, each on its own port.  With one lock for all, a
#: run.bat started while the installed ParamGen was open showed the INSTALLED
#: one - and somebody testing a change looked at the old code.
EDITOR_LOCK_NAME = "Local\\ParamGen-editor-" + hashlib.sha1(
    _app_key(APP_DIR).encode("utf-8")).hexdigest()[:16]


def claim_the_editor() -> Optional[object]:
    """Claim being THE editor of this session; ``None`` when another start has.

    A port shows an editor only once it serves - seconds after it was started,
    the first time a fresh copy runs.  A second double-click in those seconds
    found nothing and started a second editor.  The claim is made at once, so
    the second start knows to wait for the first and show it instead.  Held
    until the process ends; Windows lets it go even if it crashes.
    (Elsewhere every start may serve: nothing to claim yet.)
    """
    if not sys.platform.startswith("win"):
        return True
    import ctypes
    kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
    kernel32.CreateMutexW.restype = ctypes.c_void_p
    kernel32.CreateMutexW.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_wchar_p]
    handle = kernel32.CreateMutexW(None, False, EDITOR_LOCK_NAME)
    if not handle:
        return True                         # cannot tell: better an editor than none
    if ctypes.get_last_error() == 183:      # ERROR_ALREADY_EXISTS
        kernel32.CloseHandle.argtypes = [ctypes.c_void_p]
        kernel32.CloseHandle(handle)
        return None
    return handle


def find_running_editor(start: int = DEFAULT_PORT, host: str = "127.0.0.1") -> Optional[int]:
    """The port an editor already serves on, or ``None``.

    Looked for the way an editor picks its port: from *start* on, up to the
    first free one - which is where a new editor would go.
    """
    for port in range(start, start + PORT_TRIES):
        if port_is_free(port, host):
            return None
        if probe(port, host) == EDITOR:
            return port
    return None


def probe(port: int, host: str = "127.0.0.1", timeout: float = 2.0) -> str:
    """Is *port* free, THIS copy's editor (any version that answers ``_hello``), or other?"""
    if port_is_free(port, host):
        return FREE
    try:
        answer = _post(host, port, HELLO, {}, timeout)
    except ConnectionRefusedError:
        return FREE
    except (OSError, ValueError):
        return OTHER
    # THIS copy's editor only: another copy's - the installed one, a checkout -
    # is another program, and its port is passed over like any other.
    return (EDITOR if answer.get("tool") == __tool_name__
            and answer.get("app") == _app_key(APP_DIR) else OTHER)


def ask_to_show(port: int, host: str = "127.0.0.1", timeout: float = 5.0) -> bool:
    """Ask the editor on *port* to open one more window; ``False`` if it could not."""
    try:
        return bool(_post(host, port, SHOW, {}, timeout).get("ok"))
    except (OSError, ValueError):
        return False


def ask_to_quit(port: int, host: str = "127.0.0.1", timeout: float = 5.0) -> Optional[dict]:
    """Ask the editor on *port* to close; its answer, or ``None`` when it did not answer.

    The answer carries the editor's process id (from ``_hello``), so whoever
    asked can wait for the process itself - it holds its files a moment longer
    than its port.
    """
    try:
        pid = _post(host, port, HELLO, {}, timeout).get("pid")
        answer = _post(host, port, QUIT, {}, timeout)
    except (OSError, ValueError):
        return None
    answer["pid"] = pid
    return answer


def wait_for_process(pid: Optional[int], timeout: float) -> bool:
    """Wait until process *pid* has ended; ``True`` when it has (or cannot be found)."""
    if not pid or not sys.platform.startswith("win"):
        return True
    import ctypes
    kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
    kernel32.OpenProcess.restype = ctypes.c_void_p
    handle = kernel32.OpenProcess(0x00100000, False, int(pid))      # SYNCHRONIZE
    if not handle:
        return True                                                   # already gone
    try:
        return kernel32.WaitForSingleObject(ctypes.c_void_p(handle),
                                            int(timeout * 1000)) == 0  # WAIT_OBJECT_0
    finally:
        kernel32.CloseHandle(ctypes.c_void_p(handle))


def _post(host: str, port: int, action: str, body: dict, timeout: float) -> dict:
    request = urllib.request.Request(
        f"http://{host}:{port}/api/{action}", data=json.dumps(body).encode("utf-8"),
        headers={"Content-Type": "application/json"}, method="POST")
    try:
        with urllib.request.urlopen(request, timeout=timeout) as response:
            answer = json.loads(response.read() or b"{}")
    except urllib.error.HTTPError as error:
        # an older editor knows no "_hello": it answers 404, and is "other"
        raise ValueError(f"HTTP {error.code}") from error
    except urllib.error.URLError as error:
        if isinstance(error.reason, ConnectionRefusedError):
            raise error.reason from error
        raise OSError(str(error.reason)) from error
    if not isinstance(answer, dict):
        raise ValueError("not a JSON object")
    return answer


def _make_handler(api: Api, server: Optional["GuiServer"] = None):
    class Handler(BaseHTTPRequestHandler):
        protocol_version = "HTTP/1.1"

        # -- GET: the static files -------------------------------------
        def do_GET(self) -> None:  # noqa: N802 - required by the base class
            name = self.path.split("?", 1)[0].lstrip("/") or "index.html"
            target = (WEB_DIRECTORY / name).resolve()

            if WEB_DIRECTORY not in target.parents or not target.is_file():
                self._send(404, b"not found", "text/plain; charset=utf-8")
                return

            content_type = CONTENT_TYPES.get(target.suffix, "application/octet-stream")
            self._send(200, target.read_bytes(), content_type)

        # -- POST: the JSON api -----------------------------------------
        def do_POST(self) -> None:  # noqa: N802 - required by the base class
            if not self.path.startswith("/api/"):
                self._send(404, b"not found", "text/plain; charset=utf-8")
                return

            action = self.path[len("/api/"):].strip("/")
            length = int(self.headers.get("Content-Length") or 0)
            try:
                request = json.loads(self.rfile.read(length) or b"{}")
            except json.JSONDecodeError as error:
                self._json(400, {"ok": False, "message": f"Bad request: {error}"})
                return
            if not isinstance(request, dict):
                request = {}

            own = server.answer(action, request) if server is not None else None
            if own is not None:
                self._json(200, own)
                return

            handler = api.handlers().get(action)
            if handler is None:
                self._json(404, {"ok": False, "message": f"Unknown action '{action}'."})
                return

            try:
                response = handler(request)
            except Exception as error:  # noqa: BLE001 - never kill the server
                get_logger().exception("api '%s' failed", action)
                # CodeGeneratorError is the tool's own way of saying something
                # a person is meant to read - "'x.xml' is not a valid XML file:
                # mismatched tag: line 5, column 4".  Its class name in front
                # of that adds nothing.  Any other exception is a fault rather
                # than a message, and there the type is the first clue.
                message = (str(error) if isinstance(error, CodeGeneratorError)
                           else f"{type(error).__name__}: {error}")
                self._json(500, {"ok": False, "message": message})
                return

            self._json(200, response)

        # -- helpers ------------------------------------------------------
        def _json(self, status: int, payload: dict) -> None:
            self._send(status, json.dumps(payload).encode("utf-8"),
                       "application/json; charset=utf-8")

        def _send(self, status: int, body: bytes, content_type: str) -> None:
            self.send_response(status)
            self.send_header("Content-Type", content_type)
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(body)

        def log_message(self, *_args) -> None:  # keep the console clean
            pass

    return Handler
