"""Synthetic v4 vtable changes. No PE, COFF or compiler required."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from test_compare_reloc_audits import DEST, TABLE, audit, reference, table, vr
import check_vtable_delta as delta


class TableDeltaTests(unittest.TestCase):
    def setUp(self):
        self.va = vr.hx(TABLE)
        self.row = dict(va=self.va, rva="0x2000", name="vftable_vt", class_name="vt",
                        build="pc-1.04", status="confirmed-static", kind="vtable", section=".rdata",
                        slots=[dict(index=0, rva="0x3000", va=vr.hx(DEST))], slot_count=1,
                        evidence=dict(static=["constructor"], runtime=[]))
        self.added = delta.table_changes({}, {self.va: self.row}, {})
        self.prior = {"vtable": {}, "function": {}}
        ref = reference(0, table())
        ref.evidence = ""
        self.old = audit(ref)
        ref = reference(0, table())
        ref.evidence = "vtable DB"
        self.new = audit(ref)

    def check(self):
        return delta.check_sites(self.old, self.new, self.added, self.prior)

    def test_reference_only(self):
        self.new["sites"].reverse()
        self.assertEqual(self.check()["observations"], 1)
        self.assertEqual(self.check()["addresses"], 1)

    def test_bad_slots(self):
        for key, value in (("index", 1), ("index", False), ("rva", "0x3001")):
            row = deepcopy(self.row)
            row["slots"][0][key] = value
            with self.subTest(key=key), self.assertRaises(ValueError):
                delta.table_changes({}, {self.va: row}, {})
        for update in (dict(slot_count=2), dict(slot_count=True), dict(aliases=["vt"]), dict(rva="0x2100")):
            with self.subTest(update=update), self.assertRaises(ValueError):
                delta.table_changes({}, {self.va: dict(self.row, **update)}, {})

    def test_existing_table(self):
        old = dict(self.row, class_name="old", evidence=dict(static=["original"], runtime=["preserved"]))
        del old["slots"], old["slot_count"]
        row = dict(self.row, class_name="old", aliases=["vt"],
                   evidence=dict(static=["original", "new"], runtime=["preserved"]))
        before = {self.va: old}
        self.assertEqual(len(delta.table_changes(before, {self.va: row}, {})), 1)
        for update in (dict(name="different"), dict(class_name="different"), dict(evidence=self.row["evidence"]),
                       dict(aliases=["old"]), dict(aliases=[])):
            with self.subTest(update=update), self.assertRaises(ValueError):
                delta.table_changes(before, {self.va: dict(row, **update)}, {})

    def test_provider_and_payload(self):
        for key, value in (("size", 8), ("slots", []), ("payload", {"pe": "00000000", "obj": "00000000"})):
            ref = deepcopy(self.old["sites"][0])
            ref["providers"].append(dict(ref["providers"][0], **{key: value}))
            with self.subTest(key=key), self.assertRaises(ValueError):
                delta.check_extent(ref, self.row)
        self.new["sites"][0]["providers"][0]["file"] = "other.cpp"
        with self.assertRaises(ValueError):
            self.check()

    def test_verdict_and_review(self):
        for key, value in (("status", "failed"), ("review", ["DB label unrelated"]), ("evidence", "other")):
            old = deepcopy(self.old)
            old["sites"][0][key] = value
            with self.subTest(key=key), self.assertRaises(ValueError):
                delta.check_sites(old, self.new, self.added, self.prior)
        self.new["sites"][1]["status"] = "verified"
        with self.assertRaises(ValueError):
            self.check()

    def test_unused_and_duplicate(self):
        self.added["function", vr.hx(DEST), "unknown"] = {}
        with self.assertRaises(ValueError):
            self.check()
        self.new["sites"].append(self.new["sites"][0])
        with self.assertRaisesRegex(ValueError, "duplicate"):
            self.check()


if __name__ == "__main__":
    unittest.main()
