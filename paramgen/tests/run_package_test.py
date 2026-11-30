# -*- coding: utf-8 -*-
"""The ParamGen setup program, and the editor closing with its window.

Run it with::

    python tests/run_package_test.py

Nothing here installs anything: the setup script is compiled into a temporary
folder from a few stand-in files, and never run.  The editor's servers run on
free ports of their own, with no window.
"""
import contextlib
import importlib.util
import io
import json
import os
import pathlib
import shutil
import socket
import subprocess
import sys
import tempfile
import threading
import time
import urllib.request
from unittest.mock import patch

APP = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(APP))
sys.path.insert(0, str(APP / "src"))

if __name__ == "__main__":
    from tests import use_temporary_app_state
    use_temporary_app_state()

from pl_codegen.logging_utils import (BOLD, BRIGHT_RED, GREEN,  # noqa: E402
                                      colour_supported, paint)
import pl_codegen.logging_utils as _logging_utils               # noqa: E402
import pl_codegen.app_home as app_home                          # noqa: E402
import pl_gui.server as server_module                           # noqa: E402

_logging_utils._colour_enabled = colour_supported()

WINDOWS = sys.platform.startswith("win")
PACKAGING = APP / "packaging"


# ---- helpers ----------------------------------------------------------------
def free_port() -> int:
    with socket.socket() as probe:
        probe.bind(("127.0.0.1", 0))
        return probe.getsockname()[1]


def post(port: int, action: str, body=None) -> dict:
    request = urllib.request.Request(f"http://127.0.0.1:{port}/api/{action}",
                                     data=json.dumps(body or {}).encode(), method="POST",
                                     headers={"Content-Type": "application/json"})
    with urllib.request.urlopen(request, timeout=5) as answer:
        return json.loads(answer.read())


@contextlib.contextmanager
def running_editor(close_with_window: bool, grace: float = 0.5):
    """An editor server on a free port, no window; yields (server, thread)."""
    old_grace = server_module.CLOSE_GRACE_SECONDS
    server_module.CLOSE_GRACE_SECONDS = grace
    folder = tempfile.mkdtemp(prefix="pl_package_editor_")
    old_settings = app_home.SETTINGS_FILE
    try:
        import pl_gui.workspace as workspace_module
        server = server_module.GuiServer.__new__(server_module.GuiServer)
        server.host, server.port = "127.0.0.1", free_port()
        server.workspace = workspace_module.Workspace(
            settings_file=pathlib.Path(folder) / "settings.json")
        server.api = server_module.Api(server.workspace)
        server._httpd, server.lifetime = None, None
        server._app_window, server._profiles = True, []
        server._page_seen = threading.Event()
        shown = []
        server.show = lambda: shown.append(time.time())
        server.shown = shown
        server.bind()                       # here, so the port is taken before anything asks
        thread = threading.Thread(
            target=server.serve_forever,
            kwargs={"open_browser": False, "close_with_window": close_with_window},
            daemon=True)
        thread.start()
        deadline = time.time() + 5
        while close_with_window and server.lifetime is None and time.time() < deadline:
            time.sleep(0.02)
        yield server, thread
        server.stop()
        thread.join(timeout=5)
    finally:
        server_module.CLOSE_GRACE_SECONDS = old_grace
        app_home.SETTINGS_FILE = old_settings
        shutil.rmtree(folder, ignore_errors=True)


# ---- a package --------------------------------------------------------------------
def test_a_package_starts_projects_in_documents(folder):
    """New projects go to Documents in a package, beside the app in a checkout."""
    old = app_home.BUNDLE_FILE
    try:
        app_home.BUNDLE_FILE = folder / "no_bundle_here.json"
        in_checkout = app_home.projects_home()
        app_home.BUNDLE_FILE = folder / "paramgen_bundle.json"
        app_home.BUNDLE_FILE.write_text("{}", encoding="utf-8")
        in_package = app_home.projects_home()
    finally:
        app_home.BUNDLE_FILE = old
    documents = pathlib.Path.home() / "Documents"
    ok = (in_checkout == app_home.APP_DIR.parent
          and in_package == (documents if documents.is_dir() else pathlib.Path.home()))
    return ok, f"checkout {in_checkout}; package {in_package}"


# ---- the editor's life ------------------------------------------------------------
def test_the_editor_stops_when_its_last_page_closes(folder):
    with running_editor(close_with_window=True) as (server, thread):
        post(server.port, "_page_open", {"page": "a"})
        post(server.port, "_page_open", {"page": "b"})
        post(server.port, "_page_closed", {"page": "a"})
        time.sleep(1.0)
        alive_with_one = thread.is_alive()
        post(server.port, "_page_closed", {"page": "b"})
        thread.join(timeout=5)
        stopped = not thread.is_alive()
    return alive_with_one and stopped, f"alive with one page: {alive_with_one}; stopped: {stopped}"


def test_a_reload_does_not_stop_it(folder):
    with running_editor(close_with_window=True, grace=1.0) as (server, thread):
        post(server.port, "_page_open", {"page": "a"})
        post(server.port, "_page_closed", {"page": "a"})
        time.sleep(0.2)
        post(server.port, "_page_open", {"page": "a2"})       # the reloaded page
        time.sleep(1.6)
        alive = thread.is_alive()
    return alive, f"alive after a reload: {alive}"


