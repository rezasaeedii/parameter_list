# Parameter List Code Generator

A toolset for defining parameter lists and generating the corresponding C/C++
source and header files.

The project consists of the application used to create and manage parameter
lists, together with the libraries required to use the generated parameter-list
structures in the target application.

Smart Data projects use **Memory Map** to review persistent SETTING indexes.
Keep the last generated aggregate XML with each project. See the [application
guide](paramgen/README.md#memory-map) for migration and rebuild rules.

## Project structure

| Folder | Description |
|---|---|
| `paramgen/` | Main application for editing parameter lists and generating the corresponding C/C++ source and header files. |
| `parameter_descriptor/` | Runtime library used with the generated code to work with parameter descriptors and parameter-list structures. |
| `smart_data/` | Runtime library used with the generated code to work with parameter values and smart-data structures. |

The generated code can be integrated with the `smart_data` and
`parameter_descriptor` libraries to use the parameter-list structure in the
target application. Open a sample project in the editor (`paramgen/run.bat`,
**Project ▾ ▸ Open project…**) to see a complete one.

## Documentation

The main application documentation is located in:

`paramgen/docs/`

It contains the **User Manual**, **Developer Manual**, and usage examples.

For a quick introduction to the application, its commands, project structure,
and how to run it, see:

`paramgen/README.md`

The `paramgen/docs/` directory provides more detailed information for both users
and developers, including examples of how the generated code and libraries
are used.

## Smart Data firmware integration

Regenerate the list and rebuild all firmware objects together when updating
the descriptor layout. The system name, loggable, log encryption and parameter
mode tags are bytes (0–255). Reset proof, Tag1 through Tag3 and StorageIndex remain 32 bits.
Supply the firmware clock in `chrono.h` and copy
`smart_data/smart_data_config_template.h` to `smart_data_config.h` in the
firmware include path. Its hooks are empty until you implement them for the
target. Reads, writes, timestamp snapshots and resets use these hooks.
Configure defaults and limits before concurrent access.

Under **Project settings → Generated code**, **Parameter names** controls
`pName`. Turning it off makes lookup by name return NULL. Lookup by index
continues to work. **User names** controls `pUserName` independently. By
default, only logged values carry user names. To keep all labels, enable
**Include non-loggable user names** as well. Check for NULL before using
either string. These switches omit strings from the compiled table and keep
the XML and editor labels intact.

The defines header counts each enabled scalar, array element and structure
field once. Shared parameters count once across sublists. For example,
`PARAMETER_LIST_TYPE_SETTING_QTY` counts settings and
`PARAMETER_LIST_TAG_RESET_PROOF_QTY` counts nonzero reset-proof values.
Each type in the drop-down list has a count, including unused types.
Monitoring, setting and command keep IDs 0, 1 and 2. Extra types receive IDs
from 3 in drop-down order. Regenerate after editing the list.

Reset proof stays on/off in the editor and XML. In the generated descriptor
table, `TagResetProof` is zero when off. Protected values receive consecutive
IDs from 1 through `PARAMETER_LIST_TAG_RESET_PROOF_QTY` in table order.
For a C array of that length, check for a nonzero ID before indexing with
`TagResetProof - 1U`. Skip the array when the count is zero. IDs are assigned
again at generation time, so changing the order or flags can shift the IDs
of existing values. The reset-proof byte size remains independent of the IDs.

Tag counts use the numeric choices at generation time. Keep firmware overrides
in the byte range and consistent with the zero/nonzero choices. For a free tag
given as an application constant, include its definition before using the count.
The existing `_SIZE` macros continue to report reserved bytes. Assigning a
numeric zero can reserve space even though it contributes nothing to the count.
