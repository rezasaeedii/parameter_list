"""Builds the ParamGen setup program: one .exe that installs it like any program.

    python paramgen/packaging/build_windows.py [--python DIR] [--out DIR] [--zip]

``dist/ParamGen-Setup-<version>.exe`` is what is handed to somebody: they
double-click it and go through the setup every Windows program has (see
``paramgen.iss``), and ParamGen is on their desktop.  It brings its own
Python, so the machine it goes to needs no Python, no internet connection and
no administrator.  ``--zip`` also makes a zip of the same folder, which runs
where it is unpacked, with no setup at all.

What gets installed - the same layout as this repository, plus three things::

    ParamGen/
        ParamGen.exe              starts the editor           (launcher.c)
        paramgen_bundle.json      "this is a package", version, Python
        README.txt
        python/                   a private copy of a full CPython, tkinter included
        paramgen/                 the app, as it is in git - minus var/
        smart_data/  parameter_descriptor/
        test_smart_data/  test_param_table/
        README.md

What the machine that BUILDS it needs (not the one it goes to):

* a CPython 3.11 or newer with tkinter, to copy - by default the newest
  ``%LOCALAPPDATA%\\Python\\pythoncore-3.*-64`` (the Python install manager's),
  else the one running this;
* MinGW-w64 ``gcc`` and ``windres`` on the PATH, for ParamGen.exe;
* Inno Setup 6 (``winget install JRSoftware.InnoSetup``), for the setup.

Nothing is downloaded.  Of ``paramgen/var`` only the drop-down lists go in -
the developers', the ones run.bat uses (see the_lists); the rest of it is
this machine's own state.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
import zipfile
from pathlib import Path
from typing import Callable, List, Optional

PACKAGING = Path(__file__).resolve().parent
APP = PACKAGING.parent                  # paramgen/
REPO = APP.parent                       # the repository's top folder
sys.path.insert(0, str(APP / "src"))
sys.path.insert(0, str(APP))

from pl_codegen import __version__  # noqa: E402
from pl_codegen.app_home import BUNDLE_FILE  # noqa: E402

PLATFORM = "windows-x64"

#: The Python the package brings, when this machine has it: a release line
#: with a year of fixes behind it rather than the newest .0.  Any other 3.11+
#: is taken when it is not there (newest first), or the one named with --python.
PREFERRED_PYTHON = 14

#: Copied from the repository, beside paramgen/.
BESIDE_THE_APP = ["smart_data", "parameter_descriptor", "test_smart_data",
                  "test_param_table", "README.md"]

#: Never copied out of paramgen/: this machine's state, byte code, and the
#: packaging itself.
APP_LEFT_OUT = ["var", "packaging", "__pycache__", "*.pyc"]

#: Files of the Python folder, at its top level.
PYTHON_TOP = ["python.exe", "pythonw.exe", "python3.dll", "LICENSE.txt",
              "vcruntime140.dll", "vcruntime140_1.dll"]

#: Parts of the Python's library ParamGen never uses.  The standard library
#: is otherwise taken whole (as a zip - see zip_the_library): what the tool
#: imports is not worth guessing at.
PYTHON_LEFT_OUT = ["__pycache__", "*.pyc", "*.pdb", "test", "tests", "idlelib",
                   "turtledemo", "ensurepip", "site-packages", "_test*.pyd",
                   "python.cat"]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--python", type=Path, default=None,
                        help="the Python installation to copy (its folder)")
    parser.add_argument("--out", type=Path, default=REPO / "dist",
                        help="where the folder and the setup go (default: dist/ of the repo)")
    parser.add_argument("--zip", action="store_true",
                        help="also zip the folder: a copy that runs where it is unpacked")
    parser.add_argument("--keep-folder", action="store_true",
                        help="keep the folder the setup is made from (dist/ParamGen-...)")
    arguments = parser.parse_args()

    python = arguments.python or find_python()
    if python is None:
        print("No Python 3.11+ installation with tkinter was found to copy. "
              "Name one with --python.")
        return 2
    for tool in ("gcc", "windres"):
        if shutil.which(tool) is None:
            print(f"'{tool}' is not on the PATH. Install MinGW-w64 (winget install "
                  f"BrechtSanders.WinLibs.POSIX.UCRT) and open a new terminal.")
            return 2
    iscc = find_inno_setup()
    if iscc is None:
        print("Inno Setup 6 was not found. Install it: winget install JRSoftware.InnoSetup")
        return 2

    name = f"ParamGen-{__version__}-{PLATFORM}"
    out = arguments.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    stage = out / name
    setup = out / f"ParamGen-Setup-{__version__}.exe"
    log = _Log(out / LOG_NAME)
    log.say(f"Building ParamGen-Setup-{__version__}.exe - this takes about a minute.")
    log.say(f"  Python : {python}  ({python_version(python)})")

    # Every step says what it does before it starts: the copying and the
    # compressing are long and silent, and a window that says nothing for a
    # minute looks stuck - closing it left a half-made folder and no setup.
    steps = [
        ("clearing the last build", lambda: _clear(stage, setup, log.say)),
        ("copying Python", lambda: copy_python(python, stage / "python")),
        ("copying ParamGen", lambda: copy_app(stage)),
        ("making ParamGen.exe", lambda: build_launchers(stage)),
        ("writing the package notes", lambda: (write_bundle_file(stage, python),
                                               write_readme(stage))),
        ("checking that the copy runs on its own", lambda: smoke_test(stage, log.say)),
        ("compiling ParamGen's code", lambda: precompile(stage)),
        ("adding the developers' drop-down lists", lambda: write_the_lists(stage)),
        ("checking it gives exactly what this checkout gives",
         lambda: check_same_as_this_checkout(stage, log.say)),
        ("making the setup (the longest step)", lambda: make_setup(iscc, stage, out, log.say)),
    ]
    if arguments.zip:
        steps.append(("making the zip", lambda: make_zip(stage, out / f"{name}.zip")))
    for number, (title, step) in enumerate(steps, start=1):
        log.say(f"  [{number}/{len(steps)}] {title} ...")
        try:
            step()
        except (Exception, SystemExit) as error:          # noqa: BLE001 - said, and stops
            log.say("")
            log.say(f"  FAILED while {title}:")
            log.say(f"    {_reason(error)}")
            # no half-made folder left behind to wonder about
            shutil.rmtree(stage, ignore_errors=True)
            log.say("")
            log.say(f"  Nothing was built. All of the above is in {log.path}")
            log.close()
            return 1

    log.say("")
    log.say(f"  setup  : {setup}  ({megabytes(setup.stat().st_size)})")
    if arguments.zip:
        archive = out / f"{name}.zip"
        log.say(f"  zip    : {archive}  ({megabytes(archive.stat().st_size)})")
    # What is handed over is the setup; the folder it was made from is only
    # kept when asked for - beside it, it was one more thing to wonder about.
    if arguments.keep_folder:
        log.say(f"  folder : {stage}  ({megabytes(folder_size(stage))})")
    else:
        shutil.rmtree(stage, ignore_errors=True)
    log.close()
    return 0


#: Written into the output folder by every build: what it said, step by step -
#: read after the window is gone.
LOG_NAME = "build-log.txt"


class _Log:
    """Says a line in the window and keeps it for build-log.txt."""

    def __init__(self, path: Path) -> None:
        self.path = path
        self.lines: List[str] = [time.strftime("%Y-%m-%d %H:%M:%S")]

    def say(self, text: str) -> None:
        print(text, flush=True)
        self.lines.append(text)

    def close(self) -> None:
        try:
            self.path.write_text("\n".join(self.lines) + "\n", encoding="utf-8")
        except OSError:
            pass


#: How long a step waits for a file another program holds, before it gives up.
PATIENCE_SECONDS = 90


def patiently(action: Callable[[], None], what: str, say=print) -> None:
    """Do *action*; while another program holds the file, wait and try again.

    A brand-new .exe is held for a while after it is written - the antivirus
    scans it, Explorer reads its icon - and deleting or replacing it then
    fails ("being used by another process").  A build started right after
    the last one failed on exactly that.  Waiting a few seconds is all it
    takes; only when the file stays held for PATIENCE_SECONDS is it an error.
    """
    deadline = time.monotonic() + PATIENCE_SECONDS
    told = False
    while True:
        try:
            action()
            return
        except PermissionError as error:
            if time.monotonic() > deadline:
                raise RuntimeError(
                    f"{what}: {error}. Another program keeps it open - a ParamGen started "
                    f"from the dist folder, or the setup file open somewhere? Close it and "
                    f"build again.") from error
            if not told:
                say(f"        {what}: held by another program (the antivirus, most likely) "
                    f"- waiting ...")
                told = True
            time.sleep(3)


def _clear(stage: Path, setup: Path, say=print) -> None:
    """Remove the folder the last build of this version left.

    The setup it made stays until the new one is ready (see make_setup): a
    failed build leaves the last good setup where it was.
    """
    def remove() -> None:
        if stage.exists():
            shutil.rmtree(stage)
    patiently(remove, f"removing {stage.name}", say)
    stage.mkdir(parents=True)


def _reason(error: BaseException) -> str:
    """One readable reason, with the output of a tool that failed."""
    if isinstance(error, subprocess.CalledProcessError):
        output = "\n".join(part for part in (error.stdout, error.stderr) if part)
        tool = Path(str(error.cmd[0])).name if error.cmd else "a tool"
        return f"{tool} failed (exit {error.returncode}):\n{output.strip()[-2000:]}"
    return f"{type(error).__name__}: {error}"


# -- the Python ------------------------------------------------------------------
def find_python() -> Optional[Path]:
    """An installed CPython of the install manager (see :data:`PREFERRED_PYTHON`),
    else the running one's."""
    candidates: List[Path] = []
    base = Path(os.environ.get("LOCALAPPDATA", "")) / "Python"
    for folder in base.glob("pythoncore-3.*-64"):
        found = re.fullmatch(r"pythoncore-3\.(\d+)-64", folder.name)
        if found and int(found.group(1)) >= 11 and (folder / "python.exe").is_file():
            candidates.append(folder)
    minor = lambda folder: int(folder.name.split(".")[1].split("-")[0])  # noqa: E731
    candidates.sort(key=lambda folder: (minor(folder) == PREFERRED_PYTHON, minor(folder)))
    for folder in reversed(candidates):
        if has_tkinter(folder):
            return folder
    running = Path(sys.base_prefix)
    if sys.version_info >= (3, 11) and has_tkinter(running):
        return running
    return None


