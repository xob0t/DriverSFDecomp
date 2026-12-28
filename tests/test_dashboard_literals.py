"""Offline dashboard checks against synthetic literal audits."""

import unittest

if __package__:
    from .test_verify_relocs import CODE, DIR, RDATA, audit, capture, dword, image, unit
else:
    from test_verify_relocs import CODE, DIR, RDATA, audit, capture, dword, image, unit


def literal(name, payload, offsets=(0,), slot=None):
    symbols = [(name, 0, 2, 0, 2)]
    relocs = []
    linked = bytearray(payload)
    if slot is not None:
        symbols.append(("$case", 1, 1, 0, 6))
        relocs.append((slot, 2, DIR))
        linked[slot:slot + 4] = dword(CODE + 1)
    u = unit(b"".join(map(dword, offsets)), [(i * 4, 1, DIR) for i in range(len(offsets))],
             symbols, [(".rdata", payload, relocs)])
    pe = image(b"".join(dword(RDATA + n) for n in offsets), linked)
    return audit(pe, u), u


class DashboardLiterals(unittest.TestCase):
    def check_promotion(self, result, u, expected="failed"):
        # Preserve the verifier's genuine finding, then forge a clean report
        # including the dependent function, provider and summary counters.
        capture(result, u)
        site, = (s for s in result.sites if s.source == ".text" and s.status != "verified")
        self.assertEqual(site.status, expected)
        site.target_errors.clear()
        site.review.clear()
        site.table.error = ""
        site.evidence = "switch entries and raw bytes" if site.table.slots else "raw payload"
        result.finish_tables({CODE: u.path})
        with self.assertRaisesRegex(ValueError, "literal"):
            capture(result, u)

    def test_fixed_width_at_base_and_each_shared_reference(self):
        for name, width in [("__real@00000000", 4), ("__real@0000000000000000", 8),
                            ("__xmm@zero", 16), ("__mask@@zero", 16)]:
            with self.subTest(name=name):
                self.check_promotion(*literal(name, bytes(1)))
                for offsets in ((0, 1), (1, 0)):
                    self.check_promotion(*literal(name, bytes(width), offsets))
                result, u = literal(name, bytes(width + 1), (0, 1))
                self.assertEqual(capture(result, u)["code_fields"]["verified"], 2)

    def test_only_raw_bytes_can_cover_the_base_and_shifted_reads(self):
        for name, offset, slot in [("__real@00000000", 4, 0), ("__real@00000000", 1, 4),
                                   ("__real@00000000", 7, 4), ("??_C@_03@foo", 2, 0)]:
            with self.subTest(name=name, offset=offset, slot=slot):
                self.check_promotion(*literal(name, bytes(12), (offset,), slot))
        # A relocated word between the two reads is outside both intervals.
        result, u = literal("__real@00000000", bytes(12), (8,), 4)
        self.assertEqual(capture(result, u)["code_fields"]["verified"], 1)

    def test_string_extent_alignment_and_terminator(self):
        for name, payload, offset in [
            ("??_C@_03@foo", b"fo\0", 0),
            ("??_C@_03@foo", b"fooX\0", 0),
            ("??_C@_03@foo", b"foo\0\0", 4),
            ("??_C@_17@wide", b"f\0o\0o\0\0\0", 3),
            ("??_C@_17@wide", b"f\0o\0o\0\0\0XX", 8),
            ("??_C@_17@wide", b"f\0o\0o\0X\0", 2),
            ("??_C@_17@wide", b"f\0o\0o\0\0X", 2),
        ]:
            with self.subTest(name=name, payload=payload, offset=offset):
                self.check_promotion(*literal(name, payload, (offset,)))

    def test_string_suffixes_can_include_the_terminator_and_ignore_padding(self):
        for name, payload, offsets in [
            ("??_C@_03@foo", b"a\0b\0X", (2, 3)),
            ("??_C@_17@wide", b"f\0o\0o\0\0\0XX", (2, 6)),
            ("??_C@_0BA@long", b"x" * 15 + b"\0X", (14, 15)),
        ]:
            with self.subTest(name=name):
                self.assertEqual(capture(*literal(name, payload, offsets))["code_fields"]["verified"], 2)

    def test_unrecognized_string_extent_cannot_be_promoted(self):
        for name in ("??_C@unknown", "??_C@_12@odd"):
            with self.subTest(name=name):
                self.check_promotion(*literal(name, b"foo\0"), expected="unproven")


if __name__ == "__main__":
    unittest.main()
