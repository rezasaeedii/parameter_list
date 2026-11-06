# packaging - the offline ParamGen package

One zip that a person unpacks and runs. It brings its own Python, so the
machine it goes to needs **no Python, no internet connection and no
administrator**.

## What the person gets

```
ParamGen-<version>-windows-x64.zip
└── ParamGen-<version>-windows-x64/
    ├── ParamGen.exe            starts the editor (no console window)
    ├── Install ParamGen.exe    installs it for this user
    ├── README.txt              these three lines, in English and Persian
    ├── paramgen_bundle.json    "this is a package": version, platform, Python
    ├── python/                 a private CPython (3.14 by default), tkinter included;
    │                           its standard library as one zip of byte code
    ├── paramgen/               the app as in git, its byte code compiled - without
    │                           packaging/, and with var/choices.json = the company's
    │                           lists (templates/choices.json), never this machine's
    ├── smart_data/  parameter_descriptor/
    └── test_smart_data/  test_param_table/
```

* **Run it where it was unpacked:** double-click `ParamGen.exe`.
* **Install it:** double-click `Install ParamGen.exe`. It goes to
  `%LOCALAPPDATA%\Programs\ParamGen`, for this user only, with a ParamGen
  folder in the Start menu (the program and both manuals) and a desktop
  shortcut, and an entry under *Settings > Apps* that uninstalls it.
  Installing a newer package over it keeps `paramgen\var` - the machine's
  drop-down lists and the recent projects.
* `paramgen\run.bat` works as before (Generate, Tests, ...) and uses the
  bundled Python first (`bin\find_python.bat`).

In a package, new projects start in the person's Documents folder, never in
the program folder, which an upgrade replaces (`app_home.projects_home`).

## How the editor behaves in it

* Closing the editor's window closes ParamGen: the server stops once its last
  window has ended, or its last page has said goodbye and no new one came
  within 8 seconds (a reload comes straight back). See `_Lifetime` in
  `src/pl_gui/server.py`. Only `--no-browser` keeps it running.
* With unsaved changes, closing the window asks first (the browser's
  "Leave site?").
* Starting ParamGen again while it runs opens another window on the same
  editor - it never starts a second one on the same lists, not even when the
  second double-click comes while the first is still starting (a per-session
  lock, `claim_the_editor`). A port held by something else is skipped
  (8765, 8766, ...).
* The window is "open" when its page connects to the editor, not when the
  browser process stays: Edge may relaunch itself (to finish an update) and
  end the process ParamGen started while the window is fine.
* With no console, what the editor would print goes to `paramgen\var\editor.log`,
  and a reason it could not start comes up as a message box.

## Building it

On a Windows machine with:

* a CPython 3.11 or newer **with tkinter** - by default the
  `%LOCALAPPDATA%\Python\pythoncore-3.14-64` of the Python install manager,
  else the newest other one; `--python <folder>` names another;
* MinGW-w64 `gcc` and `windres` on the PATH
  (`winget install BrechtSanders.WinLibs.POSIX.UCRT`).

```
python paramgen\packaging\build_windows.py
```

It writes `dist\ParamGen-<version>-windows-x64\` and the zip beside it
(`dist/` is ignored by git), checks that the copy runs on its own Python
(tkinter, the Tcl library, `run_generate.py --version`) and downloads
nothing. About 45 MB unpacked, 27 MB zipped.

A fresh copy's first start is the slow one - every file is opened, and
scanned by the antivirus, for the first time - so the build keeps it short:
the standard library goes into one zip (`zip_the_library`, the layout of
python.org's embeddable package, with its `._pth` file) and ParamGen's own
code is compiled ahead (`precompile`, hash-checked byte code, so an edited
`.py` is still picked up). Measured here: about 5 s for the first start of a
fresh copy, 1-2 s after that.

Run the tests on a package the way `run.bat` does - they use the bundled
Python, and its `._pth` file keeps a script's own folder off `sys.path`, as
`-I` does.

| File | What it is |
|------|------------|
| `build_windows.py` | the build |
| `launcher.c` | `ParamGen.exe` and `Install ParamGen.exe`: start `python\pythonw.exe -I` on `run_gui.py` / `run_install.py` |
| `paramgen.ico` | the logo as an icon, 16-256 px |
| `../src/pl_install/` | installing, upgrading and uninstalling (standard library only: `ctypes`, `winreg`) |
| `../bin/run_install.py` | its entry point; `--uninstall` is what Settings > Apps runs |
| `../tests/run_package_test.py` | its tests, and the editor's closing behaviour |

## Linux, later

The install logic and the build are Python; a Linux package needs its own
launcher (a shell script), a `.desktop` file instead of shortcuts, and a
relocatable Python for Linux - `run_install.py` says so on any other system
for now.