def test_it_stops_when_its_windows_end(folder):
    """A window the server started is a process: all of them gone, the editor stops."""
    with running_editor(close_with_window=True, grace=60) as (server, thread):
        sleeper = [sys.executable, "-c", "import time; time.sleep(0.8)"]
        server.lifetime.watch(subprocess.Popen(sleeper))
        server.lifetime.watch(subprocess.Popen(sleeper[:2] + ["import time; time.sleep(1.6)"]))
        time.sleep(1.2)
        alive_with_one = thread.is_alive()
        thread.join(timeout=5)
        stopped = not thread.is_alive()
    return alive_with_one and stopped, f"alive with one window: {alive_with_one}; stopped: {stopped}"


def test_a_page_in_another_window_keeps_it_running(folder):
    """Its own window ended, but a page is open elsewhere (a relaunched window, a tab)."""
    with running_editor(close_with_window=True, grace=60) as (server, thread):
        post(server.port, "_page_open", {"page": "in-a-window-it-did-not-start"})
        server.lifetime.watch(subprocess.Popen([sys.executable, "-c", "pass"]))
        time.sleep(2.0)
        alive = thread.is_alive()
    return alive, f"alive after its own window ended: {alive}"


def test_a_page_gone_without_a_goodbye_is_forgotten(folder):
    """A page silent too long - a crashed window - no longer keeps the editor running.

    A tab closed from outside never said goodbye, and the editor ran on for
    ever, holding its files: the uninstall left the program folder behind.
    """
    kept = (server_module.PAGE_SILENT_SECONDS, server_module.PAGE_CHECK_SECONDS)
    server_module.PAGE_SILENT_SECONDS, server_module.PAGE_CHECK_SECONDS = 1.0, 0.3
    try:
        with running_editor(close_with_window=True, grace=0.5) as (server, thread):
            post(server.port, "_page_open", {"page": "speaks"})
            post(server.port, "_page_open", {"page": "crashed"})
            for _ in range(8):                   # one page keeps saying it is there
                time.sleep(0.25)
                post(server.port, "_page_alive", {"page": "speaks"})
            alive_while_one_speaks = thread.is_alive()
            post(server.port, "_page_closed", {"page": "speaks"})
            thread.join(timeout=8)
            stopped = not thread.is_alive()
    finally:
        server_module.PAGE_SILENT_SECONDS, server_module.PAGE_CHECK_SECONDS = kept
    return (alive_while_one_speaks and stopped,
            f"alive while a page speaks: {alive_while_one_speaks}; stopped after: {stopped}")


def test_quit_closes_unless_unsaved(folder):
    """What the setup and the uninstaller ask first: close - but never over unsaved changes."""
    with running_editor(close_with_window=True) as (server, thread):
        server._unsaved = lambda: True
        refused = server_module.ask_to_quit(server.port)
        time.sleep(0.5)
        still = thread.is_alive()
        server._unsaved = lambda: False
        closed = server_module.ask_to_quit(server.port)
        ended = server_module.wait_for_process(None, 1)       # nothing to wait for
        thread.join(timeout=5)
        stopped = not thread.is_alive()
    ok = (refused == {"ok": False, "unsaved": True, "pid": os.getpid()} and still
          and closed.get("ok") is True and closed.get("pid") == os.getpid()
          and ended and stopped)
    return ok, f"with unsaved changes: {refused}; then: {closed}; stopped: {stopped}"


def test_stop_reports_as_the_setup_reads_it(folder):
    """run_gui.py --stop: 0 when nothing runs; the setup's [Code] reads 3 as 'unsaved'."""
    answer = subprocess.run([sys.executable, str(APP / "bin" / "run_gui.py"), "--stop",
                             "-p", str(free_port())], capture_output=True, text=True, timeout=60)
    ok = answer.returncode == 0
    if PACKAGING.is_dir():
        text = (PACKAGING / "paramgen.iss").read_text(encoding="utf-8")
        ok = ok and ("UNSAVED = 3;" in text and "function PrepareToInstall" in text
                     and "function InitializeUninstall" in text and "--stop" in text)
    gui = (APP / "bin" / "run_gui.py").read_text(encoding="utf-8")
    ok = ok and "STOPPED, UNSAVED, STILL_RUNNING = 0, 3, 4" in gui
    return ok, f"nothing running: exit {answer.returncode}; the setup asks it first"


def test_without_a_window_it_keeps_running(folder):
    """--no-browser (and every test server): no page can stop it."""
    with running_editor(close_with_window=False) as (server, thread):
        post(server.port, "_page_open", {"page": "a"})
        post(server.port, "_page_closed", {"page": "a"})
        time.sleep(1.2)
        alive = thread.is_alive()
        hello = post(server.port, "_hello")
    return alive and hello.get("closesWithWindow") is False, f"alive {alive}; hello {hello}"


