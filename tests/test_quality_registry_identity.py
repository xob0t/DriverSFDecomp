"""Offline checks for source and operand identity in the saved registry index."""
from collections import Counter
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import reconcile_registry as review


A, B = "decomp/include/a.h", "decomp/include/b.h"
PORTABLE = "types/include/widget.h"
LEDGER = "symbols/fields.jsonl"


def record(path, name="Widget", *, field_type="int", methods=()):
    field = dict(name="item", type=field_type, line=2, offset=0, size=4)
    return dict(name=name, path=path, line=1, kind="struct", bases=[], methods=list(methods),
                fields=[field], size=4, align=4)


def report(types, *issues):
    errors = sum(i["severity"] == "error" for i in issues)
    summary = dict(counts=dict(Counter(i["code"] for i in issues)), errors=errors,
                   warnings=len(issues) - errors)
    return review.reconcile(dict(version=1, target="i686-pc-windows-msvc",
                                 types=types, issues=list(issues), summary=summary))


def member_pair(types, reference, *, spelling="Widget", canonical="Widget", code="field.type"):
    unmapped = code == "field.unmapped"
    issue = dict(code=code, type=spelling, field="item", offset=0, reference=reference,
                 severity="warning" if unmapped else "error",
                 message="no corresponding field" if unmapped else "int vs float")
    if canonical is not None:
        issue["canonical"] = canonical
    return report(types, dict(issue, location=A + ":2"), dict(issue, location=B + ":2"))


def unmapped_pair(*sources):
    # The producer records only the source path when no field corresponds.
    types = dict(Widget=dict(definitions=[record(A), record(B), *sources]),
                 Other=dict(definitions=[record(PORTABLE, "dsf_Other")]))
    return member_pair(types, PORTABLE, code="field.unmapped")


class RegistryIdentityTests(unittest.TestCase):
    def assertShared(self, result):
        self.assertEqual(result["summary"]["site_local"], {})
        self.assertEqual([r["role"] for r in result["rows"]], ["first", "repeat"])

    def assertLocal(self, result):
        self.assertEqual(result["summary"]["causes"], len(result["rows"]))
        for row in result["rows"]:
            self.assertIn("reason", row["evidence"])

    def test_portable_typedef_can_supply_a_reference_from_another_bucket(self):
        alias = dict(kind="typedef", name="dsf_Widget", path="types/include/alias.h", line=1,
                     target="Intermediate", record_target="struct dsf_Data", size=4, align=4)
        target = record(PORTABLE, "dsf_Data", field_type="float")
        types = dict(Widget=dict(definitions=[record(A), record(B), alias]),
                     Data=dict(definitions=[target]))
        self.assertShared(member_pair(types, PORTABLE + ":2"))

    def test_peer_decomp_definition_is_not_a_portable_reference(self):
        peer = record("decomp/include/peer.h", field_type="float")
        types = dict(Widget=dict(definitions=[record(A), record(B), peer]))
        self.assertLocal(member_pair(types, peer["path"] + ":2"))

    def test_absent_canonical_does_not_let_an_unrelated_owner_supply_evidence(self):
        foreign = dict(owner="Other", line=1, name="item", type="float", offset=0, size=4)
        types = dict(Widget=dict(definitions=[record(A), record(B)]), Other=dict(symbols=[foreign]))
        self.assertLocal(member_pair(types, LEDGER + ":1", canonical=None))

    def test_dedicated_engine_owner_supersedes_old_engine_reference(self):
        slot = dict(owner="Engine", line=1, name="item", type="float", offset=0, size=4)
        views = [record(path, "AudioEngine") for path in (A, B)]
        types = dict(Engine=dict(symbols=[slot]), AudioEngine=dict(definitions=views, symbols=[]))
        kwargs = dict(spelling="AudioEngine", canonical="Engine", code="engine.type")
        self.assertShared(member_pair(types, LEDGER + ":1", **kwargs))
        types["AudioEngine"]["symbols"].append(dict(slot, owner="AudioEngine", line=2))
        self.assertLocal(member_pair(types, LEDGER + ":1", **kwargs))

    def test_unmapped_ignores_other_owners_in_the_same_header(self):
        self.assertShared(unmapped_pair(dict(record(PORTABLE, "dsf_Widget"), fields=[])))

    def test_unmapped_cannot_join_owner_and_path_from_different_records(self):
        moved = dict(record("types/include/moved.h", "dsf_Widget"), fields=[])
        self.assertLocal(unmapped_pair(moved))

    def test_unmapped_path_cannot_select_between_two_eligible_records(self):
        first = dict(record(PORTABLE, "dsf_Widget"), fields=[])
        second = dict(record(PORTABLE, "Widget"), fields=[], line=8)
        self.assertLocal(unmapped_pair(first, second))

    def test_unmapped_cannot_ignore_an_existing_slot_or_displaced_alias(self):
        for change in (dict(name="other"), dict(name="other", offset=4, aliases=["m_item"])):
            source = record(PORTABLE, "dsf_Widget")
            source["fields"][0].update(change)
            self.assertLocal(unmapped_pair(source))

    def test_missing_slot_requires_the_reported_reference_offset(self):
        # engine.missing has no local field. Both name and offset describe the ledger row.
        engine = record("types/include/engine.h", "dsf_Engine")
        slot = dict(owner="Engine", line=1, name="audio", type="Handle", offset=4, size=4)
        types = dict(Engine=dict(definitions=[engine], symbols=[slot]))
        issue = dict(code="engine.missing", severity="error", type="dsf_Engine", canonical="Engine",
                     location=engine["path"] + ":1", field="audio", offset=4,
                     reference=LEDGER + ":1", message="missing audio at 0x4")
        self.assertEqual(report(types, issue)["summary"]["site_local"], {})
        slot["offset"] = 8
        self.assertLocal(report(types, issue))

    def test_conflict_sites_require_the_same_primary_even_if_an_alias_matches(self):
        first = dict(owner="Widget", line=1, name="item", type="int", offset=0, size=4)
        second = dict(first, line=2, offset=4)
        types = dict(Widget=dict(symbols=[first, second]))
        issue = dict(code="symbol.conflict", severity="error", type="Widget", field="item",
                     location=LEDGER + ":1", sites=[LEDGER + ":1", LEDGER + ":2"],
                     differences=["offset"], message="item differs in offset")
        self.assertEqual(report(types, issue)["summary"]["site_local"], {})
        second.update(name="replacement", aliases=["item"])
        self.assertLocal(report(types, issue))

    def test_odr_sites_must_cover_all_local_definitions_of_the_same_spelling(self):
        views = [record(A), record(B, methods=["void run()"]), record(PORTABLE),
                 record("decomp/include/other.h", "dsf_Widget")]
        types = dict(Widget=dict(definitions=views))
        issue = dict(code="odr.interface", severity="error", type="Widget", location=A + ":1",
                     sites=[A + ":1", B + ":1"], differences=["methods"], message="methods differ")
        before = report(types, issue)
        self.assertEqual(before["summary"]["site_local"], {})
        views.append(record("decomp/include/third.h"))
        after = report(types, issue)
        self.assertEqual(review.compare(before, after)["trace"]["statuses"], {"cause-changed": 1})
        self.assertLocal(after)


if __name__ == "__main__":
    unittest.main()
