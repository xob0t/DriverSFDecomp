"""Offline fixtures for the CI/relocation join. No compiler or PE required."""
from copy import deepcopy
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from ci_reloc_evidence import join_reloc_evidence


TU = "decomp/src/caller.cpp"
TABLE_TU = "decomp/src/tables.cpp"
OWNER = "?Caller@@YAXXZ"
TABLE = "??_7Engine@@6B@"
NAME = "?Read@Engine@@QAEHXZ"
FIRST = "0x00402000"
SECOND = "0x00403000"


def site(delta, target=None, kind=20):
    row = dict(section=3, section_offset=0x24 + delta, type=kind)
    if target is not None:
        row.update(caller="0x00401000", offset=delta, target=target)
    return row


def unit(*sites, path=TU, owner=OWNER, name=NAME):
    definition = dict(name=owner, section=3, value=0x24, function=owner == OWNER, binding="external")
    return dict(path=path, coff=dict(definitions=[definition], undefined={name: list(sites)}))


def unit_with_static_target(path, owner):
    obj = unit(path=path, owner=owner)
    obj["coff"]["undefined"].clear()
    obj["coff"]["definitions"].append(dict(name=NAME, binding="static", section=5, value=0, function=True))
    return obj


def report(*sites):
    targets = [dict(va=va) for va in sorted({s["target"] for s in sites if "target" in s})]
    record = dict(referrers=[TU], category="unmatched_native", targets=targets,
                  evidence="relocation" if targets else "name_only")
    return dict(units=[unit(*sites)], unresolved={NAME: record}, failures=["existing finding"])


def observation(delta, base=FIRST, *, start=0x401000, addend=0, **fields):
    row = dict(file=TU, function="0x00401000", source=".text", kind="call",
               owner_file=TU, owner=OWNER, owner_va=f"0x{start:08X}", va=f"0x{start + delta:08X}",
               symbol=NAME, relocation=20, section=".text", addend=addend, base=base,
               target=f"0x{(int(base, 16) + addend) & 0xFFFFFFFF:08X}",
               status="verified", target_status="verified")
    row.update(fields)
    return row


