"""Equal headline counts must not hide changes to ABI observations."""
from contextlib import redirect_stderr, redirect_stdout
from copy import deepcopy
from io import StringIO
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import compare_abi_audits as delta


def report():
    record = dict(level="confirmed", code="return", name="lookup", detail="int vs bool",
                  sites=["a.h:1", "b.h:2"])
    stack = dict(name="0x00401000 lookup", source="a.cpp:2", symbol="symbols/functions.jsonl:1",
                 status="confirmed-static", join="va", signature="int __stdcall lookup(int)",
                 predicted=4, documented=[4])
    align = dict(kind="wide", name="X.a", type="double", alignment=8, site="b.h:4", offset=0, padding=None)
    return dict(input_digest="a"*64, levels=dict(confirmed=2), codes={"return": 2},
                counts=dict(ret_checked=1, ret_evidence=1, wide=1, wide_padding=0, translation_units=2),
                findings=[record, dict(record, sites=["a.h:3", "b.h:4"])],
                alignment=[align], stack_checks=[stack])


class AuditDeltaTests(unittest.TestCase):
    def setUp(self):
        self.old = report()
        self.new = deepcopy(self.old)

    def diff(self):
        return delta.compare(self.old, self.new)

    def test_order_is_irrelevant_but_overload_sites_are_not(self):
        self.new["findings"].reverse()
        self.new["findings"][0]["sites"].reverse()
        self.assertEqual(self.diff()["findings"]["unchanged"], 2)
        self.new["findings"][0]["sites"][1] = "a.h:5"
        diff = self.diff()["findings"]
        self.assertEqual(diff["unchanged"], 1)
        self.assertEqual(diff["removed"], [self.old["findings"][1]])
        self.assertEqual(diff["added"][0]["sites"], ["a.h:5", "b.h:4"])

    def test_duplicate_cannot_replace_a_different_return(self):
        self.new["findings"][1] = self.new["findings"][0]
        diff = self.diff()["findings"]
        self.assertEqual(diff["added"], [self.old["findings"][0]])
        self.assertEqual(diff["removed"], [self.old["findings"][1]])

    def test_swapped_severity_preserves_totals(self):
        for r, index in ((self.old, 0), (self.new, 1)):
            r["findings"][index]["level"] = "uncertain"
            r["levels"] = dict(confirmed=1, uncertain=1)
        self.assertEqual(len(self.diff()["findings"]["added"]), 2)

    def test_nested_field_evidence_and_scalar_types_survive(self):
        for r in (self.old, self.new):
            r["findings"][0].update(code="field-layout", field_array=dict(source_slots=1))
            r["codes"] = {"field-layout": 1, "return": 1}
            r["counts"]["field_array"] = 1
        self.new["findings"][0]["field_array"]["source_slots"] = True
        self.assertEqual(self.diff()["findings"]["unchanged"], 1)

    def test_equal_findings_do_not_hide_changed_stack_or_alignment(self):
        self.new["stack_checks"][0].update(join="name", status="hypothesis")
        self.new["alignment"][0]["alignment"] = 4
        diff = self.diff()
        self.assertEqual(diff["findings"]["unchanged"], 2)
        for key in ("stack_checks", "alignment"):
            self.assertEqual(diff[key]["added"], self.new[key])
            self.assertEqual(diff[key]["removed"], self.old[key])

    def test_missing_fingerprint_is_unknown_and_counters_still_compared(self):
        self.new["input_digest"] = "b"*64
        self.assertEqual(self.diff()["inputs"], "different")
        del self.new["input_digest"]
        self.new["counts"]["translation_units"] = 1
        diff = self.diff()
        self.assertEqual(diff["inputs"], "unknown")
        self.assertEqual(diff["coverage_changes"], dict(translation_units=[2, 1]))

    def test_malformed_or_dropped_evidence(self):
        for mutate in (lambda r: r["levels"].update(confirmed=2.0),
                       lambda r: r["counts"].update(wide=True),
                       lambda r: r["codes"].clear(), lambda r: r["alignment"].clear(),
                       lambda r: r.pop("stack_checks"), lambda r: r["stack_checks"].clear(),
                       lambda r: r["stack_checks"][0].update(predicted=None),
                       lambda r: r["findings"][0].update(sites=[]),
                       lambda r: r.update(input_digest="bad")):
            self.new = report()
            mutate(self.new)
            with self.subTest(mutate=mutate), self.assertRaises(ValueError):
                self.diff()

    def test_cli_check_and_duplicate_json_keys(self):
        with tempfile.TemporaryDirectory() as d, redirect_stdout(StringIO()), redirect_stderr(StringIO()):
            first, second = Path(d)/"a.json", Path(d)/"b.json"
            args = [str(first), str(second), "--json"]
            first.write_text(json.dumps(self.old))
            second.write_text(json.dumps(self.new))
            self.assertEqual(delta.main(args + ["--check"]), 0)
            self.new["findings"][0]["detail"] = "bool vs void"
            second.write_text(json.dumps(self.new))
            self.assertEqual(delta.main(args), 0)
            self.assertEqual(delta.main(args + ["--check"]), 1)
            second.write_text('{"codes": {},' + json.dumps(self.new)[1:])
            self.assertEqual(delta.main(args), 2)


if __name__ == "__main__":
    unittest.main()
