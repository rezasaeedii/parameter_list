"""Installing and uninstalling a ParamGen package - for one user, no administrator.

A package (see ``paramgen/packaging/README.md``) is a folder that runs as it
is: ParamGen.exe, the app in ``paramgen/``, its own Python in ``python/``,
the C library and the sample projects beside them.  Installing copies that
folder to where programs of one user live - ``%LOCALAPPDATA%\\Programs\\ParamGen``
- and adds what makes it a program on that machine: shortcuts in the Start
menu and on the desktop, and an entry under *Settings > Apps* to uninstall it.

Nothing is downloaded and nothing needs an administrator: everything written
belongs to the user running it.

An upgrade replaces the program folder and keeps ``paramgen/var`` - the
drop-down lists of the machine and the recent projects - so a new version
starts where the old one stopped.  Projects are never inside the program
folder (see ``app_home.projects_home``), so neither an upgrade nor an
uninstall can touch one.
"""

from __future__ import annotations

import json
import os
import shutil
import subprocess
import sys
import time
from dataclasses import dataclass, field
from pathlib import Path
from typing import Callable, Dict, List, Optional

from pl_codegen.app_home import APP_DIR, BUNDLE_FILE

#: The program's name: its folder, its shortcuts and its Settings > Apps entry.
APP_NAME = "ParamGen"

#: What an upgrade carries over from the copy it replaces.
KEPT = (Path("paramgen") / "var",)

#: What is not copied into the installed program: the installer itself
#: (the installed copy uninstalls from Settings > Apps) and what Python writes
#: while it runs.
NOT_COPIED = ("Install ParamGen.exe", "__pycache__", "*.pyc")

#: The manuals the Start menu offers, by the name of their shortcut.
MANUALS = {
    "ParamGen user manual": Path("paramgen/docs/parameter_list_user_manual_fa.pdf"),
    "ParamGen developer manual": Path("paramgen/docs/parameter_list_developer_manual_fa.pdf"),
}


class InstallError(Exception):
    """Something a person has to be told, in a sentence: the install did not happen."""


@dataclass
class Ui:
    """How the installer talks to the person: dialogs, or nothing (``quiet``)."""

    ask: Callable[[str], bool]
    inform: Callable[[str], None]
    fail: Callable[[str], None]

    @classmethod
    def quiet(cls) -> "Ui":
        """Says yes to everything and shows nothing - for tests and scripts."""
        return cls(ask=lambda _text: True, inform=lambda _text: None,
                   fail=lambda _text: None)


@dataclass
class Places:
    """Where an install goes.  The defaults are the real ones; a test gives its own."""

    target: Path
    start_menu: Optional[Path] = None       # None: no Start menu shortcuts
    desktop: Optional[Path] = None          # None: no desktop shortcut
    register: bool = True                   # the Settings > Apps entry
    key_name: str = APP_NAME

    @classmethod
    def default(cls) -> "Places":
        from . import windows
        base = Path(os.environ.get("LOCALAPPDATA") or Path.home() / "AppData" / "Local")
        return cls(target=base / "Programs" / APP_NAME,
                   start_menu=windows.known_folder("programs") / APP_NAME,
                   desktop=windows.known_folder("desktop"))


@dataclass
class Bundle:
    """What ``paramgen_bundle.json`` says about one copy of the package."""

    version: str = ""
    platform: str = ""
    python: str = ""
    extra: Dict[str, object] = field(default_factory=dict)

    @classmethod
    def read(cls, root: Path) -> Optional["Bundle"]:
        try:
            data = json.loads((root / BUNDLE_FILE.name).read_text(encoding="utf-8"))
        except (OSError, ValueError):
            return None
        if not isinstance(data, dict):
            return None
        return cls(version=str(data.get("version", "")), platform=str(data.get("platform", "")),
                   python=str(data.get("python", "")), extra=data)


def package_root() -> Path:
    """The package this code runs from: the folder that holds ``paramgen/``."""
    return APP_DIR.parent


