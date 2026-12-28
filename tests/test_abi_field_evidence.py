"""Synthetic ABI observations can balance every headline count and still be invalid."""
from copy import deepcopy
from contextlib import redirect_stderr, redirect_stdout
from io import StringIO
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from abi_field_evidence import validate_fields
import compare_abi_audits as delta


FIRST, SECOND = "symbols/fields.jsonl:1", "symbols/fields.jsonl:2"


def fixture():
    parts = [dict(site=FIRST, symbol="items", member="m_values", offset=4, size=8),
             dict(site=SECOND, symbol="count", member="m_count", offset=12, size=4)]
    finding = dict(code="field-layout", level="uncertain", name="List.m_items",
                   detail="offset/size 0x4/12 vs database 0x4/8", sites=[FIRST, "a.h:1"], field_parts=parts)
    ledger = {p["site"]: dict(name=p["symbol"], offset=hex(p["offset"]), size=p["size"],
                              type="Item[2]" if i == 0 else "uint32_t", struct_name="dsf_List",
                              kind="field", build="pc-1.04", status="confirmed-static", provenance="one input")
              for i, p in enumerate(parts)}
    return finding, ledger


def array():
    finding, ledger = fixture()
    del finding["field_parts"]
    finding.update(detail="offset/size 0x4/16 vs database 0x4/8",
                   field_array=dict(owner="dsf_List", kind="count-offset-mismatch", source_slots=3,
                                    ledger_slots=2, stride=4, source_count_offset=16, ledger_count_offset=12,
                                    array_site=FIRST, array_symbol="items", count_site=SECOND, count_symbol="count"))
    return finding, ledger


class FieldEvidenceTests(unittest.TestCase):
    def test_distinct_headers_can_share_one_span(self):
        row, ledger = fixture()
        result = validate_fields(dict(findings=[row, dict(row, sites=["b.h:1", FIRST])]), ledger)
        self.assertEqual(result, dict(groups={"exact": 2}, distinct_nested_spans=1, nested_owners=1,
                                      ledger_lines=2, provenance_labels=1, single_label_findings=2))

    def test_identical_corrupt_reports_cannot_pass_strict_comparison(self):
        row, _ = fixture()
        report = dict(findings=[row], stack_checks=[], alignment=[], levels={"uncertain": 1},
                      codes={"field-layout": 1}, input_digest="d"*64, counts={"field_parts": 1})
        with tempfile.TemporaryDirectory() as temp, redirect_stderr(StringIO()), redirect_stdout(StringIO()):
            path = Path(temp) / "saved.json"
            path.write_text(json.dumps(report))
            self.assertEqual(delta.main([str(path), str(path), "--check"]), 0)
            row["field_parts"][1]["offset"] += 1
            path.write_text(json.dumps(report))
            self.assertEqual(delta.main([str(path), str(path), "--check"]), 2)

    def test_nested_citations_cannot_overlap_or_be_reassigned(self):
        for mutation in (dict(offset=11), dict(size=False), dict(size=3), dict(site=FIRST),
                         dict(symbol="renamed"), dict(site="symbols/fields.jsonl:3")):
            row, ledger = fixture()
            row["field_parts"][1].update(mutation)
            with self.subTest(mutation=mutation), self.assertRaises(ValueError):
                validate_fields(dict(findings=[row]), ledger)

    def test_ledger_provenance_must_agree(self):
        for mutation in (dict(status="hypothesis"), dict(struct_name="Other"), dict(provenance=""),
                         dict(build="other"), dict(offset=16), dict(size=4.0)):
            row, ledger = fixture()
            ledger[SECOND].update(mutation)
            with self.subTest(mutation=mutation), self.assertRaises(ValueError):
                validate_fields(dict(findings=[row]), ledger)

    def test_array_count_and_capacity_are_distinct(self):
        row, ledger = array()
        validate_fields(dict(findings=[row]), ledger)
        for mutation in (dict(kind="capacity-mismatch"), dict(source_slots=3.0), dict(ledger_slots=True),
                         dict(stride=8), dict(source_count_offset=12), dict(ledger_count_offset=13)):
            changed = deepcopy(row)
            changed["field_array"].update(mutation)
            with self.subTest(mutation=mutation), self.assertRaises(ValueError):
                validate_fields(dict(findings=[changed]), ledger)
        row["field_array"].update(kind="capacity-mismatch", ledger_count_offset=16)
        ledger[SECOND]["offset"] = 16
        validate_fields(dict(findings=[row]), ledger)
        ledger[FIRST]["type"] = "Item[3]"
        with self.assertRaises(ValueError):
            validate_fields(dict(findings=[row]), ledger)

    def test_ambiguous_or_promoted_annotations_are_rejected(self):
        row, ledger = fixture()
        for mutation in (dict(level="safe"), dict(field_array={}), dict(code="return"),
                         dict(sites=[SECOND, "a.h:1"])):
            with self.subTest(mutation=mutation), self.assertRaises(ValueError):
                validate_fields(dict(findings=[dict(row, **mutation)]), ledger)


if __name__ == "__main__":
    unittest.main()
