"""Offline tests for the ABI report fingerprint."""
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_abi_signatures as abi
from abi_inputs import input_digest


class ABIInputTests(unittest.TestCase):
    files = {
        "decomp/src/unit.cpp": b"void f();\n",
        "decomp/include/detail/a.h": b"void g();\n",
        "types/include/b.h": b"void h();\n",
        "symbols/fields.jsonl": b"\n",
        "symbols/functions.jsonl": b"\n",
        "progress/matches.json": b'{"functions": {}}\n',
    }

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        for name, data in self.files.items():
            path = self.root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)

    def test_json_digest_is_portable(self):
        output = self.root / "abi.json"
        self.assertEqual(abi.main(["--root", str(self.root), "--json", str(output)]), 0)
        digest = json.loads(output.read_text(encoding="utf-8"))["input_digest"]
        self.assertRegex(digest, r"^[0-9a-f]{64}$")
        other = self.root / "other"
        for name, data in reversed(self.files.items()):
            path = other / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data.replace(b"\n", b"\r\n"))
        self.assertEqual(input_digest(other), digest)

    def test_source_and_ledger_contents(self):
        digest = input_digest(self.root)
        for name, data in self.files.items():
            with self.subTest(name=name):
                path = self.root / name
                path.write_bytes(data + b"\n")
                self.assertNotEqual(input_digest(self.root), digest)
                path.write_bytes(data)
        (self.root / "progress/dashboard.json").write_bytes(b"{}")
        self.assertEqual(input_digest(self.root), digest)

    def test_discover_additions_renames_and_removals(self):
        digest = input_digest(self.root)
        for name in ("decomp/src/new.cpp", "decomp/include/detail/new.h", "types/include/new.h"):
            with self.subTest(name=name):
                path = self.root / name
                path.touch()
                added = input_digest(self.root)
                self.assertNotEqual(added, digest)
                moved = path.rename(path.with_stem("renamed"))
                self.assertNotEqual(input_digest(self.root), added)
                moved.unlink()
                self.assertEqual(input_digest(self.root), digest)

    def test_change_during_scan_blocks_publication(self):
        output = self.root / "abi.json"
        with patch.object(abi.Audit, "scan", side_effect=lambda root: (root / "decomp/src/late.cpp").touch()):
            with self.assertRaisesRegex(ValueError, "ABI inputs changed during audit"):
                abi.main(["--root", str(self.root), "--json", str(output)])
        self.assertFalse(output.exists())


if __name__ == "__main__":
    unittest.main()
