"""Offline LINK reconciliation and nested associative COMDAT regressions."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ci_compile_link_diag as ci


class CallerTests(unittest.TestCase):
    def setUp(self):
        self.matches = {"0x00596260": dict(symbol="_tick")}
        self.sites = [dict(section=3, section_offset=11, type=20),
                      dict(section=117, section_offset=36, type=20, caller="0x00596260", offset=36)]
        definitions = [dict(name=name, section=n, value=value, function=True) for name, n, value in
                       (("_floorf", 3, 0), ("_later", 3, 16), ("_hash", 9, 0),
                        ("_tick", 117, 0), ("_alias", 117, 0))]
        self.obj = dict(definitions=definitions, undefined={"_floor": self.sites})

    def check(self, caller, *, shared=False, standalone=False):
        units = [dict(path="a.cpp", object="a.obj", coff=self.obj)]
        lines = [f"a.obj : error LNK2019: unresolved external symbol _floor referenced in function {caller}"]
        if shared:
            units.append(dict(path="b.cpp", object="b.obj", coff=dict(undefined={"_floor": []})))
            lines.append("b.obj : error LNK2001: unresolved external symbol _floor")
        lines.append("probe.dll : fatal error LNK1120: 1 unresolved externals")
        unresolved = {"_floor": dict(referrers=[u["path"] for u in units])}
        return ci.check_link(dict(exit=1, log="\n".join(lines)), {}, unresolved, units,
                             None if standalone else self.matches)

    def test_partial_recovery_keeps_raw_and_recovered_callers_only(self):
        for standalone in (True, False):
            with self.subTest(standalone=standalone):
                for caller in ("_floorf", "_tick"):
                    self.assertEqual([], self.check(caller, standalone=standalone))
                for caller in ("_hash", "_later"):
                    errors = self.check(caller, standalone=standalone)
                    self.assertIn(f"LNK2019 _floor caller {caller}", "\n".join(errors))
        # A raw site elsewhere must not weaken exact evidence at the recovered start.
        self.assertIn("_alias", "\n".join(self.check("_alias")))

    def test_unrecovered_sites_and_empty_inventory(self):
        self.sites.pop()
        self.assertEqual([], self.check("_floorf"))
        self.assertIn("_hash", "\n".join(self.check("_hash")))
        self.sites.clear()
        self.assertEqual([], self.check("_hash"))

    def test_shared_name_allows_a_different_representative_in_the_same_object(self):
        self.assertEqual([], self.check("_hash", shared=True))
        self.sites.pop(0)
        self.assertEqual([], self.check("_hash", shared=True))
        self.assertIn("unknown caller", "\n".join(self.check("_missing", shared=True)))


class DuplicateTests(unittest.TestCase):
    def test_optional_provider_cannot_split_strong_ownership(self):
        units = [dict(path=p + ".cpp", object=p + ".obj", coff={}) for p in "abcde"]
        entries = [dict(path=u["path"], binding="external") for u in units]
        entries[-1]["selection"] = "ANY"

        def check(*edges):
            lines = [f"{a}.obj : error LNK2005: _f already defined in {b}.obj" for a, b in edges]
            lines.append("LINK : fatal error LNK1169: one or more multiply defined symbols found")
            return ci.check_link(dict(exit=1, log="\n".join(lines)), {"_f": entries}, {}, units)

        for selection in (None, "NODUPLICATES"):
            with self.subTest(selection=selection):
                for entry in entries[:-1]:
                    entry["selection"] = selection
                self.assertEqual([], check("ba", "ca", "da"))
                self.assertEqual([], check("ae", "be", "ce", "de"))
                for edges in (("ba", "dc"), ("ba", "cb", "da"), ("ba", "ce", "de")):
                    self.assertIn("LNK2005 _f inconsistent owners", "\n".join(check(*edges)))


def nested_report(*, shift=0, key="_a"):
    sections = [dict(name=".debug$S", flags=0) for _ in range(shift)]
    sections.extend([dict(name=".text", flags=0x1000, selection="ANY", key=key),
                     dict(name=".xdata", flags=0x1000, selection="ASSOCIATIVE", parent=shift + 1),
                     dict(name=".pdata", flags=0x1000, selection="ASSOCIATIVE", parent=shift + 2)])
    for index, section in enumerate(sections, 1):
        section.update(index=index, size=32, relocations=1)
    definition = dict(name=key, section=shift + 1, value=0, binding="external", function=True)
    site = dict(section=shift + 3, section_offset=4, type=6)
    obj = dict(sections=sections, definitions=[definition], undefined={"_missing": [site]})
    run = dict(log="a.cpp", exit=0, ms=1, diagnostics=[], warnings={})
    unit = dict(path="a.cpp", object="unit0000.obj", compile=run, w3=run, coff=obj)
    entry = dict(referrers=["a.cpp"], evidence="name_only", targets=[])
    return dict(units=[unit], compiler={}, duplicates={}, unresolved={"_missing": entry},
                summary=dict(tus=1, headers=0, warnings=0, warning_codes={}))


class NestedSectionTests(unittest.TestCase):
    def test_renumbering_preserves_the_full_owner_path(self):
        baseline = nested_report()
        self.assertEqual([], ci.regressions(nested_report(shift=1), baseline))
        changed = nested_report(key="_b")
        errors = ci.regressions(changed, baseline)
        self.assertEqual(1, len(errors))
        for detail in ("new unresolved site", "_b", ".xdata", ".pdata"):
            self.assertIn(detail, errors[0])

    def test_ambiguous_intermediate_siblings_keep_distinct_identities(self):
        sections = nested_report()["units"][0]["coff"]["sections"]
        sections.append(dict(sections[1], index=4))
        first = ci.section_owner(sections, 3)
        sections[2]["parent"] = 4
        self.assertNotEqual(first, ci.section_owner(sections, 3))

    def test_invalid_parent_chains_rejected_even_without_sites(self):
        for parent in (2, 3, 0, -1, 4, True, None):
            with self.subTest(parent=parent):
                unit = nested_report()["units"][0]
                obj = unit["coff"]
                obj["sections"][1]["parent"] = parent
                obj["undefined"].clear()
                with self.assertRaisesRegex(ValueError, "COMDAT"):
                    ci.validate_coff(unit, {})
                with self.assertRaisesRegex(ValueError, "COMDAT"):
                    ci.section_owner(obj["sections"], 3)


if __name__ == "__main__":
    unittest.main()