def has_tkinter(folder: Path) -> bool:
    return (folder / "DLLs" / "_tkinter.pyd").is_file() and (folder / "Lib" / "tkinter").is_dir()


def python_version(folder: Path) -> str:
    return subprocess.run([str(folder / "python.exe"), "-I", "-c",
                           "import sys; print('.'.join(map(str, sys.version_info[:3])))"],
                          capture_output=True, text=True, check=True).stdout.strip()


def copy_python(source: Path, target: Path) -> None:
    """A private copy of *source*: what runs ParamGen, and nothing it never uses."""
    target.mkdir(parents=True)
    for name in PYTHON_TOP:
        if (source / name).is_file():
            shutil.copy2(source / name, target / name)
    for dll in source.glob("python3*.dll"):
        # python3t.dll is the free-threaded build's - a different Python
        if not dll.name.startswith("python3t"):
            shutil.copy2(dll, target / dll.name)
    left_out = shutil.ignore_patterns(*PYTHON_LEFT_OUT)
    shutil.copytree(source / "DLLs", target / "DLLs", ignore=left_out)
    shutil.copytree(source / "Lib", target / "Lib", ignore=left_out)
    if (source / "tcl").is_dir():           # Tcl/Tk 8 keeps its scripts here
        shutil.copytree(source / "tcl", target / "tcl", ignore=left_out)
    zip_the_library(target)


