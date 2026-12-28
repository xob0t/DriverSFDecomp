"""Offline owner extents. Run python -B tests/test_quality_nested_layouts.py."""
import unittest

from test_triage_layouts import analyze, issue, record, registry


def view(path, *, payload_offset=4, **changes):
    owner = record(path, size=12)
    child = dict(name="value", type="unsigned", line=4, offset=0, size=4)
    child.update(changes)
    owner["fields"].extend([
        dict(name="payload", type="(unnamed struct)", line=3, offset=payload_offset,
             size=4, members=[child]),
        dict(name="tail", type="int", line=5, offset=8, size=4),
    ])
    return owner


def compare(*views):
    # The displaced tag is reported at its declaration offset, not the reference offset.
    rows = [issue(d["path"] + ":2", code="field.offset", canonical="View",
                  message="tag at 0x0 expected tag at 0x4") for d in views]
    return analyze(registry(views, *rows))


class NestedLayoutTests(unittest.TestCase):
    def test_last_bit_fits_even_when_its_declared_type_is_four_bytes(self):
        last = dict(offset=3, bit_offset=31, width=1)
        detail = compare(view("a.h", **last), view("b.h", line=3, **last),
                         view("c.h", offset=3, bit_offset=30, width=2))
        self.assertEqual(detail["variant_count"], 2)
        self.assertCountEqual([[s["location"] for s in v["sites"]] for v in detail["variants"]],
                              [["a.h:2", "b.h:2"], ["c.h:2"]])

    def test_out_of_bounds_evidence_cannot_complete_a_group(self):
        for bad in (dict(payload_offset=12),  # The aggregate starts past the owner.
                    dict(offset=4),  # The child would occupy the adjacent tail.
                    dict(offset=0, bit_offset=31, width=1),  # Conflicting byte and bit positions.
                    dict(offset=3, bit_offset=31, width=2)):  # One bit spills into the tail.
            with self.subTest(bad=bad):
                detail = compare(view("a.h"), view("b.h", **bad))
                self.assertIsNone(detail["variant_count"])
                self.assertEqual([(s["location"], s["reason"]) for s in detail["unresolved"]],
                                 [("b.h:2", "incomplete layout")])
                variant, = detail["variants"]
                self.assertEqual([s["location"] for s in variant["sites"]], ["a.h:2"])


if __name__ == "__main__":
    unittest.main()