def test_a_second_start_finds_the_first(folder):
    """The running editor is found and asked for a window; its port cannot be shared."""
    with running_editor(close_with_window=True) as (server, thread):
        found = server_module.find_running_editor(server.port)
        shown = server_module.ask_to_show(server.port)
        time.sleep(0.3)
        second = server_module.GuiServer.__new__(server_module.GuiServer)
        second.host, second.port, second._httpd = "127.0.0.1", server.port, None
        second.api = server.api
        try:
            second.bind()
            shared = True
            second._httpd.server_close()
        except OSError:
            shared = False
        free_after = server_module.port_is_free(server.port)
    ok = found == server.port and shown and len(server.shown) == 1 and not shared \
        and not free_after
    return ok, (f"found {found}, shown {shown} ({len(server.shown)} window), "
                f"second server shared the port: {shared}")


@contextlib.contextmanager
def stand_in_browser(script: str, relaunch_seconds: float = 1.0):
    """GuiServer._open_app_window with *script* run by Python as the "browser"."""
    kept = (server_module.find_browser, server_module.app_window_command,
            server_module.WINDOW_RELAUNCH_SECONDS)
    server_module.find_browser = lambda: sys.executable
    server_module.app_window_command = lambda browser, url, profile: [browser, "-c", script]
    server_module.WINDOW_RELAUNCH_SECONDS = relaunch_seconds
    gui = server_module.GuiServer.__new__(server_module.GuiServer)
    gui.host, gui.port = "127.0.0.1", free_port()
    gui.lifetime = server_module._Lifetime(lambda: None)
    gui._page_seen = threading.Event()
    try:
        yield gui
    finally:
        (server_module.find_browser, server_module.app_window_command,
         server_module.WINDOW_RELAUNCH_SECONDS) = kept


def test_a_browser_that_relaunches_itself_is_not_a_failure(folder):
    """Its process ends at once, its window's page connects a moment later: opened.

    Edge does this to finish an update; taking it for a failure opened the
    default browser too - a second editor, in somebody's own browser.
    """
    with stand_in_browser("pass", relaunch_seconds=5.0) as gui:
        threading.Timer(1.0, lambda: gui.answer("_page_open", {"page": "p"})).start()
        started = time.time()
        opened = gui._open_app_window(str(folder))
        took = time.time() - started
        watched = len(gui.lifetime._windows)
    return opened and took < 4 and watched == 0, \
        f"opened {opened} after {took:.1f}s, watching {watched} process(es)"


def test_a_browser_that_cannot_start_is_one(folder):
    with stand_in_browser("import sys; sys.stderr.write('no display'); sys.exit(1)") as gui:
        opened = gui._open_app_window(str(folder))
    return not opened, f"opened {opened}"


def test_a_window_closed_at_once_opens_no_tab(folder):
    """The page connected, then the window was closed within two seconds: still opened."""
    with stand_in_browser("import time; time.sleep(0.8)") as gui:
        threading.Timer(0.3, lambda: gui.answer("_page_open", {"page": "p"})).start()
        opened = gui._open_app_window(str(folder))
    return opened, f"opened {opened}"


def test_a_browser_that_stays_is_watched(folder):
    with stand_in_browser("import time; time.sleep(3)") as gui:
        threading.Timer(0.5, lambda: gui.answer("_page_open", {"page": "p"})).start()
        opened = gui._open_app_window(str(folder))
        watched = len(gui.lifetime._windows)
    return opened and watched == 1, f"opened {opened}, watching {watched}"


def test_one_start_at_a_time_claims_the_editor(folder):
    """The second claim fails while the first is held, and works once it is let go."""
    if not WINDOWS:
        return True, "Windows only so far"
    import ctypes
    kept = server_module.EDITOR_LOCK_NAME
    server_module.EDITOR_LOCK_NAME = f"Local\\ParamGen-selftest-{os.getpid()}"
    try:
        first = server_module.claim_the_editor()
        second = server_module.claim_the_editor()
        ctypes.windll.kernel32.CloseHandle(ctypes.c_void_p(first))
        third = server_module.claim_the_editor()
        if third:
            ctypes.windll.kernel32.CloseHandle(ctypes.c_void_p(third))
    finally:
        server_module.EDITOR_LOCK_NAME = kept
    ok = bool(first) and first is not True and second is None and bool(third)
    return ok, f"first {bool(first)}, second {second}, after letting go {bool(third)}"


def test_every_window_uses_one_kept_profile(folder):
    """No browser profile is left in the temp folder: one, var/browser, serves every start."""
    kept = (server_module.BROWSER_PROFILE, server_module.find_browser,
            server_module.webbrowser.open)
    server_module.BROWSER_PROFILE = folder / "var" / "browser"
    used = []
    server_module.find_browser = lambda: None                 # no window: say where it went
    server_module.webbrowser.open = lambda url, *args, **kwargs: used.append(url) or True
    temp = pathlib.Path(tempfile.gettempdir())
    before = {path.name for path in temp.glob("pl_editor_*")}
    try:
        gui = server_module.GuiServer.__new__(server_module.GuiServer)
        gui.host, gui.port, gui.lifetime = "127.0.0.1", free_port(), None
        gui._app_window, gui._profiles = True, []
        gui._page_seen = threading.Event()
        first, second = gui._profile_folder(), gui._profile_folder()
        gui.show()
        gui.show()
    finally:
        (server_module.BROWSER_PROFILE, server_module.find_browser,
         server_module.webbrowser.open) = kept
    new = {path.name for path in temp.glob("pl_editor_*")} - before
    ok = (first == second == str(folder / "var" / "browser") and pathlib.Path(first).is_dir()
          and not gui._profiles and not new and len(used) == 2)
    return ok, f"profile {first}; new temp profiles {sorted(new)}"


