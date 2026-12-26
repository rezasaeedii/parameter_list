"""Project storage slots. Only the last generated aggregate owns the map."""

from __future__ import annotations

import xml.etree.ElementTree as ET
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, Optional

from ..errors import CodeGeneratorError
from ..model.parameter import Parameter
from ..model.parameter_list import ParameterList
from ..xml_model import schema

MAX_INDEX = (1 << 32) - 1


@dataclass(frozen=True)
class Slot:
    data_type: str
    index: int
    enabled: bool


def data_type(leaf: Parameter) -> str:
    base = leaf.value_type_name or ""
    return f"{leaf.enum_type_name} ({base})" if leaf.enum_type_name else base


@dataclass
class MemoryMap:
    version: int = 1
    last: int = 0
    slots: Dict[str, Slot] = field(default_factory=dict)

    def index(self, leaf: Parameter) -> int:
        slot = self.slots.get(leaf.name)
        if (slot and slot.data_type == data_type(leaf)
                and (leaf.param_type or "").strip().upper() == "SETTING"):
            return slot.index
        return 0

    def append_xml(self, root: ET.Element) -> None:
        layout = ET.SubElement(root, "MemoryMap", version=str(self.version),
                               lastStorageIndex=str(self.last))
        for name, slot in self.slots.items():
            ET.SubElement(layout, "Value", name=name, dataType=slot.data_type,
                          storageIndex=str(slot.index), enabled=str(slot.enabled).lower())

    @classmethod
    def read(cls, path: Path) -> Optional[MemoryMap]:
        """Only the project MemoryMap establishes previously assigned slots."""
        try:
            root = ET.parse(path).getroot()
            return cls.from_root(root)
        except FileNotFoundError:
            return None
        except (ET.ParseError, OSError, ValueError, KeyError) as error:
            raise CodeGeneratorError(f"Cannot read the memory map in {path}: {error}. "
                                     "Restore the last generated XML before generating.") from error

    @classmethod
    def from_root(cls, root: ET.Element) -> Optional[MemoryMap]:
        """Parse the persisted slots without consulting the sublists."""
        if root.tag != schema.ROOT or len(root.findall("MemoryMap")) > 1:
            raise ValueError("unexpected project XML structure")
        layout = root.find("MemoryMap")
        if layout is None:
            return None
        result = cls(int(layout.attrib["version"]), int(layout.attrib["lastStorageIndex"]))
        if not (1 <= result.version <= MAX_INDEX and 0 <= result.last <= MAX_INDEX):
            raise ValueError("invalid version or last storage index")
        used = set()
        for item in layout:
            name, kind = item.attrib["name"], item.attrib["dataType"]
            number = int(item.attrib["storageIndex"])
            enabled = item.attrib["enabled"]
            if (item.tag != "Value" or not name or not kind or name in result.slots
                    or enabled not in ("true", "false") or number in used
                    or not 1 <= number <= result.last):
                raise ValueError(f"invalid or duplicate slot for {name}")
            used.add(number)
            result.slots[name] = Slot(kind, number, enabled == "true")
        return result


def _settings(node: Parameter, prefix: str = "", enabled: bool = True):
    """Expand disabled fields too, so their existing slots can stay reserved."""
    enabled = enabled and node.enable
    for i in range(max(1, node.array_size)):
        name = prefix + node.name + (f"[{i}]" if node.is_array else "")
        if node.is_struct:
            for child in node.children:
                yield from _settings(child, name + ".", enabled)
        else:
            yield name, data_type(node), enabled


def allocate(model: ParameterList, previous: Optional[MemoryMap],
             rebuild: bool = False) -> MemoryMap:
    """Append in descriptor order. Retire missing slots by keeping the high-water mark."""
    old = previous or MemoryMap()
    result = MemoryMap(old.version + int(rebuild and previous is not None),
                       0 if rebuild else old.last)
    if result.version > MAX_INDEX:
        raise CodeGeneratorError("Memory layout version exceeds uint32_t.")
    for node in model.for_smart_data():
        if (node.param_type or "").strip().upper() != "SETTING":
            continue
        for name, kind, enabled in _settings(node):
            slot = None if rebuild else old.slots.get(name)
            if slot and slot.data_type == kind:
                index = slot.index
            elif enabled:
                if result.last == MAX_INDEX:
                    raise CodeGeneratorError("Storage Index exceeds uint32_t. Rebuild the map.")
                result.last += 1
                index = result.last
            else:
                continue
            result.slots[name] = Slot(kind, index, enabled)
    return result


def change_warning(previous: Optional[MemoryMap], current: MemoryMap, rebuild: bool) -> str:
    if not rebuild and current == (previous or MemoryMap()):
        return ""
    old = previous or MemoryMap()
    before = sum(slot.enabled for slot in old.slots.values())
    after = sum(slot.enabled for slot in current.slots.values())
    reason = "Rebuild the storage indexes" if rebuild else "The SETTING memory map has changed"
    return (f"{reason}. Active settings: {before} -> {after}. "
            f"Last Storage Index: {old.last} -> {current.last}. "
            f"Layout version: {old.version} -> {current.version}. "
            "Stored values may no longer match. Generate code and save this map?")
