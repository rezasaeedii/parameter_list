"""Builds ``cg_parameter_list_defines.h``.

Read ``generate()`` from top to bottom: it is the generated file, in order.
"""

from __future__ import annotations

from collections import Counter
from typing import List, Optional, Tuple

from ...model.defines import BUILTIN_TYPES, GENERATED_DEFINES, type_enum_member
from ...model.parameter_list import index_groups
from ...model.tags import TAG_REGISTRY
from ...naming import index_macro, tag_quantity_macro, type_quantity_macro
from ..literals import define_number_literal
from .file_builder import FileBuilder

BRIEF = "Quantities, parameter indices, tag sizes, system names and parameter modes."


class ParameterListDefinesHeader(FileBuilder):
    """``PARAMETER_LIST_QTY``, the indices, the tag sizes and the list defines."""

    @property
    def file_name(self) -> str:
        return self.defines_header

    def generate(self) -> str:
        text = ""

        # ---- banner and guards -----------------------------------------
        text += self.banner.generate(self.file_name, BRIEF, self.generation_notes())
        text += "\n"
        text += self.guard.generate_open(self.guard_name)
        text += "\n"
        text += self.cpp.generate_open()
        text += "\n"

        # ---- includes ---------------------------------------------------
        text += self.marker.generate("Includes")
        text += self.include.generate("stdint.h", standard=True)
        text += "\n"

        # ---- exported defines -------------------------------------------
        text += self.marker.generate("Exported defines")

        text += self.comment.generate_line("Number of parameters in the parameter list")
        text += self.define.generate(self.quantity, f"({len(self.parameters)}U)",
                                     "Number of enabled parameters")
        text += "\n"

        text += self.comment.generate_line("Index of every parameter inside the parameter list")
        text += self.define.generate_aligned_block(self._index_entries())
        text += "\n"

        array_entries = self._array_size_entries()
        if array_entries:
            text += self.comment.generate_line("Array size of every array parameter")
            text += self.define.generate_aligned_block(array_entries)
            text += "\n"

        prefix = self.config.codegen.offset_define_prefix
        layout = self.model.memory_map
        if layout is not None:
            text += self.define.generate_aligned_block([
                (prefix + "MEMORY_LAYOUT_VERSION", f"({layout.version}U)", "Project memory layout"),
                (prefix + "LAST_STORAGE_INDEX", f"({layout.last}U)", "Includes retired slots")])
            text += "\n"
        text += self.comment.generate_line("Number of enabled values per parameter type")
        counts = Counter(p.param_type.strip().upper() for p in self.parameters)
        text += self.define.generate_aligned_block([
            (type_quantity_macro(name, prefix), f"({counts[name]}U)", None)
            for name in self.model.defines.smart_types])
        text += "\n"

        text += self.comment.generate_line("Number of enabled values with a nonzero tag")
        text += self.define.generate_aligned_block(self._tag_quantity_entries())
        text += "\n"

        text += self.comment.generate_line("Total size used by every tag")
        text += self.define.generate_aligned_block(self._tag_total_entries())
        text += "\n"

        # The sub-systems and the access modes the tags name.  Defines, not
        # enums, so each can have any number the drop-down list gives it, and
        # each only #ifndef: the firmware may define SYS_NAV itself, and then
        # its definition is the one used.
        text += self._list_defines()

        custom = self.model.defines.custom_types
        if custom:
            text += self.comment.generate_line("Additional parameter types in drop-down order")
            text += self.define.generate_aligned_block([
                (type_enum_member(name), f"((eParameterType){index}U)", None)
                for index, name in enumerate(custom, start=len(BUILTIN_TYPES))])
            text += "\n"

        # A tag's MemoryOffset used to be a macro here as well - one per
        # (tag, parameter) pair - so it could be poured into the descriptor
        # table.  A tag field is a bare value now, nothing in the descriptor
        # needs the offset any more, and the offset itself did not go anywhere:
        # it is still worked out exactly as before and drawn, per parameter,
        # in cg_parameter_list_table.h - a file of comments meant for a human
        # to read, which is the only place that still needs it.

        # ---- exported macros / types ------------------------------------
        text += self.marker.generate("Exported macros")
        text += self.marker.generate("Exported types")

        # ---- the remaining empty sections -------------------------------
        text += self.marker.generate("Exported functions")
        text += self.marker.generate("Exported variables")
        text += "\n"

        # ---- closing guards and footer ----------------------------------
        text += self.cpp.generate_close()
        text += "\n"
        text += self.guard.generate_close(self.guard_name)
        text += "\n"
        text += self.footer.generate()
        return text

    # -- the define blocks -----------------------------------------------
    def _index_entries(self) -> List[Tuple[str, str, Optional[str]]]:
        entries: List[Tuple[str, str, Optional[str]]] = []
        prefix = self.config.codegen.index_define_prefix
        for index, (parameter, groups) in enumerate(index_groups(self.parameters)):
            comment = parameter.value_type_name or ""
            if parameter.declared_array_size > 1:
                comment += f" (element {parameter.element_index} of {parameter.declared_array_size})"
            unit = self.unit_of(parameter)
            if unit:
                comment += f" [{unit}]"
            number = f"({index}U)"
            for path in groups:
                note = comment if parameter.name == f"{path}[0]" else f"First index of '{path}'"
                entries.append((index_macro(path, prefix), number, note))
            entries.append((self.index_of(parameter), number, comment.strip() or None))
        return entries

    def _array_size_entries(self) -> List[Tuple[str, str, Optional[str]]]:
        # One macro per array DECLARATION: a top level parameter's own array, or
        # an array field of a structure TYPE - which every parameter of that type
        # shares, so 'Stest.alive' is declared once however many parameters use
        # 'Stest'.
        return [(self.array_size_of_name(declaration), f"({size}U)",
                 f"Number of elements of '{declaration}'")
                for declaration, size, _node in self.model.array_declarations()]

    def _tag_quantity_entries(self) -> List[Tuple[str, str, Optional[str]]]:
        # Byte offsets reserve space even for an explicitly assigned zero.
        # Counts instead use the numeric value stored in the descriptor.
        prefix = self.config.codegen.offset_define_prefix
        numbers = {name: n for column in GENERATED_DEFINES
                   for name, n in self.model.defines.numbered(column)}
        entries = []
        for spec in TAG_REGISTRY:
            count = 0
            external = Counter()
            for parameter in self.parameters:
                value = parameter.effective_tag(spec.tag_id)
                if isinstance(value, str):
                    value = value.strip()
                    value = numbers.get(value, value)
                if isinstance(value, str) and value:
                    # A free tag may name a firmware constant known only to C.
                    external[value] += 1
                elif value:
                    count += 1
            terms = [f"{count}U"] + [
                f"(((uint32_t)({name}) != 0U) ? {n}U : 0U)" for name, n in external.items()]
            entries.append((tag_quantity_macro(spec.tag_id, prefix),
                            "(" + " + ".join(terms) + ")", None))
        return entries

    def _tag_total_entries(self) -> List[Tuple[str, str, Optional[str]]]:
        entries: List[Tuple[str, str, Optional[str]]] = []
        for spec in TAG_REGISTRY:
            area = self.offsets.area(spec.tag_id)
            if area is None or not area.entries:
                continue
            entries.append((self.offset_total_of(spec.tag_id), f"({area.total}U)",
                            f"Bytes used by tag '{spec.tag_id}' "
                            f"({len(area.entries)} parameter(s))"))
        return entries

    # -- the system names and the parameter modes -------------------------
    def _list_defines(self) -> str:
        text = ""
        for column in GENERATED_DEFINES:
            entries = [(name, define_number_literal(number))
                       for name, number in self.model.defines.numbered(column)]
            if not entries:
                continue
            text += self.comment.generate_line(
                f"Values of the '{column}' drop-down list (kept where already defined)")
            text += self.define.generate_guarded_block(entries)
            text += "\n"
        return text