#: Run by the package's own Python, in its folder: the standard library, as
#: byte code, into python3XX.zip, and a python3XX._pth that makes it the
#: library.  The same layout as python.org's "embeddable package".
_ZIP_THE_LIBRARY = r"""
import shutil, sys, zipfile
from pathlib import Path
folder = Path(sys.argv[1])
name = f"python{sys.version_info[0]}{sys.version_info[1]}"
with zipfile.PyZipFile(folder / f"{name}.zip", "w", zipfile.ZIP_DEFLATED) as library:
    for entry in sorted((folder / "Lib").iterdir()):
        if entry.name in ("site-packages", "__pycache__"):
            continue
        if entry.suffix == ".py" or (entry.is_dir() and (entry / "__init__.py").is_file()):
            library.writepy(str(entry))
(folder / f"{name}._pth").write_text(f"{name}.zip\nDLLs\n", encoding="utf-8")
shutil.rmtree(folder / "Lib")
"""


def zip_the_library(target: Path) -> None:
    """The standard library as one zip of byte code, instead of ~1000 files.

    Opening each of them the first time, with an antivirus scanning every
    one, is what a fresh copy's first start spends most of its time on: ten
    seconds became five.  The ``._pth`` file next to it names the library -
    and, like ``-I``, keeps PYTHONPATH and the user's site-packages out.  The
    byte code is the bundled Python's own, compiled by it.
    """
    subprocess.run([str(target / "python.exe"), "-I", "-c", _ZIP_THE_LIBRARY, str(target)],
                   check=True, cwd=target, capture_output=True, text=True)


