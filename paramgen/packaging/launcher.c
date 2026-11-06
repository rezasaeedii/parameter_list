/* ==========================================================================
   launcher.c - ParamGen.exe and "Install ParamGen.exe".

   The whole program is Python, run by the Python the package brings along in
   its python\ folder.  This is the small Windows program in front of it, so
   that somebody starts ParamGen by double-clicking ParamGen - with its icon,
   with no console window, and without knowing what Python is.

   It does one thing: start

       <this folder>\python\pythonw.exe -I "<this folder>\<SCRIPT>" <its own arguments>

   from this folder, and end.  pythonw is the Python with no console; -I keeps
   it from reading PYTHONPATH, PYTHONHOME and the user's site-packages, so a
   Python somebody installed for other work cannot change what ParamGen runs.

   One source, two programs - the build defines PARAMGEN_INSTALL for the second:
       ParamGen.exe              paramgen\bin\run_gui.py      (the editor)
       Install ParamGen.exe      paramgen\bin\run_install.py  (install / uninstall)

   Built by build_windows.py with MinGW-w64:
       gcc -O2 -municode -mwindows launcher.c resources.o -o ParamGen.exe
   ========================================================================== */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdlib.h>
#include <wchar.h>

#ifdef PARAMGEN_INSTALL
#define PARAMGEN_SCRIPT L"paramgen\\bin\\run_install.py"
#else
#define PARAMGEN_SCRIPT L"paramgen\\bin\\run_gui.py"
#endif

#define TITLE L"ParamGen"

static void tell(const wchar_t *text)
{
    MessageBoxW(NULL, text, TITLE, MB_OK | MB_ICONERROR | MB_SETFOREGROUND);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR arguments, int show)
{
    (void)instance; (void)previous; (void)show;

    /* the folder this program is in: the package's top folder */
    wchar_t folder[32768];
    DWORD length = GetModuleFileNameW(NULL, folder, (DWORD)(sizeof folder / sizeof folder[0]));
    if (length == 0 || length >= sizeof folder / sizeof folder[0]) {
        tell(L"ParamGen could not find the folder it was started from.");
        return 1;
    }
    wchar_t *slash = wcsrchr(folder, L'\\');
    if (slash != NULL) *slash = L'\0';

    size_t size = wcslen(folder) * 2 + wcslen(PARAMGEN_SCRIPT) + wcslen(arguments) + 64;
    wchar_t *python = malloc(size * sizeof(wchar_t));
    wchar_t *script = malloc(size * sizeof(wchar_t));
    wchar_t *command = malloc(size * 2 * sizeof(wchar_t));
    if (python == NULL || script == NULL || command == NULL) {
        tell(L"ParamGen ran out of memory while starting.");
        return 1;
    }
    _snwprintf(python, size, L"%ls\\python\\pythonw.exe", folder);
    _snwprintf(script, size, L"%ls\\%ls", folder, PARAMGEN_SCRIPT);

    /* A copy that is missing its Python or its code - only part of the zip
       was unpacked, or an antivirus took a file - says so, instead of a
       window that never comes. */
    if (GetFileAttributesW(python) == INVALID_FILE_ATTRIBUTES ||
        GetFileAttributesW(script) == INVALID_FILE_ATTRIBUTES) {
        tell(L"This copy of ParamGen is not complete: the python and paramgen "
             L"folders have to be next to this program.\n\n"
             L"Unpack the whole ParamGen zip file again, into a folder of its own, "
             L"and start ParamGen from there.");
        return 2;
    }

    _snwprintf(command, size * 2, L"\"%ls\" -I \"%ls\"%ls%ls",
               python, script, arguments[0] ? L" " : L"", arguments);

    STARTUPINFOW startup;
    PROCESS_INFORMATION process;
    ZeroMemory(&startup, sizeof startup);
    startup.cb = sizeof startup;
    if (!CreateProcessW(python, command, NULL, NULL, FALSE, 0, NULL, folder,
                        &startup, &process)) {
        wchar_t text[512];
        _snwprintf(text, 512, L"ParamGen could not start its Python (Windows error %lu).",
                   (unsigned long)GetLastError());
        tell(text);
        return 3;
    }
    /* the window the editor opens may come to the front: it was asked for */
    AllowSetForegroundWindow(process.dwProcessId);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    free(python);
    free(script);
    free(command);
    return 0;
}
