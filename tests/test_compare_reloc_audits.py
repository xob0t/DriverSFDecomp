"""Synthetic verifier JSON only. No objects, executable or compilation."""
from contextlib import redirect_stderr, redirect_stdout
from copy import deepcopy
import hashlib
import io
import json
from pathlib import Path
import sys
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import compare_reloc_audits as compare
import verify_relocs as vr


FIRST, SECOND, TABLE, DEST = 0x401000, 0x401100, 0x402000, 0x403000
TU, OTHER = "a.cpp", "b.cpp"
RECORDS = {
    FIRST: dict(file=TU, symbol="_first", orig_size=32, exact=True,
                compiled_size=32, byte_diffs=0, fuzzy_pct=100),
    SECOND: dict(file=OTHER, symbol="_second", orig_size=32, exact=True,
                 compiled_size=32, byte_diffs=0, fuzzy_pct=100),
}
INPUTS = dict(pe_sha256="A" * 64, input_digest="b" * 64, tu_sha256={TU: None, OTHER: None})


def code(offset=0, symbol="_dest", target=DEST, *, caller=FIRST, addend=0, scope="", **fields):
    record = RECORDS[caller]
    return vr.Site(record["file"], caller, caller + offset, symbol, vr.DIR32, addend, target, ".text",
                   owner=record["symbol"], owner_file=record["file"], owner_va=caller,
                   owner_section=1, binding_scope=scope, kind="function_pointer", **fields)


def table(owner="_vt", *, source="vtable", provider=TU, section=2, caller=FIRST, base=TABLE,
          symbol="_hook", target=DEST, **fields):
    slot = vr.Site(RECORDS[caller]["file"], caller, base, symbol, vr.DIR32, 0, target, ".text",
                   source=source, owner=owner, owner_file=provider, owner_va=base, owner_section=section,
                   binding_scope="", kind="function_pointer", **fields)
    payload = dict(obj="00000000", pe=target.to_bytes(4, "little").hex())
    definition = dict(file=provider, symbol=owner, section=section, offset=0, scope="", base=vr.hx(base), size=4)
    return vr.TableCheck(payload, definition, [slot])


def reference(offset, *tables, caller=FIRST):
    ref = code(offset, tables[0].provider["symbol"], tables[0].slots[0].owner_va, caller=caller, evidence="DB")
    ref.section = ".rdata"
    ref.kind = "vtable" if tables[0].slots[0].source == "vtable" else "global"
    ref.tables = list(tables)
    ref.payload = tables[0].payload if len(tables) == 1 else {}
    return ref


def audit(*sites, version=4):
    """Serialize fresh in-memory observations using the verifier's public fields."""
    result = vr.Audit(SimpleNamespace(sha256=INPUTS["pe_sha256"]), None, INPUTS["input_digest"])
    result.unit_count = result.functions = 2
    result.tables = {t: t for s in sites for t in s.tables}
    result.sites = [*sites, *(slot for t in result.tables for slot in t.slots)]
    for s in result.sites:
        result.bindings[s.binding_scope, s.symbol].append(s)
    result.check_bindings()
    result.finish_tables({va: r["file"] for va, r in RECORDS.items()})
    raw = result.as_dict()
    if version == 3:
        raw["verifier_version"] = 3
        del raw["binding_conflicts"]
        for s in raw["sites"]:
            for key in ("providers", "owner_section", "owner_offset", "owner_scope", "binding_scope"):
                del s[key]
    return raw


def reconcile(v3, v4):
    return compare.compare_audits(v3, v4, INPUTS, RECORDS)


