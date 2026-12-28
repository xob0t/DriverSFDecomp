"""Offline source and boundary regression tests. No compiler, SSH or game files."""
import contextlib
import io
import json
from pathlib import Path
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_decomp_quality as quality


def sites(text):
    return quality.scan("sample.inl", text + "\n")["events"]


def kinds(text):
    return [s["kind"] for s in sites(text)]


class ScannerTests(unittest.TestCase):
    def test_offset_variants(self):
        for source in (
            "*(T*)((char*)ptr + 0x544);",
            "* (const int *) ( (unsigned char *) this /* field */ +\n (24u) );",
            "reinterpret_cast<Pool<Node *> *>(buffer + 0X10UL);",
            "reinterpret_cast<const int *>(reinterpret_cast<char *>(a) + offset);",
            "((uint8_t*)this)[0x123];",
            "reinterpret_cast<uint32_t const *>(m_data)[-1];",
            "(uintptr_t)this + 0x28;",
            "((std::uintptr_t)this + 32);",
            "(uint32_t)this + 8;",
            "(void*) base + n;",
            "void f(void *base) { return base + n; }",
            "void f() { void *v = get(); v += 3; }",
            "void f() { uint32_t *p = reinterpret_cast<uint32_t *>(self); return p[1]; }",
            "return reinterpret_cast<T *>(&field + 1);",
            "return ((unsigned char *)base + MY_FIELD);",
            "return (int *)(0x40 + base);",
        ):
            with self.subTest(source=source):
                self.assertIn("offset", kinds(source))

    def test_hardcoded_addresses(self):
        for source in ("(void*)0x00FFE400", "*(int *)0x01FF0000u",
                       "reinterpret_cast<Manager *>(0x00401110)",
                       "reinterpret_cast<void (__cdecl *)(int)>(4198400)",
                       "((void (__stdcall *)(int))0x00402000)(n)"):
            with self.subTest(source=source):
                self.assertIn("address", kinds(source))

    def test_ignore_comments_literals_and_legitimate_uses(self):
        source = r'''
        /* volatile; if (false) {} // FUNCTION: DRIVER 0x00401000 SIZE 1 */
        // *((char*)this+4); __declspec(noinline)
        const char *s = "escaped \" _ReadWriteBarrier()";
        const char *t = R"tag(" ((uint8_t*)this)[4])tag";
        void *slots[4];
        void f() {
            void *value = (void *)0;
            int i = 3;
            return reinterpret_cast<Node *>(&slots[i + 1]);
        }
        auto a = static_cast<char *>(pool) + sizeof(Node);
        float x = *reinterpret_cast<float *>(&bits) - 1.0f;
        int y = static_cast<int>(n + 1);
        extern int *g_Flags;
        int printf(const char *, ...);
        '''
        self.assertEqual(kinds(source.strip()), [])
        self.assertEqual(quality.scan("sample.inl", source)["annotations"], [])

    def test_mask_preserves_physical_offsets_and_continued_comments(self):
        self.assertEqual(kinds("int n = 1'000; volatile int v = 2'000;"), ["volatile"])
        for newline in ("\n", "\r\n"):
            with self.subTest(newline=newline):
                marker = "// FUNCTION: DRIVER 0x00401000"
                source = newline.join([
                    "// example \\", "// FUNCTION: DRIVER invalid",
                    "/\\", "*", "// FUNCTION: DRIVER 0x00402000", "*\\", "/",
                    'const auto s = u8R"tag("', "// FUNCTION: DRIVER invalid", ')tag";',
                    'const char *p = "escaped \\" \\', '// FUNCTION: DRIVER invalid";',
                    "int n = 1'000;", "  " + marker, "void f() { volatile int i; }  ", "",
                ])
                code, comments = quality.mask(source)
                self.assertEqual(len(code), len(source))
                self.assertEqual([(i, c) for i, c in enumerate(code) if c in "\r\n"],
                                 [(i, c) for i, c in enumerate(source) if c in "\r\n"])
                self.assertEqual(comments, [(0, "// example \\" + newline + "// FUNCTION: DRIVER invalid"),
                                            (source.index(marker), marker)])
                self.assertEqual(code.index("volatile"), source.index("volatile"))
                result = quality.scan("sample.inl", source)
                self.assertEqual([(a["line"], a["va"]) for a in result["annotations"]],
                                 [(14, "0x00401000")])
                self.assertEqual([(e["line"], e["column"], e["kind"]) for e in result["events"]],
                                 [(15, 12, "volatile"), (15, 29, "whitespace")])

    def test_inactive_branches_cannot_supply_markers_or_sites(self):
        source = """#if (0) /* disabled */
// FUNCTION: DRIVER invalid
#if 1
#include "unused.h"
// FUNCTION: DRIVER 0x00401000 SIZE 42
void ignored() { volatile int x; }
#endif
#elif 1
// FUNCTION: DRIVER 0x00401000
void active() { _ReadBarrier(); }
#else
// TODO(match): 0x00401000
#pragma warning(disable: 4201)
#endif
"""
        code, comments = quality.mask(source)
        self.assertNotIn("ignored", code)
        self.assertEqual(code.index("active"), source.index("active"))
        self.assertEqual(comments, [(source.index("// FUNCTION", source.index("#elif")),
                                     "// FUNCTION: DRIVER 0x00401000")])
        result = quality.scan("sample.inl", source)
        self.assertEqual([a["line"] for a in result["annotations"]], [9])
        self.assertEqual([(e["line"], e["kind"]) for e in result["events"]], [(10, "read")])
        self.assertFalse(result["includes"] or result["todos"])
        self.assertEqual(kinds("#if FEATURE\nvolatile int x;\n#else\n_WriteBarrier();\n#endif"),
                         ["volatile", "write"])

    def test_multiline_block_comments_do_not_end_a_directive(self):
        for nl in ("\n", "\r\n"):
            for suffix, expected in ((" || 1", [3]), ("", [])):
                src = nl.join(["#if 0 /*", "*/" + suffix, "// FUNCTION: DRIVER 0x00401000",
                               "void f() {}", "#endif", ""])
                masked, _ = quality.mask(src)
                self.assertEqual(len(src), len(masked))
                self.assertEqual([a["line"] for a in quality.scan("a.inl", src)["annotations"]], expected)

    def test_line_splicing_precedes_directive_and_string_recognition(self):
        source = "\r\n".join([
            "#if \\", "0", "// FUNCTION: DRIVER invalid", "#endif",
            'const char *s = "word\\\\', '// FUNCTION: DRIVER invalid";',
            "#define EXAMPLE \\", "// FUNCTION: DRIVER 0x00401000", "void unmarked() {}",
            "// FUNCTION: DRIVER 0x00402000", "void active() {}", "",
        ])
        result = quality.scan("sample.inl", source)
        self.assertEqual([(a["line"], a["va"]) for a in result["annotations"]], [(10, "0x00402000")])
        self.assertEqual([(e["line"], e["kind"]) for e in result["events"]], [(8, "annotation")])

    def test_misplaced_markers_do_not_own_a_definition_or_size(self):
        marker = "// FUNCTION: DRIVER 0x00401000 SIZE 12\n"
        for wrong in ("", "\n", "/* comment */\n", '"not a function"\n', "#if 0\nvoid f() {}\n#endif\n",
                      "int x;\n", "int a[sizeof(int)] = {0};\n", "void f();\n", "if (ok) {}\n", "auto fn = []() {};\n",
                      "struct __declspec(align(16)) Data { int n; };\n"):
            with self.subTest(wrong=wrong):
                result = quality.scan("sample.inl", marker + wrong)
                self.assertFalse(result["annotations"])
                self.assertEqual([(e["line"], e["kind"]) for e in result["events"]], [(1, "annotation")])
        result = quality.scan("sample.inl", marker + "// FUNCTION: DRIVER 0x00402000\n"
                              "Foo::Foo(\n    int n) : n(n)\n{}\n")
        self.assertEqual([a["va"] for a in result["annotations"]], ["0x00402000"])
        self.assertEqual([(e["line"], e["kind"]) for e in result["events"]], [(1, "annotation")])

    def test_malformed_and_nonstandalone_markers_still_report_their_own_line(self):
        for marker in ("// FUNCTION: DRIVER 0x0040100G", "// FUNCTION: DRIVER 0x0040100\uff11",
                       "// FUNCTION: DRIVER 0x00401000 SIZE x", "// FUNCTION: DRIVER 0x00401000 trailing",
                       "int x; // FUNCTION: DRIVER 0x00401000", '"text" // FUNCTION: DRIVER 0x00401000'):
            with self.subTest(marker=marker):
                source = '#include "x.h"\r\n' + marker + "\r\nvoid f() {}\r\n"
                result = quality.scan("sample.cpp", source)
                self.assertFalse(result["annotations"])
                self.assertEqual([(e["line"], e["column"], e["kind"]) for e in result["events"]
                                  if e["group"] == "error"], [(2, marker.index("//") + 1, "annotation")])

    def test_every_occurrence_and_locations(self):
        code = """volatile int a; volatile int b;
ReadVolatileU32(a); WriteVolatile(b, 0);
_ReadWriteBarrier(); _ReadBarrier(); _WriteBarrier();
__declspec( noinline ) __forceinline void f() { __assume(x); }
#pragma intrinsic(memcpy)
#pragma optimize("", off)
X::X(int a, ...) { union { int a; float b; } slot; if (false) {} }
void Foo_Extern(); void Foo_Ext(); void Foo_Anchor();
void Foo::ScalarDeletingDtor() {}"""
        result = sites(code)
        self.assertEqual([s["kind"] for s in result], [
            "volatile", "volatile", "helper", "helper", "rw", "read", "write",
            "noinline", "forceinline", "assume", "intrinsic", "optimize",
            "variadic_ctor", "union", "dead", "ipa", "ipa", "ipa", "dtor"])
        self.assertEqual(result[1]["column"], 17)
        self.assertEqual(result[4]["line"], 3)

    def test_hygiene(self):
        events = quality.scan("x.h", "#ifndef X\n#define Y\n#pragma warning(disable: 4201)\n// \u2014  \n#endif")
        self.assertEqual({e["kind"] for e in events["events"]},
                         {"guard", "non_ascii", "warning_disable", "whitespace", "final_newline"})
        self.assertFalse(quality.scan("x.h", "#pragma once\n")["events"])
        self.assertIn("annotation", kinds("// FUNCTION: DRIVER 0x00401000 SIZE x\nvoid f() {}"))
        self.assertIn("header", [e["kind"] for e in quality.scan("x.cpp", "void f() {}\n")["events"]])


