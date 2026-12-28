"""Unresolved relocations outside recovered callers, using synthetic COFF reports."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ci_compile_link_diag as ci


def report(*definitions, sites=(("_missing", 20),), shift=0, comdat=False, data=False):
    sections = [dict(name=".debug$S", index=i + 1, size=0, flags=0, relocations=0) for i in range(shift)]
    n = shift + 1
    section = dict(name=".rdata" if data else ".text", index=n, size=48,
                   flags=0x40000040 if data else 0x60000020, relocations=len(sites))
    if comdat:
        section.update(flags=section["flags"] | 0x1000, selection="ANY", key=definitions[0][0])
    symbols = [dict(name=name, section=n, value=start, binding="static", function=not data)
               for name, start in definitions]
    refs = {}
    for name, offset in sites:
        refs.setdefault(name, []).append(dict(section=n, section_offset=offset, type=6 if data else 20))
    obj = dict(sections=sections + [section], definitions=symbols, undefined=refs)
    run = dict(log="a.cpp", exit=0, ms=1, diagnostics=[], warnings={})
    unit = dict(path="a.cpp", object="unit0000.obj", compile=run, w3=run, coff=obj)
    ci.validate_coff(unit, {})
    unresolved = {name: dict(referrers=["a.cpp"], evidence="name_only", targets=[]) for name in refs}
    return dict(units=[unit], compiler={}, duplicates={}, unresolved=unresolved,
                summary=dict(tus=1, headers=0, warnings=0, warning_codes={}))


class UnmappedRegressionTests(unittest.TestCase):
    def test_same_site_under_a_different_definition(self):
        for comdat in (False, True):
            for data in (False, True):
                with self.subTest(comdat=comdat, data=data):
                    old = report(("_root", 0), ("_old", 16), comdat=comdat, data=data)
                    new = report(("_root", 0), ("_new", 16), comdat=comdat, data=data)
                    failures = ci.regressions(new, old)
                    self.assertEqual(len(failures), 1)
                    for detail in ("new unresolved site _missing", "_new", "target unknown"):
                        self.assertIn(detail, failures[0])

    def test_swapping_owners_preserves_counts_and_raw_offsets(self):
        for sites in ((("_x", 4), ("_y", 24)), (("_x", 4), ("_x", 24))):
            with self.subTest(sites=sites):
                old = report(("_first", 0), ("_second", 16), sites=sites)
                reordered = report(("_second", 16), ("_first", 0), sites=sites[::-1])
                self.assertEqual(ci.regressions(reordered, old), [])
                swapped = report(("_second", 0), ("_first", 16), sites=sites)
                errors = ci.regressions(swapped, old)
                self.assertEqual(len(errors), 2)
                self.assertIn("_second", errors[0])
                self.assertIn("_first", errors[1])

    def test_renumbering_preserves_unique_owners_but_not_replacements(self):
        for comdat in (False, True):
            with self.subTest(comdat=comdat):
                definitions = (("_root", 0), ("_helper", 16))
                old = report(*definitions, comdat=comdat)
                shifted = report(*definitions, shift=1, comdat=comdat)
                self.assertEqual(ci.regressions(shifted, old), [])
                moved = report(*definitions, shift=1, comdat=comdat, sites=(("_missing", 21),))
                self.assertIn("+0x15", ci.regressions(moved, old)[0])
                if comdat:
                    changed = report(("_other", 0), ("_helper", 16), shift=1, comdat=True)
                    self.assertIn("_other", ci.regressions(changed, old)[0])

    def test_mixed_sites_keep_the_recovered_anchor_and_check_the_raw_owner(self):
        def mixed(first, second, shift=0):
            result = report((first, 0), (second, 16), sites=(("_x", 4), ("_x", 20)), shift=shift)
            unit = result["units"][0]
            sites = unit["coff"]["undefined"]["_x"]
            sites[0].update(caller="0x00401000", offset=4, target="0x00402000")
            ci.validate_coff(unit, {"0x00401000": dict(file="a.cpp", exact=True, symbol=first, orig_size=16,
                                                       compiled_size=16, byte_diffs=0, fuzzy_pct=100)})
            result["unresolved"]["_x"].update(evidence="relocation", targets=[dict(va="0x00402000")],
                                              coverage=ci.site_coverage({"a.cpp": sites}))
            return result

        old = mixed("_known", "_helper")
        self.assertEqual(ci.regressions(mixed("_renamed", "_helper", shift=1), old), [])
        failures = ci.regressions(mixed("_renamed", "_replacement", shift=1), old)
        self.assertEqual(len(failures), 1)
        self.assertIn("_replacement", failures[0])
        self.assertIn("target unknown", failures[0])

    def test_alias_order_does_not_select_an_arbitrary_owner(self):
        old = report(("_f", 16), ("_alias", 16))
        self.assertEqual(ci.regressions(report(("_alias", 16), ("_f", 16)), old), [])
        changed = report(("_f", 16), ("_other", 16))
        self.assertIn("_other", ci.regressions(changed, old)[0])

    def test_no_preceding_definition_keeps_the_section_fallback(self):
        old = report()
        self.assertEqual(ci.regressions(report(("_later", 32)), old), [])
        self.assertIn("section 2", ci.regressions(report(shift=1), old)[0])

    def test_duplicate_static_names_keep_distinct_sections(self):
        old = report(("_helper", 0))
        new = report(("_helper", 0))
        for r in (old, new):
            obj = r["units"][0]["coff"]
            obj["sections"].append(dict(obj["sections"][0], index=2))
            obj["definitions"].append(dict(obj["definitions"][0], section=2))
        new["units"][0]["coff"]["undefined"]["_missing"][0]["section"] = 2
        self.assertIn("section 2", ci.regressions(new, old)[0])


if __name__ == "__main__":
    unittest.main()
