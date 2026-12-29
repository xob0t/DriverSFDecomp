"""Offline controls for the VC9 library evidence. All object bytes are synthetic."""
from pathlib import Path
import struct
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import verify_crt as crt
from verify_crt import vr


def archive_member(data):
    header = b"/".ljust(48) + str(len(data)).encode().ljust(10) + b"\x60\n"
    return header + data + b"\n" * (len(data) % 2)


class LibraryTests(unittest.TestCase):
    def test_two_indexes_must_agree(self):
        first = archive_member(struct.pack(">II", 1, 180) + b"_f\0")
        for offset, index in [(180, 1), (181, 1), (180, 0)]:
            second = archive_member(struct.pack("<IIIH", 1, offset, 1, index) + b"_f\0")
            archive = b"!<arch>\n" + first + second
            if offset == 180 and index == 1:
                self.assertEqual(crt.providers(archive, ["_f"]), {"_f": 180})
                with self.assertRaises(ValueError):
                    crt.providers(archive, ["_missing"])
            else:
                with self.assertRaises(ValueError):
                    crt.providers(archive, ["_f"])

    def test_complete_placements_include_overlaps(self):
        section = vr.Section(".text", b"aaa", [])
        self.assertEqual(list(crt.placements(b"aaaa", section)), [0, 1])
        section = vr.Section(".text", b"ab1234x", [(2, 0, vr.REL32)])
        self.assertEqual(list(crt.placements(b"ab0000yab0000xab0000", section)), [7])
        section.relocs = [(2, 0, vr.SECREL)]
        with self.assertRaises(ValueError):
            list(crt.placements(b"ab0000x", section))

    def test_internal_offset_addend_and_external_relative_target(self):
        entry = vr.Symbol("_entry", 1, 1, 32, 2)
        other = vr.Symbol("_other", 0, 0, 32, 2)
        section = vr.Section(".text", b"ab" + struct.pack("<II", 3, 2),
                             [(2, 0, vr.DIR32), (6, 1, vr.REL32)])
        obj = vr.Coff.__new__(vr.Coff)
        obj.sections = {1: section}
        obj.symbols = {0: entry, 1: other}
        code = b"ab" + struct.pack("<Ii", 0x1004, -12)
        hit, = crt.candidates(code, 0x1000, obj, entry)
        self.assertEqual(hit["entry"], "0x00001001")
        self.assertEqual(hit["edges"][0]["target"], "0x00000FFC")
        self.assertEqual(list(crt.candidates(code, 0x1001, obj, entry)), [])

    def test_additional_sections_require_one_complete_consistent_placement(self):
        def candidate(entry, target):
            return dict(entry=entry, edges=[dict(name="helper", target=target, addend=0)])

        choices = [candidate("A", "X"), candidate("B", "Y")]
        entries = {"wrapper": dict(fields=1, candidates=choices)}
        with patch.object(crt, "ADDITIONAL", ("wrapper",)):
            resolve = crt.resolve_additional
            self.assertEqual(resolve(entries, {"helper": "Y"}), {"wrapper": "B"})
            for targets in ({}, {"helper": "Z"}, {"helper": "Y", "unused": "Y"}):
                with self.assertRaises(ValueError):
                    resolve(entries, targets)
            choices.append(candidate("C", "Y"))
            with self.assertRaisesRegex(ValueError, "2 consistent placements"):
                resolve(entries, {"helper": "Y"})
            choices[-1]["edges"].clear()
            with self.assertRaisesRegex(ValueError, "incomplete"):
                resolve(entries, {"helper": "Y"})

    def test_copy_and_move_need_distinct_named_wrapper_targets(self):
        def field(name, target, kind=vr.REL32):
            return dict(name=name, target=target, kind=kind, addend=0)

        def at(address, *edges):
            return dict(entry=address, edges=edges)

        names = {"_memcpy": [at("B"), at("A")], "_memmove": [at("A"), at("B")],
                 "_memcpy_s": [at("C", field("_memcpy", "A"))],
                 "_memmove_s": [at("D", field("_memmove", "B"))],
                 "__ftol2_sse": [at("E", field("___sse2_available", "G", vr.DIR32))],
                 "__get_sse2_info": [at("F")],
                 "___sse2_available_init": [at("H", field("__get_sse2_info", "F"),
                                              field("___sse2_available", "G", vr.DIR32))]}
        entries = {name: dict(candidates=items) for name, items in names.items()}
        with patch.object(crt, "NAMES", tuple(names)), patch.object(crt, "PRIMARY", ("_memcpy", "_memmove")):
            self.assertEqual(crt.resolve(entries), {"_memcpy": "A", "_memmove": "B"})
            wrapper = names["_memcpy_s"][0]["edges"][0]
            for change in (dict(target="B"), dict(target="X"), dict(addend=4), dict(kind=vr.DIR32)):
                wrapper.update(field("_memcpy", "A"))
                wrapper.update(change)
                with self.assertRaises(ValueError):
                    crt.resolve(entries)


if __name__ == "__main__":
    unittest.main()
