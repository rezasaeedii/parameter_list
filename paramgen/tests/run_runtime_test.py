"""Compile and run the same public API contracts for each C value type."""

import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

APP_DIR = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(APP_DIR))
sys.path.insert(0, str(APP_DIR / "src"))

from pl_codegen.app_home import PARAMETER_DESCRIPTOR_DIR, SMART_DATA_DIR
from pl_codegen.model.types import VALUE_TYPES
from tests.run_compile_test import C_COMPILER, have_compiler


def main() -> int:
    if not have_compiler(C_COMPILER):
        print(f"SKIPPED: {C_COMPILER} is required for the C runtime checks.")
        return 0

    with tempfile.TemporaryDirectory(prefix="pl_runtime_") as temp:
        work = Path(temp)
        (work / "chrono.h").write_text(
            "#include <stdint.h>\nuint64_t fChrono_GetContinuousTickUs(void);\n", encoding="utf-8")
        (work / "smart_data_config.h").write_text(
            "void test_enter(void);\nvoid test_exit(void);\n"
            "#define SMART_DATA_CRITICAL_SECTION_ENTER_() test_enter()\n"
            "#define SMART_DATA_CRITICAL_SECTION_EXIT_() test_exit()\n", encoding="utf-8")
        cc = [C_COMPILER, "-std=c99", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
              f"-I{work}", f"-I{SMART_DATA_DIR}", f"-I{PARAMETER_DESCRIPTOR_DIR}"]
        objects = []
        # Firmware builds often discover all C sources recursively. The tool's
        # examples and test fixtures must not add a main or require generated headers.
        for folder in (SMART_DATA_DIR, PARAMETER_DESCRIPTOR_DIR, APP_DIR / "docs" / "example",
                       APP_DIR / "tests", APP_DIR / "packaging"):
            for source in sorted(folder.rglob("*.c")):
                obj = work / f"source_{len(objects)}.o"
                subprocess.run([*cc, "-c", source, "-o", obj], check=True)
                objects.append(obj)

        # Also exercise the library's weak defaults when there is no generated list.
        fallback = work / "fallback.c"
        fallback.write_text(
            '#include "parameter_descriptor.h"\n'
            'uint64_t fChrono_GetContinuousTickUs(void) { return 0; }\n'
            'void test_enter(void) {}\nvoid test_exit(void) {}\n'
            'int main(void) {\n'
            '    fParameterDescriptor_ParameterWriteCompletedCallback(NULL, NULL);\n'
            '    return fParameterList_GetByIndex(0) != NULL\n'
            '        || fParameterList_B8_Reset(0) != ePARAMETER_DESCRIPTOR_ERROR_INDEX;\n'
            '}\n', encoding="utf-8")
        exe = work / "runtime_test.exe"
        subprocess.run([*cc, fallback, *objects, "-o", exe], check=True)
        subprocess.run([exe], check=True)

        test_source = work / "runtime_api_test.c"
        shutil.copyfile(Path(__file__).with_name("runtime_api_test.c.in"), test_source)
        for typ in VALUE_TYPES.values():
            print(f"Testing {typ.c_name} ({typ.suffix})", flush=True)
            header = work / "test_type.h"
            header.write_text(
                '#include "smart_data.h"\n'
                f'typedef {typ.c_name} Value;\n'
                f'typedef {typ.smart_data_struct} SmartData;\n'
                f'#define SD(op) fSmartData_{typ.suffix}_##op\n'
                f'#define PL(op) fParameterList_{typ.suffix}_##op\n'
                f'#define TYPE_ID {typ.enum_name}\n'
                f'#define IS_BOOL {int(typ.is_bool)}\n'
                f'#define IS_INTEGER {int(typ.kind == "int")}\n'
                f'#define IS_FLOAT {int(typ.is_float)}\n'
                f'#define TYPE_MIN {typ.limit_min_macro or "0"}\n'
                f'#define TYPE_MAX {typ.limit_max_macro or "1"}\n', encoding="utf-8")
            subprocess.run([*cc, test_source, *objects, "-o", exe], check=True)
            subprocess.run([exe], check=True)
    print(f"All {len(VALUE_TYPES)} runtime types passed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
