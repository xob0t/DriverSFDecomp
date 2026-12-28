"""Capture and replay must use one stable set of source files and effective sizes."""
from contextlib import ExitStack, redirect_stderr
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
from test_verify_relocs import CODE, FN, image, obj, vr


class InputTests(unittest.TestCase):
    def setUp(self):
        stack = ExitStack()
        self.addCleanup(stack.close)
        self.root = Path(stack.enter_context(tempfile.TemporaryDirectory())).resolve()
        self.source = self.root / "decomp/src/a.cpp"
        self.source.parent.mkdir(parents=True)
        self.source.write_text("// FUNCTION: DRIVER 0x00401000\nvoid caller() {}\n")
        self.folder = self.root / "capture"
        self.aot = self.root / "index.json"
        self.exports = self.root / "functions.jsonl"
        self.listing = "; File a.cpp\n_caller PROC\n; Line 2\n_caller ENDP\n"
        compiled = obj([(".text", b"\xc3\xcc", [])], [FN])
        stack.enter_context(patch.object(vr, "ROOT", self.root))
        stack.enter_context(patch.object(vr.match, "AOT_INDEX", self.aot))
        stack.enter_context(patch.object(vr.match, "EXPORTS_FUNCS", self.exports))
        stack.enter_context(patch.object(vr, "Image", return_value=image(b"\xc3\x90")))
        stack.enter_context(patch.object(vr, "Coff", return_value=compiled))
        stack.enter_context(patch.object(vr.Index, "load", side_effect=lambda _: vr.Index()))
        self.compile = stack.enter_context(patch.object(vr, "compile_tu", return_value=(b"obj", self.listing)))

    def size(self, value, *, exports=False):
        if exports:
            self.exports.write_text(json.dumps(dict(va=vr.hx(CODE), size=value)))
        else:
            self.aot.write_text(json.dumps(dict(functions={vr.hx(CODE): dict(size=value)})))

    def test_aot_changes_during_capture_are_not_published(self):
        self.size(1)
        def change(_):
            self.size(2)
            return b"obj", self.listing
        self.compile.side_effect = change
        with self.assertRaisesRegex(ValueError, "spans changed"):
            vr.verify([self.source], save_artifacts=self.folder)
        self.assertFalse((self.folder / "manifest.json").exists())

    def test_export_changes_during_replay_are_rejected_without_build(self):
        self.size(1, exports=True)
        vr.verify([self.source], save_artifacts=self.folder)
        self.compile.side_effect = AssertionError("unexpected compilation")
        load = vr.Artifacts.load
        def change(archive, path):
            self.size(2, exports=True)
            return load(archive, path)
        with patch.object(vr.Artifacts, "load", change), self.assertRaisesRegex(ValueError, "spans changed"):
            vr.verify([self.source], offline_artifacts=self.folder)
        self.compile.assert_called_once()

    def test_progress_size_is_fallback_and_explicit_override_wins(self):
        path = self.root / "progress/matches.json"
        path.parent.mkdir()
        path.write_text(json.dumps(dict(functions={vr.hx(CODE): dict(va=vr.hx(CODE), orig_size=1)})))
        self.assertFalse(vr.verify([self.source]).failed(strict=True))
        self.size(2)
        with self.assertRaisesRegex(ValueError, "landed size disagree"):
            vr.verify([self.source])
        self.compile.assert_called_once()
        self.source.write_text(self.source.read_text().replace("0x00401000", "0x00401000 SIZE 1"))
        self.assertFalse(vr.verify([self.source]).failed(strict=True))

    def test_new_source_blocks_default_capture_but_allows_an_explicit_subset(self):
        self.size(1)
        def add_source(_):
            self.source.with_name("b.cpp").write_text("void helper() {}")
            return b"obj", self.listing
        self.compile.side_effect = add_source
        with redirect_stderr(io.StringIO()) as errors:
            self.assertEqual(vr.main(["--save-artifacts", str(self.folder)]), 2)
        self.assertIn("inventory changed", errors.getvalue())
        self.assertFalse((self.folder / "manifest.json").exists())
        self.assertFalse(vr.verify([self.source], save_artifacts=self.root / "subset").failed(strict=True))


if __name__ == "__main__":
    unittest.main()
