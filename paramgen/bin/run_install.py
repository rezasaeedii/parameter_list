"""Installs the ParamGen package this file is part of - or removes it.

    Install ParamGen.exe                     (double-clicked in the unpacked zip)
    python run_install.py                    the same
    python run_install.py --uninstall        what Settings > Apps runs

For one user, with no administrator rights and no internet connection: see
``src/pl_install/install.py``.  The other options are for tests and scripts.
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

from pl_install.install import (APP_NAME, Places, Ui, install,  # noqa: E402
                                package_root, uninstall)


def main() -> int:
    parser = argparse.ArgumentParser(description="Install or remove ParamGen for this user.")
    parser.add_argument("--uninstall", action="store_true",
                        help="remove the ParamGen this file belongs to")
    parser.add_argument("--target", type=Path, default=None,
                        help="install into this folder instead of "
                             "%%LOCALAPPDATA%%\\Programs\\ParamGen (no shortcuts, "
                             "no Settings > Apps entry)")
    parser.add_argument("--quiet", action="store_true",
                        help="ask nothing and show nothing; the exit code says how it went")
    arguments = parser.parse_args()

    if not sys.platform.startswith("win"):
        print("Only Windows packages can be installed so far. Run ParamGen from the "
              "unpacked folder: ./paramgen/run.sh")
        return 4

    if arguments.target is not None:
        places = Places(target=arguments.target, register=False)
    else:
        places = Places.default()
    ui = Ui.quiet() if arguments.quiet else _dialogs()

    if arguments.uninstall:
        target = arguments.target or package_root()
        finish_later = Path(sys.executable).resolve().is_relative_to(Path(target).resolve())
        return 0 if uninstall(target, places, ui, finish_later=finish_later) else 1

    installed = install(package_root(), places, ui)
    if installed is None:
        return 1
    if not arguments.quiet and ui.ask(f"Start {APP_NAME} now?"):
        import subprocess
        subprocess.Popen([str(installed / f"{APP_NAME}.exe")], cwd=str(installed))
    return 0


def _dialogs() -> Ui:
    from pl_install import windows
    title = f"{APP_NAME} setup"
    return Ui(ask=lambda text: windows.ask(title, text),
              inform=lambda text: windows.inform(title, text),
              fail=lambda text: windows.inform(title, text, error=True))


if __name__ == "__main__":
    raise SystemExit(main())
