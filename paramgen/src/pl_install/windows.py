"""What installing needs from Windows itself - with the standard library only.

The package is installed by the Python it brings along, so nothing here may
need anything that Python does not have: no pywin32, no PowerShell script
(a company may forbid running those).  ``ctypes`` reaches the three Windows
APIs this needs, and ``winreg`` the registry:

* :func:`known_folder` - where the Start menu and the desktop really are
  (a company may have moved them, so they are asked for, never assumed);
* :func:`make_shortcut` - a ``.lnk`` file, through the shell's own
  IShellLink object, exactly as Explorer makes one;
* :func:`register` / :func:`unregister` - the entry under *Settings > Apps*
  that lets somebody uninstall ParamGen like any other program.  It lives
  under HKEY_CURRENT_USER, which a user may write without being an
  administrator;
* :func:`ask` / :func:`inform` - plain Windows message boxes.
"""

from __future__ import annotations

import ctypes
import winreg
from ctypes import wintypes
from pathlib import Path
from typing import Dict, Optional

#: The folders :func:`known_folder` knows, by the name the installer uses.
KNOWN_FOLDERS: Dict[str, str] = {
    "programs": "{A77F5D77-2E2B-44C3-A6A2-ABA601054A51}",   # Start menu > Programs
    "desktop": "{B4BFCC3A-DB2C-424C-B029-7FE99A87C641}",
}

#: Where Windows lists the programs a user can uninstall.
UNINSTALL_KEY = r"Software\Microsoft\Windows\CurrentVersion\Uninstall"

_CLSID_SHELL_LINK = "{00021401-0000-0000-C000-000000000046}"
_IID_SHELL_LINK_W = "{000214F9-0000-0000-C000-000000000046}"
_IID_PERSIST_FILE = "{0000010B-0000-0000-C000-000000000046}"
_CLSCTX_INPROC_SERVER = 1

# MessageBox flags and answers
_MB_OK, _MB_YESNO = 0x0, 0x4
_MB_ICONERROR, _MB_ICONQUESTION, _MB_ICONINFORMATION = 0x10, 0x20, 0x40
_MB_SETFOREGROUND, _MB_TOPMOST = 0x10000, 0x40000
_IDYES = 6


class _GUID(ctypes.Structure):
    _fields_ = [("Data1", ctypes.c_ulong), ("Data2", ctypes.c_ushort),
                ("Data3", ctypes.c_ushort), ("Data4", ctypes.c_ubyte * 8)]


def _guid(text: str) -> _GUID:
    guid = _GUID()
    ctypes.oledll.ole32.CLSIDFromString(ctypes.c_wchar_p(text), ctypes.byref(guid))
    return guid


def known_folder(name: str) -> Path:
    """The path of one of :data:`KNOWN_FOLDERS`, for the user running this."""
    path = ctypes.c_wchar_p()
    ctypes.oledll.shell32.SHGetKnownFolderPath(
        ctypes.byref(_guid(KNOWN_FOLDERS[name])), 0, None, ctypes.byref(path))
    try:
        return Path(path.value)
    finally:
        ctypes.windll.ole32.CoTaskMemFree(path)


class _Com:
    """One COM interface pointer, with its methods called by vtable position."""

    def __init__(self, pointer: ctypes.c_void_p) -> None:
        self.pointer = pointer

    def call(self, index: int, *arguments) -> int:
        argtypes = [type(argument) if isinstance(argument, ctypes._SimpleCData)
                    else ctypes.c_void_p for argument in arguments]
        vtable = ctypes.cast(self.pointer, ctypes.POINTER(ctypes.POINTER(ctypes.c_void_p)))[0]
        method = ctypes.WINFUNCTYPE(ctypes.HRESULT, ctypes.c_void_p, *argtypes)(vtable[index])
        return method(self.pointer, *arguments)

    def release(self) -> None:
        vtable = ctypes.cast(self.pointer, ctypes.POINTER(ctypes.POINTER(ctypes.c_void_p)))[0]
        ctypes.WINFUNCTYPE(ctypes.c_ulong, ctypes.c_void_p)(vtable[2])(self.pointer)


