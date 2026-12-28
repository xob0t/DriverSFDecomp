"""Offline checks for the landing gate's single-upload transport."""
import base64
import io
import json
import sys
import tarfile
import tempfile
import unittest
from contextlib import redirect_stdout, redirect_stderr
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import match
import landing_gate
import diagnose


class MatchBatchTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.enter_patch(patch.object(match, "REPO", self.root))
        self.sizes = self.enter_patch(patch.object(match, "load_size_map", return_value={}))
        self.submit = self.enter_patch(patch.object(match, "_submit"))
        self.files = []
        self.results = []
        for i in range(2):
            src = self.root / str(i) / "sample.cpp"
            src.parent.mkdir()
            va = f"0x{0x401000 + i:08X}"
            src.write_text(f"// FUNCTION: DRIVER {va} SIZE 5\n")
            src.with_suffix(".h").write_text(str(i))
            self.files.append(src)
            self.results.append(dict(compile_ok=True, results=[dict(
                va=va, orig_size=5, compiled_size=5, symbol=f"fn{i}",
                status="EXACT MATCH", exact=True, fuzzy_pct=100.0, byte_diffs=0)]))
        shared = self.root / "decomp/include/shared.h"
        shared.parent.mkdir(parents=True)
        shared.write_text("shared")

    def enter_patch(self, p):
        self.addCleanup(p.stop)
        return p.start()

    def test_one_upload_separate_local_headers_and_ordered_failures(self):
        self.results[0] = dict(compile_ok=False, stderr="bad source")
        self.submit.return_value = self.results
        self.assertEqual(match.run_batch(self.files, 12), self.results)
        self.sizes.assert_called_once()
        self.submit.assert_called_once()
        payload = self.submit.call_args.args[1]
        self.assertEqual(payload["jobs"], 12)
        buf = io.BytesIO(base64.b64decode(payload["tar_b64"]))
        with tarfile.open(fileobj=buf, mode="r:gz") as tf:
            self.assertEqual(tf.getnames().count("decomp/include/shared.h"), 1)
            for i, unit in enumerate(payload["units"]):
                self.assertEqual(unit["src_rel"], "src_dir/sample.cpp")
                self.assertEqual(unit["include_dirs"], ["decomp/include", "src_dir"])
                self.assertEqual(tf.extractfile(f"{i}/src_dir/sample.h").read(), str(i).encode())
                self.assertEqual(tf.extractfile(f"{i}/src_dir/sample.cpp").read(), self.files[i].read_bytes())

    def test_match_and_diagnose_honor_explicit_header_priority(self):
        dirs = [self.root / "first", self.root / "second"]
        for directory in dirs:
            directory.mkdir()
            (directory / "shared.h").write_text(directory.name)
        self.submit.return_value = self.results[0]
        for cli in (match, diagnose):
            argv = [cli.__name__, str(self.files[0]), "-I", str(dirs[0]), "--include", str(dirs[1])]
            with self.subTest(cli=cli.__name__), patch.object(sys, "argv", argv), redirect_stdout(io.StringIO()):
                self.assertEqual(cli.main(), 0)
                payload = self.submit.call_args.args[1]
                self.assertEqual(payload["include_dirs"],
                                 ["extra_inc_0", "extra_inc_1", "decomp/include", "src_dir"])
                buf = io.BytesIO(base64.b64decode(payload["tar_b64"]))
                with tarfile.open(fileobj=buf, mode="r:gz") as tf:
                    self.assertEqual([tf.extractfile(f"{d}/shared.h").read()
                                      for d in payload["include_dirs"][:-1]],
                                     [b"first", b"second", b"shared"])

    def test_invalid_include_never_falls_back_to_project_header(self):
        for path in (self.root / "missing", self.files[0]):
            with self.subTest(path=path):
                result = match.run_match(self.files[0], extra_inc=[path])
                self.assertFalse(result["compile_ok"])
                self.assertIn(str(path), result["error"])
        self.submit.assert_not_called()

    def test_missing_or_reordered_output_is_not_a_pass(self):
        for bad in [self.results[:1], self.results[::-1], [self.results[0]] * 2]:
            self.submit.return_value = bad
            with self.assertRaises(ValueError):
                match.run_batch(self.files, 2)

    def test_missing_annotation_rejected_before_upload(self):
        self.files[1].write_text("// unmarked")
        with self.assertRaisesRegex(ValueError, "annotations"):
            match.run_batch(self.files, 2)
        self.submit.assert_not_called()

    def gate(self, *flags):
        with patch.object(landing_gate, "REPO", self.root), \
             patch.object(landing_gate, "DECOMP_SRC", self.root), \
             patch.object(landing_gate, "PROGRESS_FILE", self.root / "progress.json"), \
             patch.object(sys, "argv", ["landing_gate.py", "--update", *flags]), \
             redirect_stdout(io.StringIO()), redirect_stderr(io.StringIO()):
            return landing_gate.main()

    def test_full_fuzzy_mismatch_gets_no_exact_credit(self):
        self.results[0]["results"][0].update(status="MISMATCH", exact=False, byte_diffs=3)
        self.submit.return_value = self.results
        self.assertEqual(self.gate(), 1)
        self.assertEqual(self.gate("--allow-partial"), 0)
        saved = json.loads((self.root / "progress.json").read_bytes())
        self.assertEqual((saved["exact_match_funcs"], saved["exact_match_bytes"]), (1, 5))
        self.assertFalse(saved["functions"]["0x00401000"]["exact"])
        self.assertEqual(saved["functions"]["0x00401000"]["fuzzy_pct"], 100.0)

    def test_full_fuzzy_regression_preserves_prior_exact_record(self):
        self.submit.return_value = self.results
        self.assertEqual(self.gate(), 0)
        progress = self.root / "progress.json"
        original = progress.read_bytes()
        self.results[0]["results"][0].update(status="MISMATCH", exact=False, byte_diffs=3)
        self.assertEqual(self.gate("--allow-partial"), 1)
        self.assertEqual(progress.read_bytes(), original)

    def test_missing_symbol_is_diagnosable_but_not_a_partial_measurement(self):
        row = dict(va="0x00401000", orig_size=5, status="NOT_FOUND", exact=False,
                   fuzzy_pct=0.0, symbol=None, error="No COFF PROC mapped near line 1")
        self.results[0]["results"] = [row]
        self.submit.return_value = self.results
        self.assertEqual(self.gate("--allow-partial"), 1)
        self.assertFalse((self.root / "progress.json").exists())
        self.submit.return_value = self.results[0]
        with patch.object(sys, "argv", ["diagnose.py", str(self.files[0])]), \
             redirect_stdout(io.StringIO()) as stdout:
            self.assertEqual(diagnose.main(), 1)
        self.assertIn("NOT_FOUND", stdout.getvalue())
        self.assertIn(row["error"], stdout.getvalue())

    def test_bad_verdict_cannot_replace_progress_even_with_allow_partial(self):
        original = self.results[0]["results"][0]
        self.submit.return_value = self.results
        progress = self.root / "progress.json"
        progress.write_bytes(b"{}")
        for change in (dict(byte_diffs=3), dict(compiled_size=4), dict(byte_diffs=False),
                       dict(orig_size=4, compiled_size=4), dict(exact="false"),
                       dict(fuzzy_pct=99.9), dict(status="MISMATCH"), dict(symbol=None),
                       dict(exact=False, status="EXACT MATCH", byte_diffs=3)):
            with self.subTest(change=change):
                self.results[0]["results"] = [dict(original, **change)]
                self.assertEqual(self.gate("--allow-partial"), 1)
                self.assertEqual(progress.read_bytes(), b"{}")

    def test_diagnosis_rejects_contradictions_before_printing_exact(self):
        row = self.results[0]["results"][0]
        for change in (dict(byte_diffs=1), dict(byte_diffs=None), dict(exact=False)):
            with self.subTest(change=change), redirect_stdout(io.StringIO()) as output:
                with self.assertRaisesRegex(ValueError, "inconsistent"):
                    diagnose.diagnose_func(dict(row, **change), 2)
                self.assertNotIn("EXACT MATCH", output.getvalue())

    def test_single_upload_rejects_missing_and_inconsistent_results(self):
        row = self.results[0]["results"][0]
        for rows in ([], [row, row], [dict(row, byte_diffs=3)], [dict(row, orig_size=6)],
                     [dict(row, va="0x00401001")], [dict(row, exact=False, byte_diffs=1)]):
            with self.subTest(rows=rows):
                self.submit.return_value = dict(compile_ok=True, results=rows)
                response = match.run_match(self.files[0])
                self.assertFalse(response["compile_ok"])
                self.assertIn("error", response)

    @patch.object(match.time, "sleep")
    def test_retry_uses_the_same_snapshot_only_for_transport_failure(self, sleep):
        self.submit.side_effect = [dict(error="SSH/remote failed (255): lost"), self.results]
        self.assertEqual(match.run_batch(self.files, 2), self.results)
        self.assertEqual(self.submit.call_args_list[0], self.submit.call_args_list[1])
        sleep.assert_called_once()
        self.submit.side_effect = [dict(error="SSH/remote failed (1): verifier error")]
        with self.assertRaisesRegex(RuntimeError, "verifier error"):
            match.run_batch(self.files, 2)


if __name__ == "__main__":
    unittest.main()
