"""Offline fixtures for the whole-build reconciliation, including resolved references."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import reconcile_link as rl


def fixture():
    owner, target = "_caller", "_callee"
    site = dict(section=1, section_offset=4, type=20, caller="0x00401000", offset=4, target="0x00402000")
    units = []
    for name, symbol in (("a", owner), ("b", target)):
        definition = dict(name=symbol, binding="external", section=1, function=True, value=0)
        section = dict(index=1, name=".text", size=16, flags=0, relocations=2)
        coff = dict(definitions=[definition], sections=[section], undefined={})
        units.append(dict(path=name + ".cpp", object=name + ".obj", coff=coff,
                          compile=dict(exit=0, warnings={}), w3=dict(exit=0, warnings={})))
    units[0]["coff"]["undefined"] = {target: [site], "_missing": []}
    unresolved = dict(_missing=dict(referrers=["a.cpp"], estimated_owner="unknown", ownership_reason="name_only"))
    provider = dict(path="b.cpp", binding="external", section=1, size=16)
    resolved = {target: dict(referrers=["a.cpp"], providers=[provider])}
    log = "a.obj : error LNK2001: unresolved external symbol _missing"
    report = dict(units=units, resolved=resolved, unresolved=unresolved, failures=[], link_flags=[],
                  link=dict(log=log, codes={"LNK2001": 1}, exit=96),
                  summary=dict(resolved=1, unresolved=1, warnings=0,
                               estimated_ownership=dict(unknown=dict(names=1, pairs=1, sites=0))),
                  relocation_evidence=dict(summary=dict(sites=0, joined_sites=0, observations=0,
                                                        ci_target_sites=0, referrer_pairs=1)))
    obs = dict(owner_file="a.cpp", file="a.cpp", owner=owner, owner_section=1, owner_offset=0,
               owner_va="0x00401000", function="0x00401000", va="0x00401004", source=".text",
               symbol=target, kind="call", owner_scope="", binding_scope="", relocation=20,
               base=site["target"], status="failed", target_status="verified", binding_error="mixed")
    return report, dict(verifier_version=4, sites=[obs])


class LinkReconciliationTests(unittest.TestCase):
    def test_link_failure_and_resolved_binding_failure_are_independent(self):
        ci, raw = fixture()
        original = deepcopy((ci, raw))
        report = rl.reconcile(ci, raw)
        self.assertEqual((ci, raw), original)
        self.assertFalse(report["link"]["succeeded"])
        self.assertFalse(report["gate_findings"])
        self.assertEqual(report["totals"]["resolved"]["binding_failed"], 1)
        self.assertEqual(report["totals"]["unresolved"]["pairs"], 1)
        self.assertEqual(report["totals"]["unresolved"]["sites"], 0)

    def test_same_definition_in_another_object_does_not_identify_a_use(self):
        ci, raw = fixture()
        obs = dict(raw["sites"][0], owner_file="b.cpp", file="b.cpp", owner="_callee")
        raw["sites"].append(obs)
        result = rl.reconcile(ci, raw)
        self.assertEqual(result["observation_indices"], {"defined_here": [1], "resolved": [0]})
        obs["owner_section"] = 2
        with self.assertRaisesRegex(ValueError, "owner_location"):
            rl.reconcile(ci, raw)

    def test_alias_chain_preserves_the_referenced_name(self):
        ci, raw = fixture()
        u = ci["units"][0]["coff"]
        u["weak"] = {"_alias": "_callee"}
        u["undefined"]["_alias"] = u["undefined"]["_callee"]
        u["undefined"]["_callee"] = []
        info = ci["resolved"]["_alias"] = ci["resolved"].pop("_callee")
        info["aliases"] = [dict(path="a.cpp", kind="weak", alias="_alias", target="_callee")]
        raw["sites"][0]["symbol"] = "_alias"
        result = rl.reconcile(ci, raw)
        self.assertEqual(result["by_resolution"]["fallback_single"]["sites"], 1)
        self.assertEqual(result["files"]["a.cpp"]["weak_defaults"], ["_callee"])
        info["aliases"][0]["target"] = "_caller"
        with self.assertRaisesRegex(ValueError, "alias"):
            rl.reconcile(ci, raw)

    def test_observations_cannot_move_between_scopes_at_one_coff_location(self):
        for mutation in (dict(symbol="_caller"), dict(binding_scope=None, kind="constant"),
                         dict(binding_scope="a.cpp"), dict(owner_offset=1), dict(relocation=6)):
            ci, raw = fixture()
            raw["sites"][0].update(mutation)
            with self.subTest(mutation=mutation), self.assertRaises(ValueError):
                rl.reconcile(ci, raw)

    def test_missing_or_competing_resolved_bases_fail_even_if_one_agrees(self):
        for extra in (False, True):
            ci, raw = fixture()
            if extra:
                raw["sites"].append(dict(raw["sites"][0], base="0x00402004"))
            else:
                raw["sites"].clear()
            with self.assertRaisesRegex(ValueError, "target"):
                rl.reconcile(ci, raw)

    def test_swapped_providers_or_referrers_and_boolean_totals_fail(self):
        for change in (lambda c: c["resolved"]["_callee"]["providers"][0].update(path="a.cpp"),
                       lambda c: c["resolved"]["_callee"].update(referrers=["b.cpp"]),
                       lambda c: c["summary"].update(resolved=True),
                       lambda c: c["relocation_evidence"]["summary"].update(observations=1)):
            ci, raw = fixture()
            change(ci)
            with self.assertRaises(ValueError):
                rl.reconcile(ci, raw)

    def test_repeated_pair_and_missing_object_are_distinct(self):
        ci, raw = fixture()
        ci["link"]["log"] += "\na.obj : error LNK2019: unresolved external symbol _missing referenced in function _caller"
        result = rl.reconcile(ci, raw)
        self.assertEqual(result["link"]["pairs"], 1)
        self.assertEqual(result["link"]["repeated_pairs"][0]["codes"], ["LNK2001", "LNK2019"])
        ci["link"]["log"] = ci["link"]["log"].replace("a.obj", "b.obj")
        with self.assertRaisesRegex(ValueError, "pairs"):
            rl.reconcile(ci, raw)

    def test_unsupported_site_survives_without_a_recovered_target(self):
        ci, raw = fixture()
        ci["units"][0]["coff"]["sections"].append(dict(index=2, name=".debug$F", size=16, relocations=1))
        ci["units"][0]["coff"]["undefined"]["_callee"].append(dict(section=2, section_offset=9, type=7))
        result = rl.reconcile(ci, raw)
        self.assertEqual(result["unobserved"]["resolved"], [dict(section=".debug$F", type=7, sites=1)])
        self.assertEqual(result["totals"]["resolved"]["unobserved_types"], {"7": 1})
        self.assertEqual(result["totals"]["resolved"]["targets"], 1)

    def test_distinct_relocations_cannot_share_bytes_or_extend_past_a_section(self):
        for off, kind in ((3, 20), (7, 6), (13, 7), (13, 11), (15, 10)):
            ci, _ = fixture()
            unit = ci["units"][0]
            unit["coff"]["undefined"]["_missing"].append(dict(section=1, section_offset=off, type=kind))
            with self.subTest(off=off, kind=kind), self.assertRaisesRegex(ValueError, "COFF site"):
                rl.ci.validate_baseline_coff(unit, {}, {})
        unit["coff"]["undefined"]["_missing"][0].update(section_offset=8, type=7)
        rl.ci.validate_baseline_coff(unit, {}, {})


if __name__ == "__main__":
    unittest.main()