# -- the app ---------------------------------------------------------------------------
def copy_app(stage: Path) -> None:
    shutil.copytree(APP, stage / "paramgen", ignore=shutil.ignore_patterns(*APP_LEFT_OUT))
    for name in BESIDE_THE_APP:
        source = REPO / name
        if source.is_dir():
            shutil.copytree(source, stage / name,
                            ignore=shutil.ignore_patterns("__pycache__", "*.pyc"))
        elif source.is_file():
            shutil.copy2(source, stage / name)


def version_numbers() -> List[str]:
    """``01.04.04`` as the four numbers a Windows file version is: 1, 4, 4, 0."""
    return [str(int(part)) for part in (re.findall(r"\d+", __version__) + ["0"] * 4)[:4]]


def build_launchers(stage: Path) -> None:
    """ParamGen.exe, from launcher.c, with the icon and the version."""
    with tempfile.TemporaryDirectory() as work_folder:
        work = Path(work_folder)
        shutil.copy2(PACKAGING / "paramgen.ico", work / "paramgen.ico")
        rc = work / "resources.rc"
        rc.write_text(_resources("ParamGen.exe", "ParamGen - parameter list editor",
                                 version_numbers()), encoding="utf-8")
        subprocess.run(["windres", str(rc), "-O", "coff", "-o", str(work / "resources.o")],
                       check=True, cwd=work, capture_output=True, text=True)
        subprocess.run(["gcc", "-DPARAMGEN_BUILD_LAUNCHER", "-O2", "-s", "-static", "-municode", "-mwindows",
                        str(PACKAGING / "launcher.c"), str(work / "resources.o"),
                        "-o", str(stage / "ParamGen.exe")],
                       check=True, cwd=work, capture_output=True, text=True)


def find_inno_setup() -> Optional[Path]:
    """ISCC.exe, Inno Setup's compiler: on the PATH, or where Inno Setup installs it."""
    found = shutil.which("ISCC")
    if found:
        return Path(found)
    places = []
    if os.environ.get("LOCALAPPDATA"):                    # winget --scope user
        places.append(Path(os.environ["LOCALAPPDATA"]) / "Programs")
    for variable in ("ProgramFiles(x86)", "ProgramFiles"):
        if os.environ.get(variable):
            places.append(Path(os.environ[variable]))
    for place in places:
        candidate = place / "Inno Setup 6" / "ISCC.exe"
        if candidate.is_file():
            return candidate
    return None


#: How many times Inno Setup is run when the setup it has just written is held
#: by another program for a moment (see make_setup).
SETUP_TRIES = 5

#: What Inno Setup says when that happens - nothing else is tried again: a
#: mistake in paramgen.iss fails the same way every time.
HELD_FILE_SIGNS = ("EndUpdateResource", "Resource update error",
                   "being used by another process", "Access is denied")


