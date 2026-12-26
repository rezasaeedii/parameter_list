"""Project storage lifecycle, legacy XML and publication safety."""
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch
from xml.etree import ElementTree as ET

APP = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(APP))
if __name__ == "__main__":
    from tests import use_temporary_app_state
    use_temporary_app_state()

from tests.run_editor_test import open_copy
from pl_codegen.errors import CodeGeneratorError, DiagnosticCollector
from pl_codegen.layout.memory_map import MAX_INDEX, MemoryMap, allocate, change_warning
from pl_codegen.model.parameter import Parameter, ParameterKind
from pl_codegen.model.parameter_list import ParameterList, merge_lists
from pl_codegen.xml_model.xml_reader import read_xml


def setting(name, **kwargs):
    return Parameter(name, param_type="SETTING", value_type_name="uint32_t", **kwargs)


class Lifecycle(unittest.TestCase):
    def test_project_identity(self):
        a, b = setting("A"), setting("B")
        old = allocate(ParameterList([a, b]), None)
        a.unit = "new unit"
        model = ParameterList([b, setting("X"), a])
        new = allocate(model, old)
        self.assertEqual([new.index(p) for p in model], [2, 3, 1])
        self.assertEqual(allocate(ParameterList([b, a]), old), old)
        self.assertFalse(change_warning(old, old, False))
        self.assertEqual(allocate(model, None).index(a), 3)
        new = allocate(ParameterList([a]), new)
        self.assertEqual(new.last, 3)
        self.assertEqual(allocate(model, new).index(b), 4)
        a.value_type_name = "float32_t"
        changed = allocate(ParameterList([a]), new)
        self.assertEqual(changed.index(a), 4)
        self.assertTrue(change_warning(new, changed, False))
        a.name = "a"
        self.assertEqual(allocate(ParameterList([a]), changed).index(a), 5)

    def test_disabled_and_reclassified(self):
        a = setting("A")
        model = ParameterList([a])
        old = allocate(model, None)
        a.enable = False
        reserved = allocate(model, old)
        self.assertFalse(reserved.slots["A"].enabled)
        a.enable = True
        self.assertEqual(allocate(model, reserved), old)
        a.param_type = "COMMAND"
        retired = allocate(model, old)
        self.assertEqual((retired.index(a), retired.last), (0, 1))
        a.param_type = "SETTING"
        self.assertEqual(allocate(model, retired).index(a), 2)
        a.enable = False
        rebuilt = allocate(model, reserved, True)
        self.assertEqual((rebuilt.slots, rebuilt.last, rebuilt.version), ({}, 0, 2))

    def test_nested_arrays(self):
        field = setting("Gain", array_size=3)
        group = setting("Motor", kind=ParameterKind.STRUCT, array_size=2, children=[field])
        model = ParameterList([group, setting("Tail")])
        old = allocate(model, None)
        field.array_size = 2
        small = allocate(model, old)
        group.children.append(setting("Limit"))
        field.array_size = 3
        grown = allocate(model, small)
        model.memory_map = grown
        self.assertEqual([p.tags["StorageIndex"] for p in model.flatten()], [1, 2, 8, 9, 4, 5, 10, 11, 7])
        group.name = "Rotor"
        renamed = allocate(model, grown)
        self.assertEqual(renamed.slots["Rotor[0].Gain[0]"].index, 12)
        self.assertEqual(renamed.last, 19)
        self.assertEqual(renamed.version, 1)

    def test_nested_field_in_editor(self):
        from pl_gui.api import _indices_for_parts, _node
        motor = setting("Motor", kind=ParameterKind.STRUCT,
                        children=[setting("Gain"), setting("Trim")], tags={"StorageIndex": 888})
        model = ParameterList([motor])
        saved = allocate(model, None)
        rows = _indices_for_parts([("one", model)], True, saved=saved)
        view = _node(motor, motor.name, {}, None, indices=rows[0][0], fixed={"StorageIndex": 0})
        self.assertIsNone(view["tags"]["StorageIndex"])
        self.assertEqual([v["effectiveTags"]["StorageIndex"] for v in view["children"]], [1, 2])

    def test_shared_and_overflow(self):
        a = ParameterList([setting("X", tags={"StorageIndex": 42})])
        b = ParameterList([setting("X", tags={"StorageIndex": "arbitrary"})])
        merged = merge_lists([("one", a), ("two", b)], share_identical=True)
        self.assertEqual(len(merged), 1)
        self.assertEqual(allocate(b, allocate(a, None)).last, 1)
        with self.assertRaises(CodeGeneratorError):
            allocate(a, MemoryMap(last=MAX_INDEX))
        with self.assertRaises(CodeGeneratorError):
            allocate(a, MemoryMap(version=MAX_INDEX), True)


