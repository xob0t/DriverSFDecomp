"""Offline COFF fixtures for local targets of competing table slots."""

from copy import deepcopy
import json
import unittest

if __package__:
    from . import test_verify_relocs as f
else:
    import test_verify_relocs as f

import generate_dashboard as dashboard
import compare_reloc_audits as compare


TARGETS = "competing provider relocation targets or addends differ"
INPUTS = dict(pe_sha256="test", input_digest=None, tu_sha256={"test.cpp": None, "def.cpp": None})
RECORDS = {f.CODE: dict(file="test.cpp", symbol="_caller", orig_size=8, exact=True,
                        compiled_size=8, byte_diffs=0, fuzzy_pct=100)}
LABEL = ("$LN1", 0, 3, 0, 6)


def fixture(second=LABEL, *, first=LABEL, alias=False, single=False, data=".text"):
    """Two _hooks definitions in one object can refer to separate records named $LN1."""
    refs = [("_hooks", 0, 0, 0, 2)]
    if alias:
        refs.append(("_alias", 0, 0, 0, 2))
    caller = f.unit(bytes(8), [(4 * i, i + 1, f.DIR) for i in range(len(refs))], refs)
    target = f.CODE + 8 if data == ".text" else f.RDATA + 16
    sections = [(".rdata", bytes(4), [(0, 2, f.DIR)]), (".rdata", bytes(4), [(0, 3, f.DIR)]),
                (data, bytes(8), []), (data, bytes(8), [])]
    symbols = [("_hooks", 0, 1, 0, 2), ("_other" if single else "_hooks", 0, 2, 0, 2), first, second]
    if alias:
        symbols.append(("_alias", 0, 1, 0, 2))
    provider = f.vr.Unit("def.cpp", f.obj(sections, symbols), {})
    pe = f.image(f.dword(f.RDATA) * len(refs), f.dword(target))
    return f.audit(pe, caller, provider, index=f.anchor("hooks"))


def report(result):
    result.finish_tables({f.CODE: "test.cpp"})
    return json.loads(json.dumps(result.as_dict()))


def compact(raw, *, historical=False):
    return dashboard.compact_reloc(raw, INPUTS, RECORDS, historical=historical)


