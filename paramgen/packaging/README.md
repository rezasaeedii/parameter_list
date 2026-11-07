# packaging - the ParamGen setup program

One file, `ParamGen-Setup-<version>.exe`, that installs ParamGen the way
every Windows program is installed - and needs **no Python, no internet
connection and no administrator** on the machine it goes to.

## What the person does

Double-click `ParamGen-Setup-<version>.exe`:

1. **Welcome**
2. **Select Destination Location** - `%LOCALAPPDATA%\Programs\ParamGen` (only
   on the first install; an upgrade goes where the last one went)
3. **Select Additional Tasks** - "Create a desktop shortcut", ticked
4. **Ready to Install** -> **Installing** (with "Preparing ParamGen for its
   first start...")
5. **Finish** - "Launch ParamGen", ticked

Then ParamGen is on the desktop and in the Start menu - with both manuals and
"ParamGen menu (run.bat)" - and in *Settings > Apps*, where it is uninstalled
like any other program.
A running ParamGen is closed first (setup asks).

Installing a newer version over it keeps the recent projects. New projects
start in the person's Documents folder, never in the program folder
(`app_home.projects_home`).

**The drop-down lists are the developers'.** The installed ParamGen is the
users' program: it has no "Drop-down lists…" item in its ⚙ menu, and its
server refuses to change them (`Api(lists_editable=False)`). Its lists are
`paramgen\var\choices.json` of the checkout it was built from - the file
`run.bat` edits and git keeps - and every install and update writes them
again. So the program generates what `run.bat` generates. Messages that would
send somebody to the dialog say "the developers set them" there instead.

**A running ParamGen is closed first.** Before the setup replaces files, and
before the uninstaller removes them, they ask a running ParamGen to close
(`run_gui.py --stop`, the `[Code]` of `paramgen.iss`). With changes not saved
yet it stays open, and the setup says to save and close it first.

## What is installed

```
%LOCALAPPDATA%\Programs\ParamGen\
├── ParamGen.exe            what the icon opens: the editor, no console (launcher.c)
├── paramgen_bundle.json    "this is a package": version, platform, Python
├── README.txt
├── python\                 a private CPython (3.14 by default), tkinter included;
│                           its standard library as one zip of byte code
├── paramgen\               the app as in git, its byte code compiled - without
│                           packaging\; var\choices.json = the company's lists
├── smart_data\  parameter_descriptor\
├── test_smart_data\  test_param_table\
└── unins000.exe            the uninstaller (Inno Setup's)
```

`paramgen\run.bat` works there as everywhere - Editor, Generate code, Tests,
Check this PC, and every command line form - on the bundled Python
(`bin\find_python.bat` tries it first); the Start menu has it as "ParamGen
menu (run.bat)". It is one program with two ways to start it: the package
holds `paramgen/` exactly as git has it (only `var/`, `packaging/` and byte
code are left out), so a project made with the installed ParamGen opens with
`run.bat` / `run.sh` of the same version, and the reverse, and both generate
the same code - given the same drop-down lists, which belong to each machine
(`paramgen\var\choices.json`).

## How the editor behaves

* Closing the editor's window closes ParamGen: the server stops once its last
  window has ended, or its last page has said goodbye and no new one came
  within 8 seconds (a reload comes straight back). A page that went without
  a goodbye - a crashed window - stops saying "still here" (every 30 s) and
  is forgotten after 2.5 minutes, once no window of the server's own is
  open. See `_Lifetime` in `src/pl_gui/server.py`. Only `--no-browser` keeps
  it running.
* With unsaved changes, closing the window asks first (the browser's
  "Leave site?").
* Starting ParamGen again while it runs opens another window on the same
  editor - never a second editor on the same lists, not even when the second
  click comes while the first is still starting (`claim_the_editor`). A port
  held by something else is skipped (8765, 8766, ...).
* The window is "open" when its page connects to the editor, not when the
  browser process stays: Edge may relaunch itself (to finish an update) and
  end the process ParamGen started while the window is fine.
* With no console, what the editor would print goes to
  `paramgen\var\editor.log`, and a reason it could not start comes up as a
  message box.
* Its windows use one browser profile of their own, `paramgen\var\browser`,
  kept from start to start and removed by the uninstaller - nothing is left
  in the temp folder. (A new profile per start used to be left there every
  time.)

## Building it

On a Windows machine with:

* a CPython 3.11 or newer **with tkinter** - by default the
  `%LOCALAPPDATA%\Python\pythoncore-3.14-64` of the Python install manager,
  else the newest other one; `--python <folder>` names another;
* MinGW-w64 `gcc` and `windres` on the PATH
  (`winget install BrechtSanders.WinLibs.POSIX.UCRT`);
* Inno Setup 6 (`winget install JRSoftware.InnoSetup --scope user`).

```
paramgen\packaging\build_setup.bat                 double-click: builds the setup,
                                                    opens dist\ and waits
python paramgen\packaging\build_windows.py          the same, from a terminal
python paramgen\packaging\build_windows.py --zip    and a zip of the same folder,
                                                    which runs where it is unpacked
```

The setup holds the code as it was when it was built: after a change, build
it again - and raise the version first (`bin\set_version.bat`), so the new
setup installs over the old one under a version of its own.

The build says each of its ten steps as it starts it, and writes all it said
to `dist\build-log.txt`. One of them makes sure the setup is what this
checkout is (`check_same_as_this_checkout`): every file of `paramgen/`, the C
library and the sample projects byte for byte, and both sample projects
generated by the bundled Python and by an ordinary one, compared file by
file. Anything different, and no setup is made.

A failed step is named with its reason, and the half-made folder is removed;
the last good setup stays where it was until a new one replaces it. A file
that another program holds for a moment - the antivirus scanning a brand-new
`.exe`, Explorer reading its icon - is waited for, and Inno Setup's
"Resource update error: EndUpdateResource failed" is tried again
(`patiently`, `make_setup`), each try in a folder of its own.

Every install writes a log (`SetupLogging`): `%TEMP%\Setup Log <date> #<n>.txt`.

It writes `dist\ParamGen-Setup-<version>.exe` (about 26 MB) and nothing else
(`--keep-folder` keeps the folder it was made from; `dist/` is ignored by
git), checks that the folder runs on its own Python (tkinter, the Tcl
library, `run_generate.py --version`), and downloads nothing.

**Why the first start is fast.** Every file a new program opens is scanned by
the antivirus the first time - and a new, unsigned `ParamGen.exe` is looked
at longest. Left to the first click on the icon, that was 20 seconds with
nothing on the screen. So:

* the standard library is one zip of byte code (`zip_the_library`, the
  layout of python.org's embeddable package, with its `._pth` file), not
  ~1000 files;
* ParamGen's own code is compiled ahead (`precompile`, hash-checked byte code,
  so an edited `.py` is still picked up);
* the setup runs `run_gui.py --prepare` and `ParamGen.exe --prepare` before
  its Finish page: they open every file a start opens, and start nothing.

Measured here: the install takes about 30 s, the first start then 2 s.

| File | What it is |
|------|------------|
| `build_setup.bat` | the build, by double-click |
| `build_windows.py` | the build |
| `paramgen.iss` | the setup program (Inno Setup script) |
| `launcher.c` | `ParamGen.exe`: starts `python\pythonw.exe -I paramgen\bin\run_gui.py` |
| `paramgen.ico` | the logo as an icon, 16-256 px |
| `wizard-*.bmp` | the setup's pictures, at 100 % and 200 % |
| `../tests/run_package_test.py` | its tests, and the editor's closing behaviour |

## Linux, later

The build is Python; a Linux package needs its own launcher (a shell script),
a `.desktop` file instead of the setup's shortcuts, and a relocatable Python
for Linux.