def test_another_copy_is_another_program(folder):
    """The installed ParamGen and a checkout's run.bat each have their own editor.

    A run.bat started while the installed one was open used to show the
    installed one - somebody trying a change looked at the old code.
    """
    with running_editor(close_with_window=True) as (server, thread):
        server.app_dir = folder / "another copy of ParamGen"
        other = server_module.probe(server.port)
        found = server_module.find_running_editor(server.port)
        server.app_dir = server_module.APP_DIR
        mine = server_module.probe(server.port)
    lock = server_module.EDITOR_LOCK_NAME
    ok = (other == server_module.OTHER and found is None and mine == server_module.EDITOR
          and lock.startswith("Local\\ParamGen-editor-")
          and lock != "Local\\ParamGen-editor-" + server_module.hashlib.sha1(
              server_module._app_key(folder).encode("utf-8")).hexdigest()[:16])
    return ok, f"another copy's editor: {other}, passed over: {found is None}; this copy's: {mine}"


def test_a_free_port_is_free(folder):
    port = free_port()
    return (server_module.port_is_free(port) and server_module.probe(port) == server_module.FREE
            and server_module.find_running_editor(port) is None,
            f"port {port}")


# ---- the package's parts ----------------------------------------------------------
#: Said by the cases that read the build's own files: a package leaves them out.
NO_PACKAGING = "SKIPPED: a package does not carry its build (paramgen/packaging)"


def test_the_launcher_builds(folder):
    """launcher.c compiles into ParamGen.exe - when MinGW-w64 is there."""
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    if not WINDOWS or shutil.which("gcc") is None:
        return True, "SKIPPED: no gcc (MinGW-w64) on the PATH"
    answer = subprocess.run(["gcc", "-DPARAMGEN_BUILD_LAUNCHER", "-O2", "-municode", "-mwindows", "-Wall", "-Wextra",
                             str(PACKAGING / "launcher.c"), "-o", str(folder / "ParamGen.exe")],
                            capture_output=True, text=True)
    if answer.returncode != 0 or answer.stderr.strip():
        return False, answer.stderr.strip()[:300]
    return (folder / "ParamGen.exe").is_file(), "ParamGen.exe, no warning"


def test_the_launcher_reports_a_broken_package(folder):
    """Started where python\\ or paramgen\\ is missing, it says so - it does not hang."""
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    text = (PACKAGING / "launcher.c").read_text(encoding="utf-8")
    ok = ("python\\\\pythonw.exe" in text and "GetFileAttributesW(python)" in text
          and "GetFileAttributesW(script)" in text and "MessageBoxW" in text
          and '-I \\"%ls\\"' in text)
    return ok, "checks python and the script, runs pythonw -I"


def test_the_build_leaves_this_machine_out(folder):
    """paramgen/var - this machine's lists and recent projects - never goes into a package."""
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    spec = importlib.util.spec_from_file_location("build_windows", PACKAGING / "build_windows.py")
    build = importlib.util.module_from_spec(spec)
    with contextlib.redirect_stdout(io.StringIO()):
        spec.loader.exec_module(build)
    # Exactly these - so everything run.bat and run.sh use (bin/, src/, templates/,
    # tests/, docs/) is in the package, as it is in git: one program, two ways
    # to start it.
    ok = (sorted(build.APP_LEFT_OUT) == sorted(["var", "packaging", "__pycache__", "*.pyc"])
          and set(build.BESIDE_THE_APP) >= {"smart_data", "parameter_descriptor"}
          and "site-packages" in build.PYTHON_LEFT_OUT
          and (PACKAGING / "paramgen.ico").is_file()
          and build.BUNDLE_FILE.name == app_home.BUNDLE_FILE.name)
    rc = build._resources("ParamGen.exe", "ParamGen", ["1", "4", "4", "0"])
    ok = ok and '1 ICON "paramgen.ico"' in rc and "FILEVERSION 1,4,4,0" in rc

    # ...and its drop-down lists are the developers' - the ones run.bat uses
    build.write_the_lists(folder)
    shipped = (folder / "paramgen" / "var" / "choices.json").read_bytes()
    developers = APP / "var" / "choices.json"
    ok = (ok and build.the_lists() == (developers if developers.is_file()
                                        else APP / "templates" / "choices.json")
          and shipped == build.the_lists().read_bytes())
    return ok, f"left out of paramgen/: {build.APP_LEFT_OUT}; lists: {build.the_lists()}"


def setup_script_lines():
    """paramgen.iss, one entry per line - a line ending in a backslash continues."""
    text = (PACKAGING / "paramgen.iss").read_text(encoding="utf-8")
    return [line.strip() for line in text.replace("\\\n", " ").splitlines()]


