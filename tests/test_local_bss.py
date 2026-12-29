"""Offline coverage for scopes and bounds of zero-initialized static data."""
import unittest

from test_verify_relocs import DATA, DIR, audit, dword, image, unit, vr


NAME = "?local@?1??Getter@@YAXXZ@4IA"


def record(**updates):
    local = dict(file="test.cpp", symbol=NAME, size=4)
    local.update(updates)
    return dict(name="counter", va=vr.hx(DATA), kind="global", status="confirmed-static", local_bss=local)


def check(*, row=None, symbol=NAME, storage=3, offset=0, size=4, base=DATA, addend=0,
          raw=b"", payload=b"", extra=(), other=False):
    index = vr.Index()
    index.add_record(record() if row is None else row)
    if other:
        index.add_record(dict(name=vr.identifier(NAME), kind="global", va=vr.hx(DATA + 4),
                              status="confirmed-static"))
    obj = unit(dword(addend), [(0, 1, DIR)], [(symbol, offset, 2, 0, storage), *extra],
               extra=[(".bss", payload, [])])
    obj.obj.sections[2].declared_size = size
    pe = image(dword(base + addend))
    pe.sections[".data"] = (DATA, 4096, len(pe.raw), len(raw))
    pe.raw += raw
    result = audit(pe, obj, index=index)
    return result.sites[0]


class LocalBssTests(unittest.TestCase):
    def test_full_and_partial_zero_fill(self):
        for raw in (bytes(4), bytes(2), b""):
            site = check(addend=3, raw=raw)
            self.assertEqual((site.status, site.evidence, site.binding_scope),
                             ("verified", "scoped BSS DB", "test.cpp"))

    def test_exact_tu_decoration_and_linkage_required(self):
        overload = NAME.replace("YAXXZ", "YAXH@Z")
        self.assertEqual(vr.identifier(overload), vr.identifier(NAME))
        for args in (dict(row=record(file="other.cpp")), dict(symbol=overload), dict(storage=2),
                     dict(row=dict(record(), status="hypothesis"))):
            with self.subTest(args=args):
                self.assertEqual(check(**args).status, "unproven")

    def test_section_and_object_must_agree(self):
        for args in (dict(offset=1), dict(size=8), dict(payload=bytes(4)), dict(storage=6),
                     dict(extra=[("_second", 2, 2, 0, 3)])):
            with self.subTest(args=args):
                self.assertEqual(check(**args).status, "failed")

    def test_bad_target_or_initializer(self):
        for args in (dict(addend=4), dict(base=DATA + 4), dict(raw=b"x"),
                     dict(raw=bytes(3) + b"x"), dict(other=True),
                     dict(row=record(size=4097), size=4097)):
            with self.subTest(args=args):
                self.assertEqual(check(**args).status, "failed")

    def test_malformed_or_duplicate_ledger_keys(self):
        for field in (dict(size=True), dict(size=0), dict(file=""), dict(symbol="short"),
                      dict(unknown=True)):
            with self.subTest(field=field), self.assertRaises(ValueError):
                vr.Index().add_record(record(**field))
        index = vr.Index()
        index.add_record(record())
        with self.assertRaises(ValueError):
            index.add_record(dict(record(), va=vr.hx(DATA + 4)))


if __name__ == "__main__":
    unittest.main()
