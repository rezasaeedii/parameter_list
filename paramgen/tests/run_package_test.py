# -*- coding: utf-8 -*-
"""The offline package: installing it, and the editor closing with its window.

Run it with::

    python tests/run_package_test.py

Nothing here touches the real installation places: every install goes into a
temporary folder, its shortcuts into temporary folders, and the one case that
writes a Settings > Apps entry uses a name of its own and removes it again.
The editor's servers run on free ports of their own, with no window.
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

APP = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(APP / "src"))

from pl_codegen.logging_utils import (BOLD, BRIGHT_RED, GREEN,  # noqa: E402
                                      colour_supported, paint)
import pl_codegen.logging_utils as _logging_utils               # noqa: E402
import pl_codegen.app_home as app_home                          # noqa: E402
import pl_gui.server as server_module                           # noqa: E402
from pl_install import install as installer                     # noqa: E402

_logging_utils._colour_enabled = colour_supported()

WINDOWS = sys.platform.startswith("win")
PACKAGING = APP / "packaging"


# ---- helpers ----------------------------------------------------------------
def fake_package(folder: pathlib.Path, version: str = "01.02.03") -> pathlib.Path:
    """A package-shaped folder: what install() copies, small enough for a test."""
    root = folder / "package"
    (root / "paramgen" / "bin").mkdir(parents=True)
    (root / "paramgen" / "bin" / "run_gui.py").write_text("# the editor\n", encoding="utf-8")
    (root / "paramgen" / "docs").mkdir()
    (root / "paramgen" / "docs" / "parameter_list_user_manual_fa.pdf").write_bytes(b"%PDF")
    (root / "python").mkdir()
    (root / "python" / "pythonw.exe").write_bytes(b"MZ")
    (root / "ParamGen.exe").write_bytes(b"MZ")
    (root / "Install ParamGen.exe").write_bytes(b"MZ")
    (root / "paramgen" / "bin" / "__pycache__").mkdir()
    (root / "paramgen" / "bin" / "__pycache__" / "x.pyc").write_bytes(b"")
    (root / app_home.BUNDLE_FILE.name).write_text(
        json.dumps({"name": "ParamGen", "version": version, "platform": "windows-x64"}),
        encoding="utf-8")
    return root


class Recorder:
    """A Ui that answers yes and remembers what it was told."""

    def __init__(self, answer: bool = True) -> None:
        self.asked, self.told, self.failed = [], [], []
        self.answer = answer
        self.ui = installer.Ui(ask=self._ask, inform=self.told.append, fail=self.failed.append)

    def _ask(self, text):
        self.asked.append(text)
        return self.answer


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


# ---- installing -----------------------------------------------------------------
def test_an_install_copies_the_package(folder):
    """The package lands in the target; the installer and byte code stay behind."""
    source = fake_package(folder)
    target = folder / "Programs" / "ParamGen"
    recorder = Recorder()
    done = installer.install(source, installer.Places(target=target, register=False),
                             recorder.ui)
    stamped = json.loads((target / app_home.BUNDLE_FILE.name).read_text(encoding="utf-8"))
    ok = (done == target and (target / "ParamGen.exe").is_file()
          and (target / "paramgen" / "bin" / "run_gui.py").is_file()
          and not (target / "Install ParamGen.exe").exists()
          and not list(target.rglob("__pycache__"))
          and stamped.get("version") == "01.02.03" and "installed" in stamped
          and not (folder / "Programs" / "ParamGen.new").exists()
          and len(recorder.asked) == 1 and "Install ParamGen 01.02.03" in recorder.asked[0]
          and not recorder.failed)
    return ok, f"installed {done}; asked {recorder.asked[:1]}; failed {recorder.failed}"


def test_no_means_nothing_is_installed(folder):
    source = fake_package(folder)
    target = folder / "Programs" / "ParamGen"
    recorder = Recorder(answer=False)
    done = installer.install(source, installer.Places(target=target, register=False),
                             recorder.ui)
    return done is None and not target.exists(), f"target exists: {target.exists()}"


def test_an_upgrade_keeps_the_lists_and_the_recent_projects(folder):
    """paramgen/var - the machine's drop-down lists, the recent projects - survives."""
    target = folder / "Programs" / "ParamGen"
    places = installer.Places(target=target, register=False)
    installer.install(fake_package(folder / "one", "01.00.00"), places, Recorder().ui)
    (target / "paramgen" / "var").mkdir()
    (target / "paramgen" / "var" / "choices.json").write_text('{"mine": 1}', encoding="utf-8")
    (target / "left_over_by_the_old_version.txt").write_text("x", encoding="utf-8")

    recorder = Recorder()
    installer.install(fake_package(folder / "two", "02.00.00"), places, recorder.ui)
    kept = (target / "paramgen" / "var" / "choices.json").read_text(encoding="utf-8")
    version = json.loads((target / app_home.BUNDLE_FILE.name).read_text())["version"]
    ok = (kept == '{"mine": 1}' and version == "02.00.00"
          and not (target / "left_over_by_the_old_version.txt").exists()
          and not (folder / "Programs" / "ParamGen.old").exists()
          and "Replace ParamGen 01.00.00 with 02.00.00" in recorder.asked[0])
    return ok, f"kept {kept!r}, version {version}, asked {recorder.asked[:1]}"