def inno_setup():
    """Inno Setup's compiler, found the way the build finds it; None without it."""
    spec = importlib.util.spec_from_file_location("build_windows", PACKAGING / "build_windows.py")
    build = importlib.util.module_from_spec(spec)
    with contextlib.redirect_stdout(io.StringIO()):
        spec.loader.exec_module(build)
    return build.find_inno_setup()


def test_the_setup_is_what_every_program_has(folder):
    """Welcome, the folder, the desktop icon (ticked), Finish with Launch - and no admin."""
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    lines = setup_script_lines()
    wanted = ["PrivilegesRequired=lowest", "DisableWelcomePage=no",
              r"DefaultDirName={autopf}\ParamGen", r"UninstallDisplayIcon={app}\ParamGen.exe",
              "CloseApplications=yes", "SetupIconFile=paramgen.ico",
              "AppId={{7C3E2A91-5B4D-4F0E-9A61-2D8C4B7E1F35}"]
    missing = [item for item in wanted if item not in lines]
    desktop_task = [line for line in lines if line.startswith('Name: "desktopicon"')]
    desktop_icon = [line for line in lines if line.startswith(r'Name: "{autodesktop}\ParamGen"')]
    launch = [line for line in lines if "{cm:LaunchProgram,ParamGen}" in line]
    ok = (not missing and len(desktop_task) == 1 and "unchecked" not in desktop_task[0]
          and len(desktop_icon) == 1 and "Tasks: desktopicon" in desktop_icon[0]
          and len(launch) == 1 and "postinstall" in launch[0])
    return ok, (f"missing {missing}" if missing
                else "for this user, desktop icon ticked, Launch ParamGen at the end")


def test_the_run_bat_menu_is_in_the_start_menu(folder):
    """Every run.bat action - Editor, Generate, Tests, Check this PC - one click away."""
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    menu = [line for line in setup_script_lines()
            if line.startswith(r'Name: "{group}\ParamGen menu (run.bat)"')]
    ok = (len(menu) == 1 and r'Filename: "{app}\paramgen\run.bat"' in menu[0]
          and r'WorkingDir: "{app}\paramgen"' in menu[0])
    return ok, menu[0] if menu else "no Start menu entry for run.bat"


def test_build_setup_bat_builds_with_what_it_needs(folder):
    """build_setup.bat: the Python run.bat would use, gcc found, the build run, and it waits."""
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    raw = (PACKAGING / "build_setup.bat").read_bytes()
    text = raw.decode("utf-8")
    ok = (b"\r\n" in raw and raw.count(b"\n") == raw.count(b"\r\n")
          and r'call "%~dp0..\bin\find_python.bat"' in text
          and '"%PYTHON%" build_windows.py %*' in text
          and "BrechtSanders.WinLibs" in text and "pause" in text)
    return ok, "CRLF, find_python.bat, gcc from winget, build_windows.py, pause"


def test_an_update_brings_the_developers_lists(folder):
    """var/choices.json is written by every install and update; nothing else of var/ ever.

    The users cannot change the lists, so an update must bring the developers'
    new ones - it used to keep whatever the machine had.  (Asked for.)
    """
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    sources = [line for line in setup_script_lines() if line.startswith("Source:")]
    lists = [line for line in sources if "choices.json" in line]
    everything = [line for line in sources if "choices.json" not in line]
    ok = (len(lists) == 1 and "onlyifdoesntexist" not in lists[0] and "ignoreversion" in lists[0]
          and len(everything) == 1 and r'Excludes: "\paramgen\var\*"' in everything[0])
    return ok, f"the lists: {lists[0] if lists else None}"


def test_the_program_has_no_drop_down_lists_dialog(folder):
    """The installed ParamGen shows the lists and cannot change them; run.bat can.  (Asked for.)"""
    import pl_gui.workspace as workspace_module
    from pl_gui.api import LISTS_NOT_EDITABLE, Api
    workspace = workspace_module.Workspace(settings_file=folder / "settings.json")
    users, developers = Api(workspace, lists_editable=False), Api(workspace)
    refused = users.set_defines({"list": "systemNames", "values": ["SYS_X = 1"]})
    state = users.state({})
    web = APP / "src" / "pl_gui" / "web"
    app_js = (web / "app.js").read_text(encoding="utf-8")
    server_py = (APP / "src" / "pl_gui" / "server.py").read_text(encoding="utf-8")
    ok = (refused == {"ok": False, "message": LISTS_NOT_EDITABLE}
          and state["listsEditable"] is False and developers.state({})["listsEditable"] is True
          and "Api(self.workspace, lists_editable=not is_bundled())" in server_py
          and """[data-action="choices"]').hidden =""" in app_js
          and "if (this.state.listsEditable === false) return;" in app_js
          and "forThisCopy(item.hint)" in app_js)
    return ok, f"the program: {refused.get('message', '')[:60]}..."