def install(source: Path, places: Places, ui: Ui) -> Optional[Path]:
    """Install the package *source* at *places*; the installed folder, or ``None``.

    ``None`` means it did not happen - the person said no, or *ui* was told why.
    """
    source, target = Path(source).resolve(), Path(places.target)
    bundle = Bundle.read(source)
    if bundle is None:
        ui.fail("This is not a ParamGen package: paramgen_bundle.json is missing. "
                "Install from the folder the ParamGen zip file was unpacked into.")
        return None
    if target.exists() and target.resolve() == source:
        ui.inform(f"ParamGen {bundle.version} is installed here already:\n{target}")
        return None

    installed = Bundle.read(target) if target.is_dir() else None
    question = (f"Replace ParamGen {installed.version or '(unknown version)'} with "
                f"{bundle.version}?\n\nYour drop-down lists and recent projects are kept. "
                f"Projects are not touched." if installed else
                f"Install ParamGen {bundle.version} for {_user()}?")
    question += (f"\n\nFolder: {target}\n"
                 + ("Shortcuts: Start menu and desktop\n" if places.start_menu else "")
                 + "\nNo administrator rights and no internet connection are needed.")
    if not ui.ask(question):
        return None

    try:
        _copy_in(source, target)
    except InstallError as error:
        ui.fail(str(error))
        return None
    _stamp(target, bundle)

    problems: List[str] = []
    try:
        _shortcuts(target, places)
    except OSError as error:
        problems.append(f"The shortcuts could not be made ({error}). Start ParamGen "
                        f"with ParamGen.exe in the folder above.")
    if places.register:
        try:
            _register(target, bundle, places.key_name)
        except OSError as error:
            problems.append(f"It could not be added to Settings > Apps ({error}).")

    text = f"ParamGen {bundle.version} is installed.\n\n{target}"
    if problems:
        text += "\n\n" + "\n".join(problems)
    ui.inform(text)
    return target


def uninstall(target: Path, places: Places, ui: Ui, *, finish_later: bool = False) -> bool:
    """Remove the installed ParamGen at *target*; ``True`` when it is gone (or going).

    *finish_later* is for the uninstaller started from the installed copy: the
    Python running it is inside *target* and cannot delete itself, so the last
    files go a few seconds after it ends (see :func:`_remove_after_exit`).
    """
    target = Path(target)
    bundle = Bundle.read(target)
    if bundle is None:
        ui.fail(f"No ParamGen is installed at\n{target}")
        return False
    if not ui.ask(f"Remove ParamGen {bundle.version}?\n\n{target}\n\n"
                  f"Your projects are not touched. The drop-down lists and the list of "
                  f"recent projects kept by the program are removed with it."):
        return False
    if _editor_running() or _in_use(target):
        ui.fail("ParamGen is running. Close its window, then uninstall again.")
        return False

    for link in _links(places):
        try:
            link.unlink()
        except FileNotFoundError:
            pass
    if places.start_menu is not None:
        shutil.rmtree(places.start_menu, ignore_errors=True)
    if places.register:
        from . import windows
        windows.unregister(places.key_name)

    if finish_later:
        _remove_after_exit(target)
    else:
        shutil.rmtree(target)
    ui.inform("ParamGen was removed.")
    return True


# -- the steps ----------------------------------------------------------------
def _copy_in(source: Path, target: Path) -> None:
    """Copy *source* to *target*, keeping :data:`KEPT` of a copy already there.

    The new copy is made beside the old one and swapped in at the end, so an
    install that fails half way leaves the old program as it was.
    """
    staging = target.with_name(target.name + ".new")
    previous = target.with_name(target.name + ".old")
    for leftover in (staging, previous):
        shutil.rmtree(leftover, ignore_errors=True)
    target.parent.mkdir(parents=True, exist_ok=True)
    try:
        shutil.copytree(source, staging, ignore=shutil.ignore_patterns(*NOT_COPIED))
    except OSError as error:
        shutil.rmtree(staging, ignore_errors=True)
        raise InstallError(f"ParamGen could not be copied to {target.parent}:\n{error}")

    if target.exists():
        for kept in KEPT:
            if (target / kept).is_dir():
                shutil.rmtree(staging / kept, ignore_errors=True)
                shutil.copytree(target / kept, staging / kept)
        try:
            target.rename(previous)
        except OSError:
            shutil.rmtree(staging, ignore_errors=True)
            raise InstallError("ParamGen is running, or one of its files is open. "
                               "Close it, then install again.")
        staging.rename(target)
        shutil.rmtree(previous, ignore_errors=True)
    else:
        staging.rename(target)