def test_a_running_copy_is_not_replaced(folder):
    """A file open in the installed copy (it runs) stops the upgrade - the old copy stays whole."""
    if not WINDOWS:
        return True, "only Windows refuses to rename a folder with an open file in it"
    target = folder / "Programs" / "ParamGen"
    places = installer.Places(target=target, register=False)
    installer.install(fake_package(folder / "one", "01.00.00"), places, Recorder().ui)
    recorder = Recorder()
    with open(target / "paramgen" / "bin" / "run_gui.py", "rb"):
        done = installer.install(fake_package(folder / "two", "02.00.00"), places, recorder.ui)
    version = json.loads((target / app_home.BUNDLE_FILE.name).read_text())["version"]
    ok = (done is None and version == "01.00.00" and recorder.failed
          and "running" in recorder.failed[0]
          and not (folder / "Programs" / "ParamGen.new").exists())
    return ok, f"version {version}; told {recorder.failed}"


def test_only_a_package_installs(folder):
    source = fake_package(folder)
    (source / app_home.BUNDLE_FILE.name).unlink()
    recorder = Recorder()
    done = installer.install(source, installer.Places(target=folder / "t", register=False),
                             recorder.ui)
    return (done is None and recorder.failed and "not a ParamGen package" in recorder.failed[0],
            f"told {recorder.failed}")


def test_installing_onto_itself_says_so(folder):
    source = fake_package(folder)
    recorder = Recorder()
    done = installer.install(source, installer.Places(target=source, register=False),
                             recorder.ui)
    return (done is None and recorder.told and "installed here already" in recorder.told[0]
            and not recorder.asked, f"told {recorder.told}")


def test_shortcuts_are_made_and_removed(folder):
    """Start menu (the program and the manuals) and desktop - real .lnk files."""
    if not WINDOWS:
        return True, "Windows shortcuts only"
    target = folder / "Programs" / "ParamGen"
    places = installer.Places(target=target, start_menu=folder / "start" / "ParamGen",
                              desktop=folder / "desktop", register=False)
    installer.install(fake_package(folder), places, Recorder().ui)
    links = sorted(path.relative_to(folder).as_posix() for path in folder.rglob("*.lnk"))
    expected = ["desktop/ParamGen.lnk", "start/ParamGen/ParamGen user manual.lnk",
                "start/ParamGen/ParamGen.lnk"]
    target_named = b"ParamGen.exe" in (folder / "desktop" / "ParamGen.lnk").read_bytes() or \
        "ParamGen.exe".encode("utf-16-le") in (folder / "desktop" / "ParamGen.lnk").read_bytes()

    gone = installer.uninstall(target, places, Recorder().ui)
    left = sorted(path.name for path in folder.rglob("*.lnk"))
    ok = (links == expected and target_named and gone and not target.exists()
          and not left and not (folder / "start" / "ParamGen").exists())
    return ok, f"made {links}; after uninstall {left}, target exists {target.exists()}"


def test_the_apps_entry_is_written_and_removed(folder):
    """Settings > Apps: under HKEY_CURRENT_USER, with a name only this test uses."""
    if not WINDOWS:
        return True, "Windows only"
    from pl_install import windows
    key = f"ParamGen-selftest-{os.getpid()}"
    target = folder / "Programs" / "ParamGen"
    places = installer.Places(target=target, register=True, key_name=key)
    try:
        installer.install(fake_package(folder), places, Recorder().ui)
        entry = windows.registered(key)
        installer.uninstall(target, places, Recorder().ui)
        after = windows.registered(key)
    finally:
        windows.unregister(key)
    ok = (entry.get("DisplayName") == "ParamGen" and entry.get("DisplayVersion") == "01.02.03"
          and "--uninstall" in str(entry.get("UninstallString"))
          and str(target) in str(entry.get("UninstallString"))
          and entry.get("NoModify") == 1 and not after)
    return ok, f"entry {sorted(entry)}; after uninstall {after}"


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