def test_the_setup_compiles(folder):
    """paramgen.iss compiles into a setup program - when Inno Setup is there."""
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    iscc = inno_setup() if WINDOWS else None
    if iscc is None:
        return True, "SKIPPED: Inno Setup 6 is not installed"
    source = folder / "package"
    for name in ("ParamGen.exe", "README.txt", "paramgen/var/choices.json",
                 "paramgen/var/settings.json", "paramgen/docs/parameter_list_user_manual_fa.pdf",
                 "paramgen/docs/parameter_list_developer_manual_fa.pdf"):
        (source / name).parent.mkdir(parents=True, exist_ok=True)
        (source / name).write_bytes(b"stand-in")
    version = "09.08.07"
    answer = subprocess.run([str(iscc), "/Q", f"/DAppVersion={version}", "/DVersionNumbers=9.8.7.0",
                             f"/DSourceDir={source}", f"/DOutputDir={folder}",
                             str(PACKAGING / "paramgen.iss")],
                            capture_output=True, text=True, cwd=PACKAGING)
    setup = folder / f"ParamGen-Setup-{version}.exe"
    if answer.returncode != 0 or not setup.is_file():
        return False, (answer.stdout + answer.stderr)[-400:]
    # Read both version strings as Windows Explorer does, including the leading zeros.
    info = subprocess.run(
        ["powershell.exe", "-NoProfile", "-NonInteractive", "-Command",
         "$v = [Diagnostics.FileVersionInfo]::GetVersionInfo($env:PARAMGEN_TEST_SETUP); "
         "$v.FileVersion.Trim(); $v.ProductVersion.Trim()"],
        env={**os.environ, "PARAMGEN_TEST_SETUP": str(setup)}, capture_output=True, text=True)
    if info.returncode or info.stdout.split() != [version, version]:
        return False, f"Expected file and product versions {version}: {(info.stdout + info.stderr).strip()}"
    return True, f"{setup.name}, {setup.stat().st_size // 1024} KB"


def test_a_failed_build_says_why_and_leaves_no_folder(folder):
    """A step that fails is named, with its reason; no half-made folder stays behind.

    A build that stopped half way left dist/ParamGen-<version>-windows-x64
    with only python/ in it, and no setup - and nothing said why.
    """
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    spec = importlib.util.spec_from_file_location("build_windows", PACKAGING / "build_windows.py")
    build = importlib.util.module_from_spec(spec)
    with contextlib.redirect_stdout(io.StringIO()):
        spec.loader.exec_module(build)
    if build.find_inno_setup() is None or shutil.which("gcc") is None:
        return True, "SKIPPED: the build's tools (gcc, Inno Setup) are not here"

    def broken(python, target):
        target.mkdir(parents=True)
        (target / "python.exe").write_bytes(b"half")
        raise OSError("the disk is full (a stand-in)")

    build.copy_python = broken
    build.find_python = lambda: pathlib.Path(sys.base_prefix)
    build.python_version = lambda python: "3.x"
    kept = sys.argv
    sys.argv = ["build_windows.py", "--out", str(folder)]
    said = io.StringIO()
    try:
        with contextlib.redirect_stdout(said):
            code = build.main()
    finally:
        sys.argv = kept
    text = said.getvalue()
    log = folder / build.LOG_NAME
    left = [path.name for path in folder.iterdir() if path.is_dir()]
    ok = (code == 1 and "FAILED while copying Python" in text
          and "the disk is full" in text and not left
          and log.is_file() and "FAILED while copying Python" in log.read_text(encoding="utf-8"))
    return ok, f"exit {code}; folders left {left}; log {log.name if log.is_file() else None}"


def test_a_setup_that_differs_from_the_checkout_is_not_made(folder):
    """One file of the package changed - the build stops and names it."""
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    spec = importlib.util.spec_from_file_location("build_windows", PACKAGING / "build_windows.py")
    build = importlib.util.module_from_spec(spec)
    with contextlib.redirect_stdout(io.StringIO()):
        spec.loader.exec_module(build)
    stage = folder / "stage"
    with contextlib.redirect_stdout(io.StringIO()):
        build.copy_app(stage)
        build.write_the_lists(stage)
    clean = None
    try:
        build.check_same_as_this_checkout(stage, say=lambda text: None)
    except Exception as error:          # noqa: BLE001 - no Python here: the 2nd half stops
        clean = str(error)
    tampered = stage / "paramgen" / "src" / "pl_codegen" / "codegen" / "literals.py"
    tampered.write_text(tampered.read_text(encoding="utf-8") + "\n# changed\n", encoding="utf-8")
    try:
        build.check_same_as_this_checkout(stage, say=lambda text: None)
        caught = ""
    except RuntimeError as error:
        caught = str(error)
    # the clean copy gets past the files (it has no Python, so the second half stops it)
    ok = ("differ from this checkout" not in (clean or "")
          and "differ from this checkout" in caught and "literals.py" in caught)
    return ok, caught[:160] or "the changed file was not noticed"


def test_installer_checks_both_formats_without_sample_folders(folder):
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    spec = importlib.util.spec_from_file_location("build_windows", PACKAGING / "build_windows.py")
    build = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(build)
    stage = folder / "stage"
    with patch.object(build, "BESIDE_THE_APP", ["smart_data", "parameter_descriptor"]):
        build.copy_app(stage)
    build.write_the_lists(stage)
    messages = []
    python = pathlib.Path(sys.executable)
    build.compare_generated_code(stage, {"first": python, "second": python}, messages.append)
    ok = all(any(f"test_{fmt}:" in message for message in messages)
             and not (stage / f"test_{fmt}").exists() for fmt in ("smart_data", "param_table"))
    return ok, " | ".join(message.strip() for message in messages)


