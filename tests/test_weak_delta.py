"""Offline regression tests for weak destructor alias comparisons."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import check_weak_delta as delta


class WeakDeltaTests(unittest.TestCase):
    def setUp(self):
        self.alias, self.scalar, self.table = "??_EFoo@@UAEPAXI@Z", "??_GFoo@@UAEPAXI@Z", "??_7Foo@@6B@"
        va, slot, path = "0x00401000", "0x00402000", "foo.cpp"
        self.va = va
        self.row = dict(va=va, rva="0x1000", build="pc-1.04", kind="function", status="confirmed-static",
                        name="Destroy", size=31, aliases=[self.alias], evidence=dict(static=["proof"], runtime=[]))
        self.old = {}
        self.new = {va: self.row}
        self.slot = dict(va=slot, owner_va=slot, owner=self.table, owner_section=1, owner_offset=0,
                         owner_file=path, owner_scope="", source="vtable", kind="function_pointer",
                         base=va, target=va, symbol=self.alias, relocation=6, section=".text", addend=0,
                         status="unproven", target_status="unproven", evidence="", providers=[], review=[],
                         errors=[], target_errors=[], binding_error="", binding_scope="")
        provider = dict(file=path, symbol=self.table, base=slot, section=1, status="unproven")
        ref = dict(self.slot, source=".text", kind="vtable", symbol=self.table, base=slot,
                   owner="caller", va="0x00403001", providers=[provider])
        self.before = dict(sites=[self.slot, ref], aliases={}, binding_conflicts=[],
                           functions={"caller": dict(status="unproven", vtable_deps=[slot])})
        self.after = deepcopy(self.before)
        self.after["sites"][0].update(status="verified", target_status="verified", evidence="function DB")
        self.after["sites"][1]["providers"][0]["status"] = "verified"
        self.after["functions"]["caller"]["status"] = "verified"
        self.obj = dict(
            definitions=[dict(name=name, section=i, value=0, binding="external", function=i == 2)
                         for i, name in enumerate((self.table, self.scalar), 1)],
            sections=[dict(name=".rdata", key=self.table, selection="ANY", size=4),
                      dict(name=".text", key=self.scalar, selection="ANY", size=31)],
            weak={self.alias: self.scalar}, undefined={self.alias: [dict(section=1, section_offset=0, type=6)]})
        record = dict(providers=[dict(path=path, section=2, size=31)], referrers=[path])
        self.report = dict(units=[dict(path=path, coff=self.obj)], resolved={self.alias: record})
        self.left = deepcopy(self.report)

    def check(self):
        added = delta.changes(self.old, self.new)
        return delta.check_sites(self.before, self.after, added, self.old, (self.left, self.report))

    def test_exact_changes(self):
        self.after["sites"].reverse()
        self.assertEqual(self.check(), dict(slots=["0x00402000"], providers=1, functions=["caller"]))

    def test_prior_label_and_evidence(self):
        self.old[self.va] = dict(self.row, aliases=[], evidence=dict(static=["prior"], runtime=[]))
        self.row["evidence"]["static"].insert(0, "prior")
        with self.assertRaises(ValueError):
            self.check()
        self.slot["review"] = ["DB label Destroy"]
        self.assertEqual(self.check()["providers"], 1)
        for text in ("", "prior", " prior "):
            self.row["evidence"]["static"][1] = text
            with self.subTest(text=text), self.assertRaises(ValueError):
                self.check()

    def test_unrelated_ledger_changes(self):
        for edits in (dict(aliases=[self.scalar]), dict(aliases=[self.alias, "extra"]),
                      dict(section=".data"), dict(size=30), dict(size=True), dict(status="hypothesis")):
            self.new[self.va] = dict(self.row, **edits)
            with self.subTest(edits=edits), self.assertRaises(ValueError):
                self.check()
        with self.assertRaises(ValueError):
            delta.changes(self.new, self.new)

    def test_competing_definitions(self):
        for name in (self.table, self.scalar, self.alias):
            definition = dict(self.obj["definitions"][1], name=name)
            self.report["units"].append(dict(path="other.cpp", coff=dict(definitions=[definition])))
            with self.subTest(name=name), self.assertRaises(ValueError):
                self.check()
            self.report["units"].pop()

    def test_both_weak_maps_required(self):
        for report in (self.left, self.report):
            obj = report["units"][0]["coff"]
            for mapping in ({}, {self.alias: "wrong"}, {self.alias: self.scalar, self.scalar: self.alias}):
                obj["weak"] = mapping
                with self.subTest(mapping=mapping), self.assertRaises(ValueError):
                    self.check()
            obj["weak"] = {self.alias: self.scalar}

    def test_slot_relocation_and_section(self):
        ref = self.obj["undefined"][self.alias][0]
        for field, value in (("section", 2), ("type", 20), ("section_offset", 4)):
            self.obj["undefined"][self.alias] = [dict(ref, **{field: value})]
            with self.subTest(field=field), self.assertRaises(ValueError):
                self.check()
        self.obj["undefined"][self.alias] = [ref, ref]
        with self.assertRaises(ValueError):
            self.check()

    def test_unrelated_relocation(self):
        for field, value in (("status", "verified"), ("evidence", "function DB"), ("addend", 4)):
            self.after["sites"][1][field] = value
            with self.subTest(field=field), self.assertRaises(ValueError):
                self.check()
            self.after["sites"][1][field] = self.before["sites"][1][field]

    def test_unrelated_owner(self):
        self.after["functions"]["caller"]["vtable_deps"] = []
        with self.assertRaises(ValueError):
            self.check()

    def test_failed_siblings(self):
        for audit in (self.before, self.after):
            audit["sites"][1]["providers"][0]["status"] = "failed"
            audit["functions"]["caller"]["status"] = "failed"
        self.assertEqual(self.check()["providers"], 0)
        self.after["sites"][1]["providers"][0]["status"] = "verified"
        with self.assertRaises(ValueError):
            self.check()

    def test_slot_rollback(self):
        self.after["sites"][0] = self.slot
        with self.assertRaises(ValueError):
            self.check()

    def test_nonzero_slot_and_retained_scalar_review(self):
        note = "callee name differs from definition ?ScalarDeletingDtor@Foo@@QAEPAXE@Z"
        self.old[self.va] = dict(self.row, aliases=[], evidence=dict(static=["prior"], runtime=[]))
        self.row["evidence"]["static"].insert(0, "prior")
        self.slot.update(va="0x00402004", review=["DB label Destroy", note])
        self.after["sites"][0].update(va="0x00402004", review=[note])
        for report in (self.left, self.report):
            obj = report["units"][0]["coff"]
            obj["sections"][0]["size"] = 8
            obj["undefined"][self.alias] = [dict(section=1, section_offset=4, type=6)]
        self.assertEqual(self.check(), dict(slots=["0x00402004"], providers=1, functions=["caller"]))
        # Unexpected non-ScalarDeletingDtor review note must still fail.
        self.slot["review"] = ["DB label Destroy", "callee name differs from definition ?Other@Foo@@QAEXXZ"]
        self.after["sites"][0]["review"] = ["callee name differs from definition ?Other@Foo@@QAEXXZ"]
        with self.assertRaises(ValueError):
            self.check()

    def test_template_and_identical_multi_tu_comdat_fallback(self):
        self.alias = "??_E?$Pool@$0BE@@@UAEPAXI@Z"
        self.scalar = "??_G?$Pool@$0BE@@@UAEPAXI@Z"
        self.table = "??_7?$Pool@$0BE@@@6B@"
        self.row["aliases"] = [self.alias]
        self.slot["symbol"] = self.alias
        self.slot["owner"] = self.table
        self.after["sites"][0]["symbol"] = self.alias
        self.after["sites"][0]["owner"] = self.table
        self.before["sites"][1]["symbol"] = self.table
        self.before["sites"][1]["providers"][0]["symbol"] = self.table
        self.after["sites"][1]["symbol"] = self.table
        self.after["sites"][1]["providers"][0]["symbol"] = self.table
        slot2 = deepcopy(self.slot)
        slot2["owner_file"] = "bar.cpp"
        after_slot2 = deepcopy(self.after["sites"][0])
        after_slot2["owner_file"] = "bar.cpp"
        self.before["sites"].append(slot2)
        self.after["sites"].append(after_slot2)
        for report in (self.left, self.report):
            obj1 = dict(
                definitions=[dict(name=name, section=i, value=0, binding="external", function=i == 2)
                             for i, name in enumerate((self.table, self.scalar), 1)],
                sections=[dict(name=".rdata", key=self.table, selection="ANY", size=4),
                          dict(name=".text", key=self.scalar, selection="ANY", size=31)],
                weak={self.alias: self.scalar}, undefined={self.alias: [dict(section=1, section_offset=0, type=6)]},
            )
            obj2 = deepcopy(obj1)
            report["units"] = [dict(path="foo.cpp", coff=obj1), dict(path="bar.cpp", coff=obj2)]
            report["resolved"] = {self.alias: dict(
                providers=[dict(path="foo.cpp", section=2, size=31), dict(path="bar.cpp", section=2, size=31)],
                referrers=["bar.cpp", "foo.cpp"],
            )}
        self.assertEqual(self.check()["providers"], 1)
        # Mismatched provider size in second TU must fail.
        self.report["units"][1]["coff"]["sections"][1]["size"] = 32
        self.report["resolved"][self.alias]["providers"][1]["size"] = 32
        with self.assertRaises(ValueError):
            self.check()


if __name__ == "__main__":
    unittest.main()
