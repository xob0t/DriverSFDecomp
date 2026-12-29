"""Dedicated TU-local scalar arrays must match at the declared location."""
import unittest

from test_verify_relocs import DIR, RDATA, audit, capture, dword, image, unit, vr

NAME = "?values@?1??Getter@@YAXXZ@4QBMB"
VALUES = dword(1) + dword(2)


def record(**updates):
    local = dict(file="test.cpp", symbol=NAME, size=8, element_size=4)
    local.update(updates)
    return dict(name="values", va=vr.hx(RDATA), kind="global", status="confirmed-static", local_rdata=local)


def check(*, row=None, symbol=NAME, storage=3, base=RDATA, addend=0, data=VALUES, pe=VALUES,
          others=(), relocs=(), conflict=False):
    index = vr.Index()
    index.add_record(record() if row is None else row)
    if conflict:
        index.add_record(dict(name=vr.identifier(NAME), kind="global", va=vr.hx(RDATA + 4),
                              status="confirmed-static"))
    obj = unit(dword(addend), [(0, 1, DIR)], [(symbol, 0, 2, 0, storage), *others],
               extra=[(".rdata", data, relocs)])
    result = audit(image(dword(base + addend), pe), obj, index=index)
    site = result.sites[0]
    if site.status == "verified":
        capture(result, obj)
    return site


class ReadOnlyTests(unittest.TestCase):
    def test_first_and_last_element(self):
        for offset in (0, 4):
            site = check(addend=offset)
            self.assertEqual((site.status, site.evidence, site.binding_scope),
                             ("verified", "scoped read-only DB", "test.cpp"))

    def test_spelling_and_scope(self):
        overload = NAME.replace("YAXXZ", "YAXH@Z")
        self.assertEqual(vr.identifier(overload), vr.identifier(NAME))
        for args in (dict(row=record(file="other.cpp")), dict(symbol=overload), dict(storage=2),
                     dict(row=dict(record(), status="hypothesis"))):
            with self.subTest(args=args):
                self.assertEqual(check(**args).status, "unproven")

    def test_mismatches(self):
        for args in (dict(addend=1), dict(addend=7), dict(addend=8), dict(storage=6), dict(conflict=True),
                     dict(base=RDATA + 8, pe=VALUES * 2), dict(pe=dword(1) + dword(3)),
                     dict(data=VALUES[:4]), dict(data=VALUES * 2, pe=VALUES * 2),
                     dict(others=[("_tail", 4, 2, 0, 3)]),
                     dict(data=dword(0) * 2, pe=dword(RDATA) * 2, relocs=[(0, 1, DIR)])):
            with self.subTest(args=args):
                self.assertEqual(check(**args).status, "failed")

    def test_bad_metadata(self):
        for update in (dict(element_size=True), dict(element_size=3), dict(size=6), dict(size=0),
                       dict(symbol="short"), dict(file=""), dict(unrelated=True)):
            with self.subTest(update=update), self.assertRaises(ValueError):
                vr.Index().add_record(record(**update))
        index = vr.Index()
        index.add_record(record())
        with self.assertRaises(ValueError):
            index.add_record(record())
        with self.assertRaises(ValueError):
            index.add_record(dict(record(), local_bss=dict(file="test.cpp", symbol=NAME, size=8)))


if __name__ == "__main__":
    unittest.main()