def test_a_held_setup_file_is_tried_again(folder):
    """An antivirus holding the new setup does not fail the build.  (Reported.)

    "Resource update error: EndUpdateResource failed" - Inno Setup could not
    write the icon and version into a setup a scanner was reading.  Here a
    thread holds the new file the moment it appears, longer than Inno Setup
    waits on its own; the build must say so, wait and make the setup anyway.
    """
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    if not WINDOWS:
        return True, "Windows only"
    spec = importlib.util.spec_from_file_location("build_windows", PACKAGING / "build_windows.py")
    build = importlib.util.module_from_spec(spec)
    with contextlib.redirect_stdout(io.StringIO()):
        spec.loader.exec_module(build)
    iscc = build.find_inno_setup()
    if iscc is None:
        return True, "SKIPPED: Inno Setup 6 is not installed"
    import ctypes
    from ctypes import wintypes
    stage = folder / "stage"
    for name in ("ParamGen.exe", "README.txt", "paramgen/var/choices.json",
                 "paramgen/docs/parameter_list_user_manual_fa.pdf",
                 "paramgen/docs/parameter_list_developer_manual_fa.pdf"):
        (stage / name).parent.mkdir(parents=True, exist_ok=True)
        (stage / name).write_bytes(b"stand-in")
    setup = folder / f"ParamGen-Setup-{build.__version__}.exe"
    kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
    kernel32.CreateFileW.restype = wintypes.HANDLE
    kernel32.CreateFileW.argtypes = [wintypes.LPCWSTR, wintypes.DWORD, wintypes.DWORD,
                                     ctypes.c_void_p, wintypes.DWORD, wintypes.DWORD,
                                     wintypes.HANDLE]
    held = []

    def hold():                       # what a scanner reading the new .exe looks like
        deadline = time.time() + 60
        while time.time() < deadline and not held:
            # where Inno Setup writes it: the build's working folder
            new = next(iter(folder.glob(f".making-*/try-*/{setup.name}")), None)
            if new is not None:
                handle = kernel32.CreateFileW(str(new), 0x80000000, 0, None, 3, 0, None)
                if handle and handle != wintypes.HANDLE(-1).value:
                    held.append(time.time())
                    time.sleep(9)
                    kernel32.CloseHandle(handle)
                    return
            time.sleep(0.005)

    holder = threading.Thread(target=hold, daemon=True)
    holder.start()
    said = []
    try:
        made = build.make_setup(iscc, stage, folder, say=said.append)
    except subprocess.CalledProcessError as error:
        return False, f"the build failed: {build._reason(error)[:300]}"
    holder.join(timeout=30)
    if not held:
        return True, "SKIPPED: the file could not be held in time on this run"
    leftovers = [path.name for path in folder.glob(".making-*")]
    # Held while Inno Setup wrote it: tried again.  Held just after: waited for,
    # then put in place.  Either way the setup is made.
    ok = (made == setup and made.is_file() and not leftovers
          and all("trying again" in line or "waiting" in line for line in said))
    return ok, (f"held {len(held)} time(s), tried again {len(said)} time(s), "
                f"then made {made.name}; working folders left: {leftovers}"
                + ("" if ok else f"; made {made} (wanted {setup}); said {said}"))


def test_a_held_old_setup_is_waited_for(folder):
    """The last build's setup, still held by the antivirus, is replaced once it is let go.

    A build started right after another failed: the setup just made was held,
    and could not be removed.
    """
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    spec = importlib.util.spec_from_file_location("build_windows", PACKAGING / "build_windows.py")
    build = importlib.util.module_from_spec(spec)
    with contextlib.redirect_stdout(io.StringIO()):
        spec.loader.exec_module(build)
    target = folder / "old.exe"
    target.write_bytes(b"old")
    new = folder / "new.exe"
    new.write_bytes(b"new")
    calls = []

    def replace():                   # held twice, then let go - as a scanner does
        calls.append(time.time())
        if len(calls) < 3:
            raise PermissionError(32, "The process cannot access the file because it is "
                                      "being used by another process")
        os.replace(new, target)

    said = []
    kept = build.time.sleep
    build.time.sleep = lambda seconds: None
    try:
        build.patiently(replace, "putting old.exe in place", said.append)
    finally:
        build.time.sleep = kept
    ok = target.read_bytes() == b"new" and len(calls) == 3 and len(said) == 1
    return ok, f"tried {len(calls)} times, said: {said[0].strip() if said else None}"


def test_prepare_loads_and_starts_nothing(folder):
    """run_gui.py --prepare, what the setup runs: loads what a start loads, and ends."""
    port = free_port()
    answer = subprocess.run([sys.executable, str(APP / "bin" / "run_gui.py"), "--prepare",
                             "-p", str(port)], capture_output=True, text=True, timeout=120)
    ok = answer.returncode == 0 and server_module.port_is_free(port) and not answer.stdout
    return ok, f"exit {answer.returncode}; {answer.stderr.strip()[-200:] or 'said nothing'}"