class ProbeTests(unittest.TestCase):
    def measure(self, data):
        # Exercise the real path walker with synthetic instructions.
        # The offline suite has neither Capstone nor the target PE as a dependency.
        cs = SimpleNamespace(CS_GRP_RET="ret", CS_GRP_JUMP="jmp", CS_GRP_CALL="call",
                             CS_GRP_BRANCH_RELATIVE="relative", CS_GRP_IRET="iret",
                             CS_GRP_INT="int", CS_OP_IMM="imm", CS_OP_MEM="mem")
        with patch.dict(sys.modules, capstone=cs, pefile=SimpleNamespace()):
            import audit_size_boundaries as probe

        def disasm(buf, pc, count=0):
            while buf:
                name = {0x90: "nop", 0xCC: "int3", 0xC3: "ret", 0xCB: "retf", 0xCF: "iretd",
                        0xEB: "jmp", 0x75: "jne", 0xE0: "loopne", 0xE1: "loope", 0xE2: "loop",
                        0xE3: "jecxz", 0x67: "jcxz", 0xE8: "call", 0xCD: "int", 0x9A: "lcall",
                        0xEA: "ljmp", 0xC7: "xbegin", 0xF4: "hlt"}.get(buf[0])
                if not name:
                    return
                groups = {"ret": ["ret"], "retf": ["ret"], "iretd": ["iret"],
                          "int3": ["int"], "int": ["int"], "lcall": ["call"],
                          "call": ["call", "relative"], "ljmp": ["jmp"],
                          "jmp": ["jmp", "relative"], "jne": ["jmp", "relative"],
                          "xbegin": ["relative", "jmp"]}.get(name, [])
                if name in ("loopne", "loope", "loop", "jecxz", "jcxz"):
                    groups = ["relative"]  # No dependency on a second JUMP tag.
                size = {"call": 5, "jcxz": 3, "lcall": 7, "ljmp": 7, "int": 2,
                        "xbegin": 6}.get(name, 2 if "relative" in groups else 1)
                operands = []
                if "relative" in groups:
                    width = 4 if size >= 5 else 1
                    disp = int.from_bytes(buf[size-width:size], "little", signed=True)
                    operands.append(SimpleNamespace(type="imm", imm=pc + size + disp))
                yield SimpleNamespace(address=pc, size=size, mnemonic=name, op_str="",
                                      group=groups.__contains__, operands=operands)
                if count == 1:
                    return
                buf, pc = buf[size:], pc + size

        pe = SimpleNamespace(OPTIONAL_HEADER=SimpleNamespace(ImageBase=0x400000),
                             get_data=lambda rva, length: data)
        return probe.measure(pe, SimpleNamespace(disasm=disasm), 0x401000)

    def test_relative_loops_follow_both_paths(self):
        for branch in ("e0 0e", "e1 0e", "e2 0e", "e3 0e", "67 e3 0d"):
            head = bytes.fromhex(branch + " c3")
            with self.subTest(branch=branch):
                data = head.ljust(16, b"\x90") + b"\x90\xc3" + b"\xcc" * 14
                self.assertEqual(self.measure(data), {"code": 18, "gap": 16-len(head), "pad": 14})
                with self.assertRaisesRegex(ValueError, "unsupported external branch"):
                    self.measure(head.ljust(16, b"\xcc"))

    def test_loop_over_breakpoint_padding_cannot_certify_short_body(self):
        data = bytes.fromhex("e2 0e c3") + b"\xcc"*13 + b"\x90\xc3" + b"\xcc"*14
        with self.assertRaisesRegex(ValueError, "unexplained gap"):
            self.measure(data)

    def test_near_call_falls_through_and_unsupported_transfers_fail_closed(self):
        self.assertEqual(self.measure(bytes.fromhex("e8 40 00 00 00 c3").ljust(16, b"\xcc")),
                         {"code": 6, "pad": 10})
        # Conditional path ends in a valid ret, so checking only the last
        # instruction cannot catch a far or interrupt return on the other path.
        for op in ("cb", "cf", "cd 80", "9a 00 00 00 00 00 00", "ea 00 00 00 00 00 00",
                   "c7 f8 00 00 00 00", "f4"):
            transfer = bytes.fromhex(op)
            data = bytes([0x75, len(transfer)]) + transfer + b"\xc3"
            with self.subTest(op=op), self.assertRaisesRegex(ValueError, "unsupported"):
                self.measure(data.ljust(16, b"\xcc"))

    def test_debugbreak_resumes_after_fallthrough_or_branch(self):
        # Both release functions jump over the trap and its early return on success.
        self.assertEqual(self.measure(b"\x75\x03\xcc\x90\xc3\xc3" + b"\xcc" * 10),
                         {"code": 6, "pad": 10})
        self.assertEqual(self.measure(b"\xeb\x00\xcc\x90\xc3" + b"\xcc" * 11),
                         {"code": 5, "pad": 11})

    def test_reject_padding_and_invalid_continuations(self):
        for data in (b"\xcc\xc3" + b"\xcc" * 14,  # trap at entry
                     b"\x90\xcc\xcc\xc3" + b"\xcc" * 12,
                     b"\xeb\x00\xcc\xcc\xc3" + b"\xcc" * 11,
                     b"\x90\xcc",  # truncated probe
                     b"\x90\xcc\xff",  # undecodable successor
                     b"\x90" * 15 + b"\xcc\xc3" + b"\xcc" * 15):  # next function
            with self.subTest(data=data), self.assertRaisesRegex(ValueError, "invalid path"):
                self.measure(data)


class AuditTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        for sub in ("decomp/src", "decomp/include", "docs", "builds", "tools", "progress"):
            (self.root / sub).mkdir(parents=True)
        self.src = self.root / "decomp/src/a.cpp"
        self.hdr = self.root / "decomp/include/a.h"
        self.log = self.root / quality.LOG
        self.index = self.root / "index.json"
        self.src.write_text('#include "a.h"\n// FUNCTION: DRIVER 0x00401000\nvoid f() {}\n')
        self.hdr.write_text("#pragma once\n")
        self.record(16)

    def record(self, length):
        row = dict(va="0x00401000", file="decomp/src/a.cpp", exact=True,
                   orig_size=length, compiled_size=length, byte_diffs=0)
        (self.root / "progress/matches.json").write_text(json.dumps({"functions": {row["va"]: row}}))

    def report(self):
        return quality.audit(self.root, self.index)

    def problems(self):
        return {i["kind"] for i in self.report()["issues"]}

    def document(self):
        note = "## Matching notes\n| `0x00401000` | f | `decomp/src/a.cpp` | Ordering |\n"
        self.log.write_text(note + "\n".join(quality.registry(self.report())) + "\n", encoding="utf-8")

    def test_inventory_alone_does_not_replace_a_reason(self):
        self.hdr.write_text("#pragma once\nvolatile int flag;\n")
        self.log.write_text("\n".join(quality.registry(self.report())))
        self.assertEqual(self.problems(), {"undocumented"})

    def test_new_raw_site_in_reviewed_file_is_an_error(self):
        self.hdr.write_text("#pragma once\nint *a = (int*)((char*)p + 8);\n")
        signature = quality.pointer_review_id(self.report()["pointers"], "debt", "old offset")
        self.log.write_text("## Pointer review\n"
                            f"| `decomp/include/a.h` | 2 | debt | `{signature}` | old offset |\n")
        self.assertFalse(self.problems())
        self.hdr.write_text("#pragma once\nint *a = (int*)((char*)p + 12);\n")
        self.assertEqual(self.problems(), {"offset", "review"})

    def test_duplicate_va_across_tus(self):
        self.src.with_name("b.cpp").write_text(self.src.read_text())
        self.assertEqual([(i["file"], i["line"], i["kind"]) for i in self.report()["issues"]],
                         [("decomp/src/b.cpp", 2, "duplicate")])

    def test_duplicate_va_in_one_tu_does_not_replace_first_owner(self):
        self.src.write_text(self.src.read_text() + "// FUNCTION: DRIVER 0x00401000 SIZE 8\nvoid g() {}\n")
        report = self.report()
        self.assertEqual([(i["line"], i["kind"]) for i in report["issues"] if i["kind"] == "duplicate"],
                         [(4, "duplicate")])
        self.assertTrue(any(i["kind"] == "boundary" and "Conflicting SIZE" in i["message"]
                            for i in report["issues"]))
        self.assertEqual(report["totals"]["verified"], 0)
        self.assertEqual(report["counts"]["size"], 1)
        self.assertEqual(report["units"][0]["functions"], 1)
        self.assertFalse(report["units"][0]["sizes"])

    def test_progress_requires_typed_exact_evidence(self):
        self.record(1)  # True compares equal to a one-byte compiled size.
        path = self.root / "progress/matches.json"
        original = path.read_text()
        self.assertFalse(self.problems())
        for field, value in (("exact", "false"), ("exact", 1), ("byte_diffs", False),
                             ("byte_diffs", 0.0), ("compiled_size", True), ("compiled_size", 1.0)):
            with self.subTest(field=field, value=value):
                progress = json.loads(original)
                progress["functions"]["0x00401000"][field] = value
                path.write_text(json.dumps(progress))
                self.assertEqual(self.problems(), {"progress"})

    def test_progress_totals_must_match_records_as_integers(self):
        path = self.root / "progress/matches.json"
        progress = json.loads(path.read_text())
        progress.update(tracked_funcs=1, exact_match_funcs=1, exact_match_bytes=16)
        path.write_text(json.dumps(progress))
        self.assertFalse(self.problems())
        for field, value in (("tracked_funcs", True), ("exact_match_funcs", 1.0),
                             ("exact_match_bytes", 15), ("exact_match_bytes", 16.0)):
            with self.subTest(field=field, value=value):
                path.write_text(json.dumps(progress | {field: value}))
                self.assertEqual(self.problems(), {"progress"})

    def test_invalid_record_does_not_trigger_partial_byte_total(self):
        path = self.root / "progress/matches.json"
        path.write_text(json.dumps({"functions": {"0x00401000": None}, "exact_match_bytes": 16}))
        issues = self.report()["issues"]
        self.assertEqual([(i["kind"], i["file"]) for i in issues], [("progress", "decomp/src/a.cpp")])

    def test_transitive_header_coverage_and_drift(self):
        self.hdr.write_text('#pragma once\n#include "impl.h"\n')
        other = self.hdr.with_name("impl.h")
        other.write_text("#pragma once\nvolatile int flag;\n")
        self.assertIn("undocumented", self.problems())
        self.document()
        self.assertEqual(self.problems(), set())
        other.write_text("#pragma once\nvolatile int different;\n")
        self.assertIn("registry", self.problems())
        other.write_text("#pragma once\n")
        self.assertIn("registry", self.problems())
        other.unlink()
        self.assertIn("include", self.problems())

    def test_opt_in_common_headers_still_scanned(self):
        common = self.hdr.parent / "common"
        common.mkdir()
        header = common / "dsf_base.h"
        header.write_text("#pragma once\nvolatile int word;\n")
        self.assertEqual(self.problems(), set())
        self.assertEqual(self.report()["counts"]["volatile"], 1)
        header.write_text("#pragma once\nint *ptr = (int*)((char*)p + 4);\n")
        self.assertEqual(self.problems(), {"offset"})
        header.write_text("#pragma once\nvolatile int word;\n")
        self.hdr.write_text('#pragma once\n#include "common/dsf_base.h"\n')
        self.assertEqual(self.problems(), {"undocumented"})
        self.hdr.with_name("orphan.h").write_text(header.read_text())
        self.assertIn("orphan", self.problems())

    def test_stale_history(self):
        self.log.write_text("## Matching notes\n| `0x00401010` | `f` | `gone.cpp` | SIZE 0x8 |\n")
        self.assertIn("history", self.problems())
        self.log.write_text("## Matching notes\n| `0x00401000` | `f` | `a.cpp` | __forceinline |\n")
        self.assertEqual(self.problems(), {"history"})

    def test_todo_is_an_advisory_and_not_an_annotation(self):
        self.src.write_text(self.src.read_text() + "// TODO(match): DRIVER 0x00401000\n")
        report = self.report()
        self.assertFalse(report["issues"])
        self.assertEqual(report["hygiene"][0]["kind"], "stale_todo")
        self.assertEqual(report["totals"]["annotations"], 1)

    def test_shared_guard_and_repeated_dtor_are_reported(self):
        self.hdr.write_text("#ifndef DUP\n#define DUP\n#endif\n")
        self.hdr.with_name("b.h").write_text(self.hdr.read_text())
        self.src.write_text(self.src.read_text() + "Foo::~Foo() {}\nFoo::~Foo() {}\n")
        warnings = self.report()["hygiene"]
        self.assertEqual({w["kind"] for w in warnings}, {"shared_guard", "repeated_destructor"})

    def test_unreviewed_pointer_and_untracked_va(self):
        self.hdr.write_text("#pragma once\nint *p = (int*)0x00400100;\n")
        self.src.write_text(self.src.read_text().replace("00401000", "00402000"))
        self.assertEqual(self.problems(), {"address", "progress"})

    def test_bogus_shrink_even_if_progress_and_registry_agree(self):
        self.src.write_text(self.src.read_text().replace("00401000", "00401000 SIZE 0x08"))
        self.record(8)
        self.document()
        self.assertEqual(self.problems(), {"boundary"})  # absent evidence
        (self.root / quality.REMOTE).write_text("probe")
        (self.root / "builds/pc-1.04.json").write_text('{"sha256":"binary"}')
        proof = dict(sha256="binary", probe=quality.digest("probe"),
                     functions={"0x00401000": dict(code=16, pad=0, aot=16)})
        (self.root / quality.PROOF).write_text(json.dumps(proof))
        self.assertEqual(self.problems(), {"boundary"})
        # Replacing only the code size and padding cannot justify a shorter body.
        proof["functions"]["0x00401000"].update(code=8, pad=8)
        (self.root / quality.PROOF).write_text(json.dumps(proof))
        self.assertEqual(self.problems(), {"boundary"})
        proof["functions"]["0x00401000"].update(tail="0x00402000", target_bytes=8)
        (self.root / quality.PROOF).write_text(json.dumps(proof))
        self.assertFalse(self.problems())
        self.index.write_text('{"functions":{"0x00401000":{"size":9}}}')
        self.assertEqual(self.problems(), {"aot", "boundary"})

    def test_table_extent_and_alignment(self):
        row = dict(code=27, table=52, aot=27, pad=0)
        self.assertFalse(quality.boundary_error(80, row))
        self.assertTrue(quality.boundary_error(27, row))
        self.assertTrue(quality.boundary_error(80, dict(row, pad=1)))
        self.assertTrue(quality.boundary_error(4, dict(code=4, table=0, aot=None, pad=12)))
        self.assertFalse(quality.boundary_error(6, dict(code=6, pad=10, aot=None)))

    def test_undeclared_size_must_match_available_aot(self):
        self.index.write_text('{"functions":{"0x00401000":{"size":16}}}')
        self.assertFalse(self.problems())
        for length in (1, 17):
            self.record(length)
            with self.subTest(length=length):
                self.assertEqual(self.problems(), {"aot"})
        self.index.write_text('{"functions":{}}')
        self.assertFalse(self.problems())

    def test_revalidated_snapshot_requires_both_unchanged_files(self):
        self.src.write_text(self.src.read_text().replace("00401000", "00401000 SIZE 16"))
        self.document()
        (self.root / "builds/pc-1.04.json").write_text('{"sha256":"binary"}')
        proof = json.dumps(dict(sha256="binary", probe=quality.digest("old"),
                                functions={"0x00401000": dict(code=16, pad=0, aot=16)}))
        (self.root / quality.PROOF).write_text(proof)
        (self.root / quality.REMOTE).write_text("new")
        with patch.object(quality, "REVALIDATED_SNAPSHOT", (quality.digest("new"), quality.digest(proof))):
            self.assertFalse(self.problems())
            (self.root / quality.REMOTE).write_text("changed")
            with self.assertRaisesRegex(ValueError, "Probe changed"):
                self.report()
            (self.root / quality.REMOTE).write_text("new")
            (self.root / quality.PROOF).write_text(proof.replace('"aot": 16', '"aot": 15'))
            with self.assertRaisesRegex(ValueError, "Probe changed"):
                self.report()

    def test_invalid_proof_arithmetic(self):
        self.assertTrue(quality.boundary_error(4, dict(code=16, table=-12, aot=None, pad=12)))
        for change in (dict(table="0"), dict(table=False), dict(code=0), dict(code=True),
                       dict(aot=-1), dict(aot=0), dict(aot="16"), dict(gap=16), dict(gap=-1),
                       dict(pad=False), dict(tail="0x00402000", target_bytes=-1)):
            with self.subTest(change=change):
                self.assertTrue(quality.boundary_error(16, dict(code=16, pad=0, aot=None) | change))

    def test_cli_modes(self):
        self.hdr.write_text("#pragma once\nvolatile int flag;\n")
        with patch.object(quality, "audit", return_value=self.report()):
            for args in (["--json", "--check"], ["--markdown"], ["--registry"]):
                with self.subTest(args=args), contextlib.redirect_stdout(io.StringIO()) as out:
                    self.assertEqual(quality.main(args), int("--check" in args))
                    if "--json" in args:
                        self.assertEqual(json.loads(out.getvalue())["totals"]["errors"], 1)
                    else:
                        self.assertIn("|", out.getvalue())


if __name__ == "__main__":
    unittest.main()