def make_setup(iscc: Path, stage: Path, out: Path, say=print) -> Path:
    """dist/ParamGen-Setup-<version>.exe, from paramgen.iss and the folder *stage*.

    The last thing Inno Setup does is write the icon and the version into the
    setup it has made - and an antivirus that is busy scanning the brand-new
    .exe holds it just then: "Resource update error: EndUpdateResource
    failed".  It comes and goes; a second try a few seconds later finds the
    file free.  So that failure is tried again, with a longer wait each time -
    each try in a folder of its own, so a file still held from the last one is
    not in the way.  The finished setup replaces the one in *out* only at the
    end: until then the last good setup stays where it was.
    """
    name = f"ParamGen-Setup-{__version__}.exe"
    final = out / name
    work = out / f".making-{__version__}"
    shutil.rmtree(work, ignore_errors=True)            # left by a build that stopped
    for attempt in range(1, SETUP_TRIES + 1):
        folder = work / f"try-{attempt}"
        folder.mkdir(parents=True, exist_ok=True)
        command = [str(iscc), "/Q", f"/DAppVersion={__version__}",
                   f"/DVersionNumbers={'.'.join(version_numbers())}",
                   f"/DSourceDir={stage}", f"/DOutputDir={folder}",
                   str(PACKAGING / "paramgen.iss")]
        answer = subprocess.run(command, cwd=PACKAGING, capture_output=True, text=True)
        if answer.returncode == 0:
            patiently(lambda: os.replace(folder / name, final), f"putting {name} in place", say)
            for _ in range(10):                           # its leftovers, when let go
                shutil.rmtree(work, ignore_errors=True)
                if not work.exists():
                    break
                time.sleep(1)
            return final
        output = f"{answer.stdout}\n{answer.stderr}"
        if attempt == SETUP_TRIES or not any(sign in output for sign in HELD_FILE_SIGNS):
            shutil.rmtree(work, ignore_errors=True)
            raise subprocess.CalledProcessError(answer.returncode, command,
                                                answer.stdout, answer.stderr)
        wait = 5 * attempt
        say(f"        the new setup file was held by another program (the antivirus, "
            f"most likely) - trying again in {wait} s ({attempt + 1}/{SETUP_TRIES}) ...")
        time.sleep(wait)
    raise AssertionError("not reached")


def _resources(exe: str, description: str, numbers: List[str]) -> str:
    comma = ",".join(numbers)
    return f"""1 ICON "paramgen.ico"
1 VERSIONINFO
FILEVERSION {comma}
PRODUCTVERSION {comma}
FILEOS 0x40004
FILETYPE 0x1
BEGIN
  BLOCK "StringFileInfo"
  BEGIN
    BLOCK "040904B0"
    BEGIN
      VALUE "FileDescription", "{description}"
      VALUE "FileVersion", "{__version__}"
      VALUE "ProductName", "ParamGen"
      VALUE "ProductVersion", "{__version__}"
      VALUE "OriginalFilename", "{exe}"
    END
  END
  BLOCK "VarFileInfo"
  BEGIN
    VALUE "Translation", 0x409, 1200
  END
END
"""


def write_bundle_file(stage: Path, python: Path) -> None:
    data = {"name": "ParamGen", "version": __version__, "platform": PLATFORM,
            "python": python_version(python), "built": time.strftime("%Y-%m-%d %H:%M:%S")}
    (stage / BUNDLE_FILE.name).write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")


def write_readme(stage: Path) -> None:
    lines = [
        f"ParamGen {__version__} - parameter list editor and code generator",
        "",
        "Start it from the ParamGen icon on the desktop or in the Start menu.",
        "Closing its window closes ParamGen.",
        "",
        "It brings its own Python and never uses the network.",
        "Remove it in Settings > Apps, like any other program.",
        "",
        "The manuals are in the Start menu, and in paramgen\\docs (Persian).",
        "The sample projects (test_smart_data, test_param_table) are examples: copy",
        "one to a folder of your own before you change it.",
        "",
        "-" * 72,
        "",
        f"ParamGen {__version__} - ویرایشگر و تولیدکننده‌ی کد لیست پارامتر",
        "",
        "از آیکون ParamGen روی دسکتاپ یا در منوی Start اجرا کنید.",
        "با بستن پنجره‌اش برنامه بسته می‌شود.",
        "حذف: Settings > Apps، مثل هر برنامه‌ی دیگر.",
        "راهنماها در منوی Start و در paramgen\\docs هستند.",
        "",
    ]
    (stage / "README.txt").write_text("\r\n".join(lines), encoding="utf-8")