def test_the_version_is_shown_like_any_program(folder):
    """Title bar, start screen and About say which ParamGen this is.  (Asked for.)"""
    from pl_codegen import __version__
    from pl_gui.api import _tool_info
    tool = _tool_info()
    web = APP / "src" / "pl_gui" / "web"
    app_js = (web / "app.js").read_text(encoding="utf-8")
    index = (web / "index.html").read_text(encoding="utf-8")
    title = app_js.split("  windowTitle(state) {", 1)[1].split("\n  },", 1)[0]
    about = app_js.split("  about() {", 1)[1].split("\n  },", 1)[0]
    ok = (tool["version"] == __version__ and {"python", "folder", "installed"} <= set(tool)
          and "state.tool.version" in title and "APP_TITLE" in title
          and 'data-action="about">About ParamGen' in index
          and 'id="start-version"' in index and "tool.version" in about
          and '"about": () => this.about()' in app_js)
    return ok, f"version {tool['version']}, Python {tool['python']}, installed {tool['installed']}"


def test_run_bat_uses_the_bundled_python_first(folder):
    text = (APP / "bin" / "find_python.bat").read_text(encoding="utf-8")
    first_try = text.index('call :try "%~dp0..\\..\\python\\python.exe"')
    return first_try < text.index("where python.exe"), "the package's python is tried first"


CASES = [
    ("a package starts projects in Documents", test_a_package_starts_projects_in_documents),
    ("the editor stops with its last page", test_the_editor_stops_when_its_last_page_closes),
    ("a reload does not stop it", test_a_reload_does_not_stop_it),
    ("it stops when its windows end", test_it_stops_when_its_windows_end),
    ("a page in another window keeps it running",
     test_a_page_in_another_window_keeps_it_running),
    ("a page gone without a goodbye is forgotten",
     test_a_page_gone_without_a_goodbye_is_forgotten),
    ("quit closes, unless unsaved", test_quit_closes_unless_unsaved),
    ("--stop reports as the setup reads it", test_stop_reports_as_the_setup_reads_it),
    ("without a window it keeps running", test_without_a_window_it_keeps_running),
    ("a second start finds the first", test_a_second_start_finds_the_first),
    ("a browser that relaunches itself has opened",
     test_a_browser_that_relaunches_itself_is_not_a_failure),
    ("a browser that cannot start has not", test_a_browser_that_cannot_start_is_one),
    ("a window closed at once opens no tab", test_a_window_closed_at_once_opens_no_tab),
    ("a browser that stays is watched", test_a_browser_that_stays_is_watched),
    ("one start at a time claims the editor", test_one_start_at_a_time_claims_the_editor),
    ("every window uses one kept profile", test_every_window_uses_one_kept_profile),
    ("another copy is another program", test_another_copy_is_another_program),
    ("a free port is free", test_a_free_port_is_free),
    ("the launcher builds", test_the_launcher_builds),
    ("the launcher reports a broken package", test_the_launcher_reports_a_broken_package),
    ("the build leaves this machine out", test_the_build_leaves_this_machine_out),
    ("the setup is what every program has", test_the_setup_is_what_every_program_has),
    ("the run.bat menu is in the Start menu", test_the_run_bat_menu_is_in_the_start_menu),
    ("build_setup.bat builds with what it needs", test_build_setup_bat_builds_with_what_it_needs),
    ("an update brings the developers' lists", test_an_update_brings_the_developers_lists),
    ("the program has no Drop-down lists dialog", test_the_program_has_no_drop_down_lists_dialog),
    ("the setup compiles", test_the_setup_compiles),
    ("a failed build says why, leaves no folder",
     test_a_failed_build_says_why_and_leaves_no_folder),
    ("a setup unlike the checkout is not made",
     test_a_setup_that_differs_from_the_checkout_is_not_made),
    ("both generators work without sample folders", test_installer_checks_both_formats_without_sample_folders),
    ("a held setup file is tried again", test_a_held_setup_file_is_tried_again),
    ("a held old setup is waited for", test_a_held_old_setup_is_waited_for),
    ("--prepare loads and starts nothing", test_prepare_loads_and_starts_nothing),
    ("the version is shown like any program", test_the_version_is_shown_like_any_program),
    ("run.bat uses the bundled Python first", test_run_bat_uses_the_bundled_python_first),
]


def main() -> int:
    failures = 0
    for title, test in CASES:
        with tempfile.TemporaryDirectory(prefix="pl_package_", ignore_cleanup_errors=True) as raw:
            try:
                ok, note = test(pathlib.Path(raw))
            except Exception as error:            # noqa: BLE001
                ok, note = False, f"blew up: {error!r}"
        mark = paint("PASS", GREEN) if ok else paint("FAIL", BOLD + BRIGHT_RED)
        print(f"  [{mark}] {title:<46} {note}")
        failures += 0 if ok else 1

    print()
    if failures:
        print(paint(f"{failures} of {len(CASES)} package case(s) FAILED.", BOLD + BRIGHT_RED))
        return 1
    print(paint(f"All {len(CASES)} package cases passed.", GREEN))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
