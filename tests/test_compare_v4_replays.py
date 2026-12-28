"""Offline v4 replay checks using the synthetic verifier fixtures."""
from contextlib import redirect_stderr, redirect_stdout
from copy import deepcopy
import hashlib
import io
import json
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
from test_compare_reloc_audits import (DEST, FIRST, INPUTS, OTHER, RECORDS, SECOND, TABLE, TU,
                                       audit, code, compare, reference, table, vr)


def replay(before, after):
    return compare.compare_v4_replays(before, after, INPUTS, RECORDS)


def definition(offset, **kwargs):
    result = table(**kwargs)
    result.provider["offset"] = result.slots[0].owner_offset = offset
    return result


def literal(*, size=4, **identity):
    """A provider with no slots can change without adding or removing sites."""
    provider = table(source="table")
    ref = reference(0, provider)
    ref.kind, ref.binding_scope = "constant", None
    provider.provider.update(size=size, **identity)
    provider.payload.update(obj="00" * size, pe="00" * size)
    provider.slots.clear()
    return audit(ref)


class ReplayTests(unittest.TestCase):
    def test_reordered_competing_definitions_match_by_section_and_offset(self):
        def shared(caller, evidence):
            providers = [definition(0, caller=caller), definition(8, caller=caller, evidence=evidence),
                         definition(8, section=3, caller=caller)]
            return audit(reference(0, *providers), reference(0, *providers, caller=SECOND))

        before, after = shared(FIRST, "DB"), shared(SECOND, "")
        original = deepcopy((before, after))
        report = replay(before, after)
        self.assertEqual(original, (before, after))
        self.assertEqual(report["summary"]["joined"], 5)
        self.assertTrue(report["summary"]["full_join"])
        self.assertEqual(report["provider_changes"], [])
        change, = report["changes"]
        self.assertEqual(change["fields"], ["target_status", "status", "evidence"])
        self.assertEqual((change["after"]["owner_section"], change["after"]["owner_offset"]), (2, 8))
        self.assertEqual(report["transitions"]["status"]["verified->unproven"], 1)
        for site in after["sites"]:
            site["providers"].reverse()
        after["sites"].reverse()
        self.assertEqual(replay(before, after), report)
        self.assertEqual(replay(after, after)["changes"], [])

    def test_inventory_only_changes_are_independent_of_targets_and_statuses(self):
        for field, value in (("file", OTHER), ("scope", TU), ("offset", 12), ("section", 3), ("size", 8)):
            with self.subTest(field=field):
                report = replay(literal(), literal(**{field: value}))
                summary = report["summary"]
                self.assertTrue(summary["full_join"])
                self.assertEqual(summary["changed_provider_inventories"], 1)
                self.assertEqual(report["changes"], [])
                self.assertFalse(any(summary[k] for k in ("changed_targets", "changed_pe_targets", "changed_bases",
                                                         "changed_local", "changed_overall")))
                change, = report["provider_changes"]
                self.assertEqual(change["site"]["va"], vr.hx(FIRST))
                self.assertEqual(change["after"][0][field], value)
                self.assertNotIn("payload", json.dumps(report))

    def test_owner_move_does_not_hide_a_literal_provider_move(self):
        before, moved, replaced = literal(), literal(), literal(offset=12)
        for raw in (moved, replaced):
            raw["sites"][0]["owner_offset"] = 8
        control = replay(before, moved)
        report = replay(before, replaced)
        self.assertNotEqual(report, control)
        self.assertEqual(report["summary"]["joined"], 0)
        self.assertEqual(report["summary"]["changed_provider_inventories"], 0)
        self.assertEqual(report["provider_changes"], [])
        original = dict(file=TU, section=2, offset=0, scope="", symbol="_vt", size=4, slot_offsets=[])
        self.assertEqual(report["removed"][0]["providers"], [original])
        self.assertEqual(control["added"][0]["providers"], [original])
        self.assertEqual(report["added"][0]["providers"], [dict(original, offset=12)])

    def test_nested_provider_survives_a_table_to_vtable_change(self):
        def nested(source, offset):
            outer = table(source=source, symbol="_data")
            slot, = outer.slots
            slot.kind, slot.section = "global", ".rdata"
            slot.payload = dict(obj="00000000", pe="00000000")
            provider = dict(file=TU, section=3, offset=offset, scope="", symbol=slot.symbol,
                            base=vr.hx(DEST), size=4)
            slot.tables = [vr.TableCheck(slot.payload, provider, status="verified")]
            if source == "vtable":
                slot.target_errors.append("vtable slot requires an absolute code pointer")
            return audit(reference(0, outer))

        before = nested("table", 0)
        report = replay(before, nested("vtable", 12))
        self.assertNotEqual(report, replay(before, nested("vtable", 0)))
        self.assertEqual(report["summary"]["joined"], 1)
        self.assertEqual(report["provider_changes"], [])
        for key, source, offset in (("removed", "table", 0), ("added", "vtable", 12)):
            slot, = report[key]
            self.assertEqual(slot["source"], source)
            self.assertEqual(slot["providers"][0]["offset"], offset)

    def test_unjoinable_references_keep_ordered_definitions_and_relative_slots(self):
        def competing(name):
            tables = [definition(offset, owner=name, source="table", provider=path)
                      for path, offset in ((OTHER, 0), (TU, 16), (TU, 8))]
            for item in tables:
                item.provider["size"] = 8
                item.slots[0].va += 4
                for key in ("obj", "pe"):
                    item.payload[key] = "00000000" + item.payload[key]
            return audit(reference(0, *tables))

        before, after = competing("_old"), competing("_new")
        original = deepcopy((before, after))
        report = replay(before, after)
        self.assertEqual((before, after), original)
        self.assertEqual(report["summary"]["joined"], 0)
        self.assertEqual(report["provider_changes"], [])
        row, = report["unjoinable"]
        self.assertEqual(row["reason"], "symbol_changed")
        for side, name in (("before", "_old"), ("after", "_new")):
            ref, = row[side]
            self.assertEqual(ref["providers"], [
                dict(file=path, section=2, offset=offset, scope="", symbol=name, size=8, slot_offsets=[4])
                for path, offset in ((TU, 8), (TU, 16), (OTHER, 0))])
        for slot in report["added"] + report["removed"]:
            self.assertEqual(slot["providers"], [])
        self.assertNotIn("payload", json.dumps(report))
        for raw in (before, after):
            raw["sites"][0]["providers"].reverse()
            raw["sites"].reverse()
        self.assertEqual(replay(before, after), report)

    def test_archive_unmatched_details_still_omit_inventories(self):
        for offset in (0, 4):
            with self.subTest(offset=offset):
                archive = compare.compare_audits(audit(code(offset), version=3), literal(), INPUTS, RECORDS)
                self.assertNotIn('"providers"', json.dumps(archive))

    def test_replaced_definition_does_not_steal_another_slot(self):
        before = audit(reference(0, definition(0), definition(8)))
        after = audit(reference(0, definition(16), definition(0)))
        report = replay(before, after)
        self.assertEqual(report["summary"]["joined"], 2)
        self.assertFalse(report["summary"]["full_join"])
        self.assertEqual([r["owner_offset"] for r in report["added"]], [16])
        self.assertEqual([r["owner_offset"] for r in report["removed"]], [8])
        change, = report["provider_changes"]
        self.assertEqual([p["offset"] for p in change["before"]], [0, 8])
        self.assertEqual([p["offset"] for p in change["after"]], [0, 16])
        self.assertEqual(report["changes"], [])
        after["sites"][0]["providers"].reverse()
        self.assertEqual(replay(before, after), report)

    def test_moved_placement_is_not_a_different_coff_inventory(self):
        report = replay(audit(reference(0, table())), audit(reference(0, table(base=TABLE + 8))))
        self.assertEqual(report["summary"]["changed_targets"], 1)
        self.assertEqual(report["summary"]["changed_bases"], 1)
        self.assertEqual(report["provider_changes"], [])
        self.assertEqual(report["removed"][0]["owner_va"], vr.hx(TABLE))
        self.assertEqual(report["added"][0]["owner_va"], vr.hx(TABLE + 8))

    def test_aliases_and_table_callers_preserve_observations_per_pe_field(self):
        def aliases(target):
            return audit(reference(0, table("_one", source="table", target=target)),
                         reference(4, table("_two", source="table", target=target)),
                         reference(0, table("_one", source="table", caller=SECOND, target=target), caller=SECOND))

        before, after = aliases(DEST), aliases(DEST + 4)
        after["aliases"][vr.hx(TABLE)].reverse()
        report = replay(before, after)
        self.assertEqual(report["summary"]["joined"], 6)
        self.assertEqual(report["summary"]["changed_targets"], 3)
        self.assertEqual(report["summary"]["changed_pe_targets"], 1)
        self.assertEqual(report["alias_changes"], [])
        self.assertEqual(report["provider_changes"], [])
        self.assertEqual([(r["before"]["owner"], r["before"]["function"]) for r in report["changes"]],
                         [("_one", vr.hx(FIRST)), ("_one", vr.hx(SECOND)), ("_two", vr.hx(FIRST))])
        after["sites"].reverse()
        self.assertEqual(replay(before, after), report)

    def test_incompatible_relocations_never_join_even_if_the_base_agrees(self):
        before = audit(code(symbol="?f@@YAXH@Z", addend=-4))
        for field, new in (("relocation", vr.REL32), ("symbol", "?f@@YAXI@Z"),
                           ("binding_scope", TU), ("addend", 4)):
            with self.subTest(field=field):
                other = code(symbol="?f@@YAXH@Z", addend=-4)
                setattr(other, field, new)
                other.target += other.addend + 4
                report = replay(before, audit(other))
                self.assertEqual(report["summary"]["joined"], 0)
                self.assertFalse(report["summary"]["full_join"])
                self.assertEqual(report["summary"]["changed_pe_targets"], int(field == "addend"))
                self.assertEqual(report["unjoinable"][0]["reason"], field + "_changed")
                for label in ("before", "after"):
                    self.assertEqual(report["summary"]["unjoinable_" + label], 1)
        report = replay(audit(code()), audit(code(owner_scope=TU)))
        self.assertEqual((report["summary"]["added"], report["summary"]["removed"]), (1, 1))

    def test_flag_order_and_multiplicity_and_scoped_alias_membership(self):
        for key in ("review", "target_errors"):
            with self.subTest(key=key):
                before = audit(code(**{key: ["a", "z", "a"]}))
                self.assertFalse(replay(before, audit(code(**{key: ["a", "a", "z"]})))["changes"])
                change, = replay(before, audit(code(**{key: ["a", "z", "z"]})))["changes"]
                self.assertEqual(change["fields"], [key])
                self.assertEqual(change["before"][key], ["a", "a", "z"])
        before = audit(code(), code(4, "_alias"))
        after = audit(code(), code(4, "_alias", scope=TU))
        change, = replay(before, after)["alias_changes"]
        self.assertIn(TU + "::_alias", change["after"])
        after["aliases"][vr.hx(DEST)].append(TU + "::_alias")
        with self.assertRaisesRegex(ValueError, "alias inventory"):
            replay(before, after)

    def test_both_reports_must_match_the_independent_context(self):
        valid = audit(code())
        for mutate, message in (
                (lambda r: r.update(verifier_version=3), "verifier_version"),
                (lambda r: r.update(verifier_version=4.0), "verifier_version"),
                (lambda r: r.update(input_digest="0" * 64), "input_digest"),
                (lambda r: r["summary"].update(sha256="0" * 64), "wrong PE"),
                (lambda r: r["functions"].pop(vr.hx(SECOND)), "inventory"),
                (lambda r: r["sites"][0].update(symbol=True), "invalid v4 COFF name"),
                (lambda r: r["sites"][0].update(addend=True), "malformed relocation"),
                (lambda r: r["sites"][0].update(owner_offset=False), "invalid owner")):
            invalid = deepcopy(valid)
            mutate(invalid)
            for pair in ((valid, invalid), (invalid, valid), (invalid, invalid)):
                with self.subTest(message=message), self.assertRaisesRegex(ValueError, message):
                    replay(*pair)

    def test_duplicate_sites_providers_and_ambiguous_bindings_fail_closed(self):
        valid = audit(reference(0, table()))
        duplicate = deepcopy(valid)
        providers = duplicate["sites"][0]["providers"]
        providers.append(deepcopy(providers[0]))
        ambiguous = audit(reference(0, table(source="table", evidence="DB")),
                          reference(0, table(source="table", caller=SECOND), caller=SECOND),
                          code(8, "_hook", DEST + 4))
        for raw, reason in ((duplicate, "provider identity"), (audit(code(), code()), "duplicate relocation"),
                            (ambiguous, "ambiguous local status")):
            for pair in ((valid, raw), (raw, valid)):
                with self.subTest(reason=reason), self.assertRaisesRegex(ValueError, reason):
                    replay(*pair)