# -- checks and the zip ------------------------------------------------------------
def smoke_test(stage: Path, say=print) -> None:
    """The copy really runs on its own: its Python, tkinter, the tool."""
    python = stage / "python" / "python.exe"
    checks = [
        # Tcl() starts the interpreter the Open dialogs need - its own script
        # library included - without opening a window
        [str(python), "-I", "-c", "import tkinter, ctypes, winreg; "
         "print('python ok, Tcl', tkinter.Tcl().eval('info patchlevel'))"],
        [str(python), "-I", str(stage / "paramgen" / "bin" / "run_generate.py"), "--version"],
    ]
    for command in checks:
        answer = subprocess.run(command, capture_output=True, text=True, cwd=stage)
        if answer.returncode != 0:
            raise SystemExit(f"smoke test failed: {' '.join(command)}\n{answer.stdout}"
                             f"{answer.stderr}")
        say(f"        {answer.stdout.strip().splitlines()[-1]}")
    for pycache in stage.rglob("__pycache__"):          # left by the checks
        shutil.rmtree(pycache, ignore_errors=True)
    shutil.rmtree(stage / "paramgen" / "var", ignore_errors=True)


#: A line of generated output that says WHEN it was made - the one thing two
#: builds of the same lists may differ in.
_WHEN = re.compile(r"Generated at|generatedAt=")


def check_same_as_this_checkout(stage: Path, say=print) -> None:
    """The setup holds THIS code, and gives what this code gives.  Or no setup.

    Two promises, checked on every build, because a customer gets the one and
    somebody else may run the other (run.bat, run.sh):

    1. every file of paramgen/ (byte code and var/ aside), of the C library
       and of the sample projects is byte for byte the one in this checkout;
    2. its own Python generates what an ordinary Python generates from the
       same code and the same lists for both output formats.
    """
    # 1 - the same files
    pairs = [(APP, stage / "paramgen")] + [(REPO / name, stage / name) for name in BESIDE_THE_APP]
    different: List[str] = []
    for source, copy in pairs:
        if source.is_file():
            if source.read_bytes() != copy.read_bytes():
                different.append(source.name)
            continue
        for path in source.rglob("*"):
            relative = path.relative_to(source)
            if not path.is_file() or "__pycache__" in relative.parts \
                    or path.suffix == ".pyc" or (source == APP and relative.parts[0] in
                                                 ("var", "packaging")):
                continue
            if not (copy / relative).is_file() or (copy / relative).read_bytes() != path.read_bytes():
                different.append(str(Path(source.name) / relative))
    # ...and the drop-down lists are the developers', the ones run.bat uses here
    lists_copy = stage / "paramgen" / "var" / "choices.json"
    if not lists_copy.is_file() or lists_copy.read_bytes() != the_lists().read_bytes():
        different.append("paramgen/var/choices.json (the drop-down lists)")
    if different:
        raise RuntimeError(f"{len(different)} file(s) of the setup differ from this checkout: "
                           f"{', '.join(different[:8])}")
    say("        the setup's files and drop-down lists are this checkout's, byte for byte")

    # 2 - the same results, from its own Python and from an ordinary one
    pythons = {"its own Python": stage / "python" / "python.exe",
               f"Python {sys.version_info[0]}.{sys.version_info[1]}": Path(sys.executable)}
    compare_generated_code(stage, pythons, say)