class LocalSlotEvidence(unittest.TestCase):
    def test_replay_requires_matching_local_definitions(self):
        a = report(fixture())
        b = report(fixture(("$LN1", 4, 3, 0, 6)))
        old = deepcopy(a)
        for slot in old["sites"][1:]:
            del slot["local_target"]
        for before, after, count in ((a, b, 1), (old, a, 2), (a, old, 2), (a, a, 0)):
            delta = compare.compare_v4_replays(before, after, INPUTS, RECORDS)
            self.assertEqual(delta["summary"]["joined"], 3 - count)
            self.assertEqual(delta["summary"]["full_join"], not count)
            self.assertEqual(len(delta["unjoinable"]), count)
            for site in delta["unjoinable"]:
                self.assertEqual(site["reason"], "local_target_changed")
                self.assertNotEqual(site["before"][0].get("local_target"),
                                    site["after"][0].get("local_target"))

    def test_promoted_parent_cannot_hide_different_local_symbols(self):
        control = report(fixture())
        self.assertEqual(compact(control)["code_fields"]["verified"], 1)
        self.assertEqual(compact(control)["extra_fields"]["unproven"], 2)
        self.assertEqual(control["sites"][1]["local_target"],
                         dict(scope="def.cpp", section=3, offset=0, type=0, storage=6))
        old_control = deepcopy(control)
        for slot in old_control["sites"][1:]:
            slot.pop("local_target")
        for second in (("$LN1", 4, 3, 0, 6), ("$LN1", 0, 4, 0, 6), ("$LN1", 0, 3, 4, 6)):
            with self.subTest(second=second):
                audit = fixture(second)
                ref = audit.sites[0]
                self.assertIn(TARGETS, ref.review)
                self.assertEqual(compact(report(audit))["code_fields"]["unproven"], 1)
                # Rebuild every derived verdict and counter after the false promotion.
                ref.review.remove(TARGETS)
                ref.evidence = "global DB"
                forged = report(audit)
                for historical in (False, True):
                    with self.assertRaisesRegex(ValueError, TARGETS):
                        compact(forged, historical=historical)
                for slot in forged["sites"][1:]:
                    slot.pop("local_target")
                self.assertEqual(forged, old_control)
                with self.assertRaisesRegex(ValueError, "missing competing local target"):
                    compact(forged)
                compact(forged, historical=True)

    def test_identity_is_not_an_independent_address_anchor(self):
        audit = fixture()
        _, left, right = audit.sites
        self.assertEqual(left.target_status, right.target_status)
        self.assertEqual(left.target_status, "unproven")
        left.evidence = "function-relative offset"
        with self.assertRaisesRegex(ValueError, "unresolved provider label"):
            compact(report(audit))

    def test_distinct_storage_classes_at_one_entry_do_not_prove_equivalence(self):
        audit = fixture(("_fn", 0, 3, 32, 6), first=("_fn", 0, 3, 32, 3))
        raw = report(audit)
        self.assertEqual([s["local_target"]["storage"] for s in raw["sites"][1:]], [3, 6])
        self.assertEqual(compact(raw)["code_fields"]["unproven"], 1)
        audit.sites[0].evidence = "global DB"
        with self.assertRaisesRegex(ValueError, TARGETS):
            compact(report(audit))

    def test_malformed_or_partial_evidence_is_not_a_legacy_report(self):
        raw = report(fixture())
        slot = raw["sites"][1]
        local = slot.pop("local_target")
        for historical in (False, True):
            with self.assertRaisesRegex(ValueError, "missing competing local target"):
                compact(raw, historical=historical)
        for value in (None, {}, dict(local, scope="test.cpp"), dict(local, section=0),
                      dict(local, section=True), dict(local, offset=-1), dict(local, offset=False),
                      dict(local, type=65536), dict(local, storage=2)):
            slot["local_target"] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, "invalid local target"):
                compact(raw, historical=True)

    def test_one_physical_field_keeps_its_identity_under_an_alias(self):
        raw = report(fixture(("$LN1", 4, 3, 0, 6), alias=True))
        self.assertEqual(compact(raw)["physical_field_count"], 4)
        slots = [s for s in raw["sites"] if s["source"] == "table" and s["owner_section"] == 1]
        original, alias = slots
        self.assertEqual(original["local_target"], alias["local_target"])
        alias["local_target"]["offset"] = 4
        with self.assertRaisesRegex(ValueError, "shared COFF field"):
            compact(raw)

    def test_local_pool_must_agree_with_its_own_definition(self):
        raw = report(fixture(("$SG1", 0, 4, 0, 3), first=("$SG1", 0, 3, 0, 3), data=".rdata"))
        self.assertEqual(compact(raw)["code_fields"]["unproven"], 1)
        raw["sites"][2]["local_target"]["section"] = 3
        with self.assertRaisesRegex(ValueError, "local target disagrees"):
            compact(raw)

    def test_same_address_does_not_establish_an_alias_between_local_names(self):
        audit = fixture(("$LN2", 0, 3, 0, 6))
        raw = report(audit)
        self.assertFalse(any("local_target" in s for s in raw["sites"]))
        self.assertEqual(compact(raw)["code_fields"]["unproven"], 1)
        audit.sites[0].review.remove(TARGETS)
        audit.sites[0].evidence = "global DB"
        with self.assertRaisesRegex(ValueError, TARGETS):
            compact(report(audit))

    def test_unaffected_v4_sites_keep_their_shape(self):
        external = ("_fn", 0, 0, 32, 2)
        for raw in (report(fixture(single=True)), report(fixture(external, first=external))):
            self.assertEqual(raw["verifier_version"], 4)
            self.assertFalse(any("local_target" in s for s in raw["sites"]))
            compact(raw)
        detail = report(fixture())["sites"][1]["local_target"]
        for index in (0, 1):
            raw = report(fixture(external, first=external))
            raw["sites"][index]["local_target"] = detail
            with self.assertRaisesRegex(ValueError, "local target"):
                compact(raw)


if __name__ == "__main__":
    unittest.main()
