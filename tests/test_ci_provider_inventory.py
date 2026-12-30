"""Saved provider inventories must agree with the report's own COFF observations."""
import json
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ci_compile_link_diag as ci


def report(*, cycle=False):
    def unit(path, coff):
        run = dict(log=path, exit=0, ms=1)
        return dict(path=path, object=path.replace(".cpp", ".obj"), w3=run.copy(), compile=run, coff=coff)

    def definition():
        section = dict(index=1, size=32, flags=0x1000, relocations=0, selection="EXACT_MATCH",
                       key="_f", content_id="a" * 64)
        symbol = dict(section=1, value=0, name="_f", binding="external", function=True)
        return dict(sections=[section], definitions=[symbol], undefined={})

    site = dict(section=1, section_offset=4, type=20)
    caller = dict(sections=[dict(index=1, size=16, flags=0, relocations=1)], definitions=[],
                  undefined={"_weak": [site], "_fallback": [], "_f": []},
                  weak={"_weak": "_fallback"}, alternatename={"_fallback": "_f", "_f": "_unused"})
    link = dict(log="", exit=0, ms=1)
    if cycle:
        del caller["undefined"]["_f"]
        caller["alternatename"]["_fallback"] = "_weak"
        link.update(exit=1, log="c.obj : error LNK2001: unresolved external symbol _weak\n"
                                "probe.dll : fatal error LNK1120: 1 unresolved externals")

    class Knowledge(ci.Knowledge):
        def __init__(self, root):
            self.landed = {("a.cpp", "_f"): "0x00401000"}
            self.matched, self.by_name = {}, {}

    units = [unit("a.cpp", definition()), unit("b.cpp", definition()), unit("c.cpp", caller)]
    with patch.object(ci, "Knowledge", Knowledge):
        data = dict(units=units, compiler={}, link=link)
        result = ci.analyze(Path("."), data)
    return ci.saved_report(json.dumps(result))


class ProviderInventoryTests(unittest.TestCase):
    def test_saved_direct_and_aliased_references(self):
        old = report()
        self.assertEqual(old["failures"], [])
        # A direct definition wins. The unused weak fallback isn't another reference.
        self.assertEqual(set(old["resolved"]), {"_f", "_weak"})
        self.assertNotIn("aliases", old["resolved"]["_f"])
        self.assertEqual(len(old["resolved"]["_weak"]["aliases"]), 2)
        ci.validate_baseline(old)
        del old["summary"]["matched_coverage"]  # Anchored reports still include both inventories.
        ci.validate_baseline(old)

    def test_missing_or_substituted_inventories(self):
        for key, name in (("resolved", "_weak"), ("coalescible", "_f")):
            for change in ("missing", "dropped", "replaced", "count"):
                with self.subTest(key=key, change=change):
                    old = report()
                    if change == "missing":
                        del old[key]
                    elif change == "dropped":
                        del old[key][name]
                        old["summary"][key] -= 1
                    elif change == "replaced":
                        old[key]["_other"] = old[key].pop(name)
                    else:
                        old["summary"][key] = 0
                    with self.assertRaisesRegex(ValueError, key):
                        ci.validate_baseline(old)

    def test_unresolved_cycle_and_unreferenced_coalescible_definitions(self):
        old = report(cycle=True)
        self.assertEqual(old["failures"], [])
        self.assertEqual(old["resolved"], {})
        ci.validate_baseline(old)
        old["unresolved"]["_weak"]["aliases"].pop()
        with self.assertRaisesRegex(ValueError, "aliases"):
            ci.validate_baseline(old)
        old = report(cycle=True)
        old["coalescible"]["_f"].pop()
        with self.assertRaisesRegex(ValueError, "providers"):
            ci.validate_baseline(old)

    def test_empty_inventory_is_still_part_of_a_full_report(self):
        old = report(cycle=True)
        del old["resolved"], old["summary"]["resolved"]
        with self.assertRaisesRegex(ValueError, "resolved"):
            ci.validate_baseline(old)

    def test_physical_inventory_totals_must_be_complete_and_exact(self):
        old = report()
        summary = old["summary"]
        for key, count in dict(headers_failed=0, objects=3, sections=3, comdats=2,
                               definitions=2, external_names=1).items():
            self.assertEqual(summary[key], count)
            for value in (None, count + 1, float(count), bool(count)):
                if value is None:
                    del summary[key]
                else:
                    summary[key] = value
                with self.subTest(key=key, value=value), self.assertRaisesRegex(ValueError, key):
                    ci.validate_baseline(old)
                summary[key] = count
        for key in ("sections", "comdats", "definitions", "external_names"):
            del summary[key]
        with self.assertRaisesRegex(ValueError, "sections"):
            ci.validate_baseline(old)

    def test_provider_order_is_independent_of_selection(self):
        old = report()
        old["coalescible"]["_f"].reverse()
        old["resolved"]["_weak"]["providers"].reverse()
        ci.validate_baseline(old)

    def test_provider_multiplicity_and_metadata(self):
        for key in ("resolved", "coalescible"):
            for change in (None, {"path": "c.cpp"}, {"section": True}, {"size": 31}, {"binding": "common"},
                           {"selection": "ANY"}, {"content_id": "b" * 64}, {"landed_va": "bad"}):
                with self.subTest(key=key, change=change):
                    old = report()
                    rows = old[key]["_weak"]["providers"] if key == "resolved" else old[key]["_f"]
                    if change is None:
                        rows.pop()
                    else:
                        rows[0].update(change)
                    with self.assertRaisesRegex(ValueError, "providers"):
                        ci.validate_baseline(old)

    def test_alias_chain_and_referrers(self):
        for change in ("dropped", "reordered", "forged", "direct", "referrer"):
            with self.subTest(change=change):
                old = report()
                record = old["resolved"]["_weak"]
                if change == "dropped":
                    del record["aliases"]
                elif change == "reordered":
                    record["aliases"].reverse()
                elif change == "forged":
                    record["aliases"][0]["target"] = "_f"
                elif change == "direct":
                    old["resolved"]["_f"]["aliases"] = record["aliases"]
                else:
                    record["referrers"] = ["a.cpp"]
                with self.assertRaisesRegex(ValueError, "aliases|referrers"):
                    ci.validate_baseline(old)


    def test_paired_ownership_refinement_preserves_baseline_coff_invariants(self):
        old = report(cycle=True)
        record = old["unresolved"]["_weak"]
        self.assertEqual((record["evidence"], record["targets"]), ("name_only", []))
        # Paired relocation refinement may upgrade estimated_owner/ownership_reason
        # without altering COFF-derived evidence, targets, or coverage.
        record["estimated_owner"] = "internal"
        record["ownership_reason"] = "registered_engine_or_data"
        old["summary"].update(ci.unresolved_diagnostics(old["unresolved"]))
        ci.validate_baseline(old)
        # Negative: claiming COFF recovered a target or evidence="relocation" must still fail.
        for mutation in (dict(evidence="relocation", targets=[dict(va="0x00401000")]),
                         dict(targets=[dict(va="0x00401000")])):
            with self.subTest(mutation=mutation):
                broken = json.loads(json.dumps(old))
                broken["unresolved"]["_weak"].update(mutation)
                with self.assertRaisesRegex(ValueError, "targets"):
                    ci.validate_baseline(broken)

if __name__ == "__main__":
    unittest.main()
