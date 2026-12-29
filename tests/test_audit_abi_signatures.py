"""Offline ABI regressions. Run with python tests/test_audit_abi_signatures.py."""
import contextlib
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_abi_signatures as abi


def symbol(va, name, signature, ret=None, **kwargs):
    evidence = [] if ret is None else [f"Driver.exe .text 0x{va:08X} verifies {ret}"]
    return dict(va=hex(va), name=name, signature=signature, status="confirmed-static",
                evidence={"static": evidence}, **kwargs)


class TestABI(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        for folder in ("decomp/include", "decomp/src", "types/include", "symbols"):
            (self.root / folder).mkdir(parents=True)
        self.data("functions")
        self.data("fields")

    def write(self, path, source):
        path = self.root / path
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(source, encoding="utf-8")

    def data(self, table, *records):
        self.write(f"symbols/{table}.jsonl", "".join(json.dumps(r) + "\n" for r in records))

    def pair(self, a, b):
        for file, src in [("a", a), ("b", b)]:
            self.write(f"decomp/include/test/{file}.h", src)
            self.write(f"decomp/src/{file}.cpp", f'#include "test/{file}.h"\n')

    def scan(self):
        self.report = abi.audit_repository(self.root)
        self.assertFalse([i for i in self.report["findings"] if i["code"] == "parse"])
        self.confirmed = abi.counts(self.report, "confirmed")
        self.uncertain = abi.counts(self.report, "uncertain")
        self.safe = abi.counts(self.report, "safe")

    def test_anonymous_union_paths_and_pack_order(self):
        self.pair("#pragma pack(push, 4)\nstruct Holder { union { double value; int word; }; };\n"
                  + "\n" * 8 + "#pragma pack(pop)\n", "struct Other {};")
        self.scan()
        events = self.report["alignment"]
        member, = [e for e in events if e["kind"] == "wide"]
        self.assertIn("decomp/include/test/a.h:2:", member["name"])
        self.assertNotIn(str(self.root), member["name"])
        self.assertEqual([e["kind"] for e in events], ["pack", "wide", "pack"])
        rendered = abi.markdown(self.report)
        self.assertLess(rendered.index("pack(push"), rendered.index("pack(pop"))

    def test_review_advice_follows_observed_conflicts(self):
        self.pair('extern "C" int Game_Snprintf(); int Str_CopySafe();',
                  'int Game_Snprintf(); void Str_CopySafe();')
        self.scan()
        focus = abi.markdown(self.report).split("## Integrator priorities")[1].split("## Confirmed")[0]
        self.assertIn("Game_Snprintf", focus)
        self.assertIn("Str_CopySafe", focus)
        self.assertNotIn("int/void split", focus)

    def test_swap_specialization_in_standalone_header(self):
        self.write("decomp/include/Pair.h", """
            #include <utility>
            struct Pair { void swap(Pair &); };
            namespace std {
                template<> inline void swap<Pair>(Pair &a, Pair &b) { a.swap(b); }
            }
        """)
        self.scan()

    def test_cross_tu_conflicting_conventions_and_return(self):
        self.pair("extern int __cdecl f(int); struct A { int g(int); };",
                  "extern void __stdcall f(int); struct A { static int g(int); };")
        self.scan()
        self.assertEqual(self.confirmed, {"calling-convention": 2, "return": 1})
        self.assertIn("decomp/include/test/a.h:1", self.report["findings"][0]["sites"])

    def test_c_symbol_across_namespaces_and_mixed_overloads(self):
        self.pair('namespace A { extern "C" int f(int); } extern "C" int g(int);',
                  'namespace B { extern "C" int f(double); } extern "C" int g(double);')
        self.write("decomp/src/c.cpp", "void g(float);")
        self.scan()
        self.assertEqual(self.confirmed, {"parameter-type": 2})
        self.assertEqual(self.uncertain, {"parameter-type": 1})

    def test_member_specializations_and_distinct_template_families(self):
        self.write("decomp/include/templates.h", """
            struct Factory {
                template<class T> T make();
                template<class T> int read(int) const;
                template<class T> float read(int);
            };
            template<> int Factory::make<int>();
            template<> double Factory::make<double>();
            template<class T> int f(int);
            template<int N> float f(int);
        """)
        self.scan()
        self.assertFalse(self.report["findings"])

    def test_member_template_receiver_affects_stack_and_identity(self):
        self.pair("struct A { template<class T> static void __stdcall fetch(int); };",
                  "struct A { template<class T> void __stdcall fetch(int); };")
        self.data("functions", symbol(0x401000, "A::fetch", "void __stdcall fetch(int)", "ret 4"))
        self.scan()
        self.assertEqual(self.confirmed, {"receiver": 1})
        self.assertCountEqual([s["predicted"] for s in self.report["stack_checks"]], [4, 8])

    def test_static_receiver_and_operator_return_are_concrete_conflicts(self):
        self.pair("struct A { static void __stdcall f(int); int operator<(int); };",
                  "struct A { void __stdcall f(int) const; bool operator<(int); };")
        self.scan()
        self.assertEqual(self.confirmed, {"receiver": 1, "return": 1})

    def test_c_linkage_counts_one_identity_and_detects_storage_collision(self):
        self.pair('namespace A { extern "C" int f(int); } extern "C" int score;',
                  'namespace A { extern "C" float f(int); } extern "C" int score;')
        self.write("decomp/src/c.cpp", 'namespace B { extern "C" int f(int); extern "C" void score(); }')
        self.scan()
        self.assertEqual(self.confirmed, {"return": 1, "symbol-kind": 1})
        self.assertFalse(self.safe)

    def test_template_and_file_local_helpers_have_independent_identities(self):
        self.write("decomp/src/a.cpp", 'extern "C" int f(int); template<class T> double f(int);\n'
                   '// FUNCTION: DRIVER 0x00401000\nstatic void __cdecl local(int) {}')
        self.write("decomp/src/b.cpp", "// FUNCTION: DRIVER 0x00402000\nstatic int __stdcall local(int) { return 0; }")
        self.scan()
        self.assertEqual(self.uncertain, {"missing-symbol": 2})
        self.assertFalse(self.confirmed)

    def test_actual_tu_visibility_and_conditional_parameter_variants(self):
        self.write("decomp/include/a.h", "void f(int); void h(int);")
        self.write("decomp/include/b.h", "void f(double); void h(double);")
        self.write("decomp/include/config.h", "void g(TYPE);")
        self.write("decomp/src/a.cpp", '#include "a.h"\n#include "b.h"\n#define TYPE int\n#include "config.h"')
        self.write("decomp/src/b.cpp", '#define TYPE double\n#include "config.h"\nvoid h(float);')
        self.scan()
        self.assertEqual(self.uncertain, {"parameter-type": 2})
        self.assertEqual([i["name"] for i in self.report["findings"]], ["g", "h"])

    def test_marked_overload_does_not_hide_name_only_mismatch(self):
        self.write("decomp/src/f.cpp", "// FUNCTION: DRIVER 0x00401000\n"
                   "void __stdcall fetch(int) {}\nextern void __stdcall fetch(double);")
        self.data("functions", symbol(0x401000, "fetch", "void __stdcall fetch(int)", "ret 4"))
        self.scan()
        self.assertEqual(self.uncertain, {"symbol-signature": 1, "stack-cleanup": 1})
        self.assertFalse(self.confirmed)
        self.assertCountEqual([(r["join"], r["predicted"]) for r in self.report["stack_checks"]],
                              [("va", 4), ("name", 8)])

    def test_receiver_and_qualifier_overloads_are_separate_evidence(self):
        self.pair("struct A { static void __stdcall f(int); void __stdcall g(int) const; };",
                  "struct A { void __stdcall f(int); void __cdecl g(int); };")
        self.scan()
        self.assertEqual(self.confirmed, {"receiver": 1})
        self.assertEqual(self.uncertain, {"method-cv": 1, "calling-convention": 1})

    def test_weak_third_declaration_cannot_erase_concrete_conflicts(self):
        for file, t in (("a", "A"), ("b", "B"), ("c", "void")):
            self.write(f"decomp/src/{file}.cpp",
                       f'struct A; struct B; {t} *f(int); extern {t} *global; extern "C" void g({t}*);')
        self.scan()
        self.assertEqual(self.confirmed, {"return": 1, "global-type": 1, "parameter-type": 1})

    def test_pointer_to_array_dimensions_are_part_of_global_type(self):
        self.pair("extern int (*table)[3]; extern int data[][2];",
                  "extern int (*table)[4]; extern int data[3][2];")
        self.scan()
        self.assertEqual(self.confirmed, {"global-type": 1})
        self.assertEqual(self.report["findings"][0]["name"], "table")

    def test_same_va_different_names(self):
        self.write("decomp/src/a.cpp", "// FUNCTION: DRIVER 0x00401000\nint __fastcall first(int) { return 0; }")
        self.write("decomp/src/b.cpp", "// alternate\n// FUNCTION: DRIVER 0x00401000 SIZE 0x08\n"
                   "void __stdcall other(int, float) {}")
        self.data("functions", symbol(0x401000, "first", "int __fastcall first(int n)"))
        self.scan()
        self.assertEqual(self.confirmed, {"calling-convention": 1, "return": 1, "parameter-count": 1})
        self.assertEqual(self.uncertain["symbol-convention"], 1)
        self.assertEqual(self.report["counts"]["marked_joins"], 2)

    def test_multiline_linkage_callbacks_and_parameters(self):
        self.pair('extern "C" {\n int a(int x, float y);\n int b(int);\n}\nextern void cb(void (__cdecl *)(int, int));',
                  'extern "C" int a(int, double);\nextern "C" int b(int, int);\n'
                  'extern "C" void cb(void (__cdecl *fn)(int, int));')
        self.scan()
        self.assertEqual(self.confirmed, {"linkage": 1, "parameter-type": 1, "parameter-count": 1})

    def test_compatible_aliases_static_helpers_overloads_and_namespaces(self):
        self.pair("typedef int Id; extern int f(const Id); static void local(int); "
                  "namespace one { extern int g(int); } struct A { int m(int); void m(float); };",
                  "extern int f(int x); static float local(int); "
                  "namespace two { extern float g(int); } struct A { int m(int x); };")
        self.scan()
        self.assertFalse(self.confirmed)
        self.assertFalse(self.uncertain)
        self.assertEqual(self.safe["function"], 1)

    def test_unverified_overloads_and_placeholder_do_not_fail(self):
        self.pair("struct Obj; extern int f(void*); extern void g(int); extern void h(double);",
                  "struct Obj; extern int f(Obj*); extern void g(int, int); extern void h(int);")
        self.scan()
        self.assertFalse(self.confirmed)
        self.assertEqual(self.uncertain, {"placeholder": 1, "parameter-count": 1, "parameter-type": 1})
        self.assertFalse(self.safe)

    def test_global_type_size_and_block_scope_extern(self):
        self.pair("extern int g_a; extern double g_b[2]; extern int g_same; "
                  "inline int get() { extern int g_local; return g_local; }",
                  "extern float g_a; extern double g_b[3]; extern int g_same; extern char g_local;")
        self.scan()
        self.assertEqual(self.confirmed, {"global-type": 1, "global-size": 2})
        self.assertEqual(self.safe["global"], 1)

    def test_block_externs_use_each_including_translation_unit(self):
        self.write("decomp/include/helper.h", """
            #ifdef WIDE
            typedef double Value;
            #else
            typedef int Value;
            #endif
            inline void helper() { extern Value f(int); extern Value data; extern void g(int); }
        """)
        self.write("decomp/src/a.cpp", '#define WIDE\n#include "helper.h"\nvoid g(double);')
        self.write("decomp/src/b.cpp", '#include "helper.h"')
        self.scan()
        self.assertEqual(self.confirmed, {"return": 1, "global-size": 1})
        self.assertFalse(self.uncertain)

    def test_block_extern_recovery_reparses_only_affected_tus_once(self):
        self.write("decomp/include/helper.h",
                   "#ifdef ENABLED\ninline void h() { extern int f(int); }\n#endif")
        self.write("decomp/src/a.cpp", '#include "helper.h"\n#define ENABLED\n#include "helper.h"\n'
                   'extern "C" void other() {}')
        self.write("decomp/src/b.cpp", '#include "helper.h"\nextern double f(int);')
        with patch.object(abi.ci.Index, "parse", autospec=True, side_effect=abi.ci.Index.parse) as parse:
            self.scan()
        self.assertEqual(self.confirmed, {"return": 1})
        self.assertCountEqual([Path(c.args[1]).name for c in parse.call_args_list], ["a.cpp", "a.cpp", "b.cpp"])

    def test_unmarked_extern_definitions_are_not_consolidation_candidates(self):
        self.write("decomp/src/a.cpp", 'extern "C" int f(int x) { return x; }\n'
                   'extern "C" int decl(int); extern int mixed(int);')
        self.write("decomp/src/b.cpp", '#define DEF(name) extern "C" int name(int) { return 0; }\nDEF(f);\n'
                   'extern "C" int decl(int); extern int mixed(int) { return 0; }')
        self.write("decomp/src/c.cpp", 'extern "C" int f(int);')
        self.scan()
        self.assertEqual(self.report["counts"]["functions"], 7)
        self.assertEqual([i["name"] for i in self.report["findings"] if i["level"] == "safe"], ["decl"])

    def test_incomplete_array_and_weak_global(self):
        self.pair("extern int g_x[]; extern void *g_y;", "struct A; extern int g_x[5]; extern A *g_y;")
        self.scan()
        self.assertFalse(self.confirmed)
        self.assertEqual(self.uncertain["global-type"], 1)
        self.assertFalse(self.safe)

    def test_global_language_linkage_is_part_of_identity(self):
        self.pair('extern "C" int g_count; extern "C" float g_speed;',
                  'extern "C" int g_count; extern float g_speed;')
        self.scan()
        self.assertEqual(self.confirmed, {"global-linkage": 1})
        self.assertEqual(self.safe["global"], 1)

    def test_global_c_symbol_crosses_namespace_boundaries(self):
        self.pair('namespace A { extern "C" int count; extern int separate; } extern "C" int total;',
                  'namespace B { extern "C" double count; extern float separate; } extern "C" int total;')
        self.write("decomp/src/c.cpp", 'namespace C { extern "C" float total; }')
        self.scan()
        self.assertEqual(self.confirmed, {"global-size": 1, "global-type": 1})
        self.assertFalse(self.safe)

    def test_namespaced_c_does_not_merge_with_unrelated_cpp(self):
        self.pair('namespace A { extern "C" int count; }', 'extern double count;')
        self.scan()
        self.assertFalse(self.report["findings"])

    def test_x86_global_reference_storage(self):
        self.pair("extern double &ref;", "extern int &ref;")
        self.scan()
        self.assertEqual(self.confirmed, {"global-type": 1})
        self.assertEqual(self.report["findings"][0]["detail"], "double& (4 B) vs int& (4 B)")

    def test_global_definition_vs_declaration(self):
        self.write("decomp/src/a.cpp", 'extern "C" int g_score; extern int g_ok; static int g_private;')
        self.write("decomp/src/b.cpp", 'extern "C" { double g_score=1; } int g_ok=2; static double g_private;')
        self.scan()
        self.assertEqual(self.confirmed, {"global-size": 1})
        self.assertEqual(self.report["findings"][0]["name"], "g_score")
        self.assertFalse(self.safe)

    def test_dependent_static_member_is_not_global_storage(self):
        self.pair("template<class T> struct List { static T g_Head; };", "extern double g_Head;")
        self.scan()
        self.assertEqual(self.report["counts"]["globals"], 1)
        self.assertFalse(self.report["findings"])

    def test_external_storage_does_not_require_a_naming_prefix(self):
        self.pair("extern float score;", "unsigned score = 0;")
        self.scan()
        self.assertEqual(self.confirmed, {"global-type": 1})

    def test_macro_parameterized_shared_declarations(self):
        self.write("decomp/include/shared.h", 'extern "C" TYPE f(TYPE);\nextern TYPE g_value;\n'
                   'struct View { TYPE method(); };')
        for name, spelling in (("a", "int"), ("b", "double"), ("c", "int")):
            self.write(f"decomp/src/{name}.cpp", f'#define TYPE {spelling}\n#include "shared.h"\n')
        self.scan()
        self.assertEqual(self.confirmed, {"return": 2, "parameter-type": 1, "global-size": 1})
        self.assertEqual(self.report["counts"]["functions"], 4)
        self.assertEqual(self.report["counts"]["globals"], 2)

    def test_preprocessor_skips_inactive_pack_directives(self):
        self.write("decomp/include/shared.h", """
            #if 0
            #pragma pack(push, 1)
            #if 1
            #pragma pack(2)
            #endif
            #else
            #pragma pack(push, 4)
            #endif
            struct X { int a; };
            #pragma pack(pop)
        """)
        self.write("decomp/src/a.cpp", '#include "shared.h"\n#if 0\n#pragma pack(push, 1)\n#endif\n')
        self.write("decomp/src/b.cpp", '#include "shared.h"\n')
        self.scan()
        self.assertFalse(self.confirmed)
        self.assertCountEqual([e["value"] for e in self.report["alignment"]], ["push, 4", "pop"])

    def test_function_type_decays_arrays_but_preserves_array_references(self):
        self.pair('extern "C" void a(int data[10], const int *const p); extern "C" void b(int (&r)[10]);',
                  'extern "C" void a(int *data, const int *p); extern "C" void b(int (&r)[12]);')
        self.scan()
        self.assertEqual(self.confirmed, {"parameter-type": 1})
        self.assertEqual(self.safe["function"], 1)

    def test_unbalanced_pack_named_restore_and_plain_leak(self):
        self.pair("#pragma pack(push, start, 1)\n#pragma pack(push, 2)\n#pragma pack(pop, start)\n"
                  "#pragma pack(pop)\n", "#pragma pack(push, 4)\nstruct A { int n; };\n")
        self.write("types/include/leak.h", "#pragma pack(1)\n")
        self.scan()
        self.assertEqual(self.confirmed, {"pack-pop": 1, "pack-push": 1, "pack-leak": 1})
        self.assertEqual(self.report["counts"]["pack"], 6)

    def test_wide_fields_alignment_shift_and_field_db(self):
        self.write("types/include/packet.h", "#include <stdint.h>\n"
                   "// #pragma pack(push, 1)\n/* __declspec(align(16)) */\n"
                   "struct __declspec(align(16)) Entry { int x; double time; };\n"
                   "#pragma pack(push, 1)\nstruct Packet { char tag; uint64_t m_timeStamp; };\n#pragma pack(pop)\n")
        self.data("fields", dict(struct_name="dsf_Packet", name="time_stamp", offset="0x8", size=8))
        self.scan()
        self.assertFalse(self.confirmed)
        self.assertEqual(self.uncertain, {"packed-wide": 1, "field-layout": 1})
        for name, count in dict(pack=2, align=1, wide=2, wide_padding=1, field_joins=1).items():
            self.assertEqual(self.report["counts"][name], count, name)
        self.assertIn("symbols/fields.jsonl:1", self.report["findings"][0]["sites"])

    def test_malformed_field_evidence_cannot_join_or_truncate(self):
        self.write("decomp/include/view.h", "struct View { int count; };")
        row = dict(struct_name="View", name="count", offset=0, size=4)
        self.data("fields", *(dict(row, **change) for change in (
            dict(offset=False), dict(offset=0.5), dict(size=4.1), dict(size=-4), dict(name=None))))
        report = abi.audit_repository(self.root)
        self.assertEqual(report["codes"], {"parse": 5})
        self.assertFalse(report["counts"].get("field_joins"))

    def test_adjacent_ledger_rows_explain_boundaries_without_clearing_width_finding(self):
        self.write("decomp/include/view.h", "struct List { int items[2]; int count; }; "
                   "struct View { int tag; List m_values; };")
        first = dict(struct_name="View", name="values", offset=4, size=8, status="confirmed-static")
        last = dict(first, name="count", offset=12, size=4)
        self.data("fields", first, last)
        self.scan()
        self.assertEqual(self.uncertain, {"field-layout": 1})
        self.assertEqual(self.report["findings"][0]["field_parts"], [
            dict(member="items", symbol="values", site="symbols/fields.jsonl:1", offset=4, size=8),
            dict(member="count", symbol="count", site="symbols/fields.jsonl:2", offset=12, size=4)])
        for records in [(first,), (first, last, last), (first, dict(last, status="hypothesis")),
                        (first, dict(last, offset=13)), (first, dict(last, struct_name="dsf_View")),
                        (dict(first, size=4), dict(last, offset=8, size=8)),
                        (first, last, dict(last, name="overlap", offset=2))]:
            with self.subTest(records=records):
                self.data("fields", *records)
                self.scan()
                self.assertEqual(self.uncertain, {"field-layout": 1})
                self.assertNotIn("field_parts", self.report["findings"][0])

    def test_field_array_count_boundary_and_physical_slots_are_separate_reviews(self):
        self.write("decomp/include/view.h", """#include <stdint.h>
struct HighLevelAIRoute;
struct Requests { HighLevelAIRoute *m_items[25]; uint32_t m_count; };
struct HighLevelAIRouteManager { void **vft; Requests m_activeRequests; };
struct CameraSplineNode { float data[20]; };
struct Nodes { uint8_t m_rawNodes[100 * sizeof(CameraSplineNode)]; uint32_t m_count; };
struct CameraSceneManager { char pad[0x254]; Nodes m_splineNodes; };
""")
        routes = dict(struct_name="dsf_HighLevelAIRouteManager", status="confirmed-static")
        camera = dict(struct_name="dsf_CameraSceneManager", status="confirmed-runtime")
        self.data("fields",
                  dict(routes, name="active_requests", offset=4, size=96, type="dsf_HighLevelAIRoute *[24]"),
                  dict(routes, name="active_count", offset="0x64", size=4, type="uint32_t"),
                  dict(camera, name="spline_node_count", offset="0x2194", size=4, type="uint32_t"),
                  dict(camera, name="spline_nodes", offset="0x254", size=7920, type="dsf_CameraSplineNode[99]"))
        self.scan()
        self.assertEqual(self.uncertain, {"field-layout": 2})
        self.assertEqual(self.report["counts"]["field_size_mismatches"], 2)
        self.assertEqual(self.report["counts"]["field_array"], 2)
        nodes, requests = self.report["findings"]
        self.assertNotIn("field_parts", requests)
        self.assertNotIn("field_parts", nodes)
        self.assertEqual(requests["sites"], ["decomp/include/view.h:4", "symbols/fields.jsonl:1"])
        self.assertEqual(requests["field_array"], dict(
            kind="count-offset-mismatch", owner=routes["struct_name"], stride=4,
            source_slots=25, ledger_slots=24, source_count_offset=0x68, ledger_count_offset=0x64,
            array_symbol="active_requests", array_site="symbols/fields.jsonl:1",
            count_symbol="active_count", count_site="symbols/fields.jsonl:2"))
        self.assertEqual(nodes["sites"], ["decomp/include/view.h:7", "symbols/fields.jsonl:4"])
        self.assertEqual(nodes["field_array"], dict(
            kind="capacity-mismatch", owner=camera["struct_name"], stride=80,
            source_slots=100, ledger_slots=99, source_count_offset=0x2194, ledger_count_offset=0x2194,
            array_symbol="spline_nodes", array_site="symbols/fields.jsonl:4",
            count_symbol="spline_node_count", count_site="symbols/fields.jsonl:3"))
        review = abi.markdown(self.report).split("### Array storage and trailing counts")[1]
        self.assertIn("25 slots of 4 bytes in the header. The ledger lists 24 slots.", review)
        self.assertIn("at `+0x68` in the header and `+0x64` in the ledger", review)
        self.assertIn("100 slots of 80 bytes in the header. The ledger lists 99 slots.", review)
        self.assertIn("Both counts start at `+0x2194`.", review)
        for line in range(1, 5):
            self.assertIn(f"symbols/fields.jsonl:{line}", review)

    def test_field_array_requires_explicit_unambiguous_metadata_from_one_owner(self):
        self.write("decomp/include/view.h", "struct HighLevelAIRoute; "
                   "struct Requests { HighLevelAIRoute *items[25]; unsigned count; }; "
                   "struct HighLevelAIRouteManager { int pad; Requests m_activeRequests; };")
        array = dict(struct_name="dsf_HighLevelAIRouteManager", name="active_requests", offset=4,
                     size=96, type="dsf_HighLevelAIRoute *[24]", status="confirmed-static")
        count = dict(array, name="active_count", offset=0x64, size=4, type="uint32_t")
        for records in [
                (array,), (array, count, count), (array, dict(count, struct_name="HighLevelAIRouteManager")),
                (dict(array, status="hypothesis"), count), (array, dict(count, status="hypothesis")),
                (array, dict(count, name="unrelated_count")), (array, dict(count, type="float")),
                (array, dict(count, offset=0x65)), (array, dict(count, size=2)),
                (dict(array, type=None), count), (dict(array, type="void *[]"), count),
                (dict(array, type="dsf_HighLevelAIRoute *[12]"), count),
                (dict(array, type="dsf_HighLevelAIRoute *[24][1]"), count),
                (dict(array, type="dsf_Other *[24]"), count),
                (array, count, dict(count, offset=0x6C)),
                (array, count, dict(count, name="other", offset=0x68))]:
            with self.subTest(records=records):
                self.data("fields", *records)
                self.scan()
                self.assertEqual(self.uncertain, {"field-layout": 1})
                self.assertNotIn("field_array", self.report["findings"][0])
        self.data("fields", array, count, dict(array, offset=0x70))
        self.scan()
        self.assertEqual(self.uncertain, {"field-layout": 2})
        self.assertFalse(any("field_array" in i for i in self.report["findings"]))
        self.data("fields", array, count, dict(count, name="other", offset=0x6C),
                  dict(count, struct_name="HighLevelAIRouteManager", offset=0x6C))
        self.scan()
        self.assertEqual(self.report["counts"]["field_array"], 1)
        self.data("fields", dict(array, type="dsf_HighLevelAIRoute *[25]", size=100), dict(count, offset=0x68))
        self.scan()
        self.assertEqual(self.report["counts"]["field_parts"], 1)
        self.assertNotIn("field_array", self.report["findings"][0])

    def test_field_array_requires_typed_storage_and_a_trailing_integer_count(self):
        camera = dict(struct_name="dsf_CameraSceneManager", status="confirmed-static")
        self.data("fields",
                  dict(camera, name="spline_nodes", offset=0, size=7920, type="dsf_CameraSplineNode[99]"),
                  dict(camera, name="spline_node_count", offset=8000, size=4, type="uint32_t"))
        for members in ("unsigned char raw[8000]; unsigned count;",
                        "unsigned char raw[100 * sizeof(Other)]; unsigned count;",
                        "unsigned char raw[2000 * sizeof(CameraSplineNode *)]; unsigned count;",
                        "unsigned char raw[100 * sizeof(CameraSplineNode[1])]; unsigned count;",
                        "unsigned char raw[8000 + 0 * sizeof(CameraSplineNode)]; unsigned count;",
                        "unsigned char raw[7920 + sizeof(CameraSplineNode)]; unsigned count;",
                        "unsigned char raw[100][80]; unsigned count;",
                        "CameraSplineNode nodes[100][1]; unsigned count;",
                        "Other nodes[100]; unsigned count;",
                        "CameraSplineNode nodes[100]; unsigned flags;",
                        "CameraSplineNode nodes[100]; float count;",
                        "CameraSplineNode nodes[100]; unsigned count : 32;",
                        "CameraSplineNode nodes[100]; unsigned count; unsigned extra;"):
            with self.subTest(members=members):
                self.write("decomp/include/view.h", "struct CameraSplineNode { float data[20]; }; "
                           "struct Other { float data[20]; }; struct Nodes { " + members + " }; "
                           "struct CameraSceneManager { Nodes m_splineNodes; };")
                self.scan()
                self.assertEqual(self.uncertain, {"field-layout": 1})
                self.assertNotIn("field_array", self.report["findings"][0])

    def test_field_array_checks_the_record_stride_for_typed_and_raw_storage(self):
        camera = dict(struct_name="dsf_CameraSceneManager", status="confirmed-static")
        self.data("fields",
                  dict(camera, name="spline_nodes", offset=0, size=7920, type="dsf_CameraSplineNode[99]"),
                  dict(camera, name="spline_node_count", offset=8000, size=4, type="uint32_t"))
        for size, slots in [(80, 100), (40, 200)]:
            for storage in (f"CameraSplineNode nodes[{slots}];",
                            f"unsigned char raw[sizeof(CameraSplineNode) * {slots}];"):
                with self.subTest(size=size, storage=storage):
                    self.write("decomp/include/view.h", f"struct CameraSplineNode {{ char data[{size}]; }}; "
                               "struct Nodes { " + storage + " unsigned count; }; "
                               "struct CameraSceneManager { Nodes m_splineNodes; };")
                    self.scan()
                    self.assertEqual(self.uncertain, {"field-layout": 1})
                    self.assertEqual("field_array" in self.report["findings"][0], size == 80)

    def test_field_spelling_separates_distinct_slots(self):
        self.write("types/include/view.h", "struct dsf_View { int one_shot; short oneShot; };")
        self.write("decomp/include/view.h", "struct View { int pad; short m_oneShot; };")
        self.data("fields", dict(struct_name="View", name="one_shot", offset=0, size=4),
                  dict(struct_name="View", name="oneShot", offset=4, size=2))
        self.scan()
        self.assertEqual(self.report["counts"]["field_joins"], 3)
        self.assertFalse(self.report["findings"])

    def test_field_collision_preserves_wrong_offsets_and_widths(self):
        self.write("decomp/include/view.h", "struct View { int m_dataSize; };")
        self.data("fields", dict(struct_name="View", name="data_size", offset=4, size=4),
                  dict(struct_name="View", name="dataSize", offset=8, size=4),
                  dict(struct_name="View", name="dataSize", offset=0, size=2),
                  dict(struct_name="View", name="dataSize", offset=0, size=4))
        self.scan()
        self.assertEqual(self.report["counts"]["field_joins"], 3)
        self.assertEqual(self.uncertain, {"field-layout": 2})
        self.assertEqual(self.report["counts"]["field_offset_mismatches"], 1)
        self.assertEqual(self.report["counts"]["field_size_mismatches"], 1)
        self.assertEqual([i["sites"] for i in self.report["findings"]],
                         [["decomp/include/view.h:1", f"symbols/fields.jsonl:{n}"] for n in (2, 3)])

    def test_field_spelling_cannot_hide_same_slot_or_other_owner_evidence(self):
        self.write("decomp/include/view.h", "struct View { int m_dataSize; };")
        self.data("fields", dict(struct_name="View", name="dataSize", offset=0, size=4),
                  dict(struct_name="View", name="data_size", offset=0, size=2),
                  dict(struct_name="dsf_View", name="data_size", offset=8, size=None))
        self.scan()
        self.assertEqual(self.report["counts"]["field_joins"], 3)
        self.assertEqual(self.uncertain, {"field-layout": 2})
        self.assertEqual([i["sites"][-1] for i in self.report["findings"]],
                         ["symbols/fields.jsonl:2", "symbols/fields.jsonl:3"])

    def test_field_collision_in_source_and_ambiguous_fallback(self):
        self.write("decomp/include/view.h", "struct View { int slot_id; short slotId; int m_DataSize; };")
        self.data("fields", dict(struct_name="View", name="slotId", offset=4, size=2),
                  dict(struct_name="View", name="data_size", offset=8, size=4),
                  dict(struct_name="View", name="dataSize", offset=4, size=4))
        self.scan()
        self.assertEqual(self.report["counts"]["field_joins"], 3)
        self.assertEqual(self.uncertain, {"field-layout": 1})
        self.assertEqual(self.report["findings"][0]["name"], "View.m_DataSize")

    def test_field_prefix_belongs_to_record_not_namespace(self):
        self.write("decomp/include/view.h", "namespace dsf_Net { struct View { int id; }; }\n"
                   "namespace Net { struct dsf_View { int id; }; struct View { short id; }; }")
        self.data("fields", dict(struct_name="Net::View", name="id", offset=0, size=4))
        self.scan()
        self.assertEqual(self.report["counts"]["field_joins"], 1)
        self.assertEqual(self.uncertain, {"field-layout": 1})
        self.assertEqual(self.report["findings"][0]["name"], "Net::View.id")

    def test_field_key_preserves_enclosing_record_and_template_argument(self):
        self.assertEqual(abi.field_key("dsf_Outer<int>::dsf_View<Net::dsf_Item<int>>", "m_id"),
                         ("dsf_Outer<int>::dsf_View<Net::dsf_Item<int>>", "id"))

    def test_field_reference_width_is_x86_storage(self):
        self.write("decomp/include/view.h", """
            struct Opaque;
            typedef double &Ref;
            struct View { char &a; Ref b; Opaque &c; int (&d)[3]; char tail; };
        """)
        rows = [("a", 0, 4), ("b", 4, 4), ("c", 8, 4), ("d", 12, 4), ("tail", 16, 1), ("d", 12, 12)]
        self.data("fields", *(dict(struct_name="View", name=f, offset=o, size=n) for f, o, n in rows))
        self.scan()
        self.assertEqual(self.report["counts"]["field_joins"], len(rows))
        self.assertEqual(self.uncertain, {"field-layout": 1})
        self.assertEqual(self.report["findings"][0]["detail"], "offset/size 0xc/4 vs database 0xc/12")

    def test_header_under_two_pack_contexts(self):
        self.write("decomp/include/shared.h", "struct Shared { char a; double value; };")
        self.write("decomp/src/a.cpp", '#include "shared.h"\n')
        self.write("decomp/src/b.cpp", '#pragma pack(push, 2)\n#include "shared.h"\n#pragma pack(pop)\n')
        self.scan()
        self.assertEqual(self.confirmed["alignment"], 1)
        self.assertEqual(self.uncertain["packed-wide"], 1)

    def test_pack_context_changes_size_or_member_only(self):
        self.write("decomp/include/shared.h", """
            struct __declspec(align(8)) S {char x; int y; char z;};
            struct __declspec(align(8)) SameSize {char x; int y;};
        """)
        self.write("decomp/src/a.cpp", '#include "shared.h"\n')
        self.write("decomp/src/b.cpp", '#pragma pack(push, 1)\n#include "shared.h"\n#pragma pack(pop)\n')
        self.data("fields", dict(struct_name="SameSize", name="y", offset=4, size=4))
        self.scan()
        self.assertEqual(self.confirmed["alignment"], 2)
        self.assertEqual(self.uncertain["field-layout"], 1)
        by_name = {i["name"]: i["detail"] for i in self.report["findings"] if i["code"] == "alignment"}
        self.assertIn("8/16", by_name["S"])
        self.assertIn("8/8", by_name["S"])
        self.assertIn("y", by_name["SameSize"])

    def test_vc9_stl_prelude_sizes_and_enclosing_offset(self):
        self.write("decomp/include/shared.h", """
            #include <string>
            #include <fstream>
            #include <vector>
            #include <bitset>
            struct X { std::wstring w; std::ifstream f; int z; };
            struct Y { std::vector<int> v; std::string s; std::bitset<32> bits; std::bitset<0> empty; };
        """)
        rows = [("X", "w", 0, 28), ("X", "f", 28, 140), ("X", "z", 168, 4),
                ("Y", "v", 0, 24), ("Y", "s", 24, 28), ("Y", "bits", 52, 4), ("Y", "empty", 56, 4)]
        self.data("fields", *(dict(struct_name=s, name=f, offset=o, size=n) for s, f, o, n in rows))
        self.scan()
        self.assertEqual(self.report["counts"]["field_joins"], len(rows))
        self.assertFalse(self.report["findings"])

    def test_vc9_wide_string_specializations_join_their_markers(self):
        self.write("decomp/src/a.cpp", """
            #include <string>
            // FUNCTION: DRIVER 0x00401000
            template <> void std::basic_string<wchar_t>::_Copy(size_type, size_type) {}
            // FUNCTION: DRIVER 0x00401010
            template <> template <> void std::basic_string<wchar_t>::_Construct<wchar_t *>(
                wchar_t *, wchar_t *, std::forward_iterator_tag) {}
        """)
        self.data("functions", symbol(0x401000, "copy", "void __thiscall copy(void *, unsigned, unsigned)"),
                  symbol(0x401010, "make", "void __thiscall make(void *, wchar_t *, wchar_t *)"))
        self.scan()
        self.assertEqual(self.report["counts"]["marked_joins"], 2)
        self.assertEqual(self.report["counts"]["marked"], 2)
        self.assertFalse(self.confirmed)

    def test_vc9_container_member_specializations(self):
        self.write("decomp/src/a.cpp", """
            #include <string>
            #include <vector>
            struct Entry { unsigned id; };
            // FUNCTION: DRIVER 0x00401000
            template <> std::string::iterator std::basic_string<char>::erase(
                const_iterator, const_iterator) { return iterator(); }
            // FUNCTION: DRIVER 0x00401010
            template <> std::vector<Entry>::iterator std::vector<Entry>::insert(
                const_iterator, const Entry &) { return iterator(); }
        """)
        self.scan()
        self.assertEqual(self.report["counts"]["marked"], 2)
        self.assertFalse(self.confirmed)

    def test_vc9_member_records_use_caller_storage_and_rounded_slots(self):
        self.write("decomp/src/a.cpp", """
            struct FixedString68 { char bytes[68]; };
            typedef std::vector<FixedString68> V;
            struct Test {
                std::string::iterator erase(std::string::const_iterator, std::string::const_iterator);
                V::iterator remove(V::const_iterator, V::const_iterator);
                V::iterator put(V::const_iterator, const FixedString68 &);
                std::wstring name();
                void construct(wchar_t *, wchar_t *, std::forward_iterator_tag);
            };
            // FUNCTION: DRIVER 0x00401000
            std::string::iterator Test::erase(std::string::const_iterator, std::string::const_iterator) {}
            // FUNCTION: DRIVER 0x00401010
            V::iterator Test::remove(V::const_iterator, V::const_iterator) {}
            // FUNCTION: DRIVER 0x00401020
            V::iterator Test::put(V::const_iterator, const FixedString68 &) {}
            // FUNCTION: DRIVER 0x00401030
            std::wstring Test::name() {}
            // FUNCTION: DRIVER 0x00401040
            void Test::construct(wchar_t *, wchar_t *, std::forward_iterator_tag) {}
        """)
        audit = abi.Audit()
        audit.scan(self.root)
        self.assertFalse(audit.errors)
        measured = {f.va: f.cleanup for f in audit.functions if f.va is not None}
        self.assertEqual(measured, {0x401000: 20, 0x401010: 20, 0x401020: 16,
                                    0x401030: 4, 0x401040: 12})
        # The iterator is a record. A pointer to an element is still one word.
        self.assertTrue(any("std::_Vector_iterator" in f.result for f in audit.functions))

    def test_vc9_unverified_layouts_and_conventions_stay_unknown(self):
        self.write("decomp/src/a.cpp", """
            struct Test {
                std::wstring unmarked();
                void unused(std::forward_iterator_tag);
                // FUNCTION: DRIVER 0x00401000
                void other(std::random_access_iterator_tag) {}
                // FUNCTION: DRIVER 0x00401010
                void by_value(std::wstring) {}
                // FUNCTION: DRIVER 0x00401020
                void unknown(std::vector<int>::iterator) {}
                // FUNCTION: DRIVER 0x00401030
                static void __stdcall alternate(std::forward_iterator_tag) {}
                // FUNCTION: DRIVER 0x00401040
                void pointers(std::vector<int>::pointer, std::wstring &) {}
            };
        """)
        audit = abi.Audit()
        audit.scan(self.root)
        self.assertFalse(audit.errors)
        measured = {f.name: f.cleanup for f in audit.functions if f.name.startswith("Test::")}
        self.assertEqual(measured, {"Test::unmarked": None, "Test::unused": None, "Test::other": None,
                                    "Test::by_value": None, "Test::unknown": None,
                                    "Test::alternate": None, "Test::pointers": 8})

    def test_documented_stack_cleanup_negative(self):
        self.write("decomp/src/a.cpp", "// FUNCTION: DRIVER 0x00400010\nvoid __cdecl a(int i) {}\n"
                   "// FUNCTION: DRIVER 0x00400020\nvoid __stdcall b(double x) {}\n"
                   "// FUNCTION: DRIVER 0x00400030\nvoid __stdcall c(int x) {}")
        self.data("functions", symbol(0x400010, "a", "void __cdecl a(int)", "ret 4"),
                  symbol(0x400020, "b", "void __stdcall b(double)", "ret 0x4"),
                  symbol(0x400030, "c", "void __stdcall c(int)", stack_cleanup_bytes=0))
        self.scan()
        self.assertEqual(self.confirmed["stack-cleanup"], 3)
        self.assertEqual(self.report["counts"]["ret_checked"], 3)

    def test_plain_ret_and_real_thiscall_receiver(self):
        self.write("decomp/src/a.cpp", "struct A { void f(short); };\n"
                   "// FUNCTION: DRIVER 0x00401010\nvoid A::f(short x) {}")
        self.data("functions", symbol(0x401010, "A_f", "void __thiscall A_f(dsf_A *this, short x)", "ret"))
        self.scan()
        self.assertEqual(self.confirmed["stack-cleanup"], 1)
        self.assertFalse(self.uncertain)

    def test_hidden_return_pointer_fastcall_and_varargs(self):
        self.write("decomp/src/test.cpp", "struct Small { int value; }; struct A { Small f(char); };\n"
                   "// FUNCTION: DRIVER 0x00401010\nSmall A::f(char x) { return Small(); }\n"
                   "// FUNCTION: DRIVER 0x00401020\nvoid __fastcall g(int, double, void*, short) {}\n"
                   "// FUNCTION: DRIVER 0x00401030\nvoid __cdecl h(int, ...) {}")
        self.data("functions", symbol(0x401010, "A_f", "Small __thiscall A_f(A *this, char)", "ret 8"),
                  symbol(0x401020, "g", "void __fastcall g(int, double, void*, short)", "ret 0Ch"),
                  symbol(0x401030, "h", "void __cdecl h(int, ...)", ret_bytes=0))
        self.scan()
        self.assertFalse(self.confirmed)
        self.assertFalse(self.uncertain)
        self.assertEqual(self.report["counts"]["ret_checked"], 3)
        self.assertEqual([row["predicted"] for row in self.report["stack_checks"]], [8, 12, 0])

    def test_no_cleanup_inference_from_prefix_or_prose(self):
        self.assertEqual(abi.ret_values(dict(notes="3-byte no-op ret stub", bytes="C3")), set())
        self.assertEqual(abi.ret_values(dict(evidence={"static": ["mov eax,edx; ret"]})), {0})
        self.assertEqual(abi.ret_values(dict(evidence={"static": ["ret 4", "ret 0xC"]})), {4, 12})
        self.assertEqual(abi.ret_values(dict(stack_cleanup="ret 0x10")), {16})

    def test_cleanup_requires_address_identity_and_confirmed_evidence(self):
        self.write("decomp/include/api.h", "extern void __stdcall fetch(int);")
        row = symbol(0x401000, "lookup", "void __stdcall lookup(int)", "ret 8", aliases=["fetch"])
        self.data("functions", row)
        self.scan()
        self.assertEqual(self.uncertain, {"stack-cleanup": 1})
        self.assertFalse(self.confirmed)
        self.assertEqual(self.report["stack_checks"][0]["join"], "name")
        self.data("functions", row, dict(row, va="0x402000"))
        self.scan()
        self.assertFalse(self.report["stack_checks"])
        self.write("decomp/src/a.cpp", "// FUNCTION: DRIVER 0x00401000\nvoid __stdcall fetch(int) {}")
        for status in ["confirmed-static", "confirmed-runtime", "hypothesis", "imported-unverified", None]:
            with self.subTest(status=status):
                self.data("functions", dict(row, status=status))
                self.scan()
                self.assertEqual(self.report["stack_checks"][0]["join"], "va")
                self.assertEqual(self.confirmed["stack-cleanup"], int(status in ("confirmed-static", "confirmed-runtime")))

    def test_cleanup_rejects_invalid_immediates_and_unsubstantiated_prose(self):
        for bad in [True, 0.5, -1, 65536, "ret 4.5", "4 bytes", {}, ["ret 8"]]:
            with self.subTest(bad=bad):
                self.assertEqual(abi.ret_values(dict(ret_bytes=bad)), set())
        for text in ["not ret 8", "caller uses ret 4", "no ret 4 here", "ret 4?",
                     "expected ret 8", "not a 1-byte ret stub", "ret 4.5", "ret 0x10000"]:
            with self.subTest(text=text):
                self.assertFalse(abi.ret_values(dict(notes=text)))
        self.assertEqual(abi.ret_values(dict(notes="ret 4, not ret 8")), {4})
        self.assertEqual(abi.ret_values(dict(stack_cleanup="0x10", evidence={"runtime": ["ret 8"]})), {16})
        self.assertEqual(abi.ret_values(dict(notes="1-byte ret stub", evidence={"static": None})), {0})

    def test_review_cleanup_statement_scope_and_identity(self):
        for bad in ("ret ,8", "ret 8,4", "ret ch", "ret 4?", "0x10000"):
            self.assertFalse(abi.ret_values(dict(stack_cleanup=bad)), bad)
        for text in ("caller: ret 8", "ret 8, unconfirmed", "Driver.exe .text 0x00402000 verifies ret 8"):
            self.assertFalse(abi.ret_values(dict(va="0x401000", notes=text)), text)
        for text in ("ret 8. ret 4.", "ret 8\nret 4", "ret 8; ret 4"):
            self.assertEqual(abi.ret_values(dict(notes=text)), {4, 8}, text)
        self.assertEqual(abi.ret_values(dict(notes="expected ret 4; ret 8")), {8})

    def test_cleanup_reconciles_records_before_confirming(self):
        self.write("decomp/src/a.cpp", "// FUNCTION: DRIVER 0x00401000\nvoid __stdcall fetch(int) {}")
        row = symbol(0x401000, "fetch", "void __stdcall fetch(int)", "ret 8")
        self.data("functions", row, dict(row, evidence={}, ret_bytes=4))
        self.scan()
        self.assertEqual(self.uncertain, {"cleanup-unknown": 1})
        self.assertFalse(self.confirmed)
        self.assertEqual(self.report["stack_checks"][0]["documented"], [4, 8])
        self.data("functions", row, dict(row, evidence={}, ret_bytes=4, status="hypothesis"))
        self.scan()
        self.assertEqual(self.confirmed["stack-cleanup"], 1)
        self.data("functions", dict(row, rva="0x2000"))
        report = abi.audit_repository(self.root)
        self.assertEqual(report["codes"], {"parse": 1, "missing-symbol": 1})
        self.assertFalse(report["stack_checks"])

    def test_contradictory_cleanup_is_unresolved(self):
        self.write("decomp/src/a.cpp", "// FUNCTION: DRIVER 0x00401000\nvoid __stdcall fetch(int) {}")
        self.data("functions", symbol(0x401000, "fetch", "void __stdcall fetch(int)", "ret 8", ret_bytes=12))
        self.scan()
        self.assertFalse(self.confirmed)
        self.assertEqual(self.uncertain, {"cleanup-unknown": 1})
        self.assertEqual(self.report["stack_checks"][0]["documented"], [8, 12])

    def test_database_callback_includes_types_and_cc_but_not_parameter_names(self):
        self.write("decomp/include/api.h", """
            struct Route;
            extern void fetch(void (*)(void *), unsigned char (*)(void *, Route *),
                              int (__stdcall *)(int, int), void (*)(int (*)(void)));
        """)
        params = ("void (*callback)(void *ctx), uint8_t (__cdecl *nav_pred)(void *, dsf_Route *route), "
                  "int (__stdcall *sum)(int x, int y), void (*notify)(int (*get)(void))")
        for change, expected in [(params, 0), (params.replace("__stdcall", "__cdecl"), 1),
                                 (params.replace("uint8_t", "bool"), 1), (params.replace("int y", "float y"), 1)]:
            with self.subTest(change=change):
                self.data("functions", symbol(0x401000, "fetch", f"void __cdecl fetch({change})"))
                self.scan()
                self.assertEqual(len(self.report["findings"]), expected, self.report["findings"])

    def test_pointer_result_callback_spelling(self):
        self.write("decomp/include/api.h", """
            typedef void *(__cdecl *Alloc)(void *, void *, unsigned int, unsigned int);
            extern void install(Alloc, const char *(__stdcall **)(int), void (*)(int *(*)(void)));
        """)
        params = ("void *(__cdecl *alloc)(void *ctx, void *ptr, size_t old_size, size_t size), "
                  "const char *(__stdcall **lookup)(int n), void (*publish)(int *(*get)(void))")
        for signature, expected in [(params, 0), (params.replace("__cdecl", "__fastcall"), 1),
                                    (params.replace("const char", "char"), 1),
                                    (params.replace("**lookup", "*lookup"), 1),
                                    (params.replace("int *(*get)", "int (*get)"), 1),
                                    (params.replace("size_t size", "int size"), 1)]:
            with self.subTest(signature=signature):
                self.data("functions", symbol(0x401000, "install", f"void __cdecl install({signature})"))
                self.scan()
                self.assertEqual(len(self.report["findings"]), expected, self.report["findings"])

    def test_database_parameter_cv_and_array_dimensions(self):
        self.write("decomp/include/api.h", "extern void f(int, const int*, int*const*, const int (*)[5]);")
        params = "const int n, const int *const p, int *const *q, const int data[3][5]"
        for change, expected in [(params, 0), (params.replace("[5]", "[6]"), 1),
                                 (params.replace("const int *", "int *"), 1),
                                 (params.replace("const *q", "*q"), 1)]:
            self.data("functions", symbol(0x401000, "f", f"void __cdecl f({change})"))
            self.scan()
            self.assertEqual(len(self.report["findings"]), expected, self.report["findings"])

    def test_database_nested_declarator_controls(self):
        for param, expected in [
            ("long double", "long double"), ("int const [3] [5]", "const int (*)[5]"),
            ("const char* const []", "const char*const*"), ("int volatile [4]", "volatile int*"),
            ("void (**out_fn)(void)", "void (**)()"), ("void (*fn)(long double)", "void (*)(long double)"),
            ("int (*table)[5]", "int (*)[5]"), ("int const *p", "const int*"),
            ("int *const p", "int*"), ("int *const *p", "int*const*"),
        ]:
            with self.subTest(param=param):
                self.assertEqual(abi.parameters(param), (expected,))
        for param in ("void (*cb)(int,)", "void (*123)(float)", "__thiscall", "void (*cb)(int (*123)(int))"):
            self.assertIsNone(abi.signature(dict(signature=f"void __thiscall f({param})")), param)

    def test_database_malformed_argument_list_never_matches_empty_function(self):
        for params in ["int (*broken)(int", "int,", ",int", "int]", "int (]"]:
            with self.subTest(params=params):
                self.assertIsNone(abi.signature(dict(signature=f"void __cdecl f({params})")))

    def test_name_join_db_placeholder_and_convention(self):
        self.write("decomp/include/orphan.h", "extern void fetch(unsigned int);")
        self.data("functions", symbol(0x401000, "fetch", "void __stdcall fetch(dsf_Car *car)",
                                      calling_conv="__cdecl"))
        self.scan()
        self.assertEqual(self.uncertain, {"symbol-convention": 1, "symbol-placeholder": 1})
        self.assertFalse(self.confirmed)

    def test_check_rejects_empty_source_inventory(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            status = abi.main(["--root", str(self.root), "--check", "--json"])
        self.assertEqual(status, 1)
        report = json.loads(out.getvalue())
        self.assertEqual(report["codes"], {"parse": 1})
        self.assertIn("No input", report["findings"][0]["detail"])

    def test_bad_marker_cannot_silently_remove_abi_check(self):
        for annotation in ("0x0040100G", "0x00401000 SIZE x", "0x00401000 trailing"):
            with self.subTest(annotation=annotation):
                self.write("decomp/src/a.cpp", f"// FUNCTION: DRIVER {annotation}\nvoid f() {{}}")
                report = abi.audit_repository(self.root)
                self.assertEqual(report["codes"], {"parse": 1})
                self.assertIn("Malformed FUNCTION", report["findings"][0]["detail"])
        self.write("decomp/src/a.cpp", "/*\n// FUNCTION: DRIVER 0x0040100G\n*/\nvoid f() {}")
        self.scan()

    def test_cli_machine_output_markdown_gate_and_parse_failure(self):
        self.pair("extern int g_counter;", "extern float g_counter;")
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(abi.main(["--root", str(self.root), "--check", "--json"]), 1)
        report = json.loads(out.getvalue())
        self.assertEqual(report["codes"]["global-type"], 1)
        path = self.root / "report.md"
        self.assertEqual(abi.main(["--root", str(self.root), "--markdown", str(path)]), 0)
        self.assertEqual(path.read_text(encoding="utf-8"), abi.markdown(report))
        self.pair("extern int f();", "extern int f();")
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(abi.main(["--root", str(self.root), "--check"]), 0)
            self.write("decomp/src/a.cpp", "// FUNCTION: DRIVER 0x00400000\n")
            self.assertEqual(abi.main(["--root", str(self.root), "--check"]), 1)


if __name__ == "__main__":
    unittest.main()