class EvidenceTests(unittest.TestCase):
    def test_v4_owner_scope_is_independent_of_external_target_scope(self):
        ci = report(site(4, FIRST))
        definitions = ci["units"][0]["coff"]["definitions"]
        obs = observation(4, owner_section=3, owner_offset=0x24, owner_scope=TU, binding_scope="")
        raw = dict(verifier_version=4, sites=[obs])
        result = join_reloc_evidence(ci, raw)
        self.assertEqual(result["summary"]["unjoined_observations"], {"owner_scope_mismatch": 1})
        self.assertEqual(result["summary"]["ci_targets"]["unobserved"], 1)
        definitions.append(dict(definitions[0], binding="static"))
        definitions.append(dict(definitions[0], name=NAME, binding="static", section=5))
        raw["sites"].extend([dict(obs, binding_scope=TU), dict(obs, binding_scope=None, kind="switch_entry")])
        result = join_reloc_evidence(ci, raw)
        self.assertEqual(result["summary"]["observations"], 1)
        self.assertEqual(result["summary"]["ci_targets"]["agree"], 1)
        self.assertEqual(result["unresolved"][NAME]["sites"][0]["observations"][0]["owner_scope"], TU)
        legacy = join_reloc_evidence(ci, dict(verifier_version=3, sites=[observation(4)]))
        self.assertEqual(legacy["unjoined"][0]["reason"], "ambiguous_owner")

    def test_v4_local_scope_cannot_hide_an_external_candidate_contradiction(self):
        ci = report()
        # A static in the caller cannot explain a local binding in the table's TU.
        ci["units"] = [unit_with_static_target(TU, OWNER), unit(site(12, kind=6), path=TABLE_TU, owner=TABLE)]
        ci["unresolved"][NAME].update(referrers=[TABLE_TU], evidence="unique_name_candidate",
                                      targets=[dict(va=FIRST)])
        slot = observation(12, SECOND, source="vtable", kind="function_pointer", relocation=6,
                           owner_file=TABLE_TU, owner=TABLE, owner_section=3, owner_offset=0x24,
                           owner_scope="", binding_scope="")
        raw = dict(verifier_version=4, sites=[slot])
        self.assertEqual(join_reloc_evidence(ci, raw)["summary"]["contradicted_candidates"], 1)
        slot["binding_scope"] = TABLE_TU
        with self.assertRaisesRegex(ValueError, "binding_scope"):
            join_reloc_evidence(ci, raw)
        # Only an exact COFF site can disprove the claimed local binding.
        for change in (dict(va="0x00401010"), dict(owner_section=5), dict(relocation=20)):
            with self.subTest(change=change):
                other = dict(raw, sites=[dict(slot, **change)])
                self.assertEqual(join_reloc_evidence(ci, other)["summary"]["observations"], 0)

    def test_v3_excludes_only_demonstrably_local_targets_in_the_owner_tu(self):
        ci = report(site(4))
        other = unit_with_static_target(TABLE_TU, TABLE)
        ci["units"].append(other)
        slot = observation(4, SECOND, source="vtable", kind="function_pointer", relocation=6,
                           owner_file=TABLE_TU, owner=TABLE)
        raw = dict(verifier_version=3, sites=[observation(4, evidence="function DB"), slot])
        result = join_reloc_evidence(ci, raw)
        self.assertEqual(result["unjoined"], [])
        self.assertEqual(result["unresolved"][NAME]["bases"], [FIRST])
        self.assertEqual(result["unresolved"][NAME]["target_support"]["state"], "corroborated")

        # Absence of a reference alone cannot establish internal linkage.
        definition = other["coff"]["definitions"].pop()
        self.assertEqual(join_reloc_evidence(ci, raw)["summary"]["unjoined_observations"], {"missing_site": 1})
        other["coff"]["definitions"].append(definition)
        # With both linkages in this TU, keep unmatched observations visible.
        other["coff"]["undefined"][NAME] = [site(8, kind=6)]
        ci["unresolved"][NAME]["referrers"].append(TABLE_TU)
        self.assertEqual(join_reloc_evidence(ci, raw)["summary"]["unjoined_observations"], {"missing_site": 1})
        slot["va"] = "0x00401008"
        self.assertEqual(join_reloc_evidence(ci, raw)["summary"]["joined_sites"], 2)

    def test_version_mismatch_cannot_bypass_owner_checks(self):
        for version, obs in [(3, observation(4, binding_scope=TU)), (4, observation(4))]:
            with self.subTest(version=version), self.assertRaisesRegex(ValueError, "linkage"):
                join_reloc_evidence(report(site(4)), dict(verifier_version=version, sites=[obs]))

    def test_code_requires_exact_referrer_and_function_even_without_ci_target(self):
        ci = report(site(4))
        for fields, reason in [(dict(file=TABLE_TU), "caller_mismatch"),
                               (dict(function=SECOND), "caller_mismatch"),
                               (dict(source="table"), "owner_kind_mismatch")]:
            with self.subTest(fields=fields):
                result = join_reloc_evidence(ci, dict(sites=[observation(4, **fields)]))
                self.assertEqual(result["unjoined"][0]["reason"], reason)
        ci["unresolved"][NAME]["referrers"] = [TABLE_TU]
        with self.assertRaisesRegex(ValueError, "referrer"):
            join_reloc_evidence(ci, dict(sites=[observation(4)]))

    def test_referrer_pairs_include_no_sites_but_exclude_unused_weak_defaults(self):
        ci = report()
        fallback = unit(path=TABLE_TU)
        fallback["coff"]["weak"] = {"_weak": NAME}
        ci["units"].append(fallback)
        result = join_reloc_evidence(ci, dict(sites=[]))
        self.assertEqual(result["unresolved"][NAME]["referrers"], [TU])
        self.assertEqual(result["summary"]["referrer_pairs"], 1)
        self.assertEqual(result["summary"]["sites"], 0)
        ci["unresolved"][NAME]["referrers"].append(TU)
        with self.assertRaisesRegex(ValueError, "referrer"):
            join_reloc_evidence(ci, dict(sites=[]))

    def test_lookup_collisions_and_link_aliases_do_not_transfer_evidence(self):
        other = "?Read@Engine@@UAEHXZ"
        alias = "_Engine_Read"
        ci = report(site(4))
        ci["units"][0]["coff"]["undefined"].update({other: [site(8)], alias: [site(12)]})
        for name in (other, alias):
            ci["unresolved"][name] = deepcopy(ci["unresolved"][NAME])
        chain = [dict(path=TU, kind="alternatename", alias=alias, target=NAME)]
        ci["unresolved"][alias]["aliases"] = chain
        raw = dict(verifier_version=3, aliases={FIRST: [NAME, alias, "_invented"]},
                   sites=[observation(4, evidence="function DB"), observation(8, SECOND, symbol=other)])
        result = join_reloc_evidence(ci, raw)
        self.assertEqual(result["lookup_collisions"], {"Engine_Read": sorted([NAME, other, alias])})
        self.assertEqual(result["summary"]["mixed_lookup_collisions"], 1)
        self.assertEqual(result["shared_bases"], {})
        self.assertEqual(result["unresolved"][other]["bases"], [SECOND])
        detail = result["unresolved"][alias]
        self.assertEqual(detail["link_aliases"], chain)
        self.assertEqual(detail["estimated_owner"], "unknown")
        self.assertEqual(detail["target_support"]["state"], "unobserved")

    def test_shared_base_requires_observed_external_peer_and_never_proves_owner(self):
        ci = report(site(4))
        defs = ci["units"][0]["coff"]["definitions"]
        defs.extend([dict(defs[0], name="_real"), dict(defs[0], name="_local", binding="static")])
        for version, fields in [(3, {}), (4, dict(owner_scope="", owner_section=3, owner_offset=0x24,
                                                 binding_scope=""))]:
            with self.subTest(version=version):
                rows = [observation(4, status="unproven", target_status="unproven", **fields),
                        observation(8, symbol="_real", evidence="cross TU", **fields),
                        observation(12, symbol="_local", **fields)]
                if version == 4:
                    rows[-1]["binding_scope"] = TU
                result = join_reloc_evidence(ci, dict(verifier_version=version, sites=rows))
                self.assertEqual(result["shared_bases"], {FIRST: sorted([NAME, "_real"])})
                self.assertEqual(result["summary"]["observations"], 1)
                self.assertEqual(result["summary"]["unknown_owner_support"], {"address_only": 1})

    def test_candidate_support_requires_consistent_joined_local_evidence(self):
        ci = report(site(4))
        ci["unresolved"][NAME].update(evidence="unique_name_candidate", targets=[dict(va=FIRST)])
        good = observation(4, evidence="function DB", review=["signature differs"])
        for rows, state in [
            ([], "unobserved"),
            ([observation(4, status="unproven", target_status="unproven")], "address_only"),
            ([good], "corroborated"),
            ([dict(good, status="failed", binding_error="conflict")], "conflicting"),
            ([observation(4, status="failed", target_status="failed")], "failed"),
            ([good, observation(12)], "unjoined"),
            ([observation(4, SECOND)], "contradicted"),
        ]:
            with self.subTest(state=state):
                result = join_reloc_evidence(ci, dict(sites=rows))
                self.assertEqual(result["summary"]["candidate_support"], {state: 1})
                self.assertEqual(result["summary"]["unknown_owner_support"], {state: 1})
                self.assertEqual(result["summary"]["ci_target_sites"], 0)

    def test_repeated_table_walks_count_one_site_and_preserve_review_and_binding(self):
        ci = report(site(4, kind=6))
        ci["units"] = [unit(site(4, kind=6), owner=TABLE)]
        obs = observation(4, owner=TABLE, kind="function_pointer", relocation=6, source="table",
                          evidence="function DB", review=["alias"], status="failed", binding_error="conflict",
                          owner_scope="", owner_section=3, owner_offset=0x24, binding_scope="")
        raw = dict(verifier_version=4, sites=[dict(obs, function=SECOND), obs])
        result = join_reloc_evidence(ci, raw)
        self.assertEqual(result["unresolved"][NAME]["target_support"],
                         dict(state="conflicting", locally_verified_sites=1, local_failure_sites=0,
                              binding_error_sites=1, review_sites=1))
        raw["sites"].reverse()
        self.assertEqual(result, join_reloc_evidence(ci, raw))

    def test_swapped_bases_disagree_despite_identical_symbol_target_sets(self):
        ci = report(site(4, FIRST), site(12, SECOND))
        raw = dict(sites=[observation(12, FIRST), observation(4, SECOND)])
        before = deepcopy((ci, raw))
        result = join_reloc_evidence(ci, raw)
        self.assertEqual(before, (ci, raw))
        self.assertEqual(result, json.loads(json.dumps(result)))
        self.assertEqual(result["summary"]["ci_targets"], dict(agree=0, disagree=2, unobserved=0))
        detail = result["unresolved"][NAME]
        self.assertEqual(detail["bases"], [FIRST, SECOND])
        self.assertEqual(detail["target_support"]["state"], "contradicted")
        self.assertEqual([s["comparison"] for s in detail["sites"]], ["disagree", "disagree"])
        self.assertEqual([s["observations"][0]["base"] for s in detail["sites"]], [SECOND, FIRST])

    def test_nonzero_addends_compare_base_even_with_failed_binding(self):
        ci = report(site(4, FIRST, 6), site(12, SECOND, 6))
        raw = dict(sites=[observation(4, addend=8, relocation=6, status="failed"),
                          observation(12, addend=0x1000, relocation=6)])
        self.assertEqual(raw["sites"][1]["target"], SECOND)
        result = join_reloc_evidence(ci, raw)
        sites = result["unresolved"][NAME]["sites"]
        self.assertEqual([s["comparison"] for s in sites], ["agree", "disagree"])
        self.assertEqual(sites[0]["observations"][0]["status"], "failed")
        self.assertEqual(sites[0]["observations"][0]["target_status"], "verified")
        self.assertEqual(sites[0]["observations"][0]["addend"], 8)

    def test_partial_none_and_no_sites_are_distinct(self):
        ci = report(site(4, FIRST), site(12, FIRST))
        ci["units"][0]["coff"]["undefined"].update(_missing=[site(20)], __fltused=[], _resolved=[site(24)])
        for name in ("_missing", "__fltused"):
            ci["unresolved"][name] = dict(evidence="name_only", targets=[], referrers=[TU])
        raw = dict(sites=[observation(4), observation(24, symbol="_resolved")])
        result = join_reloc_evidence(ci, raw)
        summary = result["summary"]
        self.assertEqual(summary["coverage"], dict(full=0, partial=1, none=1, no_sites=1))
        self.assertEqual(summary["ci_targets"], dict(agree=1, disagree=0, unobserved=1))
        self.assertEqual((summary["sites"], summary["joined_sites"], summary["uncovered_sites"]), (3, 1, 2))
        self.assertEqual(result["unresolved"][NAME]["coverage"], "partial")
        self.assertEqual(result["unresolved"][NAME]["target_support"]["state"], "partial")
        self.assertEqual(result["unresolved"][NAME]["sites"][1]["observations"], [])
        self.assertNotIn("_resolved", result["unresolved"])
        self.assertEqual(result["unjoined"], [])

    def test_cross_tu_slot_keeps_both_table_addresses_at_one_coff_site(self):
        name = "__purecall"
        # The caller also has an identical COMDAT. Only the owner TU counts.
        units = [unit(site(4, kind=6), path=p, owner=TABLE, name=name) for p in (TU, TABLE_TU)]
        ci = dict(units=units, unresolved={name: dict(evidence="name_only", targets=[], referrers=[TU, TABLE_TU])})
        slots = [observation(4, base, start=start, source="vtable", kind="function_pointer", owner=TABLE,
                             owner_file=TABLE_TU, symbol=name, relocation=6, status="unproven")
                 for start, base in [(0xE00000, SECOND), (0xD00000, FIRST)]]
        result = join_reloc_evidence(ci, dict(sites=slots))
        summary = result["summary"]
        self.assertEqual((summary["joined_sites"], summary["observations"], summary["multiple_observation_sites"]),
                         (1, 2, 1))
        self.assertEqual(summary["ci_target_sites"], 0)
        detail = result["unresolved"][name]
        self.assertEqual(detail["coverage"], "partial")
        self.assertEqual(detail["target_support"]["state"], "conflicting")
        caller, table = detail["sites"]
        self.assertEqual(caller["observations"], [])
        self.assertEqual(table["owner_file"], TABLE_TU)
        self.assertEqual([(o["owner_va"], o["base"]) for o in table["observations"]],
                         [("0x00D00000", FIRST), ("0x00E00000", SECOND)])
        self.assertNotIn("target", table)
        self.assertEqual(result, join_reloc_evidence(ci, dict(sites=slots[::-1])))

    def test_name_candidate_contradicted_even_with_partial_and_mixed_evidence(self):
        ci = report(site(4), site(12), site(20))
        target = dict(va=FIRST, landed_symbol="?Read@Engine@@UAEHXZ", landed_file=TABLE_TU)
        ci["unresolved"][NAME].update(category="matched_va_mismatch", evidence="unique_name_candidate",
                                      targets=[target])
        before = deepcopy(ci)
        raw = dict(sites=[observation(4, addend=8), observation(12, SECOND, addend=-0x1000)])
        result = join_reloc_evidence(ci, raw)
        self.assertEqual(ci, before)
        detail = result["unresolved"][NAME]
        self.assertEqual(detail["coverage"], "partial")
        self.assertEqual(detail["candidate"], dict(va=FIRST, landed=True, contradicted=True,
                                                   contradicting_bases=[SECOND]))
        self.assertEqual(result["summary"]["contradicted_landed_candidates"], 1)
        self.assertEqual(result["summary"]["ci_target_sites"], 0)
        del target["landed_symbol"], target["landed_file"]
        ci["unresolved"][NAME]["category"] = "unmatched_native"
        summary = join_reloc_evidence(ci, raw)["summary"]
        self.assertEqual((summary["name_candidates"], summary["contradicted_candidates"]), (1, 1))
        self.assertEqual((summary["landed_candidates"], summary["contradicted_landed_candidates"]), (0, 0))

    def test_unobserved_or_consistent_candidate_remains_name_only(self):
        ci = report(site(4, kind=6))
        ci["unresolved"][NAME].update(evidence="unique_name_candidate", targets=[dict(va=FIRST)])
        for observations, coverage in [([], "none"), ([observation(4, addend=4, relocation=6)], "full")]:
            with self.subTest(coverage=coverage):
                result = join_reloc_evidence(ci, dict(sites=observations))
                detail = result["unresolved"][NAME]
                self.assertEqual(detail["coverage"], coverage)
                self.assertFalse(detail["candidate"]["contradicted"])
                self.assertNotIn("target", detail["sites"][0])
                self.assertEqual(result["summary"]["ci_target_sites"], 0)
                self.assertEqual(ci["unresolved"][NAME]["evidence"], "unique_name_candidate")

    def test_decorated_target_must_match_even_when_both_names_are_unresolved(self):
        ci = report(site(4, FIRST))
        other = "?Read@Engine@@UAEHXZ"
        ci["units"][0]["coff"]["undefined"][other] = [site(12, FIRST)]
        ci["unresolved"][other] = deepcopy(ci["unresolved"][NAME])
        result = join_reloc_evidence(ci, dict(sites=[observation(4, symbol=other)]))
        self.assertEqual(result["summary"]["ci_targets"]["unobserved"], 2)
        self.assertEqual(result["unjoined"][0]["reason"], "missing_site")

    def test_ambiguous_owner_or_duplicate_key_never_picks_a_winner(self):
        ci = report(site(4, FIRST))
        definitions = ci["units"][0]["coff"]["definitions"]
        definitions.append(dict(definitions[0], section=9))
        raw = dict(sites=[observation(4)])
        result = join_reloc_evidence(ci, raw)
        self.assertEqual(result["summary"]["unjoined_observations"], {"ambiguous_owner": 1})
        self.assertEqual(result["summary"]["ci_targets"]["unobserved"], 1)
        self.assertEqual(result["unjoined"][0]["owner"], OWNER)
        located = observation(4, owner_section=3, owner_offset=0x24)
        joined = join_reloc_evidence(ci, dict(sites=[located, dict(located, binding_scope=TU)]))
        self.assertEqual(joined["summary"]["observations"], 1)
        self.assertEqual(joined["summary"]["ci_targets"]["agree"], 1)
        located["owner_offset"] += 1
        self.assertEqual(join_reloc_evidence(ci, dict(sites=[located]))["unjoined"][0]["reason"],
                         "owner_location_mismatch")
        result = join_reloc_evidence(report(site(4, FIRST), site(4, FIRST)), raw)
        self.assertEqual(result["unjoined"][0]["reason"], "ambiguous_site")
        self.assertEqual(result["summary"]["joined_sites"], 0)

    def test_no_fallback_to_similar_site_or_decoration(self):
        for fields, reason in [
            (dict(owner_file=TABLE_TU), "missing_owner"),
            (dict(owner="?Caller@@YGXXZ"), "missing_owner"),
            (dict(relocation=6), "missing_site"),
            (dict(va="0x00401008"), "missing_site"),
            (dict(va="0x00400FFC"), "negative_offset"),
            (dict(start=0x402000), "caller_mismatch"),
        ]:
            with self.subTest(fields=fields):
                result = join_reloc_evidence(report(site(4, FIRST)), dict(sites=[observation(4, **fields)]))
                self.assertEqual(result["summary"]["joined_sites"], 0)
                self.assertEqual(result["unjoined"][0]["reason"], reason)
        ci = report(site(4, FIRST))
        ci["units"][0]["coff"]["definitions"][0]["section"] = 9
        self.assertEqual(join_reloc_evidence(ci, dict(sites=[observation(4)]))["summary"]["joined_sites"], 0)


if __name__ == "__main__":
    unittest.main()
