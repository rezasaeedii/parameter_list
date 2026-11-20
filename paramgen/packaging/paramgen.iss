; ===========================================================================
;  paramgen.iss - the ParamGen setup program (Inno Setup 6).
;
;  build_windows.py compiles it into dist\ParamGen-Setup-<version>.exe:
;      ISCC /DAppVersion=01.04.04 /DVersionNumbers=1.4.4.0
;           /DSourceDir=<the package folder> /DOutputDir=<dist> paramgen.iss
;
;  What a person sees is the setup every Windows program has: Welcome, the
;  folder, a desktop icon (ticked), Install, Finish with "Launch ParamGen".
;  It installs for that user only - no administrator, nothing downloaded -
;  into %LOCALAPPDATA%\Programs\ParamGen, adds ParamGen to the Start menu
;  (with the two manuals) and to the desktop, and to Settings > Apps, where
;  it is uninstalled like any other program.
;
;  Installing a newer version over it keeps the recent projects, and brings
;  the developers' drop-down lists along: paramgen\var\choices.json is the
;  one run.bat uses, users cannot change it (the installed ParamGen has no
;  Drop-down lists dialog), and every install writes it again - so the
;  program generates what run.bat generates.  Projects are never in the
;  program folder.
; ===========================================================================

#ifndef AppVersion
  #error Compile with /DAppVersion=..., /DVersionNumbers=..., /DSourceDir=... and /DOutputDir=...
#endif

[Setup]
; The id Windows knows ParamGen by: never change it, or a new version would
; install beside the old one instead of over it.
AppId={{7C3E2A91-5B4D-4F0E-9A61-2D8C4B7E1F35}
AppName=ParamGen
AppVersion={#AppVersion}
AppVerName=ParamGen {#AppVersion}
VersionInfoVersion={#VersionNumbers}
VersionInfoTextVersion={#AppVersion}
VersionInfoProductName=ParamGen
VersionInfoDescription=ParamGen setup
; for this user, no administrator: {autopf} is %LOCALAPPDATA%\Programs then
PrivilegesRequired=lowest
DefaultDirName={autopf}\ParamGen
DefaultGroupName=ParamGen
DisableProgramGroupPage=yes
DisableWelcomePage=no
UsePreviousAppDir=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir={#OutputDir}
OutputBaseFilename=ParamGen-Setup-{#AppVersion}
SetupIconFile=paramgen.ico
UninstallDisplayIcon={app}\ParamGen.exe
UninstallDisplayName=ParamGen
WizardStyle=modern
WizardImageFile=wizard-large-100.bmp,wizard-large-200.bmp
WizardSmallImageFile=wizard-small-100.bmp,wizard-small-200.bmp
Compression=lzma2/max
SolidCompression=yes
; A running ParamGen holds its Python open: setup offers to close it.
CloseApplications=yes
RestartApplications=no
; Every install writes what it did - its files, its shortcuts, its entry under
; Settings > Apps - to "%TEMP%\Setup Log <date> #<n>.txt": where to look when
; an install went wrong on somebody's machine.
SetupLogging=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"

[Files]
Source: "{#SourceDir}\*"; DestDir: "{app}"; Excludes: "\paramgen\var\*"; \
    Flags: recursesubdirs createallsubdirs ignoreversion
; the developers' drop-down lists - written by every install and update
Source: "{#SourceDir}\paramgen\var\choices.json"; DestDir: "{app}\paramgen\var"; \
    Flags: ignoreversion

[Icons]
Name: "{group}\ParamGen"; Filename: "{app}\ParamGen.exe"; \
    Comment: "Parameter list editor and code generator"
; the run.bat menu - Editor, Generate code, Tests, Check this PC - exactly as
; a checkout of the repository has it, on the bundled Python
Name: "{group}\ParamGen menu (run.bat)"; Filename: "{app}\paramgen\run.bat"; \
    WorkingDir: "{app}\paramgen"; IconFilename: "{app}\ParamGen.exe"; \
    Comment: "Editor, Generate code, Tests, Check this PC"
Name: "{group}\ParamGen user manual"; Filename: "{app}\paramgen\docs\parameter_list_user_manual_fa.pdf"
Name: "{group}\ParamGen developer manual"; Filename: "{app}\paramgen\docs\parameter_list_developer_manual_fa.pdf"
Name: "{autodesktop}\ParamGen"; Filename: "{app}\ParamGen.exe"; Tasks: desktopicon; \
    Comment: "Parameter list editor and code generator"

[Run]
; Every file a start of the editor opens is opened once here, under the
; progress bar: the antivirus scans them now.  The first start after an
; install used to do it - 20 seconds with nothing on the screen.
Filename: "{app}\python\pythonw.exe"; \
    Parameters: "-I ""{app}\paramgen\bin\run_gui.py"" --prepare"; \
    StatusMsg: "Preparing ParamGen for its first start..."; Flags: runhidden waituntilterminated
Filename: "{app}\ParamGen.exe"; Parameters: "--prepare"; \
    StatusMsg: "Preparing ParamGen for its first start..."; Flags: runhidden waituntilterminated
Filename: "{app}\ParamGen.exe"; Description: "{cm:LaunchProgram,ParamGen}"; \
    Flags: nowait postinstall skipifsilent

[UninstallDelete]
; what ParamGen writes while it runs: the recent projects, its log, byte code
Type: filesandordirs; Name: "{app}\paramgen\var"
Type: filesandordirs; Name: "{app}\paramgen\src\pl_codegen\__pycache__"
Type: filesandordirs; Name: "{app}\paramgen\src\pl_gui\__pycache__"
Type: filesandordirs; Name: "{app}\paramgen\bin\__pycache__"
Type: dirifempty; Name: "{app}"

[Code]
// A ParamGen that is running holds the files the setup replaces and the
// uninstaller removes: an uninstall left the program folder behind.  So it is
// closed first - cleanly, by asking it (run_gui.py --stop).  With changes not
// saved yet it is left open, and the person is told to save and close it:
// closing it would throw them away.
const
  UNSAVED = 3;    // run_gui.py --stop: unsaved changes, left open

function StopParamGen(const App: String): Integer;
var
  Python, Script: String;
  Code: Integer;
begin
  Result := 0;
  Python := App + '\python\python.exe';
  Script := App + '\paramgen\bin\run_gui.py';
  if FileExists(Python) and FileExists(Script) then
    if Exec(Python, '-I "' + Script + '" --stop', App, SW_HIDE,
            ewWaitUntilTerminated, Code) then
      Result := Code;
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
begin
  Result := '';
  if StopParamGen(ExpandConstant('{app}')) = UNSAVED then
    Result := 'ParamGen is open, with changes that are not saved yet. ' +
              'Save them, close ParamGen, and run the setup again.';
end;

function InitializeUninstall(): Boolean;
begin
  Result := True;
  if StopParamGen(ExpandConstant('{app}')) = UNSAVED then
  begin
    MsgBox('ParamGen is open, with changes that are not saved yet. ' +
           'Save them, close ParamGen, and uninstall it again.', mbError, MB_OK);
    Result := False;
  end;
end;