def test_a_free_port_is_free(folder):
    port = free_port()
    return (server_module.port_is_free(port) and server_module.probe(port) == server_module.FREE
            and server_module.find_running_editor(port) is None,
            f"port {port}")


# ---- the package's parts ----------------------------------------------------------
#: Said by the cases that read the build's own files: a package leaves them out.
NO_PACKAGING = "SKIPPED: a package does not carry its build (paramgen/packaging)"


def test_the_launcher_builds(folder):
    """launcher.c compiles into both programs - when MinGW-w64 is there."""
    if not PACKAGING.is_dir():
        return True, NO_PACKAGING
    if not WINDOWS or shutil.which("gcc") is None:
        return True, "SKIPPED: no gcc (MinGW-w64) on the PATH"
    built = []
    for exe, defines in (("ParamGen.exe", []), ("Install ParamGen.exe", ["-DPARAMGEN_INSTALL"])):
        answer = subprocess.run(["gcc", "-O2", "-municode", "-mwindows", "-Wall", "-Wextra",
                                 *defines, str(PACKAGING / "launcher.c"),
                                 "-o", str(folder / exe)], capture_output=True, text=True)
        if answer.returncode != 0 or answer.stderr.strip():
            return False, f"{exe}: {answer.stderr.strip()[:300]}"
        built.append(exe)
    return True, ", ".join(built)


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
    ok = ("var" in build.APP_LEFT_OUT and "packaging" in build.APP_LEFT_OUT
          and "site-packages" in build.PYTHON_LEFT_OUT
          and (PACKAGING / "paramgen.ico").is_file()
          and build.BUNDLE_FILE.name == app_home.BUNDLE_FILE.name)
    rc = build._resources("ParamGen.exe", "ParamGen", ["1", "4", "4", "0"])
    ok = ok and '1 ICON "paramgen.ico"' in rc and "FILEVERSION 1,4,4,0" in rc

    # ...and the machine it goes to starts with the company's lists, not none
    build.write_the_lists(folder)
    shipped = (folder / "paramgen" / "var" / "choices.json").read_bytes()
    ok = ok and shipped == (APP / "templates" / "choices.json").read_bytes()
    return ok, f"left out of paramgen/: {build.APP_LEFT_OUT}; lists: the company's"


def test_run_bat_uses_the_bundled_python_first(folder):
    text = (APP / "bin" / "find_python.bat").read_text(encoding="utf-8")
    first_try = text.index('call :try "%~dp0..\\..\\python\\python.exe"')
    return first_try < text.index("where python.exe"), "the package's python is tried first"


CASES = [
    ("an install copies the package", test_an_install_copies_the_package),
    ("no means nothing is installed", test_no_means_nothing_is_installed),
    ("an upgrade keeps the lists and recent projects",
     test_an_upgrade_keeps_the_lists_and_the_recent_projects),
    ("a running copy is not replaced", test_a_running_copy_is_not_replaced),
    ("only a package installs", test_only_a_package_installs),
    ("installing onto itself says so", test_installing_onto_itself_says_so),
    ("shortcuts are made and removed", test_shortcuts_are_made_and_removed),
    ("the Settings > Apps entry", test_the_apps_entry_is_written_and_removed),
    ("a package starts projects in Documents", test_a_package_starts_projects_in_documents),
    ("the editor stops with its last page", test_the_editor_stops_when_its_last_page_closes),
    ("a reload does not stop it", test_a_reload_does_not_stop_it),
    ("it stops when its windows end", test_it_stops_when_its_windows_end),
    ("a page in another window keeps it running",
     test_a_page_in_another_window_keeps_it_running),
    ("without a window it keeps running", test_without_a_window_it_keeps_running),
    ("a second start finds the first", test_a_second_start_finds_the_first),
    ("a browser that relaunches itself has opened",
     test_a_browser_that_relaunches_itself_is_not_a_failure),
    ("a browser that cannot start has not", test_a_browser_that_cannot_start_is_one),
    ("a window closed at once opens no tab", test_a_window_closed_at_once_opens_no_tab),
    ("a browser that stays is watched", test_a_browser_that_stays_is_watched),
    ("one start at a time claims the editor", test_one_start_at_a_time_claims_the_editor),
    ("a free port is free", test_a_free_port_is_free),
    ("the launcher builds", test_the_launcher_builds),
    ("the launcher reports a broken package", test_the_launcher_reports_a_broken_package),
    ("the build leaves this machine out", test_the_build_leaves_this_machine_out),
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