class Project(unittest.TestCase):
    def setUp(self):
        temp = TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        doc, self.api, self.project = open_copy(Path(temp.name), empty=True)
        self.doc = doc
        self.source = doc.path
        self.xml = doc.config.output.xml_file
        data = self.source.read_text(encoding="utf-8").replace("MONITORING", "SETTING")
        data = data.replace("</Tags>", '<Tag id="Tag4" kind="free" value="old text!" /></Tags>')
        self.source.write_text(data, encoding="utf-8")
        self.xml.parent.mkdir(parents=True, exist_ok=True)
        self.xml.write_text(data.replace("old text!", "905"), encoding="utf-8")
        doc.load(self.source)

    def build(self, rebuild=False):
        result = self.api.generate({"rebuild": rebuild})
        self.assertIn("confirmation", result)
        result = self.api.generate({"confirmed": True, "rebuild": rebuild})
        self.assertTrue(result["success"], result)
        return result

    def test_legacy_and_confirmation(self):
        before = self.source.read_bytes(), self.xml.read_bytes()
        self.assertEqual(self.api.memory_map({})["rows"][0]["index"], 1)
        self.assertIn("confirmation", self.api.generate({}))
        self.assertEqual(before, (self.source.read_bytes(), self.xml.read_bytes()))
        result = self.build()
        self.assertEqual(before[0], self.source.read_bytes())
        self.assertEqual(MemoryMap.read(self.xml).last, 1)
        self.assertEqual(ET.parse(self.xml).find(".//Tag[@id='StorageIndex']").get("value"), "1")
        self.assertEqual(self.api.state({})["tree"][0]["tags"]["StorageIndex"], 1)
        code = "\n".join(Path(p).read_text(encoding="utf-8") for p in result["files"])
        self.assertIn(".StorageIndex = 1U", code)
        self.assertNotIn("tag4", code.lower())
        self.assertIsNone(ET.parse(self.xml).find(".//Tag[@id='Tag4']"))
        self.assertIn("PARAMETER_LIST_LAST_STORAGE_INDEX", code)
        self.assertIn("PARAMETER_LIST_MEMORY_LAYOUT_VERSION", code)
        self.assertNotIn("old text!", code)
        self.assertTrue(self.api.generate({})["success"])
        self.doc.update("Airspeed", {"name": "Speed", "tags": dict(
            self.doc.find("Airspeed").tags, Tag4=999, StorageIndex=888)})
        self.assertIn("confirmation", self.api.generate({}))
        self.assertEqual(before[0], self.source.read_bytes())
        self.build()
        self.assertEqual(MemoryMap.read(self.xml).slots["Speed"].index, 2)
        self.assertIsNone(ET.parse(self.source).find(".//Tag[@id='Tag4']"))
        self.assertIsNone(ET.parse(self.source).find(".//Tag[@id='StorageIndex']"))

    def test_storage_order_in_aggregate_and_generated_descriptor(self):
        node = self.doc.find("Airspeed")
        self.doc.update("Airspeed", {"tags": dict(node.tags, Tag1=41, Tag2=42, Tag3=43)})
        result = self.build()
        tags = ET.parse(self.xml).find("./Parameters/Parameter/Tags")
        self.assertEqual([(tag.get("id"), tag.get("value")) for tag in tags][-4:],
                         [("StorageIndex", "1"), ("Tag1", "41"), ("Tag2", "42"), ("Tag3", "43")])
        self.assertEqual([tag.get("id") for tag in ET.parse(self.source).find(
            "./Parameters/Parameter/Tags")][-3:], ["Tag1", "Tag2", "Tag3"])
        code = "\n".join(Path(f).read_text(encoding="utf-8") for f in result["files"]
                         if Path(f).suffix == ".c")
        self.assertLess(code.index(".StorageIndex = 1U"), code.index(".Tag1 = 41U"))
        self.assertTrue(self.api.generate({})["success"])

    def test_existing_map_wins_over_sublist_and_legacy_tags(self):
        self.build()
        root = ET.parse(self.xml)
        layout = root.find("MemoryMap")
        layout.set("version", "6")
        layout.set("lastStorageIndex", "37")
        layout.find("Value").set("storageIndex", "15")
        root.find(".//Tag[@id='StorageIndex']").set("id", "Tag4")
        root.write(self.xml, encoding="utf-8")
        data = self.source.read_text(encoding="utf-8")
        self.source.write_text(data.replace("</Tags>",
            '<Tag id="StorageIndex" kind="free" value="999" /></Tags>'), encoding="utf-8")
        self.doc.load(self.source)
        self.assertNotIn("StorageIndex", self.doc.find("Airspeed").tags)
        self.assertEqual(self.api.state({})["tree"][0]["tags"]["StorageIndex"], 15)
        self.doc.update("Airspeed", {"description": "edited"})
        self.assertTrue(self.api.generate({})["success"])
        generated = ET.parse(self.xml)
        self.assertEqual(ET.tostring(generated.find("MemoryMap")), ET.tostring(layout))
        self.assertEqual(generated.find(".//Tag[@id='StorageIndex']").get("value"), "15")
        self.assertIsNone(ET.parse(self.source).find(".//Tag[@id='StorageIndex']"))

    def test_repeated_preview_and_failed_publish(self):
        result = self.build()
        for _ in range(3):
            self.assertEqual(self.api.memory_map({"rebuild": True})["version"], 2)
        self.assertEqual(MemoryMap.read(self.xml).version, 1)
        files = [self.xml] + [Path(f) for f in result["files"]]
        before = [f.read_bytes() for f in files]
        replace = Path.replace

        def fail_final(source, target):
            if target == self.xml:
                raise OSError("test failure")
            return replace(source, target)

        with patch.object(Path, "replace", fail_final):
            self.api.generate({"rebuild": True})
            self.assertFalse(self.api.generate({"rebuild": True, "confirmed": True})["success"])
        self.assertEqual(before, [f.read_bytes() for f in files])
        self.build(True)
        self.assertEqual(MemoryMap.read(self.xml).version, 2)

    def test_legacy_number_and_multiple_values(self):
        old = self.source.read_text(encoding="utf-8").replace("old text!", "000271")
        self.source.write_text(old.replace('arraySize="1"', 'arraySize="3"'), encoding="utf-8")
        self.doc.load(self.source)
        self.doc.update("Airspeed", {"description": "edited"})
        self.build()
        saved = ET.parse(self.source)
        self.assertIsNone(saved.find(".//Tag[@id='Tag4']"))
        self.assertIsNone(saved.find("MemoryMap"))
        self.assertIsNone(saved.find(".//Tag[@id='StorageIndex']"))
        full = read_xml(self.xml, DiagnosticCollector())
        self.assertEqual([p.tag("StorageIndex") for p in full.flatten()], [1, 2, 3])
        self.assertEqual([v["storageIndex"] for v in self.api.state({})["tree"][0]["values"]],
                         [1, 2, 3])
        self.doc.update("Airspeed", {"array_size": 2})
        self.build()
        self.doc.update("Airspeed", {"array_size": 3})
        self.build()
        self.assertEqual([p.tag("StorageIndex") for p in read_xml(
            self.xml, DiagnosticCollector()).flatten()], [1, 2, 4])

    def test_stale_approval(self):
        self.assertIn("confirmation", self.api.generate({}))
        self.doc.update("Airspeed", {"name": "Changed"})
        self.assertIn("confirmation", self.api.generate({"confirmed": True}))
        self.assertIsNone(MemoryMap.read(self.xml))
        self.assertTrue(self.doc.dirty)

    def test_cli(self):
        from pl_codegen.cli import main
        args = ["-c", str(self.project), "--quiet"]
        before = self.xml.read_bytes()
        with patch("builtins.input", return_value="n"):
            self.assertNotEqual(main(args), 0)
        self.assertEqual(self.xml.read_bytes(), before)
        self.assertEqual(main(args + ["--accept-memory-map"]), 0)
        with patch("builtins.input", side_effect=AssertionError("unexpected confirmation")):
            self.assertEqual(main(args), 0)

    def test_corrupt_map(self):
        self.build()
        root = ET.parse(self.xml)
        layout = root.find("MemoryMap")
        layout.append(layout[0])
        root.write(self.xml)
        before = self.xml.read_bytes()
        self.assertFalse(self.api.generate({})["success"])
        self.assertEqual(self.xml.read_bytes(), before)


if __name__ == "__main__":
    unittest.main()