class ReplayCliTests(unittest.TestCase):
    def cli(self, before, after, *options):
        out, err = io.StringIO(), io.StringIO()
        with patch.object(Path, "read_bytes", side_effect=[before, after]), \
                patch.object(compare, "checkout_scope", return_value=(INPUTS, RECORDS)), \
                redirect_stdout(out), redirect_stderr(err):
            status = compare.main(["before.json", "after.json", *options])
        return status, out.getvalue(), err.getvalue()

    def test_explicit_mode_and_raw_hashes_do_not_bypass_the_archive_pin(self):
        a = json.dumps(audit(code(evidence="DB"))).encode("utf-16")
        b = json.dumps(audit(code())).encode()
        sha_a, sha_b = (hashlib.sha256(data).hexdigest() for data in (a, b))
        options = ("--v4-v4", "--json", "--before-sha256", sha_a, "--after-sha256", sha_b)
        status, out, err = self.cli(a, b, *options)
        self.assertEqual((status, err), (0, ""))
        self.assertEqual((status, out, err), self.cli(a, b, *options))
        result = json.loads(out)
        self.assertEqual(result["before"]["report_sha256"], sha_a)
        self.assertEqual(result["after"]["report_sha256"], sha_b)
        self.assertEqual(result["summary"]["changed_sites"], 1)
        self.assertEqual(result["summary"]["changed_functions"], 1)
        self.assertNotIn("v3", result)
        for args in ((), ("--before-sha256", sha_a), ("--v4-v4", "--before-sha256", sha_b),
                     ("--v4-v4", "--v4-sha256", sha_a)):
            with self.subTest(args=args):
                status, out, err = self.cli(a, b, *args)
                self.assertEqual((status, out), (2, ""))
                self.assertTrue(err)
        self.assertEqual(self.cli(b'{"a": 1, "a": 1}', b, "--v4-v4")[0], 2)

    def test_structural_changes_have_a_distinct_exit_code(self):
        for a, b in ((literal(), literal(offset=8)), (audit(code()), audit(code(addend=4))),
                     (audit(code()), audit(code(target=DEST + 4)))):
            status, out, err = self.cli(json.dumps(a).encode(), json.dumps(b).encode(), "--v4-v4")
            self.assertEqual((status, err), (1, ""))
            self.assertIn("changed provider inventories", out)


if __name__ == "__main__":
    unittest.main()