class ComparisonTests(unittest.TestCase):
    def test_swapped_destinations_survive_equal_symbol_sets_and_overall_failures(self):
        old = audit(code(evidence="DB"), code(4, target=DEST + 4), version=3)
        new = audit(code(target=DEST + 4, target_errors=["wrong"]), code(4), version=4)
        before = deepcopy((old, new))
        result = reconcile(old, new)
        self.assertEqual(before, (old, new))
        self.assertEqual(result["summary"]["changed_targets"], 2)
        self.assertEqual(result["summary"]["changed_pe_targets"], 2)
        self.assertEqual(result["summary"]["changed_overall"], 0)
        self.assertEqual(result["summary"]["changed_local"], 1)
        self.assertEqual(result["v3"]["binding_local"], dict(verified=1, unproven=1, failed=0))
        self.assertEqual(result["v4"]["binding_local"], dict(verified=0, unproven=1, failed=1))
        self.assertEqual(result["transitions"]["status"], {"failed->failed": 2})
        self.assertEqual(result["transitions"]["target_status"]["verified->failed"], 1)
        self.assertIsNone(result["v3"]["physical_binding_failures"])
        self.assertEqual(result["v4"]["physical_binding_failures"], 2)
        self.assertEqual(result, json.loads(json.dumps(result)))

    def test_changed_adjusted_base_is_separate_from_changed_raw_target(self):
        old = audit(code(target=0, addend=4), version=3)
        result = reconcile(old, audit(code(target=0, addend=-4)))
        self.assertEqual(result["summary"]["changed_targets"], 0)
        self.assertEqual(result["summary"]["changed_bases"], 1)
        change, = result["changes"]
        self.assertEqual((change["v3"]["base"], change["v4"]["base"]), ("0xFFFFFFFC", "0x00000004"))
        result = reconcile(old, audit(code(target=4, addend=8)))
        self.assertEqual(result["summary"]["changed_targets"], 1)
        self.assertEqual(result["summary"]["changed_bases"], 0)

    def test_flag_order_is_ignored_but_multiplicity_is_preserved(self):
        for field in ("review", "target_errors"):
            with self.subTest(field=field):
                old = audit(code(**{field: ["z", "a", "z"]}), version=3)
                new = audit(code(**{field: ["z", "z", "a"]}))
                before = deepcopy((old, new))
                self.assertEqual(reconcile(old, new)["changes"], [])
                self.assertEqual((old, new), before)

                # Same set and length, different occurrence counts.
                new = audit(code(**{field: ["a", "z", "a"]}))
                result = reconcile(old, new)
                change, = result["changes"]
                self.assertEqual(change["fields"], [field])
                self.assertEqual(change["v3"][field], ["a", "z", "z"])
                self.assertEqual(change["v4"][field], ["a", "a", "z"])
                reordered = reconcile(audit(code(**{field: ["z", "z", "a"]}), version=3),
                                      audit(code(**{field: ["z", "a", "a"]})))
                self.assertEqual(result, reordered)

    def test_new_removed_and_incompatible_fields_preserve_pe_disagreement(self):
        old = audit(code(), code(4, "_gone"), code(12, "_rel"), version=3)
        different = code(12, "_rel")
        different.relocation = vr.REL32
        new = audit(code(symbol="_new", target=DEST + 4), code(8, "_added"), different)
        result = reconcile(old, new)
        self.assertEqual(result["summary"]["joined"], 0)
        self.assertEqual([s["symbol"] for s in result["removed"]], ["_gone"])
        self.assertEqual([s["symbol"] for s in result["added"]], ["_added"])
        self.assertEqual([r["reason"] for r in result["unjoinable"]], ["symbol_changed", "relocation_changed"])
        self.assertEqual(result["summary"]["changed_pe_targets"], 1)
        self.assertFalse(result["summary"]["full_join"])
        self.assertEqual(result["pe_target_changes"][0]["va"], vr.hx(FIRST))

    def test_first_vtable_caller_can_change_and_distinct_providers_are_retained(self):
        def shared(version, caller):
            a, b = table(caller=caller), table(provider=OTHER, caller=caller)
            return audit(reference(0, a, b), reference(0, a, b, caller=SECOND), version=version)
        old, new = shared(3, FIRST), shared(4, SECOND)
        result = reconcile(old, new)
        self.assertEqual(result["summary"]["joined"], 4)
        self.assertTrue(result["summary"]["full_join"])
        self.assertFalse(result["changes"])
        new["sites"].reverse()
        self.assertEqual(reconcile(old, new), result)

    def test_v3_cannot_select_one_of_two_coff_sections(self):
        old = audit(reference(0, table()), version=3)
        new = audit(reference(0, table(section=3), table(section=2)))
        result = reconcile(old, new)
        self.assertEqual(result["summary"]["joined"], 1)
        self.assertEqual(result["summary"]["unjoinable_v3"], 1)
        self.assertEqual(result["summary"]["unjoinable_v4"], 2)
        entry, = result["unjoinable"]
        self.assertEqual(entry["reason"], "ambiguous_owner")
        self.assertEqual([s["owner_section"] for s in entry["v4"]], [2, 3])
        new["sites"].reverse()
        self.assertEqual(reconcile(old, new), result)

    def test_aliases_preserve_physical_conflicts_and_distinct_local_results(self):
        def aliases(version):
            return audit(reference(0, table("_one", source="table", evidence="DB")),
                         reference(4, table("_two", source="table", evidence="DB")),
                         code(8, "_hook", DEST + 4), version=version)
        old, new = aliases(3), aliases(4)
        result = reconcile(old, new)
        self.assertEqual(result["v4"]["physical_binding_failures"], 2)
        self.assertEqual(result["v4"]["binding_failures"], 3)
        self.assertEqual(result["v4"]["binding_local"]["verified"], 2)
        self.assertEqual(result["summary"]["joined"], 5)
        new["binding_conflicts"][0]["sites"] = 3
        with self.assertRaisesRegex(ValueError, "physical binding"):
            reconcile(old, new)

    def test_singleton_and_local_count_must_identify_the_same_alias_in_either_order(self):
        new = audit(reference(0, table("_one", source="table", evidence="DB")),
                    reference(4, table("_two", source="table", target_errors=["wrong"])),
                    code(8, "_hook", DEST + 4))
        dest = new["binding_conflicts"][0]["destinations"][0]
        verified = dict(verified=1, unproven=0, failed=0)
        failed = dict(verified=0, unproven=0, failed=1)
        for reverse in (False, True):
            raw = dict(new, sites=new["sites"][::-1]) if reverse else new
            for owner, valid, invalid in (("_one", verified, failed), ("_two", failed, verified)):
                with self.subTest(owner=owner, reverse=reverse):
                    dest["singleton"]["owner"] = owner
                    dest["local"] = valid
                    summary, _ = compare.validate(raw, 4, INPUTS, RECORDS)
                    self.assertEqual(summary["physical_binding_failures"], 2)
                    dest["local"] = invalid
                    with self.assertRaisesRegex(ValueError, "binding destination counts"):
                        compare.validate(raw, 4, INPUTS, RECORDS)

    def test_multi_site_counts_use_each_physical_verdict_once(self):
        raw = audit(reference(0, table("_one", source="table", evidence="DB")),
                    reference(4, table("_two", source="table", evidence="DB")),
                    code(8, "_hook"), code(12, "_hook", DEST + 4))
        dest = raw["binding_conflicts"][0]["destinations"][0]
        summary, _ = compare.validate(raw, 4, INPUTS, RECORDS)
        self.assertEqual(summary["physical_binding_failures"], 3)
        self.assertEqual(dest["local"], dict(verified=1, unproven=1, failed=0))
        dest["local"] = dict(verified=2, unproven=0, failed=0)
        with self.assertRaisesRegex(ValueError, "binding destination counts"):
            compare.validate(raw, 4, INPUTS, RECORDS)

    def test_ambiguous_local_verdicts_are_rejected_in_either_order(self):
        # Singleton metadata omits the caller. Larger destinations omit the
        # representative altogether. Neither can resolve these verdicts.
        shared = audit(reference(0, table(source="table", evidence="DB")),
                       reference(0, table(source="table", caller=SECOND), caller=SECOND),
                       code(8, "_hook", DEST + 4))
        multiple = audit(reference(0, table("_one", source="table", evidence="DB")),
                         reference(4, table("_two", source="table")),
                         code(8, "_hook"), code(12, "_hook", DEST + 4))
        for case, raw in (("shared caller field", shared), ("multiple sites", multiple)):
            for reverse in (False, True):
                sites = raw["sites"][::-1] if reverse else raw["sites"]
                with self.subTest(case=case, reverse=reverse), self.assertRaisesRegex(ValueError, "ambiguous"):
                    compare.validate(dict(raw, sites=sites), 4, INPUTS, RECORDS)

    def test_tables_keep_caller_context_when_fields_are_shared(self):
        first = reference(0, table(source="table"))
        second = reference(4, table(source="table", caller=SECOND), caller=SECOND)
        old = audit(first, second, version=3)
        new = audit(reference(0, table(source="table")))
        result = reconcile(old, new)
        self.assertEqual(result["summary"]["joined"], 2)
        self.assertEqual(result["summary"]["removed"], 2)
        self.assertEqual({s["function"] for s in result["removed"]}, {vr.hx(SECOND)})

    def test_one_coff_field_at_two_pe_addresses_retains_both_destinations(self):
        def placements(version):
            return audit(reference(0, table()), reference(4, table(base=TABLE + 4, target=DEST + 4)),
                         version=version)
        old, new = placements(3), placements(4)
        result = reconcile(old, new)
        self.assertEqual(result["v4"]["scoped_conflicts"], 2)
        self.assertEqual(result["v4"]["physical_binding_failures"], 4)
        self.assertEqual(result["v4"]["pe_fields"], 4)
        self.assertEqual(result["summary"]["joined"], 4)
        new["binding_conflicts"][0]["destinations"][0]["sites"] = True
        with self.assertRaisesRegex(ValueError, "binding destination counts"):
            reconcile(old, new)

    def test_equal_decorations_in_different_static_scopes_do_not_merge(self):
        old = audit(code(), code(caller=SECOND, target=DEST + 4), version=3)
        new = audit(code(scope=TU), code(caller=SECOND, target=DEST + 4, scope=OTHER))
        result = reconcile(old, new)
        self.assertEqual(result["v4"]["scoped_conflicts"], 0)
        self.assertEqual(result["summary"]["changed_local"], 0)
        self.assertEqual(result["summary"]["changed_overall"], 2)
        self.assertEqual(result["transitions"]["binding_error"], {"True->False": 2})

    def test_named_and_address_rollups_count_shared_aliases_separately(self):
        def pair(version, errors):
            return audit(reference(0, table("_vt", symbol="_good", evidence="DB")),
                         reference(0, table("_other", section=3, caller=SECOND, symbol="_bad",
                                            target_errors=errors), caller=SECOND), version=version)
        result = reconcile(pair(3, []), pair(4, ["wrong"]))
        self.assertEqual(result["v4"]["named"]["failed"]["funcs"], 1)
        self.assertEqual(result["v4"]["address"]["failed"]["funcs"], 2)
        self.assertEqual(result["v4"]["named_address_differences"],
                         {vr.hx(FIRST): dict(named="verified", address="failed")})
        self.assertEqual(result["summary"]["changed_functions"], 2)

    def test_alias_membership_changes_even_with_stable_count_and_destinations(self):
        old = audit(code(), code(4, "_alias"), version=3)
        old["aliases"][vr.hx(DEST)].reverse()
        self.assertFalse(reconcile(old, audit(code(), code(4, "_alias")))["alias_changes"])
        new = audit(code(), code(4, "_alias", scope=TU))
        result = reconcile(old, new)
        change, = result["alias_changes"]
        self.assertEqual(change["base"], vr.hx(DEST))
        self.assertIn(TU + "::_alias", change["v4"])
        self.assertEqual(result["summary"]["changed_targets"], 0)
        self.assertEqual(result["summary"]["changed_aliases"], 1)

    def test_invalid_scope_totals_evidence_and_aliases_are_rejected(self):
        old = audit(code(), version=3)
        for mutate, message in [
            (lambda r: r.update(verifier_version=4.0), "verifier_version"),
            (lambda r: r.update(input_digest="0" * 64), "input_digest"),
            (lambda r: r["summary"].update(sha256="0" * 64), "wrong PE"),
            (lambda r: r["summary"].update(units=1), "incomplete"),
            (lambda r: r["functions"].pop(vr.hx(SECOND)), "inventory"),
            (lambda r: r["sites"][0].update(base="0xFFFFFFFF"), "inconsistent relocation evidence"),
            (lambda r: r["summary"].update(aliases=2), "alias count"),
            (lambda r: r["summary"].update(sites=0), "incomplete"),
        ]:
            with self.subTest(message=message), self.assertRaisesRegex(ValueError, message):
                new = audit(code())
                mutate(new)
                reconcile(old, new)
        with self.assertRaisesRegex(ValueError, "verifier_version"):
            reconcile(audit(code()), old)
        new = audit(code(), code(4, "_alias"))
        new["aliases"][vr.hx(DEST)][0] = "_invented"
        with self.assertRaisesRegex(ValueError, "alias inventory"):
            reconcile(old, new)

    def test_contradictory_targets_and_detached_provider_slots_are_invalid(self):
        old = audit(reference(0, table()), version=3)
        new = audit(reference(0, table(), table(provider=OTHER, target=DEST + 4)))
        with self.assertRaisesRegex(ValueError, "contradictory physical target"):
            reconcile(old, new)
        new = audit(reference(0, table()))
        new["sites"][0]["providers"][0]["slots"] = []
        with self.assertRaisesRegex(ValueError, "slot inventory"):
            reconcile(old, new)


