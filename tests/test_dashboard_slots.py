"""Offline checks for competing serialized relocation slots during dashboard capture."""

from dataclasses import replace
import unittest

if __package__:
    from . import test_compare_reloc_audits as reports, test_verify_relocs as fixtures
else:
    import test_compare_reloc_audits as reports, test_verify_relocs as fixtures

import generate_dashboard as dashboard


TARGETS = "competing provider relocation targets or addends differ"
LAYOUTS = "competing provider relocation layouts differ"


def compact(*refs, historical=False, version=4):
    raw = reports.audit(*refs, version=version)
    return dashboard.compact_reloc(raw, reports.INPUTS, reports.RECORDS, historical=historical)


class DashboardSlots(unittest.TestCase):
    def test_each_vtable_reference_needs_review_and_cleared_evidence(self):
        # Both external names resolve to the same PE word. Rebuild all derived
        # totals after each edit so only the provider comparison can catch it.
        left = reports.table()
        right = reports.table(provider=reports.OTHER, symbol="?hook@@YAXXZ")
        first = reports.reference(0, left, right)
        second = reports.reference(0, right, left, caller=reports.SECOND)
        first.review = [TARGETS]
        first.evidence = ""
        self.assertEqual(compact(first, second, historical=True)["code_fields"]["verified"], 1)
        for evidence, review in (("DB", []), ("DB", [TARGETS]), ("", []), ("", [LAYOUTS])):
            with self.subTest(evidence=evidence, review=review):
                second.evidence, second.review = evidence, review
                with self.assertRaisesRegex(ValueError, TARGETS):
                    compact(first, second)
        second.evidence, second.review = "", [TARGETS]
        self.assertEqual(compact(first, second)["code_fields"]["unproven"], 2)

    def test_competing_slot_identity_and_layout(self):
        for field, value, reason in (("binding_scope", reports.OTHER, TARGETS),
                                     ("symbol", "_other", TARGETS),
                                     ("kind", "call", TARGETS),
                                     ("relocation", reports.vr.DIR32NB, LAYOUTS)):
            with self.subTest(field=field):
                left = reports.table(source="table")
                right = reports.table(source="table", provider=reports.OTHER)
                ref = reports.reference(0, left, right)
                self.assertEqual(compact(ref)["code_fields"]["verified"], 1)
                setattr(right.slots[0], field, value)
                with self.assertRaisesRegex(ValueError, reason):
                    compact(ref)
                ref.evidence, ref.review = "", [reason]
                compact(ref)

    def test_competing_names_must_agree_at_each_offset(self):
        left = reports.table(symbol="_one")
        right = reports.table(provider=reports.OTHER, symbol="_two")
        for provider, symbol in ((left, "_two"), (right, "_one")):
            slot, = provider.slots
            provider.slots.append(replace(slot, va=slot.va + 4, symbol=symbol))
            provider.provider["size"] = 8
            provider.payload = {k: v * 2 for k, v in provider.payload.items()}
        ref = reports.reference(0, left, right)

        def capture_reordered():
            raw = reports.audit(ref)
            raw["sites"][-2:] = reversed(raw["sites"][-2:])
            dashboard.compact_reloc(raw, reports.INPUTS, reports.RECORDS)

        # A different observation order must not hide the swap or create one.
        with self.assertRaisesRegex(ValueError, TARGETS):
            capture_reordered()
        right.slots[0].symbol, right.slots[1].symbol = "_one", "_two"
        capture_reordered()

    def test_shared_physical_field_has_one_scope_and_kind_even_in_history(self):
        first = reports.reference(0, reports.table("_one", source="table"))
        for field, value in (("binding_scope", reports.TU), ("kind", "call")):
            other = reports.table("_alias", source="table")
            second = reports.reference(4, other)
            compact(first, second)
            setattr(other.slots[0], field, value)
            for historical in (False, True):
                with self.subTest(field=field, historical=historical), self.assertRaisesRegex(ValueError, "COFF field"):
                    compact(first, second, historical=historical)

    def test_unbound_slots_preserve_addends_and_known_local_scopes(self):
        f = fixtures
        ref = f.unit(bytes(4), [(0, 1, f.DIR)], [("_hooks", 0, 0, 0, 2)])
        for storage, addend, different in [(2, 0, False), (2, 1, True), (3, 0, True), (6, 0, True)]:
            with self.subTest(storage=storage, addend=addend):
                name, section, target = ("$LN1", ".text", f.CODE + 8) if storage == 6 else (
                    "??_C@_03@zeros", ".rdata", f.RDATA + 16)
                providers = []
                for i, value in enumerate((0, addend)):
                    sections = [(".rdata", f.dword(value), [(0, 1, f.DIR)]), (section, bytes(4), [])]
                    symbols = [("_hooks", 0, 1, 0, 2), (name, 0, 2, 0, storage)]
                    providers.append(f.vr.Unit(f"def{i}.cpp", f.obj(sections, symbols), {}))
                pe = f.image(f.dword(f.RDATA), f.dword(target))
                result = f.audit(pe, ref, *providers, index=f.anchor("hooks"))
                self.assertEqual(TARGETS in result.sites[0].review, different)
                f.capture(result, ref, *providers)
                if different:
                    sites = result.as_dict()["sites"]
                    sites[0]["review"].remove(TARGETS)
                    with self.assertRaisesRegex(ValueError, TARGETS):
                        dashboard.validate_providers(sites, {u.path for u in (ref, *providers)})

    def test_unserialized_local_label_offsets_do_not_invalidate_a_review(self):
        f = fixtures
        ref = f.unit(bytes(4), [(0, 1, f.DIR)], [("_hooks", 0, 0, 0, 2)])
        sections = [(".rdata", bytes(4), [(0, 2, f.DIR)]), (".rdata", bytes(4), [(0, 3, f.DIR)]),
                    (".text", bytes(8), [])]
        for offset in (0, 4):
            symbols = [("_hooks", 0, 1, 0, 2), ("_hooks", 0, 2, 0, 2),
                       ("$LN1", 0, 3, 0, 6), ("$LN1", offset, 3, 0, 6)]
            provider = f.vr.Unit("def.cpp", f.obj(sections, symbols), {})
            result = f.audit(f.image(f.dword(f.RDATA), f.dword(f.CODE + 8)), ref, provider, index=f.anchor("hooks"))
            self.assertEqual(TARGETS in result.sites[0].review, bool(offset))
            f.capture(result, ref, provider)

    def test_v3_still_requires_explicit_history(self):
        ref = reports.reference(0, reports.table())
        with self.assertRaisesRegex(ValueError, "verifier_version"):
            compact(ref, version=3)
        compact(ref, version=3, historical=True)


if __name__ == "__main__":
    unittest.main()
