"""In-memory regressions for the source locations and keys used by hygiene warnings."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_decomp_quality as quality


class HygieneTests(unittest.TestCase):
    def test_todo_does_not_claim_an_already_matched_callee(self):
        source = ('#include "tasks.h"\n'
                  '// TODO(match): DRIVER 0x00401000 (calls 0x00402000)\n'
                  '// FUNCTION: DRIVER 0x00402000\n'
                  'void callee() {}\n')
        self.assertEqual(quality.scan("tasks.cpp", source)["todos"], [(2, "0x00401000")])

    def test_todo_accepts_the_same_uppercase_hex_prefix_as_function_markers(self):
        source = "// TODO(match): DRIVER 0X004010ab\n"
        self.assertEqual(quality.scan("tasks.inl", source)["todos"], [(1, "0x004010AB")])

    def test_non_ascii_digit_cannot_alias_a_matched_address(self):
        source = "// TODO(match): DRIVER 0x0040100\uff10\n"
        result = quality.scan("tasks.inl", source)
        self.assertEqual([e["kind"] for e in result["events"]], ["non_ascii"])
        self.assertEqual(result["todos"], [])

    def test_indented_destructor_definition_excludes_explicit_call(self):
        source = ('#include "tasks.h"\n'
                  '    Task::~Task() {}\n'
                  '// FUNCTION: DRIVER 0x00401000\n'
                  'void release(Task *p) { p->Task::~Task(); }\n')
        self.assertEqual(quality.scan("tasks.cpp", source)["dtors"], [(2, "Task")])

    def test_utf8_bom_does_not_hide_a_shared_guard(self):
        source = "\ufeff#ifndef REPLAY_H\n#define REPLAY_H\n#endif\n"
        result = quality.scan("ReplaySystem.h", source)
        self.assertEqual(result["guard"], "REPLAY_H")
        self.assertEqual([e["kind"] for e in result["events"]], ["non_ascii"])

    def test_unrelated_final_endif_cannot_close_an_early_guard(self):
        source = ("#ifndef REPLAY_H\n#define REPLAY_H\n#endif\n"
                  "#if FEATURE\nstruct Replay {};\n#endif\n")
        result = quality.scan("ReplayCore.h", source)
        self.assertEqual([e["kind"] for e in result["events"]], ["guard"])
        self.assertIsNone(result["guard"])

    def test_nested_inactive_branch_and_comments_inside_guard(self):
        source = ("#ifndef REPLAY_H\n#define REPLAY_H\n#if 0\n"
                  "// #endif\n#else\nstruct Replay {};\n#endif\n#endif // REPLAY_H\n")
        result = quality.scan("Replay.h", source)
        self.assertEqual(result["guard"], "REPLAY_H")
        self.assertFalse(result["events"])

    def test_non_ascii_comment_after_unicode_separator_quotes_its_own_line(self):
        comment = "// Implicit destructor \u2014 scalar deleting destructor"
        source = "#pragma once\n// a\u2028b\n" + comment + "\n"
        result = quality.scan("Shield.h", source)
        self.assertEqual([(e["line"], e["text"]) for e in result["events"]
                          if e["kind"] == "non_ascii"], [(2, "// a\u2028b"), (3, comment)])


if __name__ == "__main__":
    unittest.main()