def _stamp(target: Path, bundle: Bundle) -> None:
    """Note in the installed copy's bundle file when, and that, it was installed."""
    data = dict(bundle.extra)
    data["installed"] = time.strftime("%Y-%m-%d %H:%M:%S")
    (target / BUNDLE_FILE.name).write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")


def _links(places: Places) -> List[Path]:
    links = []
    if places.start_menu is not None:
        links.append(places.start_menu / f"{APP_NAME}.lnk")
        links += [places.start_menu / f"{name}.lnk" for name in MANUALS]
    if places.desktop is not None:
        links.append(places.desktop / f"{APP_NAME}.lnk")
    return links


def _shortcuts(target: Path, places: Places) -> None:
    if places.start_menu is None and places.desktop is None:
        return
    from . import windows
    program = target / f"{APP_NAME}.exe"
    description = "Parameter list editor and code generator"
    for folder in (places.start_menu, places.desktop):
        if folder is not None:
            windows.make_shortcut(folder / f"{APP_NAME}.lnk", program,
                                  description=description, icon=program)
    if places.start_menu is not None:
        for name, manual in MANUALS.items():
            if (target / manual).is_file():
                windows.make_shortcut(places.start_menu / f"{name}.lnk", target / manual,
                                      description=name)


def _register(target: Path, bundle: Bundle, key_name: str) -> None:
    from . import windows
    pythonw = target / "python" / "pythonw.exe"
    script = target / "paramgen" / "bin" / "run_install.py"
    windows.register(key_name, {
        "DisplayName": APP_NAME,
        "DisplayVersion": bundle.version,
        "DisplayIcon": str(target / f"{APP_NAME}.exe"),
        "InstallLocation": str(target),
        "UninstallString": f'"{pythonw}" -I "{script}" --uninstall',
        "NoModify": 1,
        "NoRepair": 1,
        "EstimatedSize": _size_kb(target),
        "InstallDate": time.strftime("%Y%m%d"),
    })


def _size_kb(folder: Path) -> int:
    total = 0
    for path in folder.rglob("*"):
        try:
            if path.is_file():
                total += path.stat().st_size
        except OSError:
            pass
    return total // 1024


def _editor_running() -> bool:
    """Whether a ParamGen editor answers on its ports right now."""
    from pl_gui.server import find_running_editor
    return find_running_editor() is not None


def _in_use(target: Path) -> bool:
    """Whether a program runs from *target* - checked the way Windows says it:
    a folder with an open file in it cannot be renamed."""
    probe = target / "paramgen"
    moved = target / "paramgen.in-use-check"
    try:
        probe.rename(moved)
    except OSError:
        return probe.exists()
    moved.rename(probe)
    return False


def _remove_after_exit(target: Path) -> None:
    """Delete *target* once this Python, which lives in it, has ended.

    Everything but the running Python goes now; a hidden ``cmd`` waits a few
    seconds and removes the rest.
    """
    for child in target.iterdir():
        if child.name == "python":
            continue
        if child.is_dir():
            shutil.rmtree(child, ignore_errors=True)
        else:
            try:
                child.unlink()
            except OSError:
                pass
    if sys.platform.startswith("win"):
        subprocess.Popen(
            f'cmd /c ping -n 4 127.0.0.1 >nul & rmdir /s /q "{target}"',
            creationflags=subprocess.CREATE_NO_WINDOW | subprocess.DETACHED_PROCESS,
            cwd=str(target.parent), close_fds=True)
    else:
        shutil.rmtree(target, ignore_errors=True)


def _user() -> str:
    return os.environ.get("USERNAME") or os.environ.get("USER") or "this user"