class CliTests(unittest.TestCase):
    def run_cli(self, raw, *args):
        v3 = json.dumps(audit(code(), version=3)).encode()
        out, err = io.StringIO(), io.StringIO()
        with patch.object(compare, "V3_SHA256", hashlib.sha256(v3).hexdigest()), \
                patch.object(Path, "read_bytes", side_effect=[v3, raw]), \
                patch.object(compare, "checkout_scope", return_value=(INPUTS, RECORDS)), \
                redirect_stdout(out), redirect_stderr(err):
            status = compare.main(["old.json", "new.json", *args])
        return status, out.getvalue(), err.getvalue()

    def test_deterministic_json_pins_original_bytes_and_counts_changes(self):
        raw = json.dumps(audit(code())).encode("utf-16")
        first = self.run_cli(raw, "--json")
        self.assertEqual(first, self.run_cli(raw, "--json"))
        status, out, err = first
        self.assertEqual((status, err), (0, ""))
        self.assertEqual(json.loads(out)["v4"]["report_sha256"], hashlib.sha256(raw).hexdigest())
        status, out, err = self.run_cli(json.dumps(audit(code(target=DEST + 4))).encode())
        self.assertEqual((status, err), (1, ""))
        self.assertIn("1 joined targets", out)

    def test_bad_hash_duplicate_keys_and_output_collisions_fail_closed(self):
        raw = json.dumps(audit(code())).encode()
        with patch.object(Path, "read_bytes", return_value=raw), self.assertRaisesRegex(ValueError, "SHA-256"):
            compare.read_audit(Path("fake_v3.json"), compare.V3_SHA256)
        status, out, err = self.run_cli(raw, "--v4-sha256", "0" * 64)
        self.assertEqual((status, out), (2, ""))
        self.assertIn("unexpected SHA-256", err)
        status, out, err = self.run_cli(b'{"sites": [], "sites": []}', "--json")
        self.assertEqual((status, out), (2, ""))
        self.assertIn("duplicate JSON key", err)
        with patch.object(Path, "open", side_effect=FileExistsError("already exists")) as opened:
            status, out, err = self.run_cli(raw, "--out", "old.json")
            self.assertEqual((status, out), (2, ""))
            self.assertEqual(opened.call_args.args[0], "x")


if __name__ == "__main__":
    unittest.main()
