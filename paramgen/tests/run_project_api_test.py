"""Exercise the public model views, launcher and editor HTTP API on temporary projects."""

import ctypes
import io
import json
import os
import re
import runpy
import subprocess
import sys
import tempfile
import threading
import unittest
from contextlib import closing, redirect_stdout
from http.client import HTTPConnection
from http.server import ThreadingHTTPServer
from pathlib import Path
from queue import Queue
from unittest.mock import Mock, patch

APP = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(APP))
sys.path.insert(0, str(APP / "src"))

if __name__ == "__main__":
    from tests import use_temporary_app_state
    use_temporary_app_state()

from pl_codegen import app_home
from pl_codegen.codegen.blocks.enum import Enum
from pl_codegen.codegen.descriptor_layout import descriptor_field_order
from pl_codegen.codegen.literals import unsigned_literal
from pl_codegen.config import load_jsonc
from pl_codegen.errors import DiagnosticCollector
from pl_codegen.layout.tag_offset import build_offset_map
from pl_codegen.logging_utils import colour_supported
from pl_codegen.model.enum_type import EnumType, EnumValue
from pl_codegen.model.struct_sync import type_of
from pl_codegen.model.tags import mandatory_tags
from pl_codegen.naming import include_guard
from pl_codegen.validation.rules.name_rules import _fields_of
from pl_codegen.validation.rules.rule_base import dotted_names, enabled_structs
from pl_codegen.validation.validator import Validator
from pl_codegen.xml_model.xml_reader import read_xml
from pl_codegen.xml_model.xml_writer import write_xml
from pl_gui import browser, server
from pl_gui.config_file import rewrite_model_files
from pl_gui.workspace import Workspace
from tests.run_paramtable_test import add, new_project
from tests.run_validation_test import field, model, struct, value


class ProjectApiTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory(prefix="pl_api_")
        self.addCleanup(folder.cleanup)
        self.work = Path(folder.name)

    def project(self):
        document, api, root = new_project(self.work, lists=("main", "extra"),
                                          output_format="smart_data", code_directory="generated")
        add(api, document, "Signal")
        document.save()
        return document, root

    def test_existing_sublists_keep_their_paths_across_a_project_move(self):
        tree = self.work / "team files"
        document, api, root = new_project(tree / "firmware", lists=("main",),
                                          output_format="smart_data", code_directory="generated")
        local = document.path
        add(api, document, "LocalSignal")
        document.save()
        local_xml = local.read_bytes()
        paths = ["./main.xml", "../main.xml", "../../shared lists/main.xml"]
        for i, entry in enumerate(paths):
            source = (root / entry).resolve()
            source.parent.mkdir(parents=True, exist_ok=True)
            write_xml(model(value(f"SharedSignal{i}")), source, emit_timestamp=False)
            before = source.read_bytes()
            self.assertEqual(api.browse({"directory": entry})["selected"], str(source))
            self.assertTrue(api.inspect_list({"path": entry})["ok"])
            self.assertEqual(api.add_existing_list({"path": entry})["path"], str(source))
            self.assertTrue(api.add_existing_list({"path": f'"{source}"'})["alreadyInBuild"])
            self.assertTrue(api.open_file({"path": entry})["ok"])
            self.assertEqual(document.path, source)
            self.assertEqual(source.read_bytes(), before)
        entries = ["main.xml", *paths]
        self.assertEqual(load_jsonc(document.config.path)["inputs"]["model_files"], entries)
        self.assertEqual(api.project_settings({})["listsFound"], dict.fromkeys(entries, True))
        self.assertEqual([row["reference"] for row in api.lists({})["lists"]], entries)
        beside = root / "main.xml"
        renamed = beside.rename(root / "temporarily moved.xml")
        found = api.project_settings({})["listsFound"]
        self.assertTrue(found["main.xml"])
        self.assertFalse(found["./main.xml"])
        renamed.rename(beside)
        self.assertEqual(list(local.parent.glob("main*.xml")), [local])
        self.assertEqual(local.read_bytes(), local_xml)

        config = document.config.path.relative_to(tree)
        new_tree = tree.rename(self.work / "relocated")
        reopened = Workspace(self.work / "recent.json").open(new_tree / config)
        root = reopened.config.path.parent
        expected = [root / "parameter_lists/main.xml"] + [(root / entry).resolve() for entry in paths]
        self.assertEqual(reopened.config.inputs.model_files, expected)
        built = reopened.generate()
        self.assertTrue(built["success"], built)
        self.assertEqual(built["count"], len(expected))
        checked = subprocess.run([sys.executable, str(APP / "bin/run.py"), "generate",
                                  "-c", str(reopened.config.path), "--check"], cwd=self.work,
                                 capture_output=True, text=True)
        self.assertEqual(checked.returncode, 0, checked.stderr)
        reopened.remove_list(paths[-1])
        self.assertTrue(expected[-1].is_file())
        self.assertEqual(reopened.config.inputs.model_files, expected[:-1])

    def test_shared_edits_and_missing_files(self):
        document, api, root = new_project(self.work, lists=("main",), output_format="smart_data",
                                          code_directory="generated")
        source = (self.work / "shared.xml").resolve()
        entry = "../shared.xml"
        write_xml(model(value("Original")), source, emit_timestamp=False)
        self.assertEqual(api.add_existing_list({"path": str(source)})["path"], str(source))
        self.assertTrue(api.open_file({"path": entry})["ok"])
        document.update("Original", {"name": "Edited"})
        self.assertTrue(api.save({})["ok"])
        self.assertIsNotNone(read_xml(source, DiagnosticCollector()).find("Edited"))
        write_xml(model(value("UpdatedOnDisk"), value("Second")), source, emit_timestamp=False)
        before = source.read_bytes()
        built = api.generate({})
        self.assertTrue(built["success"], built)
        self.assertEqual(built["count"], 2)
        self.assertEqual(source.read_bytes(), before)
        source.unlink()
        self.assertFalse(api.generate({})["success"])
        self.assertFalse(source.exists())
        self.assertFalse(api.open_file({"path": entry})["ok"])
        self.assertIsNotNone(document.model.find("Edited"))
        rewrite_model_files(document.config.path, [entry])
        missing = api.workspace.open(document.config.path)
        self.assertIsNone(missing.path)
        self.assertTrue(any("shared.xml" in issue["message"] for issue in missing.load_problems))
        self.assertFalse(api.generate({})["success"])
        self.assertFalse(source.exists())
        self.assertFalse((root / "parameter_lists/shared.xml").exists())

    def test_standard_parameter_mode_numbers_in_both_generated_headers(self):
        names = ["NONE", "USER", "READ_ONLY", "PRODUCT_TYPE", "FACTORY", "CALIB", "TEMPORARY"]
        expected = {"PARAM_MODE_" + name: i for i, name in enumerate(names)}
        for fmt, header in [("smart_data", "cg_parameter_list_defines.h"),
                            ("param_table", "nsrParamTables.h")]:
            with self.subTest(format=fmt), patch("pl_codegen.choices.CHOICES_FILE", self.work / "choices.json"):
                document, api, root = new_project(self.work, fmt, output_format=fmt, code_directory="generated")
                add(api, document, "PR_SIGNAL", tags={"ParamMode": "PARAM_MODE_FACTORY"})
                document.save()
                self.assertEqual(dict(document.model.defines.numbered("PARAM MODES")), expected)
                result = document.generate()
                self.assertTrue(result["success"], result)
                text = (root / "generated" / header).read_text(encoding="utf-8")
                macros = re.findall(r"^#define\s+(PARAM_MODE_\w+)\s+\((-?\d+)U?\)$", text, re.M)
                self.assertEqual({name: int(number) for name, number in macros}, expected)

    def test_declarations_and_flattened_values(self):
        rack = struct("Rack34", field("Samples", array_size=2), array_size=2)
        items = model(rack, value("Weight", value_type_name="float32_t"), value("Retired", enable=False))
        samples = items.find("Rack34.Samples")
        samples.element_descriptions["1.0"] = "replacement sensor"
        samples.element_user_names["1.0"] = "spare"
        self.assertEqual([item.name for item in items], ["Rack34", "Weight", "Retired"])
        self.assertEqual(_fields_of(rack), [samples])
        self.assertEqual(str(rack), "Parameter(Rack34, struct, 1 field(s))")
        self.assertEqual(str(samples), "Parameter(Samples, uint8_t, x2)")
        self.assertEqual(dotted_names(items), ["Rack34", "Rack34.Samples", "Weight"])
        self.assertEqual(enabled_structs(items), [rack])
        self.assertEqual(items.disabled, [items.by_name()["Retired"]])
        self.assertEqual(items.array_nodes(), [("Rack34", rack), ("Rack34.Samples", samples)])
        self.assertEqual(items.used_data_type_suffixes(), ["U8", "F32"])
        self.assertEqual(samples.user_name_at((1, 0)), "spare")
        self.assertEqual(samples.description_at((1, 0)), "replacement sensor")
        self.assertEqual(samples.user_name_at((0, 0)), "Samples")
        values = {leaf.name: leaf for leaf in items.flatten()}
        self.assertEqual(values["Rack34[1].Samples[0]"].tag("ParamMode"), "PARAM_MODE_USER")
        self.assertEqual(values["Rack34[1].Samples[0]"].description, samples.description_at((1, 0)))
        offsets = build_offset_map(items)
        self.assertEqual(offsets.areas["SystemName"].total, 8)
        self.assertEqual(offsets.size("SystemName", "Weight"), 4)
        self.assertEqual(offsets.size("SystemName", "Retired"), 0)
        self.assertTrue(items.defines.contains("param modes", "PARAM_MODE_USER"))
        self.assertIn("SETTING", items.defines.param_types)
        self.assertIn("SYS_NAV", items.defines.system_names)
        self.assertIn("PARAM_MODE_READ_ONLY", items.defines.param_modes)
        self.assertEqual({tag.tag_id for tag in mandatory_tags() if tag.is_boolean},
                         {"ResetProof", "Loggable", "LogEncryption"})

    def test_independent_copies_of_a_type_library(self):
        items = model(struct("Rack", field("Sensor")))
        library = items.struct_types
        declaration = type_of(items.parameters[0], library)
        self.assertIsNotNone(declaration)
        self.assertEqual(list(library), [declaration])
        self.assertEqual(str(declaration), f"StructType({declaration.name}, 1 field(s))")
        self.assertIsNone(type_of(items.find("Rack.Sensor"), library))
        library.put_enum(EnumType("Mode", "int8_t", [EnumValue("OFF", -1), EnumValue("ON", 7)]))
        copied = library.copy()
        copied.get(declaration.name).field_named("Sensor").name = "Replacement"
        copied.get_enum("Mode").values[0].value = 3
        self.assertEqual(declaration.field_named("Sensor").name, "Sensor")
        self.assertIsNone(declaration.field_named("Replacement"))
        self.assertEqual(library.get_enum("Mode").number_of("OFF"), -1)
        self.assertIsNone(library.get_enum("Mode").number_of("MISSING"))

    def test_c_header_contract(self):
        original = (app_home.PARAMETER_DESCRIPTOR_DIR / "parameter_descriptor.h").read_text(encoding="utf-8")
        declarations = re.search(r"typedef struct\s*\{([^{}]*)\}\s*sParameterDescriptor;", original).group(1)
        declarations = re.sub(r"/\*.*?\*/", "", declarations, flags=re.S)
        self.assertEqual(re.findall(r"(\w+)\s*;", declarations), descriptor_field_order())
        guard = include_guard("sample_types.h")
        text = Enum().generate("State", [("OFF", -1), ("ON", 7)])
        self.assertEqual(re.findall(r"(\w+)\s*=\s*(-?\d+)", text), [("OFF", "-1"), ("ON", "7")])
        self.assertIn("} State;", text)
        self.assertEqual(guard, "SAMPLE_TYPES_H")
        self.assertEqual(unsigned_literal(0xffffffff), "4294967295U")

    def test_check_only_and_launchers(self):
        document, root = self.project()
        self.assertEqual(document.error_count(), 0)
        for rule in Validator(document.config).rules:
            self.assertIn(rule.rule_id, str(rule))
        checked = subprocess.run([sys.executable, str(APP / "bin/run.py"), "generate",
                                  "-c", str(document.config.path), "--check"],
                                 capture_output=True, text=True)
        self.assertEqual(checked.returncode, 0, checked.stderr)
        self.assertFalse((root / "generated/cg_parameter_list.c").exists())

        settings = self.work / "recent.json"
        with patch.object(app_home, "SETTINGS_FILE", settings):
            app_home.write_settings({"recent": [str(self.work / "gone.json"), str(document.config.path)]})
            self.assertEqual(app_home.last_project(), document.config.path)
            launch = runpy.run_path(str(APP / "bin/run.py"))
            with patch("builtins.input", side_effect=["4", "", "0"]), redirect_stdout(io.StringIO()) as out:
                self.assertEqual(launch["menu"](), 0)
            self.assertIn("Ready.", out.getvalue())

        with patch.dict(os.environ, {"PL_CODEGEN_BROWSER": sys.executable}):
            found = browser.find_browser()
        self.assertEqual(found, sys.executable)
        command = browser.app_window_command(found, "http://127.0.0.1:8765/", str(self.work))
        self.assertIn(f"--user-data-dir={self.work}", command)
        self.assertIn("--app=http://127.0.0.1:8765/", command)

        workspace = Workspace(settings)
        with patch.object(server, "Workspace", return_value=workspace), \
             patch.object(server.GuiServer, "serve_forever", autospec=True) as serve, \
             patch.object(sys, "argv", ["run_gui.py", str(root), "--no-browser"]):
            self.assertEqual(runpy.run_path(str(APP / "bin/run_gui.py"))["main"](), 0)
            self.assertEqual(serve.call_args.kwargs, {"open_browser": False, "app_window": True})
            self.assertEqual(workspace.require().config.path, document.config.path)

    def test_legacy_template_and_invalid_xml_numbers(self):
        legacy = self.work / "legacy.xml"
        legacy.write_text("""<ParameterListModel>
  <StructTemplates><Parameter name="Sensor" kind="struct">
    <Fields><Parameter name="Reading" valueType="float32_t"/></Fields>
  </Parameter></StructTemplates>
  <Parameters>
    <Parameter name="Probe" kind="struct" valueType="Sensor">
      <Tags><Tag id="ParamMode" value="PARAM_MODE_FACTORY"/></Tags>
    </Parameter>
    <Parameter name="Voltage" valueType="float64_t"><Limits default="unknown"/></Parameter>
    <Parameter name="Counter" valueType="uint16_t"><Limits minimum="unknown"/></Parameter>
  </Parameters>
</ParameterListModel>""", encoding="utf-8")
        diagnostics = DiagnosticCollector()
        restored = read_xml(legacy, diagnostics)
        self.assertEqual(restored.struct_types.names(), ["Sensor"])
        self.assertEqual(restored.find("Probe.Reading").value_type_name, "float32_t")
        self.assertEqual(restored.find("Probe").tags["ParamMode"], "PARAM_MODE_FACTORY")
        self.assertEqual(len(diagnostics), 2)
        self.assertEqual([(issue.code, issue.location.parameter) for issue in diagnostics.items],
                         [("XML012", "Voltage"), ("XML012", "Counter")])
        self.assertIsNone(restored.find("Voltage").default_value)
        self.assertIsNone(restored.find("Counter").minimum)

    def test_sublist_selection_preserves_notes_and_identifies_type_files(self):
        config = self.work / "settings.json"
        config.write_text('{"inputs": {"model_files": ["old.xml" /* keep this note */]}}',
                          encoding="utf-8")
        rewrite_model_files(config, ["new.xml"])
        contents = config.read_text(encoding="utf-8")
        self.assertIn("/* keep this note */", contents)
        self.assertEqual(json.loads(contents.replace("/* keep this note */", ""))["inputs"]["model_files"],
                         ["new.xml"])
        document, _ = self.project()
        for name in ("sensors_types.xml", "sensors_structures.xml"):
            sidecar = self.work / name
            sidecar.write_text("<ParameterListTypes/>", encoding="utf-8")
            inspected = document.inspect_list(str(sidecar))
            self.assertFalse(inspected["ok"])
            self.assertIn("'sensors.xml'", inspected["reason"])

    def test_console_colour_detection(self):
        stream = Mock()
        stream.isatty.return_value = True
        with patch.dict(os.environ, {"NO_COLOR": ""}), patch.object(ctypes, "windll", create=True) as windows:
            windows.kernel32.GetConsoleMode.return_value = 0
            self.assertEqual(colour_supported(stream), os.name != "nt")
            windows.kernel32.GetConsoleMode.return_value = 1
            windows.kernel32.SetConsoleMode.return_value = 1
            self.assertTrue(colour_supported(stream))
            stream.isatty.return_value = False
            self.assertFalse(colour_supported(stream))

    def test_http_project_lifecycle(self):
        document, root = self.project()
        workspace = Workspace(self.work / "http-settings.json")
        listening_port = Queue()

        class LocalServer(ThreadingHTTPServer):
            def serve_forever(self):
                listening_port.put(self.server_port)
                super().serve_forever()

        with patch.object(server, "Workspace", return_value=workspace):
            gui = server.GuiServer(port=0)
        with patch.object(server, "ThreadingHTTPServer", LocalServer):
            thread = threading.Thread(target=gui.serve_forever, kwargs={"open_browser": False}, daemon=True)
            thread.start()
            port = listening_port.get(timeout=5)
            try:
                with closing(HTTPConnection(gui.host, port, timeout=5)) as client:
                    client.request("GET", "/")
                    page = client.getresponse()
                    self.assertEqual(page.status, 200)
                    self.assertIn(b"editor.js", page.read())

                    def post(action, **data):
                        client.request("POST", "/api/" + action, json.dumps(data))
                        response = client.getresponse()
                        self.assertEqual(response.status, 200)
                        return json.loads(response.read())

                    self.assertTrue(post("open_project", path=str(root))["ok"])
                    self.assertEqual(post("state")["tree"][0]["name"], "Signal")
                    self.assertTrue(post("next_log_id")["ok"])
                    extra = root / "parameter_lists/extra.xml"
                    self.assertTrue(post("remove_list", path=str(extra), delete=False)["ok"])
                    self.assertTrue(extra.is_file())
                    self.assertTrue(post("close_project")["ok"])
                    self.assertIsNone(post("state")["project"])
                    workspace.forget(document.config.path)
                    self.assertEqual(workspace.recent(), [])
            finally:
                gui.stop()
                thread.join(timeout=5)
            self.assertFalse(thread.is_alive())


if __name__ == "__main__":
    unittest.main(verbosity=2)