def compare_generated_code(stage: Path, pythons: dict, say=print) -> None:
    """Compare both generators on each shipped example or its standalone test fixture."""
    with tempfile.TemporaryDirectory(prefix="pl_build_check_") as work_folder:
        for output_format in ("smart_data", "param_table"):
            project = "test_" + output_format
            work = Path(work_folder) / project
            source = stage / project
            choices = stage / "paramgen" / "var" / "choices.json"
            if not source.is_dir():
                source = work / "fixture"
                write_fixture_project(stage, source, output_format)
                choices = stage / "paramgen" / "templates" / "choices.json"

            state = work / "state"
            state.mkdir(parents=True)
            shutil.copyfile(choices, state / "choices.json")
            results = {}
            for label, python in pythons.items():
                copy = work / label
                shutil.copytree(source, copy, ignore=shutil.ignore_patterns("cg_parameter_list"))
                answer = subprocess.run(
                    [str(python), "-I", "-B", str(stage / "paramgen" / "bin" / "run_generate.py"),
                     # Only the disposable fixture is allowed to create a fresh map unattended.
                     "-q", "-c", str(copy), "--accept-memory-map"],
                    capture_output=True, text=True, cwd=stage,
                    env={**os.environ, "PARAMGEN_STATE_DIR": str(state)})
                if answer.returncode != 0:
                    raise RuntimeError(f"{label} could not generate {project}:\n"
                                       f"{(answer.stdout + answer.stderr).strip()[-800:]}")
                results[label] = {
                    path.relative_to(copy).as_posix():
                        [line for line in path.read_text(encoding="utf-8").splitlines()
                         if not _WHEN.search(line)]
                    for path in sorted((copy / "cg_parameter_list").rglob("*")) if path.is_file()}

            (first, own), (second, other) = results.items()
            if not own or own != other:
                files = sorted(name for name in set(own) | set(other) if own.get(name) != other.get(name))
                raise RuntimeError(f"{project}: {first} and {second} generate different "
                                   f"code: {', '.join(files) or 'no files at all'}")
            say(f"        {project}: {len(own)} file(s), the same from both Pythons")


def write_fixture_project(stage: Path, target: Path, output_format: str) -> None:
    from tests.run_compile_test import example_sublists

    template = stage / "paramgen" / "templates" / "pl_project.json"
    project = json.loads(template.read_text(encoding="utf-8"))
    inputs = example_sublists(output_format)
    project["project"]["name"] = "Installer check"
    project["inputs"]["model_files"] = list(inputs)
    project["output"]["format"] = output_format
    directory = target / project["inputs"]["model_directory"]
    directory.mkdir(parents=True)
    for name, xml in inputs.items():
        (directory / name).write_text(xml, encoding="utf-8")
    (target / template.name).write_text(json.dumps(project, indent=2), encoding="utf-8")


def the_lists() -> Path:
    """The drop-down lists the setup carries: the developers'.

    paramgen/var/choices.json of this checkout - the file run.bat edits and
    git keeps - so the installed ParamGen generates what run.bat generates.
    Its users cannot change them (the Drop-down lists dialog is not there),
    and every update replaces them (paramgen.iss).  (Asked for.)  Only a
    checkout without one falls back on the company's (templates/).
    """
    developers = APP / "var" / "choices.json"
    return developers if developers.is_file() else APP / "templates" / "choices.json"


def write_the_lists(stage: Path) -> None:
    """The developers' drop-down lists (see the_lists), as the program's lists.

    Nothing else of paramgen/var goes in: the recent projects and the rest
    are this machine's.
    """
    lists = stage / "paramgen" / "var" / "choices.json"
    lists.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(the_lists(), lists)


def precompile(stage: Path) -> None:
    """Compile ParamGen's own modules once, here, so the first start does not.

    A fresh copy compiled everything it imported on its first start - with an
    antivirus scanning each file written, 30 seconds, long enough for somebody
    to think nothing happened and start it again.  (The standard library is
    byte code already, in its zip.)  ParamGen's code may be edited (the
    developer manual says how), so its byte code is checked against the
    source by hash: an edited file is compiled again.  A zip does not keep
    the file times byte code is otherwise checked by.
    """
    folders = [stage / "paramgen" / "src", stage / "paramgen" / "bin"]
    subprocess.run([str(stage / "python" / "python.exe"), "-I", "-m", "compileall", "-q",
                    "-j", "0", "--invalidation-mode", "checked-hash", *map(str, folders)],
                   check=False, cwd=stage, capture_output=True)


def make_zip(stage: Path, archive: Path) -> None:
    if archive.exists():
        archive.unlink()
    with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as bundle:
        for path in sorted(stage.rglob("*")):
            if path.is_file():
                bundle.write(path, Path(stage.name) / path.relative_to(stage))


def folder_size(folder: Path) -> int:
    return sum(path.stat().st_size for path in folder.rglob("*") if path.is_file())


def megabytes(size: int) -> str:
    return f"{size / 1024 / 1024:.1f} MB"


if __name__ == "__main__":
    raise SystemExit(main())
