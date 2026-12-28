"""Synthetic COFF and PE fixtures for provider identity and bounds."""

import unittest

if __package__:
    from .test_verify_relocs import CODE, DATA, DIR, RDATA, REL, anchor, audit, dword, image, obj, unit, vr
else:
    from test_verify_relocs import CODE, DATA, DIR, RDATA, REL, anchor, audit, dword, image, obj, unit, vr


class ProviderExtents(unittest.TestCase):
    def test_same_linked_word_does_not_prove_equivalent_relocations(self):
        ref = unit(bytes(4), [(0, 1, DIR)], [("_hooks", 0, 0, 0, 2)])
        for storage, name, addend, expected in [
            (3, "_y", 0, "unproven"),  # x + 4 and y + 0
            (3, "_x", 4, "unproven"),  # same spelling in distinct local scopes
            (2, "?x@@3HA", 4, "unproven"),  # distinct externals with the same DB name
            (2, "_x", 4, "verified"),  # same external, different symbol indices
        ]:
            with self.subTest(storage=storage, name=name):
                providers = []
                for i, (symbol, value) in enumerate([("_x", 4), (name, addend)]):
                    symbols = [("_hooks", 0, 1, 0, 2), (symbol, 0, 2 if storage == 3 else 0, 0, storage)]
                    sections = [(".rdata", dword(value), [(0, 1 - i, DIR)]), (".data", bytes(8), [])]
                    providers.append(vr.Unit(f"def{i}.cpp", obj(sections, symbols[::-1] if i else symbols), {}))
                index = anchor("hooks")
                for label, base in [("x", DATA), ("y", DATA + 4)]:
                    index.add_record(dict(name=label, kind="global", va=vr.hx(base), status="confirmed-static"))
                result = audit(image(dword(RDATA), dword(DATA + 4)), ref, *providers, index=index)
                caller, first, second = result.sites
                self.assertEqual([first.target_status, second.target_status], ["verified", "verified"])
                self.assertEqual(caller.target_status, expected)
                self.assertEqual(result.function_results[vr.hx(CODE)]["status"], expected)
                self.assertFalse(result.failed())
                self.assertEqual(result.failed(strict=True), expected == "unproven")

    def test_pooling_does_not_hide_different_slot_addends(self):
        ref = unit(bytes(4), [(0, 1, DIR)], [("_hooks", 0, 0, 0, 2)])
        providers = []
        for value in (0, 1):
            sections = [(".rdata", dword(value), [(0, 1, DIR)]), (".rdata", bytes(4), [])]
            symbols = [("_hooks", 0, 1, 0, 2), ("??_C@_03@zeros", 0, 2, 0, 2)]
            providers.append(vr.Unit(f"def{value}.cpp", obj(sections, symbols), {}))
        result = audit(image(dword(RDATA), dword(RDATA + 16)), ref, *providers, index=anchor("hooks"))
        self.assertEqual([s.target_status for s in result.sites], ["unproven", "verified", "verified"])
        self.assertFalse(result.failed())
        self.assertTrue(result.failed(strict=True))

    def test_local_name_requires_one_physical_definition_in_its_unit(self):
        for storage in (3, 6):
            for section, offset in [(2, 0), (2, 4), (3, 0)]:
                with self.subTest(storage=storage, section=section, offset=offset):
                    u = unit(bytes(8), [(0, 1, DIR), (4, 2, DIR)],
                             [("_g", 0, 2, 0, storage), ("_g", offset, section, 4, storage)],
                             [(".rdata", bytes(8), []), (".rdata", bytes(8), [])])
                    pe = image(dword(RDATA) * 2)
                    if (section, offset) == (2, 0):
                        self.assertFalse(audit(pe, u, index=anchor("g")).failed(strict=True))
                    else:
                        with self.assertRaisesRegex(ValueError, "ambiguous.*_g"):
                            audit(pe, u, index=anchor("g"))

    def test_repeated_compiler_labels_still_use_their_symbol_indices(self):
        u = unit(bytes(8), [(0, 1, DIR), (4, 2, DIR)], [("$LN1", 1, 1, 0, 6), ("$LN1", 5, 1, 0, 6)])
        self.assertFalse(audit(image(dword(CODE + 1) + dword(CODE + 5)), u).failed(strict=True))

    def test_fixed_width_must_fit_at_each_reference(self):
        for name, width in [("__real@00000000", 4), ("__real@0000000000000000", 8), ("__xmm@zero", 16)]:
            for offsets in [(0, 1), (1, 0)]:
                with self.subTest(name=name, offsets=offsets):
                    u = unit(b"".join(map(dword, offsets)), [(0, 1, DIR), (4, 1, DIR)],
                             [(name, 0, 2, 0, 2), ("_next", width, 2, 0, 3)], [(".rdata", bytes(width + 1), [])])
                    result = audit(image(b"".join(dword(RDATA + n) for n in offsets)), u)
                    self.assertEqual([s.target_status for s in result.sites],
                                     ["failed" if n else "verified" for n in offsets])
                    self.assertTrue(result.failed())

    def test_shifted_literal_cannot_use_relocated_bytes(self):
        u = unit(dword(4), [(0, 1, DIR)], [("__real@00000000", 0, 2, 0, 2), ("$case", 1, 1, 0, 6)],
                 [(".rdata", bytes(8), [(4, 2, DIR)])])
        result = audit(image(dword(RDATA + 4), bytes(4) + dword(CODE + 1)), u)
        self.assertEqual([s.target_status for s in result.sites], ["failed", "verified"])

    def test_string_extent_includes_the_encoded_terminator(self):
        for name, payload, size, expected in [
            ("??_C@_03@foo", b"foo\0", 3, "failed"),
            ("??_C@_03@foo", b"fooX", 4, "failed"),
            ("??_C@_03@embedded", b"a\0b\0", 2, "failed"),
            ("??_C@_03@embedded", b"a\0b\0", 4, "verified"),
            ("??_C@_09@ten", b"123456789\0", 10, "verified"),
            ("??_C@_0BA@long", b"x" * 15 + b"\0", 16, "verified"),
            ("??_C@_0BA@long", b"x" * 14 + b"\0\0", 15, "failed"),
            ("??_C@_17@wide", b"f\0o\0o\0\0\0", 8, "verified"),
            ("??_C@_17@wide", b"f\0o\0o\0X\0", 8, "failed"),
            ("??_C@_17@wide", b"f\0o\0o\0\0\0", 7, "failed"),
            ("??_C@unknown", b"foo\0", 4, "unproven"),
        ]:
            with self.subTest(name=name, payload=payload, size=size):
                u = unit(bytes(4), [(0, 1, DIR)], [(name, 0, 2, 0, 2), ("_next", size, 2, 0, 3)],
                         [(".rdata", payload + b"!", [])])
                result = audit(image(dword(RDATA), payload[:size] + b"X"), u)
                self.assertEqual(result.sites[0].target_status, expected)
                self.assertEqual(result.failed(strict=True), expected != "verified")

    def test_string_suffix_requires_a_complete_character_and_excludes_padding(self):
        payload = b"f\0o\0o\0\0\0" + bytes(4)
        for offset, expected in [(2, "verified"), (7, "failed"), (8, "failed")]:
            with self.subTest(offset=offset):
                u = unit(dword(offset), [(0, 1, DIR)], [("??_C@_17@wide", 0, 2, 0, 2)],
                         [(".rdata", payload, [])])
                result = audit(image(dword(RDATA + offset), payload), u)
                self.assertEqual(result.sites[0].target_status, expected)

    def test_next_function_cannot_extend_truncated_code_relocation(self):
        ref = unit(bytes(4), [(0, 1, REL)], [("_fn", 0, 0, 32, 2)])
        symbols = [("_fn", 0, 1, 32, 2), ("_next", 4, 1, 32, 2), ("_g", 0, 0, 0, 2)]
        for count in (1, 2):
            with self.subTest(providers=count), self.assertRaisesRegex(ValueError, "truncated"):
                providers = [vr.Unit(f"def{i}.cpp", obj([(".text", bytes(2), [(0, 2, DIR)])], symbols), {})
                             for i in range(count)]
                audit(image(dword(0)), ref, *providers, index=anchor("fn", CODE + 4, "function"))

    def test_symbol_offsets_cannot_exceed_the_raw_section_limit(self):
        o = obj([(".text", bytes(2), []), (".rdata", bytes(2), [])],
                [("_fn", 0, 1, 32, 2), ("_next", 4, 1, 32, 2), ("_g", 0, 2, 0, 2), ("_h", 4, 2, 0, 2)])
        self.assertEqual(o.function_end(o.symbols[2]), 2)
        self.assertEqual(vr.extent(o, o.symbols[4]), 2)


if __name__ == "__main__":
    unittest.main()