# IShellLinkW and IPersistFile method positions (after IUnknown's three)
_SET_DESCRIPTION, _SET_WORKING_DIRECTORY, _SET_ARGUMENTS = 7, 9, 11
_SET_ICON_LOCATION, _SET_PATH = 17, 20
_QUERY_INTERFACE, _PERSIST_SAVE = 0, 6


def make_shortcut(link: Path, target: Path, *, arguments: str = "",
                  working_directory: Optional[Path] = None, description: str = "",
                  icon: Optional[Path] = None) -> None:
    """Write the shortcut *link* (a ``.lnk`` file) that opens *target*."""
    ctypes.oledll.ole32.CoInitialize(None)
    shell_link = ctypes.c_void_p()
    ctypes.oledll.ole32.CoCreateInstance(
        ctypes.byref(_guid(_CLSID_SHELL_LINK)), None, _CLSCTX_INPROC_SERVER,
        ctypes.byref(_guid(_IID_SHELL_LINK_W)), ctypes.byref(shell_link))
    link_object = _Com(shell_link)
    try:
        link_object.call(_SET_PATH, ctypes.c_wchar_p(str(target)))
        if arguments:
            link_object.call(_SET_ARGUMENTS, ctypes.c_wchar_p(arguments))
        link_object.call(_SET_WORKING_DIRECTORY,
                         ctypes.c_wchar_p(str(working_directory or target.parent)))
        if description:
            link_object.call(_SET_DESCRIPTION, ctypes.c_wchar_p(description))
        if icon is not None:
            link_object.call(_SET_ICON_LOCATION, ctypes.c_wchar_p(str(icon)), ctypes.c_int(0))

        persist = ctypes.c_void_p()
        link_object.call(_QUERY_INTERFACE, ctypes.byref(_guid(_IID_PERSIST_FILE)),
                         ctypes.byref(persist))
        persist_object = _Com(persist)
        try:
            link.parent.mkdir(parents=True, exist_ok=True)
            persist_object.call(_PERSIST_SAVE, ctypes.c_wchar_p(str(link)), wintypes.BOOL(True))
        finally:
            persist_object.release()
    finally:
        link_object.release()


def register(key_name: str, values: Dict[str, object]) -> None:
    """Write the Settings > Apps entry *key_name*: str values as text, int as DWORD."""
    with winreg.CreateKey(winreg.HKEY_CURRENT_USER, f"{UNINSTALL_KEY}\\{key_name}") as key:
        for name, value in values.items():
            if isinstance(value, int):
                winreg.SetValueEx(key, name, 0, winreg.REG_DWORD, value)
            else:
                winreg.SetValueEx(key, name, 0, winreg.REG_SZ, str(value))


def registered(key_name: str) -> Dict[str, object]:
    """The values of the entry *key_name*; empty when there is none."""
    try:
        key = winreg.OpenKey(winreg.HKEY_CURRENT_USER, f"{UNINSTALL_KEY}\\{key_name}")
    except OSError:
        return {}
    values: Dict[str, object] = {}
    with key:
        index = 0
        while True:
            try:
                name, value, _kind = winreg.EnumValue(key, index)
            except OSError:
                return values
            values[name] = value
            index += 1


def unregister(key_name: str) -> None:
    """Remove the entry *key_name*, if it is there."""
    try:
        winreg.DeleteKey(winreg.HKEY_CURRENT_USER, f"{UNINSTALL_KEY}\\{key_name}")
    except OSError:
        pass


def ask(title: str, text: str) -> bool:
    """A Yes / No question; ``True`` for Yes."""
    answer = ctypes.windll.user32.MessageBoxW(
        None, text, title, _MB_YESNO | _MB_ICONQUESTION | _MB_SETFOREGROUND | _MB_TOPMOST)
    return answer == _IDYES


def inform(title: str, text: str, error: bool = False) -> None:
    """A message with an OK button."""
    icon = _MB_ICONERROR if error else _MB_ICONINFORMATION
    ctypes.windll.user32.MessageBoxW(None, text, title,
                                     _MB_OK | icon | _MB_SETFOREGROUND | _MB_TOPMOST)
