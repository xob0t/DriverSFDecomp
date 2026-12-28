"""Synthetic LINK transcripts with otherwise consistent names and totals."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ci_compile_link_diag as ci


REFERENCE = "a.obj : error LNK2001: unresolved external symbol _x"
UNRESOLVED = "probe.dll : fatal error LNK1120: 1 unresolved externals"
CONFLICT = r"b.obj : error LNK2005: _f already defined in out\a.obj"
DUPLICATE = "LINK : fatal error LNK1169: one or more multiply defined symbols found"
UNITS = [dict(path=p + ".cpp", object=p + ".obj", coff={}) for p in "ab"]
REFS = {"_x": dict(referrers=["a.cpp"])}
PROVIDERS = {"_f": [dict(path=u["path"], binding="external") for u in UNITS]}


class LinkAgreementTests(unittest.TestCase):
    def test_extra_diagnostic_cannot_disappear_from_a_complete_transcript(self):
        link = dict(exit=96, log=f"{REFERENCE}\n{UNRESOLVED}")
        self.assertEqual([], ci.check_link(link, {}, REFS, UNITS))
        for extra in ("b.obj : Error LNK2001: unresolved external symbol _x",
                      "LINK : fatal error LNK1104"):
            with self.subTest(extra=extra):
                bad = dict(exit=96, log=f"{REFERENCE}\n{extra}\n{UNRESOLVED}")
                self.assertTrue(ci.check_link(bad, {}, REFS, UNITS))

    def test_fatal_code_must_agree_with_worker_exit(self):
        # The worker receives the low byte of the LINK error code.
        for status in (145, -9):
            with self.subTest(status=status):
                link = dict(exit=status, log=f"{REFERENCE}\n{UNRESOLVED}")
                self.assertTrue(ci.check_link(link, {}, REFS, UNITS))
        link = dict(exit=96, log=f"{CONFLICT}\n{DUPLICATE}")
        self.assertTrue(ci.check_link(link, PROVIDERS, {}, UNITS))

    def test_duplicate_peer_cannot_hide_another_diagnostic_in_its_path(self):
        link = dict(exit=145, log=f"{CONFLICT}\n{DUPLICATE}")
        self.assertEqual([], ci.check_link(link, PROVIDERS, {}, UNITS))
        merged = CONFLICT.replace("out", "missing.obj : error LNK2005: _other already defined in out")
        bad = dict(exit=145, log=f"{merged}\n{DUPLICATE}")
        self.assertTrue(ci.check_link(bad, PROVIDERS, {}, UNITS))

    def test_duplicate_fatal_requires_the_duplicate_summary(self):
        link = dict(exit=145, log=f"{CONFLICT}\nLINK : fatal error LNK1169: cannot open file")
        self.assertTrue(ci.check_link(link, PROVIDERS, {}, UNITS))


if __name__ == "__main__":
    unittest.main()
