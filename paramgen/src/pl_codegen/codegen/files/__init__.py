"""One class per generated file.

Each module here holds a ``FileBuilder`` whose ``generate()`` writes the whole
file from top to bottom with ``text += ...``.  Reading that one method tells you
exactly what the generated file will look like.

Adding a new output file: write a module here and list its class in
:data:`SMART_DATA_BUILDERS`.

There are two sets of them, because there are two output formats.  Which set a
run uses is the project's to say, and :func:`builders_for` is where that is
decided - once, from the configuration, rather than in every caller. The defaults
for tags the editor shows read-only in each format are also defined here:
:func:`fixed_tags`.
"""

from __future__ import annotations

from typing import Dict, List, Type

from ...config import Config, FORMAT_PARAM_TABLE
from ...model.parameter_list import ParameterList
from .file_builder import FileBuilder
from .parameter_list_c import ParameterListSource
from .parameter_list_defines_h import ParameterListDefinesHeader
from .parameter_list_h import ParameterListHeader
from .parameter_list_table_h import ParameterListTableHeader
from .param_offsets_h import ParamOffsetsHeader
from .param_table_h import ParamTableHeader
from .parameter_types_h import ParameterTypesHeader
from .smart_data_c import SmartDataSource
from .smart_data_h import SmartDataHeader
from .system_names_h import SystemNamesHeader

#: The ``smart_data`` format, generated in this order.
SMART_DATA_BUILDERS: List[Type[FileBuilder]] = [
    ParameterListDefinesHeader,
    ParameterTypesHeader,
    SmartDataHeader,
    SmartDataSource,
    ParameterListHeader,
    ParameterListSource,
    ParameterListTableHeader,
]

#: The ``param_table`` format: the table, a note beside it saying where in
#: memory each of its values ends up, and the system names the table's #if
#: lines compare.  The note is entirely comments, so it adds nothing to the
#: build - it answers a question the table cannot.
PARAM_TABLE_BUILDERS: List[Type[FileBuilder]] = [
    ParamTableHeader,
    ParamOffsetsHeader,
    SystemNamesHeader,
]


def builders_for(config: Config) -> List[Type[FileBuilder]]:
    """The files this project's format produces."""
    if config.output.format == FORMAT_PARAM_TABLE:
        return list(PARAM_TABLE_BUILDERS)
    return list(SMART_DATA_BUILDERS)


#: Defaults for read-only tags. A sublist shared with a parameter-table
#: project can already have an access mode on each declaration.
SMART_DATA_FIXED_TAGS: Dict[str, str] = {"ParamMode": "PARAM_MODE_NONE"}


def fixed_tags(config: Config) -> Dict[str, str]:
    """Read-only editor tags and their defaults for new or older model entries."""
    if config.output.format == FORMAT_PARAM_TABLE:
        return {}
    return dict(SMART_DATA_FIXED_TAGS)


def apply_fixed_tags(model: ParameterList, config: Config) -> ParameterList:
    """Fill missing read-only tags on the build model. Fields inherit the owner's tags."""
    for tag_id, default in fixed_tags(config).items():
        for parameter in model.parameters:
            if parameter.tags.get(tag_id) is None:
                parameter.tags[tag_id] = default
    return model


__all__ = [
    "builders_for", "fixed_tags", "apply_fixed_tags", "SMART_DATA_FIXED_TAGS",
    "SMART_DATA_BUILDERS", "PARAM_TABLE_BUILDERS", "FileBuilder",
    "ParameterListDefinesHeader", "ParameterListHeader", "ParameterListSource",
    "ParameterListTableHeader", "ParameterTypesHeader", "ParamTableHeader",
    "ParamOffsetsHeader", "SystemNamesHeader",
    "SmartDataHeader", "SmartDataSource",
]
