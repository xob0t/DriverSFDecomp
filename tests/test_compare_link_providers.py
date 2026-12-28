"""Pure fixtures for the offline provider comparison. No archive or compiler required."""
from copy import deepcopy
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import compare_link_providers as cp
from verify_relocs import Section, Symbol


def fixture():
    symbol = Symbol("_dst", 0, 0, 32, 2)
    section = Section(".text", bytes(4) + b"\xfc\xff\xff\xff", [(4, 12, 20)])
    objects = {"p.cpp": SimpleNamespace(sections={2: section}, symbols={12: symbol})}
    site = dict(owner_file="p.cpp", file="caller.cpp", owner_section=2, owner_offset=2,
                va="0x00500002", owner_va="0x00500000", binding_scope="", symbol="_dst",
                relocation=20, addend=-4, base="0x00401000", status="unproven",
                target_status="unproven", binding_error="")
    return objects, site


class ProviderComparisonTests(unittest.TestCase):
    def test_only_debug_size_and_recovered_coordinates_may_differ(self):
        obj = dict(sections=[dict(index=1, name=".debug$S", size=160),
                             dict(index=2, name=".text", size=8)],
                   undefined={"_dst": [dict(section=2, section_offset=4, type=20)]})
        saved = deepcopy(obj)
        saved["sections"][0]["size"] -= 4
        saved["undefined"]["_dst"][0].update(caller="0x00401000", offset=4, target="0x00402000")
        before = deepcopy(saved)
        self.assertEqual(cp.compare_object("p.cpp", saved, obj),
                         [dict(path="p.cpp", index=1, ci=156, archive=160)])
        self.assertEqual(before, saved)
        for row, change in [(saved["sections"][1], dict(size=12)),
                            (saved["sections"][0], dict(index=True)),
                            (saved["undefined"]["_dst"][0], dict(type=6))]:
            with self.subTest(change=change), patch.dict(row, change), self.assertRaises(ValueError):
                cp.compare_object("p.cpp", saved, obj)
        obj["sections"].pop()
        with self.assertRaises(ValueError):
            cp.compare_object("p.cpp", saved, obj)

    def test_coverage_counts_fields_separately_from_conflicting_observations(self):
        objects, site = fixture()
        self.assertEqual(cp.inventory(objects, [])[("p.cpp", 2, 4)]["observations"], [])
        sites = [site, dict(site, base="0x00402000", owner_va="0x00501000", va="0x00501002",
                            status="failed", binding_error="conflict")]
        row = cp.inventory(objects, sites)["p.cpp", 2, 4]
        result = cp.coverage([row], sites)
        self.assertEqual((result["fields"], result["joined"], result["observations"]), (1, 1, 2))
        self.assertEqual(result["statuses"], {"unproven": 1, "failed": 1})
        self.assertEqual(result["binding_failed"], 1)
        self.assertEqual(result["local_failed"], 0)
        self.assertEqual(len(result["bases"]), 2)

    def test_same_address_cannot_substitute_for_a_field(self):
        objects, site = fixture()
        for change in (dict(owner_section=1), dict(owner_file="caller.cpp"), dict(owner_offset=0),
                       dict(symbol="_other"), dict(relocation=6), dict(addend=0),
                       dict(binding_scope="p.cpp")):
            with self.subTest(change=change), self.assertRaises(ValueError):
                cp.inventory(objects, [dict(site, **change)])

    def test_overlapping_object_fields_fail_even_when_unobserved(self):
        objects, _ = fixture()
        objects["p.cpp"].sections[2].relocs.insert(0, (2, 12, 6))
        with self.assertRaises(ValueError):
            cp.inventory(objects, [])

    def test_payload_and_slots_are_checked_even_for_a_defined_target(self):
        objects, site = fixture()
        section = objects["p.cpp"].sections[2]
        objects["p.cpp"].symbols[12] = Symbol("_dst", 0, 2, 32, 2)
        provider = dict(file="p.cpp", section=2, offset=0, size=8,
                        base=site["base"], slots=["0x00401004"], payload=dict(obj=section.data.hex()))
        site["providers"] = [provider]
        cp.inventory(objects, [site])
        for change in (dict(slots=[]), dict(payload=dict(obj="00" * 8)), dict(size=10)):
            with self.subTest(change=change), patch.dict(provider, change), self.assertRaises(ValueError):
                cp.inventory(objects, [site])

    def test_visibility_and_exact_target_changes_are_different(self):
        objects, site = fixture()
        field = cp.inventory(objects, [site])["p.cpp", 2, 4]
        external = cp.signature([field])
        defined = cp.signature([dict(field, target_section=9)])
        self.assertEqual(external, defined)
        a = dict(signature=external, metadata=(8, 42, 1), sha256="x", undefined=external)
        b = dict(a, signature=defined, undefined=())
        self.assertEqual(cp.classify([a, b]), "undefined")
        self.assertEqual(cp.classify([b, b]), "unchanged")
        for change in (dict(sha256="y"), dict(signature=cp.signature([dict(field, name="_other")]))):
            self.assertEqual(cp.classify([b, dict(b, **change)]), "archive")
        self.assertEqual(cp.classify([a, dict(b, metadata=(8, 43, 1))]), "metadata")

    def test_internal_symbols_remain_file_and_location_specific(self):
        objects, _ = fixture()
        row = dict(cp.inventory(objects, [])["p.cpp", 2, 4], scope="p.cpp", target_section=1)
        for change in (dict(scope="q.cpp"), dict(target_offset=8), dict(target_section=2)):
            self.assertNotEqual(cp.signature([row]), cp.signature([dict(row, **change)]))

    def test_factory_cohorts_include_unobserved_spellings_and_exclude_unrelated_names(self):
        _, site = fixture()
        name = "?ClassFactory_FreeObject@@YA"
        site["function"] = "0x00403000"
        row = dict(name=name, path="p.cpp", observations=[0])
        group = cp.factory_rows({name: [row], name + "X": [dict(row, name=name + "X", observations=[])],
                                 "_unrelated": [row]}, [site])["FreeObject"]
        self.assertEqual((group["fields"], group["joined"], group["files"], group["pairs"]), (2, 1, 1, 2))
        self.assertEqual(group["callers"], 1)

    def test_digest_mismatch_and_existing_output_are_rejected(self):
        with TemporaryDirectory() as folder:
            path = Path(folder) / "capture.json"
            path.write_bytes(b"original")
            with self.assertRaises(ValueError):
                cp.checked(path, "0" * 64)
            with patch.object(cp, "rebuild", return_value={}), patch("sys.stderr"), self.assertRaises(SystemExit):
                cp.main(["--out", str(path)])
            self.assertEqual(path.read_bytes(), b"original")


if __name__ == "__main__":
    unittest.main()
