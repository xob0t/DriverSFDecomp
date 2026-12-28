"""Tiny, isolated v1 registries. Run python -B tests/test_registry_operand_identity.py."""
from pathlib import Path
import sys
import tempfile
import unittest

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import compare_registry_issues as comparison
import type_registry as registry


class OperandIdentityTests(unittest.TestCase):
    def fixture(self, local, portable):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name, text in (("decomp/include/local.h", local), ("types/include/ref.h", portable),
                               (registry.SYMBOLS, "")):
                path = root / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(text, encoding="utf-8")
            data = registry.build_registry(root)
        self.assertNotIn("parse", data["summary"]["counts"], data["issues"][:3])
        return data

    def references(self, data, code, field=None):
        issue = next(i for i in data["issues"] if i["code"] == code and i.get("field") == field)
        evidence = comparison.Evidence(data["types"]).lookup(issue)
        return evidence["references"][issue["reference"]]

    def test_promoted_members_use_enclosing_offsets_and_ignore_siblings(self):
        local = "struct View { int lead, m_id; };"
        portable = "struct dsf_View { int lead; union { struct { float id; int sibling; }; }; };"
        before = self.fixture(local, portable)
        row, = self.references(before, "field.type", "m_id")
        self.assertEqual((row["owner"], row["field"]["name"], row["field"]["offset"]), ("View", "id", 4))
        after = self.fixture(local, portable.replace("int sibling", "float sibling"))
        result = comparison.compare(before, after)
        self.assertEqual(result["summary"]["unchanged"], len(before["issues"]))

    def test_named_aggregate_keeps_its_nested_evidence(self):
        local = "struct View { int lead, m_packet; };"
        portable = "struct dsf_View { int lead; struct { int child; } packet; };"
        before = self.fixture(local, portable)
        after = self.fixture(local, portable.replace("int child", "float child"))
        change, = comparison.compare(before, after)["changed"]
        self.assertEqual(change["changed_keys"], [])
        row, = change["evidence"]["after"]["references"]["types/include/ref.h:1"]
        self.assertEqual(row["field"]["name"], "packet")
        self.assertEqual(row["field"]["members"][0]["type"], "float")

    def test_displaced_primary_and_overlay_both_compete_for_type(self):
        data = self.fixture("struct View { int m_trackId; };",
                            "struct dsf_View { float replacement, track_id; int elsewhere; };")
        for code, names in (("field.offset", ["track_id"]), ("field.name", ["replacement"]),
                            ("field.type", ["replacement", "track_id"])):
            with self.subTest(code=code):
                rows = self.references(data, code, "m_trackId")
                self.assertCountEqual([r["field"]["name"] for r in rows], names)

    def test_storage_distinguishes_normalized_siblings_but_keeps_a_moved_primary(self):
        portable = "struct dsf_View { float item, m_item; };"
        fixed = self.fixture("struct View { int item; };", portable)
        row, = self.references(fixed, "field.type", "item")
        self.assertEqual(row["field"]["name"], "item")
        moved = self.fixture("struct View { int m_item; };", portable)
        displaced, = self.references(moved, "field.offset", "m_item")
        self.assertEqual(displaced["field"]["name"], "m_item")
        rows = self.references(moved, "field.type", "m_item")
        self.assertCountEqual([r["field"]["name"] for r in rows], ["item", "m_item"])

    def test_same_byte_siblings_and_moved_named_bit(self):
        data = self.fixture("struct Flags { unsigned a:1, b:1, c:1; };",
                            "struct dsf_Flags { unsigned x:1, c:1, y:1; };")
        for code, field, expected in (("field.name", "a", "x"), ("field.name", "b", "c"),
                                      ("field.bit_offset", "c", "c")):
            with self.subTest(field=field):
                row, = self.references(data, code, field)
                self.assertEqual(row["field"]["name"], expected)

    def test_bitfield_identity_applies_to_the_entire_slot(self):
        data = self.fixture("struct View { int item; };",
                            "struct dsf_View { union { unsigned item:3; float other; }; };")
        for code in ("field.type", "field.width", "field.bit_offset"):
            row, = self.references(data, code, "item")
            self.assertEqual(row["field"]["name"], "item")

    def test_engine_overlay_excludes_padding_and_backing_arrays(self):
        data = self.fixture("struct AudioEngine { int item; };",
                            "struct dsf_Engine { union { float item, extra, m_services[2]; unsigned pad:2; }; };")
        names = [r["field"]["name"] for r in self.references(data, "engine.type", "item")]
        self.assertCountEqual(names, ["item", "extra"])
        overlay, = self.references(data, "engine.name", "item")
        self.assertEqual(overlay["field"]["name"], "extra")

    def test_each_snapshot_uses_its_own_declaration_offset(self):
        portable = "struct dsf_View { float x, y; };"
        before = self.fixture("struct View { int item, other; };", portable)
        after = self.fixture("struct View { int other, item; };", portable)
        result = comparison.compare(before, after)
        row = next(r for r in result["changed"] if r["before"]["field"] == "item")
        for side, expected in (("before", "x"), ("after", "y")):
            ref, = row["evidence"][side]["references"]["types/include/ref.h:1"]
            self.assertEqual(ref["field"]["name"], expected)

    def test_portable_typedef_can_reference_another_owner_on_a_shared_line(self):
        data = self.fixture("struct MixEngine { int m_level; };",
                            "struct dsf_Audio { float level; int index; }; typedef dsf_Audio Mix; "
                            "typedef Mix dsf_MixEngine; struct Other { float level; };")
        member, = self.references(data, "field.type", "m_level")
        layout, = self.references(data, "layout.prefix")
        self.assertEqual((member["owner"], member["field"]["name"]), ("Audio", "level"))
        self.assertEqual(layout["definition"]["name"], "dsf_Audio")

    def test_same_line_tag_and_typedef_have_one_layout_operand(self):
        data = self.fixture("typedef struct View { int item; } View;",
                            "typedef struct dsf_View { float item, spare; } dsf_View;")
        issue = next(i for i in data["issues"] if i["code"] == "layout.prefix")
        evidence = comparison.Evidence(data["types"]).lookup(issue)
        for side in ("declarations", "references"):
            rows, = evidence[side].values()
            row, = rows
            self.assertEqual(row["definition"]["kind"], "struct")

    def test_engine_view_retains_canonical_symbols_only(self):
        issue = dict(code="engine.alias", type="AudioEngine", canonical="Engine", field="m_old",
                     location="local.h:1", offset=0, reference="symbols/fields.jsonl:5")
        symbol = dict(name="current", line=5, offset=8, aliases=["old"], type="int", size=4)
        types = {owner: dict(symbols=[dict(symbol, owner=owner)]) for owner in ("Engine", "Other")}
        row, = comparison.Evidence(types).lookup(issue)["references"][issue["reference"]]
        self.assertEqual(row["owner"], "Engine")
        del types["Engine"]
        self.assertEqual(comparison.Evidence(types).lookup(issue)["references"][issue["reference"]], [])


if __name__ == "__main__":
    unittest.main()
