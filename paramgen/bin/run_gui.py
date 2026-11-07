"""Starts the graphical parameter-list editor.

    cd tools
    python run_gui.py

The editor runs entirely on this machine:

  * the server binds to 127.0.0.1, the loopback interface, so nothing on the
    network can reach it;
  * the pages reference no external file, so nothing leaves the machine;
  * when a Chromium based browser is installed, the editor opens in its own
    window - no address bar, no tabs - started with every background-networking
    switch turned off.  Otherwise the default browser is used.

Close the window and press Ctrl+C here to stop the server.
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

# paramgen/bin/<this file> -> the code is in paramgen/src, which is put on the import
# path here.  Every entry point does exactly this and nothing else, so there
# is one obvious place to look when an import goes wrong.
APP_DIR = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(APP_DIR / "src"))

import logging  # noqa: E402

from pl_codegen.app_home import PROJECT_FILE_NAME, VAR_DIR, last_project  # noqa: E402
from pl_codegen.errors import CodeGeneratorError  # noqa: E402
from pl_codegen.logging_utils import get_logger, setup_logging  # noqa: E402
import time  # noqa: E402

from pl_gui.server import (DEFAULT_PORT, PORT_TRIES, GuiServer,  # noqa: E402
                           ask_to_quit, ask_to_show, claim_the_editor, find_running_editor,
                           wait_for_process)

#: Where the editor writes what it would print, when it has no console to print
#: to - started from the ParamGen shortcut, by pythonw.
LOG_FILE = VAR_DIR / "editor.log"


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Parameter list editor. Opens one project at a time.")
    parser.add_argument("project", nargs="?", type=Path,
                        help=f"the project to open: its folder, or its "
                             f"{PROJECT_FILE_NAME}. Default: the one opened last")
    parser.add_argument("-c", "--config", type=Path, default=None,
                        help="the same thing, spelled as an option")
    parser.add_argument("-p", "--port", type=int, default=DEFAULT_PORT,
                        help=f"port to listen on; when it is taken, the next free one "
                             f"of {PORT_TRIES} is used")
    parser.add_argument("--no-browser", action="store_true",
                        help="do not open anything; just print the address, and keep "
                             "running until Ctrl+C")
    parser.add_argument("--tab", action="store_true",
                        help="open a tab in the default browser instead of a "
                             "separate application window")
    parser.add_argument("--prepare", action="store_true",
                        help="load everything the editor needs, then stop - what the "
                             "setup program runs, so the first start is not the slow one")
    parser.add_argument("--stop", action="store_true",
                        help="close this copy's editor if it runs - what the setup and the "
                             "uninstaller run first.  Exit 3: it has unsaved changes, and "
                             "was left open")
    arguments = parser.parse_args()

    if arguments.prepare:
        return _prepare()
    if arguments.stop:
        return _stop_running(arguments.port)

    setup_logging()

    opening = not arguments.no_browser
    # Started again while it runs - a second click on the shortcut - the editor
    # that runs shows one more window, and nothing else starts.  A second
    # server used to bind the same port and edit the same lists behind the
    # first one's back.
    if opening:
        running = find_running_editor(arguments.port)
        if running is not None and ask_to_show(running):
            get_logger().info("the editor already runs on port %d - showed it", running)
            return 0
        # Kept for as long as this editor runs (see claim_the_editor).
        global _CLAIM
        _CLAIM = claim_the_editor()
        if _CLAIM is None:
            return _wait_for_the_other_start(arguments.port)

    # Only now: the log is the one of the editor that serves, and a second
    # start that just asked for a window must not empty it.
    if sys.stderr is None:
        _log_to_file()

    # No project is a normal way to start: the editor shows its start screen
    # with the recent projects on it, which is exactly what a machine that has
    # just had the app copied onto it should see.
    chosen = arguments.project or arguments.config or last_project()
    try:
        server = GuiServer(chosen, port=arguments.port)
    except CodeGeneratorError as error:
        _tell(str(error))
        return 2

    # The port asked for, or - when the editor opens its own window, so nobody
    # has to type the address - the next free one.
    last = arguments.port + (PORT_TRIES if opening else 1)
    while True:
        try:
            server.bind()
            break
        except OSError as error:
            if server.port + 1 >= last:
                _tell(f"The editor could not start: port {server.port} is in use "
                      f"({error}).\n\nStart it with another port: run.bat editor -p 9000")
                return 3
            server.port += 1

    server.serve_forever(open_browser=opening, app_window=not arguments.tab)
    return 0


#: This editor's claim on being the one of the session, held until it ends.
_CLAIM = None

#: How long a start waits for another that is still on its way up.
WAIT_FOR_THE_OTHER_SECONDS = 90


def _wait_for_the_other_start(port: int) -> int:
    """Another start of the editor is under way: show it once it serves."""
    deadline = time.monotonic() + WAIT_FOR_THE_OTHER_SECONDS
    while time.monotonic() < deadline:
        running = find_running_editor(port)
        if running is not None and ask_to_show(running):
            get_logger().info("another start of the editor came up on port %d - showed it",
                              running)
            return 0
        time.sleep(0.5)
    _tell("ParamGen is already starting, or running without answering. Wait a moment "
          "and start it again - or end pythonw.exe in the Task Manager.")
    return 3


#: What --stop answers: closed (or not running), unsaved changes, would not close.
STOPPED, UNSAVED, STILL_RUNNING = 0, 3, 4


def _stop_running(port: int) -> int:
    """Close this copy's running editor, as the setup asks before it replaces it.

    Files the editor runs from cannot be replaced or removed while it runs:
    an uninstall left the program folder behind, an update could not write.
    With unsaved changes it stays open - the setup says so - because closing
    would throw them away.
    """
    running = find_running_editor(port)
    if running is None:
        return STOPPED
    answer = ask_to_quit(running)
    if answer is None:
        return STILL_RUNNING
    if answer.get("unsaved"):
        print("ParamGen has unsaved changes - save them and close it.")
        return UNSAVED
    # the process itself, which holds the files a moment longer than its port
    return STOPPED if wait_for_process(answer.get("pid"), 20) else STILL_RUNNING


def _prepare() -> int:
    """Open, once, every file a start of the editor opens - and start nothing.

    The first start after an install read every one of them for the first
    time, and the antivirus scanned each: 20 seconds with nothing on the
    screen.  The setup program runs this while it still shows its progress,
    where waiting is expected, so the icon opens the editor at once.
    """
    import pl_gui.api        # noqa: F401 - the imports are the point
    from pl_gui import native_dialog
    native_dialog.available()                # tkinter and Tcl, as the Open dialog loads them
    return 0


def _log_to_file() -> None:
    """With no console (pythonw), what would be printed goes to var/editor.log."""
    try:
        LOG_FILE.parent.mkdir(parents=True, exist_ok=True)
        handler = logging.FileHandler(LOG_FILE, mode="w", encoding="utf-8")
    except OSError:
        return
    handler.setFormatter(logging.Formatter("%(asctime)s %(levelname)-8s %(message)s"))
    get_logger().addHandler(handler)


def _tell(message: str) -> None:
    """Say why the editor did not start - in a message box when there is no console."""
    if sys.stderr is not None:
        print(message)
        return
    get_logger().error(message)
    if sys.platform.startswith("win"):
        import ctypes
        ctypes.windll.user32.MessageBoxW(None, message, "ParamGen", 0x10)


if __name__ == "__main__":
    raise SystemExit(main())
