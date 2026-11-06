@echo off
REM ===========================================================================
REM  Builds the ParamGen setup program - for whoever maintains the tool.
REM
REM  Double-click this file.  About a minute later
REM      dist\ParamGen-Setup-<version>.exe
REM  is ready, in the dist folder beside paramgen, and that folder opens.  That
REM  one file is what users get: they double-click it, and ParamGen is
REM  installed with its icon on the desktop.
REM
REM  The setup holds the code as it is when it is BUILT.  Change the code, and
REM  a setup made before does not change: build it again.  Raise the version
REM  first (bin\set_version.bat), so the new setup has a name of its own and
REM  installs over the old one, keeping the users' lists and recent projects.
REM
REM  What it needs on THIS machine - the users' machines need nothing:
REM      Python 3.11 or newer, with tkinter     (it is copied into the setup)
REM      MinGW-w64 gcc   winget install BrechtSanders.WinLibs.POSIX.UCRT
REM      Inno Setup 6    winget install JRSoftware.InnoSetup --scope user
REM  Nothing is downloaded while it builds.  Options go on to build_windows.py:
REM      build_setup.bat --zip           also a zip that runs where it is unpacked
REM      build_setup.bat --keep-folder   keep the folder the setup is made from
REM ===========================================================================
setlocal
cd /d "%~dp0"

REM The Python is found the way run.bat finds it - the first one that really
REM starts - and when there is none it says so in words and waits.
call "%~dp0..\bin\find_python.bat"
if not defined PYTHON (
    pause
    exit /b 9
)

REM winget puts gcc on the PATH of windows opened AFTER it was installed.  A
REM window from before - or a PATH that never got it - takes it from where
REM winget keeps it.
where gcc >nul 2>nul
if not errorlevel 1 goto :build
for /d %%d in ("%LOCALAPPDATA%\Microsoft\WinGet\Packages\BrechtSanders.WinLibs*") do (
    if exist "%%~d\mingw64\bin\gcc.exe" set "GCC_BIN=%%~d\mingw64\bin"
)
if defined GCC_BIN set "PATH=%PATH%;%GCC_BIN%"

:build
echo.
echo     Do not close this window - it says when it is done.
echo.
"%PYTHON%" build_windows.py %*
set EXITCODE=%ERRORLEVEL%

for %%i in ("%~dp0..\..\dist") do set "DIST=%%~fi"
echo.
if "%EXITCODE%"=="0" (
    echo     Done. The setup is in %DIST%
    echo     Give that one ParamGen-Setup-....exe file to the users.
    if not defined PARAMGEN_NO_EXPLORER start "" explorer "%DIST%"
) else (
    echo     The setup was NOT built - the message above says why.
    echo     It is also in %DIST%\build-log.txt
)
echo.
pause
exit /b %EXITCODE%
