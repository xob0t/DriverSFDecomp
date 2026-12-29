"""Offline checks for ledger-only changes across paired relocation reports."""
from copy import deepcopy
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from test_compare_reloc_audits import DEST, audit, code, vr
import check_ledger_delta as delta


class LedgerDeltaTests(unittest.TestCase):
    def setUp(self):
        self.old = audit(code(review=["DB label Primary", "other review"]), code(4, symbol="_unrelated"))
        self.new = audit(code(review=["other review"], evidence="function DB"), code(4, symbol="_unrelated"))
        self.added = {("function", vr.hx(DEST), "dest")}

    def test_reordering_preserves_correspondence(self):
        self.new["sites"].reverse()
        self.assertEqual(delta.check_sites(self.old, self.new, self.added), dict.fromkeys(self.added, 1))

    def test_exact_decorated_alias_matches_verify_relocs_precedence(self):
        sym = "?PrepareBank@SoundEngine@AK@@YAHHII@Z"
        old = audit(code(symbol=sym, review=["DB label AK::SoundEngine::PrepareBank_00C53270"]))
        new = audit(code(symbol=sym, evidence="function DB"))
        added = {("function", vr.hx(DEST), sym)}
        self.assertEqual(delta.check_sites(old, new, added), {("function", vr.hx(DEST), sym): 1})

    def test_only_expected_names_may_gain(self):
        for names in (set(), self.added | {("function", vr.hx(DEST), "extra")},
                      {("global", vr.hx(DEST), "dest")}, {("function", vr.hx(DEST + 1), "dest")}):
            with self.subTest(names=names), self.assertRaises(ValueError):
                delta.check_sites(self.old, self.new, names)

    def test_preserve_operands_providers_and_reviews(self):
        for field, value in (("review", []), ("review", ["other review"] * 2), ("target", vr.hx(DEST + 1)),
                             ("providers", [{}]), ("symbol", "_other"), ("owner_offset", 2), ("addend", 4),
                             ("target_status", "failed"), ("status", "unproven"), ("evidence", "same TU")):
            new = deepcopy(self.new)
            new["sites"][0][field] = value
            with self.subTest(field=field), self.assertRaises(ValueError):
                delta.check_sites(self.old, new, self.added)

    def test_reject_unrelated_edits_and_missing_or_duplicate_sites(self):
        for field in ("review", "binding_conflicts", "aliases", "missing", "duplicate"):
            new = deepcopy(self.new)
            if field == "review":
                new["sites"][1]["review"].append("unexpected")
            elif field == "missing":
                new["sites"].pop()
            elif field == "duplicate":
                new["sites"].append(new["sites"][0])
            else:
                new[field] = None
            with self.subTest(field=field), self.assertRaises(ValueError):
                delta.check_sites(self.old, new, self.added)

    def test_reject_failed_to_verified(self):
        self.old["sites"][0]["status"] = "failed"
        with self.assertRaises(ValueError):
            delta.check_sites(self.old, self.new, self.added)

    def test_ledger_allows_only_appended_names_and_evidence(self):
        va = vr.hx(DEST)
        old = {va: dict(kind="function", status="confirmed-runtime", name="Primary",
                        aliases=["existing"], evidence={"static": ["prior"], "runtime": ["prior"]})}
        new = deepcopy(old)
        new[va]["aliases"].append("dest")
        new[va]["evidence"]["static"].append("new")
        self.assertEqual(set(delta.additions(old, new, "function")), self.added)
        for field, value in (("name", "renamed"), ("aliases", ["dest"]), ("aliases", ["existing", "Primary"]), ("status", "confirmed-static"),
                             ("signature", "void()"), ("evidence", {"static": ["prior"]})):
            changed = {va: dict(new[va], **{field: value})}
            with self.subTest(field=field), self.assertRaises(ValueError):
                list(delta.additions(old, changed, "function"))
        with self.assertRaises(ValueError):
            list(delta.additions(old, {}, "function"))

    def test_new_static_entry_needs_evidence(self):
        va = vr.hx(DEST)
        new = {va: dict(kind="function", name="dest", status="confirmed-static", evidence={"static": ["body"]})}
        self.assertEqual(set(delta.additions({}, new, "function")), self.added)
        new[va]["evidence"]["static"].clear()
        with self.assertRaises(ValueError):
            list(delta.additions({}, new, "function"))

    def test_fixed_inputs_include_sources_and_other_ledgers(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            for name in ("tools/verify_relocs.py", "progress/matches.json", "symbols/functions.jsonl",
                         "symbols/fields.jsonl", "decomp/src/test.cpp"):
                path = root / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(b"same\r\n")
            original = delta.fixed_inputs(root)
            (root / "symbols/functions.jsonl").write_bytes(b"updated")
            (root / "decomp/src/test.cpp").write_bytes(b"same\n")
            self.assertEqual(delta.fixed_inputs(root), original)
            for name in ("symbols/fields.jsonl", "decomp/src/test.cpp", "tools/verify_relocs.py"):
                (root / name).write_bytes(b"changed")
                self.assertNotEqual(delta.fixed_inputs(root), original)
                (root / name).write_bytes(b"same\n")


if __name__ == "__main__":
    unittest.main()
