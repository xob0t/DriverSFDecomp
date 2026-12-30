"""Offline parser coverage and synthetic cases. No game, AOT index or VC9 build required."""
import contextlib
import io
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_ub_false_positives as audit


def image(data, va=0x401000):
    out = audit.Image.__new__(audit.Image)
    out.base, out.code, out.sha256 = va, data, "fixture"
    return out


def scan(source, header="", db=(), types="", pe=None, sizes=None, records=None):
    with tempfile.TemporaryDirectory() as temp:
        root = Path(temp)
        files = {
            "decomp/src/sub/a.cpp": source,
            "decomp/include/sub/a.h": header,
            "types/include/canonical.h": types,
            "symbols/fields.jsonl": "\n".join(map(json.dumps, db)),
        }
        for name, text in files.items():
            path = root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, encoding="utf-8")
        return audit.Audit(root, pe or image(b""), sizes or {}, records or {}).run()


def rules(result):
    return {f["rule"] for f in result["findings"]}


class SourceTests(unittest.TestCase):
    def test_anonymous_cast_evidence_is_independent_of_checkout(self):
        source = """struct Entry { int k; void *p; };
int read() {
    struct { int k; void *p; } data;
    return reinterpret_cast<const Entry *>(&data)->k;
}
"""
        first, second = scan(source), scan(source)
        self.assertEqual(first["parse_errors"], {})
        self.assertEqual(first["input_digest"], second["input_digest"])
        self.assertEqual(first["findings"], second["findings"])
        finding, = first["findings"]
        self.assertEqual((finding["rule"], finding["severity"], finding["line"]),
                         ("alias", "MEDIUM", 4))
        self.assertIn(" at decomp/src/sub/a.cpp:3:5) -> Entry in ", finding["evidence"])

    def test_missing_marker_without_a_coff_symbol_has_text_evidence(self):
        result = scan("int f();", records={0x401000: dict(symbol=None)})
        self.assertEqual([(f["rule"], f["evidence"]) for f in result["findings"]],
                         [("missing-marker", "no recorded symbol")])

    def test_input_digest_is_root_independent_and_binds_observed_includes(self):
        def digest(source="int x;", **kwargs):
            return scan(source, **kwargs)["input_digest"]

        self.assertEqual(digest(), digest())
        self.assertNotEqual(digest(), digest("int y;"))
        self.assertNotEqual(digest(), digest(sizes={0x401000: 4}))
        self.assertNotEqual(digest(), digest(types="struct V {};"))
        self.assertNotEqual(digest(), digest(header="// header"))
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            src = root / "decomp/src/sub"
            src.mkdir(parents=True)
            (src / "a.cpp").write_text('#include "../extra.inc"\n')
            dep = src.parent / "extra.inc"
            dep.write_text("int x;")
            check = audit.Audit(root, image(b""), {}, {})
            first = check.run()["input_digest"]
            dep.write_text("int y;")
            with self.assertRaisesRegex(ValueError, "changed during scan"):
                check.input_digest()
            self.assertNotEqual(first, audit.Audit(root, image(b""), {}, {}).run()["input_digest"])

    def test_original_uid_union_and_listener_accesses(self):
        result = scan("""
            #include <stdint.h>
            struct Vec { float x,y,z,w; };
            union Words { Vec vec; uint32_t u[4]; };
            uint32_t queue(uint64_t &uid) {
                uint32_t *slot = reinterpret_cast<uint32_t *>(&uid);
                return slot[0] | slot[1];
            }
            void origin(Vec point, uint32_t *out) {
                Words v;
                v.vec = point;
                out[0] = v.u[0];
                out[1] = v.u[1];
                out[2] = v.u[2];
                out[3] = v.u[3];
            }
            float distance(const Vec *listenerPos) {
                *reinterpret_cast<volatile float *>(&listenerPos) = listenerPos->x;
                return *reinterpret_cast<volatile float *>(&listenerPos);
            }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual(result["severity"]["HIGH"], 7)
        self.assertEqual([(f["rule"], f["line"]) for f in result["findings"]],
                         [("alias", 6), ("alias", 18), ("alias", 19),
                          ("union", 12), ("union", 13), ("union", 14), ("union", 15)])

    def test_typed_uid_vector_copy_and_float_rounding(self):
        result = scan("""
            #include <stdint.h>
            #include <string.h>
            #include <intrin.h>
            #include <math.h>
            struct Vec { float x,y,z,w; };
            void queue(uint64_t &uid, uint32_t &lo, uint32_t &hi, void *&pending) {
                uint64_t *slot = &uid;
                lo = static_cast<uint32_t>(*slot);
                _ReadWriteBarrier();
                uint32_t high;
                memcpy(&high, reinterpret_cast<const unsigned char *>(slot) + sizeof(high), sizeof(high));
                hi = high;
                pending = slot;
            }
            void origin(Vec point, uint32_t (&out)[4]) {
                uint32_t words[4];
                memcpy(words, &point, sizeof(words));
                *reinterpret_cast<volatile uint32_t *>(&out[0]) = words[0];
                *reinterpret_cast<volatile uint32_t *>(&out[1]) = words[1];
                out[2] = words[2];
                out[3] = words[3];
            }
            float distance(const Vec *listenerPos) {
                volatile float rounded = listenerPos->x * listenerPos->x;
                return sqrtf(rounded);
            }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual(result["findings"], [])

    def test_control_flow_and_bounds(self):
        result = scan("""
            int direct() { int local; return local; }
            int branch(bool ok) { int local; if (ok) local=1; return local; }
            int missing(bool ok) { if (ok) return 2; }
            int past() { int a[3]={}; return a[3]; }
            struct S { int a[2]; int read() { return a[-1]; } };
        """)
        self.assertEqual(rules(result), {"uninitialized", "missing-return", "bounds"})
        self.assertEqual(result["severity"]["HIGH"], 5)
        self.assertEqual({f["line"] for f in result["findings"]}, set(range(2, 7)))

    def test_arithmetic(self):
        result = scan("""
            int overflow() { return 2147483647 + 1; }
            int negative() { return 2 >> -1; }
            int wide() { return 1u << 32; }
            int range(int n) { return (n * 256) << n; }
            void *advance(void *p) { return p + 1; }
        """)
        self.assertTrue({"signed-overflow", "shift", "void-arithmetic",
                         "signed-range", "shift-range"} <= rules(result))
        self.assertEqual({f["line"] for f in result["findings"] if f["rule"] == "shift"}, {3, 4})

    def test_assumptions_and_explicit_null(self):
        result = scan("""
            #define DSF_ASSERT(p) __assume(p)
            int read(int *p) { __assume(p != 0); return *p; }
            int read2(int *p) { DSF_ASSERT(p); return *p; }
            int deref() { return *(int *)0; }
            int check(int &x) { return &x != 0; }
        """)
        self.assertEqual(rules(result), {"assume", "null-deref", "null-contract"})
        self.assertEqual(sum(f["rule"] == "assume" for f in result["findings"]), 2)

    def test_puns_and_alias_views(self):
        result = scan("""
            float pun(int x) { return *reinterpret_cast<float *>(&x); }
            float cp(int x) { return *(float *)&x; }
            int split(long long x) { int *p = (int *)&x; return p[1]; }
            int offset(long long x) { return *((int *)&x + 1); }
            float slot(int *p) { return *(float *)&p; }
            float ref(int x) { return reinterpret_cast<float &>(x); }
            void view(int *p) { float *q = reinterpret_cast<float *>(p); }
        """)
        self.assertEqual(rules(result), {"alias", "cast-view"})
        self.assertEqual(result["severity"]["HIGH"], 6)

    def test_adjacent_members_are_not_an_array(self):
        result = scan("""
            struct V { float x,y,z; };
            float bad(V *v) { float *q = &v->x;
                float *copy = q; return copy[2]; }
            float good(float *a) { float *q = &a[0]; return q[2]; }
        """)
        self.assertEqual(rules(result), {"member-index"})
        self.assertEqual(result["severity"]["HIGH"], 1)
        self.assertEqual(result["findings"][0]["line"], 4)
        self.assertIn("copy[2] from &v->x at line 3", result["findings"][0]["evidence"])

    def test_union_after_assignment(self):
        result = scan("""
            union Bits { int u; float f; };
            float bad() { Bits b; b.u=0; return b.f; }
            float good() { Bits b; b.u=0; b.f=1; return b.f; }
            struct Pair { int a,b; };
            union U { Pair pair; int value; };
            int reuse() { U u; u.value=4; u.pair.a=1; return u.pair.a; }
            int inactive() { U u; u.pair.a=1; return u.value; }
        """)
        self.assertEqual(rules(result), {"union"})
        self.assertEqual([f["line"] for f in result["findings"]], [3, 8])
        self.assertEqual(result["severity"]["HIGH"], 2)

    def test_union_assignment_reads_old_member_before_store(self):
        result = scan("""
            union U { int i; float f; };
            void good(U& u) { u.i=1; u.f=(float)u.i; }
            float after(U& u) { u.i=1; u.f /* convert */ = (float)u.i; return u.f; }
            void bad(U& u) { u.i=1; u.f=u.f+1; }
            int stale(U& u) { u.i=1; u.f=(float)u.i; return u.i; }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([(f["line"], f["severity"]) for f in result["findings"]
                          if f["rule"] == "union"], [(5, "HIGH"), (6, "HIGH")])

    def test_union_member_identity_across_scopes(self):
        result = scan("""
            union U { int i; float f; float bad() { i=1; return this->f; } };
            struct S { union { int i; float f; }; float bad() { i=1; return f; } };
            float shadow(U &u) { u.i=1; { U u; u.f=0; } return u.f; }
            float clean(U &u) { u.f=1; { U u; u.i=0; } return u.f; }
            float parens(U *u) { u->i=1; return (*u).f; }
            float other(U &u, U &v) { u.i=1; v.f=0; return v.f; }
            float branch(U &u, bool b) { u.i=1; if (b) { u.f=0; return u.f; } return u.f; }
            float nested(U &u) { u.f=1; auto set = [&] { u.i=1; }; return u.f; }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual({f["line"]: f["severity"] for f in result["findings"] if f["rule"] == "union"},
                         {2: "HIGH", 3: "HIGH", 4: "MEDIUM", 6: "HIGH", 8: "MEDIUM"})

    def test_union_array_store_and_pointer_read(self):
        result = scan("""
            union U { float f; int words[2]; int *ptr; };
            float bad(U &u) { u.words[0]=1; return u.f; }
            int good(U &u) { u.f=1; u.words[0]=2; return u.words[0]; }
            void indirect(U &u) { u.f=1; u.ptr[0]=2; }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([f["line"] for f in result["findings"] if f["rule"] == "union"], [3, 5])

    def test_cast_access_through_pointer_expressions(self):
        result = scan("""
            typedef float *FloatPtr;
            float read(int *x) { float *p=(float*)x; return *p; }
            void write(int *x) { float *p=(float*)x; *(p+1)=1; }
            float direct(int *x) { return ((float*)x)[1]; }
            float copy(int *x) { float *p=(float*)x; const float *q=p+1; return (q)[0]; }
            float select(int *x, float *safe, bool b) { float *p=b ? (float*)x : safe; return *p; }
            float safe(int *x, float *p) { FloatPtr q=reinterpret_cast<FloatPtr>(x); q=p; return *q; }
            float *address(int *x) { float *p=(float*)x; return &p[0]; }
            float *cancel(int *x) { float *p=(float*)x; return &*p; }
            float later(int *x) { float *p=(float*)x;
                return *p; }
        """)
        self.assertEqual(result["parse_errors"], {})
        high = [f for f in result["findings"] if f["severity"] == "HIGH"]
        self.assertEqual([f["line"] for f in high], [3, 4, 5, 6, 7, 11])
        self.assertIn("dereferenced at line 12", high[-1]["evidence"])

    def test_cast_origins_belong_to_the_specific_field_and_body(self):
        result = scan("""
            struct Slot { float *p; float bad(int *x) { p=(float*)x; return *this->p; } };
            float bad(Slot &a, Slot &b, int *x, float *v) { a.p=(float*)x; b.p=v; return a.p[0]; }
            float good(Slot &a, Slot &b, int *x, float *v) { a.p=(float*)x; b.p=v; return *b.p; }
            float shadow(Slot &a, int *x, float *v) { a.p=(float*)x; { Slot a; a.p=v; } return *a.p; }
            float reset(Slot *s, Slot *t, int *x) { s->p=(float*)x; s=t; return *s->p; }
            float replace(Slot &s, Slot &t, int *x) { s.p=(float*)x; s=t; return *s.p; }
            float saved(int *x, float *v) { float *p=(float*)x; auto f=[&]{p=v;}; return p[0]; }
            float unused(int *x, float *v) { float *p=v; auto f=[&]{p=(float*)x;}; return p[0]; }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([f["line"] for f in result["findings"] if f["rule"] == "alias"],
                         [2, 3, 5, 8])

    def test_cast_chains_follow_the_source_and_final_pointee(self):
        result = scan("""
            int bad(float *x) { return *static_cast<int*>(static_cast<void*>(x)); }
            int cstyle(float *x) { return *(int*)(void*)x; }
            int next(float *x) { int *p=(int*)x; return *p++; }
            int back(int *x) { return *reinterpret_cast<int*>(reinterpret_cast<float*>(x)); }
            float same(float *x) { return *static_cast<float*>(static_cast<void*>(x)); }
            int unknown(void *x) { return *static_cast<int*>(x); }
            unsigned char bytes(int *x) { return *(unsigned char*)(float*)x; }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([f["line"] for f in result["findings"] if f["severity"] == "HIGH"], [2, 3, 4])

    def test_pointer_reassignment_ends_old_cast_provenance(self):
        result = scan("""
            float good(int *p, float *valid) { float *q = (float*)p; q = valid; return q[0]; }
            float local(int *p) { float f=0; float *q = reinterpret_cast<float*>(p); q = &f; return q[0]; }
            float before(int *p, float *valid) { float *q=(float*)p; float t=q[0]; q=valid; return t; }
            float recast(int *p, float *valid) { float *q=valid; q=(float*)p; return q[0]; }
            float copy(int *p, float *valid) { float *q=(float*)p; float *r=q; q=valid; return r[0]; }
            float parens(int *p, float *valid) { float *q=(float*)p; (q)=valid; return q[0]; }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([(f["rule"], f["line"]) for f in result["findings"]
                          if f["severity"] == "HIGH"], [("alias", 4), ("alias", 5), ("alias", 6)])

    def test_signed_index_requires_both_bounds(self):
        result = scan("""
            int a[4];
            int bad(int count) { if (count < 4) { return a[count]; } return 0; }
            int bad_exit(int count) { if (count >= 4) return 0; return a[count]; }
            int bad_or(int count) { if (count >= 0 || count < 4) {return a[count];} return 0; }
            int good(int count) { if (count >= 0 && count < 4) { return a[count]; } return 0; }
            int reversed(int count) { if (count < 4 && 0 <= count) { return a[count]; } return 0; }
            int exits(int count) { if (count < 0 || count >= 4) return 0; return a[count]; }
            int split(int count) { if (count < 0) return 0; if (count < 4) {return a[count];} return 0; }
            int moved(int count) { if (count >= 0 && count < 4) {count--; return a[count];} return 0; }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([f["line"] for f in result["findings"] if f["rule"] == "count-index"],
                         [3, 4, 5, 10])

    def test_count_guard_belongs_to_the_guarded_object_and_declaration(self):
        result = scan("""
            struct Bag { unsigned count; int values[4]; };
            int direct(Bag &b) { return b.values[b.count]; }
            int arrow(Bag *b) { return b->values[b->count]; }
            int good(Bag &b) { if(b.count < 4) { return b.values[b.count]; } return 0; }
            int safe(Bag *b) { if(b->count >= 4) return 0; return b->values[b->count]; }
            int other(Bag &a, Bag &b) { if(a.count < 4) { return b.values[b.count]; } return 0; }
            int reset(Bag *a, Bag *b) { if(a->count < 4) { a=b; return a->values[a->count]; } return 0; }
            int shadow(Bag &b, unsigned count, unsigned n) {
                if(count < 4) { unsigned count(n); return b.values[count]; }
                return 0;
            }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([f["line"] for f in result["findings"] if f["rule"] == "count-index"],
                         [3, 4, 7, 8, 10])

    def test_comments_and_strings_cannot_prove_bounds(self):
        result = scan("""
            int a[4];
            int bad(int count) {
                // if (count >= 0 && count < 4) {
                return a[count];
            }
            int line(unsigned count) { // if (count < 4) {
                return a[count];
            }
            int block(unsigned count) { /* if (count >= 4) return 0; */ return a[count]; }
            int literal(unsigned count) { const char *s="if (count < 4) {"; return a[count]; }
            int ok(int count) { if (count >= 0 /* lower */ && count < 4) { return a[count]; } return 0; }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([f["line"] for f in result["findings"] if f["rule"] == "count-index"],
                         [5, 8, 10, 11])

    def test_guarded_counts_and_one_past(self):
        result = scan("""
            int data[4];
            int *end() { return &data[4]; }
            int read(unsigned count) { if(count < 4) {return data[count];} return 0; }
            void add(unsigned count) { if(count >= 4) return; data[count]=2; }
            int bad(unsigned count) { if(count < 4) { ++count; return data[count]; } return 0; }
            int past(unsigned count) { if(count < 4) {return 0;} return data[count]; }
        """)
        self.assertEqual(rules(result), {"count-index"})
        self.assertEqual([f["line"] for f in result["findings"]], [6, 7])

    def test_alignment(self):
        result = scan("""
            #pragma pack(push,1)
            struct Packed { char tag; int n; };
            #pragma pack(pop)
            int bad(Packed *p) { return p->n; }
            int offset(char *p) { return *reinterpret_cast<int *>(p+1); }
        """)
        self.assertEqual({f["line"] for f in result["findings"]
                          if f["rule"] == "alignment"}, {5, 6})

    def test_original_bug_requires_both_source_and_bytes(self):
        source = """struct V { int m_savedControlMode; };
            struct C { V m_hiddenVehicles[32]; unsigned m_hiddenVehicleCount; int read(); };
            // FUNCTION: DRIVER 0x00824A70
            int C::read() { return m_hiddenVehicles[m_hiddenVehicleCount].m_savedControlMode; }"""
        va = 0x824A70
        pe = image(b"\0" * 60 + bytes.fromhex("8b8de40100003984cdec010000") + b"\0"*30, va)
        def check():
            return scan(source, pe=pe, sizes={va: 80, va + 80: 8})
        self.assertIn("original-index", rules(check()))
        pe.code = b"\0" * 100
        result = check()
        self.assertNotIn("original-index", rules(result))
        self.assertIn("count-index", rules(result))

    def test_clean_and_no_example_noise(self):
        result = scan("""
            #include "sub/a.h"
            // int bad() { int x; __assume(x); return x; }
            /* __assume(0); */
            const char *s="DSF_ASSERT(p);";
            int clean(bool cond, int x) {
                int n;
                if (cond) n=1; else n=0;
                int a[2]={x,x};
                const volatile int *p = reinterpret_cast<const volatile int *>(&x);
                unsigned char b = *reinterpret_cast<unsigned char *>(&x);
                return a[n] + *p + b;
            }
        """, header="""
            struct Vehicle { int x; float y; char data[32]; int z; };
            static_assert(sizeof(Vehicle)==44, "layout");
            struct Handle { int value; int get() const { return value; } };
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual(result["coverage"][".h"], 1)
        self.assertEqual(result["findings"], [])

    def test_artificial_layouts_and_real_types(self):
        result = scan("", header="""
            struct ZeroInitFlag { char b; ZeroInitFlag() : b(0) {} };
            template<class T> struct PodHandle { T *p; };
            struct VolatilePtrSlot { void *volatile p; };
            template<class T> struct NonTrivialPtrArg { T *p; NonTrivialPtrArg(T *x) : p(x) {} };
            struct Dummy {};
            struct Genuine { int n; };
            struct Interface { virtual void f()=0; };
            struct Unchecked { char pad[32]; int field; };
            struct Checked { char pad[32]; int field; };
            static_assert(__builtin_offsetof(Checked,field)==32, "offset");
        """, db=[dict(struct_name="Genuine", name="n", size=4, offset=0)])
        wrappers = [f["line"] for f in result["findings"] if f["rule"] == "wrapper"]
        self.assertEqual(sorted(wrappers), [2, 3, 4, 5, 6])
        self.assertEqual([f["line"] for f in result["findings"] if f["rule"] == "unchecked-layout"], [9])

    def test_field_database_and_portable_headers(self):
        result = scan("", header="""
            struct Pair { int m_other; int m_number; };
            struct Split { char pad[2]; short hi; };
            struct Bad { int a; int m_data; };
        """, db=[dict(struct_name="Pair", name="number", offset="0x0", size=4),
                 dict(struct_name="Split", name="full", offset=0, size=4)],
            types="typedef struct dsf_Bad { int data; } dsf_Bad;")
        findings = result["findings"]
        self.assertEqual({f["line"] for f in findings if f["rule"] == "field-conflict"}, {2, 4})
        self.assertTrue(any("canonical.h" in f["evidence"] for f in findings))
        self.assertTrue(any("cuts full" in f["evidence"] for f in findings))
        self.assertTrue(any("inside full" in f["evidence"] for f in findings))

    def test_field_references_keep_namespace_and_enclosing_record(self):
        result = scan("", header="""
            struct Pair { int m_number; };
            namespace A { struct Pair { int a, m_number; }; }
            namespace B { struct Pair { int a, m_number; }; }
            struct Outer { struct Pair { int a, m_number; }; };
        """, db=[dict(struct_name="Pair", name="number", offset=0, size=4),
                 dict(struct_name="B::Pair", name="number", offset=8, size=4)],
            types="struct Outer { struct dsf_Pair { int number; }; };")
        self.assertEqual(result["parse_errors"], {})
        conflicts = [f for f in result["findings"] if f["rule"] == "field-conflict"]
        self.assertEqual([f["line"] for f in conflicts], [4, 5])
        self.assertIn("B::Pair.m_number", conflicts[0]["evidence"])
        self.assertIn("fields.jsonl:2", conflicts[0]["evidence"])
        self.assertIn("Outer::Pair.m_number", conflicts[1]["evidence"])
        self.assertIn("canonical.h", conflicts[1]["evidence"])

    def test_layout_assertions_resolve_the_checked_record(self):
        result = scan("", header="""
            namespace A { struct Pair { char pad[16]; int value; }; static_assert(sizeof(Pair)==20, ""); }
            namespace B { struct Pair { char pad[16]; int value; }; }
            struct Outer { struct Pair { char pad[16]; int value; }; };
            static_assert(offsetof(Outer::Pair,value)==16, "");
            struct Other { char pad[16]; int value; };
            // static_assert(sizeof(Other)==20, "");
            struct Ptr { char pad[16]; int value; };
            static_assert(sizeof(Ptr*)==4, "");
            namespace C { struct Pair { char pad[16]; int value; }; }
            static_assert(sizeof(C::Pair)==20, "");
            struct Unchecked { char pad[16]; int value; };
            template<class T> struct Wrap { int value; };
            static_assert(sizeof(Wrap<Unchecked>)==4, "");
            typedef Other *OtherPtr;
            static_assert(sizeof(OtherPtr)==4, "");
            struct Verified { char pad[16]; int value; };
            typedef Verified Alias;
            static_assert(sizeof(Alias /* actual record */)==20, "");
            #define C_ASSERT(e) typedef char Check[(e) ? 1 : -1]
            struct Legacy { char pad[16]; int value; };
            C_ASSERT(sizeof(Legacy)==20);
        """)
        self.assertEqual(result["parse_errors"], {})
        unchecked = [f for f in result["findings"] if f["rule"] == "unchecked-layout"]
        self.assertEqual([f["line"] for f in unchecked], [3, 6, 8, 12])
        self.assertIn("B::Pair", unchecked[0]["evidence"])

    def test_dsf_layout_assert_recognizes_sizeof_and_offsetof_only(self):
        result = scan("", header="""
            #define DSF_LAYOUT_ASSERT(cond, name) typedef char dsf_layout_assert_##name[(cond) ? 1 : -1]
            struct BySize { char pad[16]; int value; };
            DSF_LAYOUT_ASSERT(sizeof(BySize) == 20, by_size);
            struct ByOffset { char pad[16]; int value; };
            DSF_LAYOUT_ASSERT(offsetof(ByOffset, value) == 16, by_offset);
            struct AlignOnly { char pad[16]; int value; };
            DSF_LAYOUT_ASSERT(__alignof(AlignOnly) == 4, align_only);
            struct PtrOnly { char pad[16]; int value; };
            DSF_LAYOUT_ASSERT(sizeof(PtrOnly *) == 4, ptr_only);
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertNotIn("assume", rules(result))
        unchecked = [f for f in result["findings"] if f["rule"] == "unchecked-layout"]
        self.assertEqual([f["line"] for f in unchecked], [7, 9])
        self.assertIn("AlignOnly", unchecked[0]["evidence"])
        self.assertIn("PtrOnly", unchecked[1]["evidence"])

    def test_include_in_namespace_keeps_file_and_layout_scope(self):
        result = scan("""namespace Lib {
            #include "sub/a.h"
        }
        """, header="""struct Box { char pad[16]; int n; };
            inline float read(int *x) { return *reinterpret_cast<float*>(x); }
        """, db=[dict(struct_name="Lib::Box", name="n", offset=12, size=4)])
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([(f["file"], f["line"], f["rule"]) for f in result["findings"]], [
            ("decomp/include/sub/a.h", 2, "alias"),
            ("decomp/include/sub/a.h", 1, "field-conflict"),
            ("decomp/include/sub/a.h", 1, "unchecked-layout"),
        ])
        self.assertIn("Lib::Box", result["findings"][2]["evidence"])


class ParserTests(unittest.TestCase):
    def test_vc9_declarations_keep_function_bodies(self):
        result = scan("""
            #include <algorithm>
            #include <string>
            #include <vector>
            #include <fstream>
            #include <intrin.h>
            static_assert(sizeof(std::wstring) == 28, "VC9 string");
            static_assert(sizeof(std::vector<int>) == 24, "VC9 vector");
            static_assert(sizeof(std::ifstream) == 140, "VC9 stream");
            struct Wide : std::wstring {
                void copy(wchar_t *p, size_type n) {
                    std::_Traits_helper::copy_s<traits_type>(p, n, _Myptr(), _Mysize);
                }
            };
            int copy(int *p, stdext::checked_array_iterator<int *> dest) {
                std::_Copy_opt(p, p+2, _CHECKED_BASE(dest), std::forward_iterator_tag(),
                               std::_Nonscalar_ptr_iterator_tag(), std::_Range_checked_iterator_tag());
                _WriteBarrier();
                int n;
                return n;
            }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual(rules(result), {"uninitialized"})

    def test_vc9_wide_string_member_access_affects_coff_identity(self):
        source = """
            #include <string>
            // FUNCTION: DRIVER 0x00401000
            template <> void std::basic_string<wchar_t>::_Copy(size_type, size_type) {}
        """
        name = "?_Copy@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@"
        for access, mismatch in [("IAEXII@Z", False), ("QAEXII@Z", True)]:
            with self.subTest(access=access):
                record = dict(symbol=name + access, file="decomp/src/sub/a.cpp",
                              orig_size=1, compiled_size=1, exact=True, byte_diffs=0)
                result = scan(source, pe=image(b"\xc3"), sizes={0x401000: 1}, records={0x401000: record})
                self.assertEqual(result["parse_errors"], {})
                self.assertEqual("coff-signature" in rules(result), mismatch)
                self.assertNotIn("orphan-marker", rules(result))

    def test_vc9_vector_insert_accepts_const_iterator(self):
        result = scan("""
            #include <vector>
            struct Entry { unsigned id; };
            template <> std::vector<Entry>::iterator std::vector<Entry>::insert(
                const_iterator where, const Entry &value) {
                _Insert_n(where, 1, value);
                return begin();
            }
        """)
        self.assertEqual(result["parse_errors"], {})

    def test_bad_headers_and_other_union_initializers_still_fail(self):
        result = scan("""
            #include "sub/a.h"
            union Bad { int a,b; Bad() : a(1), b(2) {} };
        """, header="struct Broken { MissingType value; };")
        self.assertEqual(result["parse_errors"], {"decomp/include/sub/a.h": 1, "decomp/src/sub/a.cpp": 1})
        self.assertEqual(result["severity"]["HIGH"], 0)
        with patch.object(audit, "run", return_value=result), contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(audit.main(["--check"]), 1)

    def test_mood_copy_retains_all_accesses_and_source_locations(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp).resolve()
            header = root / "decomp/include/network/MoodLoadingOnlineError.h"
            source = root / "decomp/src/network/mood_loading_online_error.cpp"
            header.parent.mkdir(parents=True)
            source.parent.mkdir(parents=True)
            header.write_text("""
                struct MoodEntryMeta {
                    union { int m_paramsA, m_paramsB, m_paramsC, m_paramsD, m_paramsE; };
                    int mood_type, weight, is_fading_out, is_finished, name;
                    MoodEntryMeta(const MoodEntryMeta &);
                };
            """, encoding="utf-8")
            names = "m_paramsA m_paramsB m_paramsC m_paramsD m_paramsE mood_type weight is_fading_out is_finished name"
            init = "\n    , ".join(f"{n}(rhs.{n})" for n in names.split())
            source.write_text('#include "network/MoodLoadingOnlineError.h"\n'
                              'MoodEntryMeta::MoodEntryMeta(const MoodEntryMeta &rhs)\n'
                              f'    : {init} {{}}\n'
                              'int bad() { int x; return x; }\n', encoding="utf-8")
            original = source.read_bytes()
            checker = audit.Audit(root, image(b""), {}, {})
            result = checker.run()
            self.assertEqual(result["parse_errors"], {})
            self.assertEqual(source.read_bytes(), original)
            self.assertEqual(len(checker.overlays[source]), len(original))
            for n in names.split():
                self.assertIn(f"{n}=rhs.{n};".encode(), checker.overlays[source])
            self.assertIn(("union-init", 2), [(f["rule"], f["line"]) for f in result["findings"]])
            self.assertIn(("uninitialized", 13), [(f["rule"], f["line"]) for f in result["findings"]])

    def test_conditional_pointer_reassignment_branches(self):
        # Early-return branch reassigning to a safe pointer must NOT suppress HIGH after the if.
        missed = scan("""
            int f(int cond, float *x, int *safe) {
                int *p = reinterpret_cast<int *>(x);
                if (cond) {
                    p = safe;
                    return 0;
                }
                return p[1];
            }
        """)
        self.assertTrue(any(f["severity"] == "HIGH" and f["rule"] == "alias" for f in missed["findings"]))
        # Early-return branch reassigning to a safe pointer and indexing inside the branch must NOT false-positive.
        clean = scan("""
            int g(int cond, float *x, int *safe) {
                int *p = reinterpret_cast<int *>(x);
                if (cond) {
                    p = safe;
                    return p[1];
                }
                return 0;
            }
        """)
        self.assertFalse(any(f["severity"] == "HIGH" for f in clean["findings"]))

    def test_pointer_origins_with_declaration_conditions(self):
        cases = [
            ("if (int flag = cond) p = safe; else return p[1]; return 0;", True),
            ("if (int flag = cond) return 0; else p = safe; return p[1];", False),
            ("if (int flag = cond) p = safe; return p[1];", True),
            ("""if (cond) {
                    if (int flag = cond) return 0; else return 1;
                } else p = safe;
                return p[1];""", False),
        ]
        for body, high in cases:
            with self.subTest(body=body):
                result = scan("""
                    int f(int cond, float *x, int *safe) {
                        int *p = reinterpret_cast<int *>(x);
                """ + body + "}")
                self.assertEqual(result["parse_errors"], {})
                self.assertEqual(any(f["severity"] == "HIGH" and f["rule"] == "alias"
                                     for f in result["findings"]), high)

    def test_windows_unsigned_large_integer_layout(self):
        result = scan("""
            #include <windows.h>
            typedef char width[sizeof(ULARGE_INTEGER) == 8 ? 1 : -1];
            typedef char low[__builtin_offsetof(ULARGE_INTEGER, LowPart) == 0 ? 1 : -1];
            typedef char high[__builtin_offsetof(ULARGE_INTEGER, HighPart) == 4 ? 1 : -1];
            void check(ULARGE_INTEGER &uid) {
                unsigned long &lo = uid.LowPart;
                unsigned long &hi = uid.HighPart;
                unsigned __int64 &value = uid.QuadPart;
            }
        """)
        self.assertEqual(result["parse_errors"], {})

    def test_landed_translation_units_parse_without_recovery(self):
        checker = audit.Audit(audit.ROOT, image(b""), {}, {})
        paths = sorted((audit.ROOT / "decomp/src").rglob("*.cpp"))
        self.assertTrue(paths)
        for path in paths:
            with self.subTest(tu=path.name):
                tu = checker.parse(path)
                errors = [str(d) for d in tu.diagnostics if d.severity >= audit.cx.Diagnostic.Error
                          or d.option == "-Wimplicit-function-declaration"]
                self.assertEqual(errors, [])
        self.assertEqual(checker.errors, {})


class BoundaryTests(unittest.TestCase):
    def check(self, data, size, aot, distance=None):
        pe = image(bytes.fromhex(data))
        m = audit.Marker("a.cpp", 1, pe.base, size)
        issues = {}
        row = audit.check_bytes(m, size, aot, pe.base + (distance or len(pe.code)),
                                pe.read, lambda level, rule, _: issues.update({rule: level}))
        return issues, row

    def test_shrink_continues_into_code(self):
        issues, row = self.check("55 8b ec 51 33 c0 5d c3 cc cc", 4, 8)
        self.assertEqual(issues["size-shrink"], "CRITICAL")
        self.assertEqual(row["after"], "33 c0 5d c3 cc cc")
        self.assertEqual(row["delta"], 10)

    def test_pad_and_sparse_next(self):
        issues, row = self.check("55 8b ec 5d c3 cc 90 55 8b ec", 5, 9)
        self.assertEqual(issues, {"padded-shrink": "LOW"})
        self.assertEqual(row["padding"], 2)
        issues, _ = self.check("55 8b ec 51 90 33 c0 5d c3", 4, 9)
        self.assertEqual(issues, {"unproven-shrink": "HIGH"})
        issues, row = self.check("55 8b ec 5d c3 cc cc", 5, 4)
        self.assertEqual(issues, {})
        self.assertEqual(row["padding"], 2)

    def test_growth_without_boundary_and_overlap(self):
        issues, _ = self.check("55 8b ec 51 33 c0 5d c3", 4, 3)
        self.assertEqual(issues["no-pad"], "HIGH")
        issues, _ = self.check("55 8b ec 51 33 c0 5d c3", 6, 3, 5)
        self.assertEqual(issues["overlap"], "CRITICAL")

    def test_trivial_and_invalid_ranges(self):
        for code, size in (("c3", 1), ("33 c0 c3", 3), ("c2 04 00", 3)):
            self.assertEqual(self.check(code, size, size)[0], {"tiny": "LOW"})
        self.assertIn("invalid-size", self.check("cc", 0, 4)[0])
        self.assertIn("unreadable", self.check("cc", 5, 4)[0])
        with self.assertRaises(ValueError):
            image(b"\xcc").read(0x400fff, 1)

    def test_jump_table_is_not_executable_coverage(self):
        va = 0x401000
        head = struct.pack("<I", va+20) + b"\xff\x24\x85" + struct.pack("<I", va+12) + b"\x90"
        data = head + struct.pack("<II", va, va+4) + b"\0\1\1\0"
        t = audit.jump_table(va, data, 11)
        self.assertEqual(t, dict(offset=12, targets=2, alignment=1, map_bytes=4, unknown=0))
        for padding in (b"\x8b\xff", b"\x8d\x49\x00"):
            binary = head[:4] + b"\xff\x24\x85" + struct.pack("<I", va+11+len(padding))
            tab = audit.jump_table(va, binary + padding + data[12:], 11)
            self.assertEqual(tab["alignment"], len(padding))
        self.assertIsNone(audit.jump_table(va, head + b"\0"*8, 11))
        issues, _ = self.check((data + b"\xff").hex(), 25, 11)
        self.assertEqual(issues, {"jump-table": "LOW", "table-tail": "MEDIUM"})

    def test_wrong_image_refused_before_pe_parse(self):
        with tempfile.TemporaryDirectory() as temp:
            p = Path(temp) / "fixture.bin"
            p.write_bytes(b"incorrect")
            with self.assertRaisesRegex(ValueError, "SHA-256"):
                audit.Image(p, "0" * 64)


class SymbolTests(unittest.TestCase):
    def test_wrong_helper_scope_and_signature(self):
        m = audit.Marker("a.cpp", 3, 0x401000)
        d = audit.Definition(4, 8, "Get", "?Get@Car@@QAEHXZ")
        def classify(symbol, definition=d, file="a.cpp"):
            issues = []
            audit.check_symbol(m, definition, dict(file=file, symbol=symbol),
                               lambda _, rule, detail: issues.append(rule))
            return issues
        self.assertEqual(classify("?Helper@Car@@QAEHXZ"), ["coff-drift"])
        self.assertEqual(classify("?Get@Road@@QAEHXZ"), ["coff-drift"])
        self.assertEqual(classify("?Get@Car@@QAEIXZ"), ["coff-signature"])
        self.assertEqual(classify(d.symbol), [])
        self.assertEqual(classify(d.symbol, file="x.cpp"), ["wrong-file"])
        self.assertEqual(classify(d.symbol, None), ["orphan-marker"])
        self.assertEqual(classify(None), ["missing-coff"])
        self.assertEqual(classify("??1Car@@QAE@XZ", audit.Definition(1, 2, "~Car", "??_DCar@@QAEXXZ")), [])

    def test_adjacent_helper_and_ledger(self):
        va = 0x401000
        rec = dict(symbol="?Actual@@YAHXZ", file="decomp/src/sub/a.cpp",
                   orig_size=6, compiled_size=6, exact=True, byte_diffs=0)
        result = scan("""// FUNCTION: DRIVER 0x00401000 SIZE 0x5
            int Helper(){return 1;}
            int Actual(){return 1;}
            // FUNCTION: DRIVER 0x00401000 SIZE 5
            int Also(){return 1;}
        """, pe=image(b"\xc3"*32), sizes={va: 5, va+5: 10}, records={va: rec, va+5: rec})
        self.assertTrue({"coff-drift", "ledger", "duplicate", "missing-marker"} <= rules(result))
        self.assertEqual(result["coverage"]["overrides"], 2)

    def test_cli_formats_and_status(self):
        for source, expected in (("int f(){return 1;}", 0), ("int f(){int x;return x;}", 1)):
            result = scan(source)
            with patch.object(audit, "run", return_value=result):
                with contextlib.redirect_stdout(io.StringIO()) as out:
                    self.assertEqual(audit.main(["--check", "--json"]), expected)
                self.assertEqual(json.loads(out.getvalue()), result)
                with contextlib.redirect_stdout(io.StringIO()) as out:
                    self.assertEqual(audit.main(["--markdown"]), 0)
                self.assertIn("Override boundaries", out.getvalue())



class RangeIntervalTests(unittest.TestCase):
    def assert_range_findings(self, source, expected):
        result = scan(source)
        self.assertEqual(result["parse_errors"], {})
        actual = sorted((f["line"], f["rule"]) for f in result["findings"]
                        if f["rule"] in ("shift-range", "signed-range"))
        self.assertEqual(actual, sorted(expected), result["findings"])

    def test_bounded_for_loop_shifts_and_muls(self):
        self.assert_range_findings("""
            #include <stdint.h>
            void sink(int32_t);
            void mutate(int32_t &);
            uint32_t good_shift() {
                uint32_t m = 0;
                for (int32_t i = 0; i < 12; ++i) {
                    m |= (1u << i);
                    sink(i);
                }
                return m;
            }
            int32_t good_mul(const int32_t *a) {
                int32_t s = 0;
                for (int32_t i = 0; i < 2; ++i) s += a[i * 2];
                return s;
            }
            uint32_t bad_upper() {
                uint32_t m = 0;
                for (int32_t i = 0; i < 33; ++i) m |= (1u << i);
                return m;
            }
            uint32_t bad_neg() {
                uint32_t m = 0;
                for (int32_t i = -1; i < 3; ++i) m |= (1u << i);
                return m;
            }
            uint32_t bad_mutated(int32_t n) {
                uint32_t m = 0;
                for (int32_t i = 0; i < 12; ++i) { i = n; m |= (1u << i); }
                return m;
            }
            uint32_t bad_ref() {
                uint32_t m = 0;
                for (int32_t i = 0; i < 12; ++i) { mutate(i); m |= (1u << i); }
                return m;
            }
            uint32_t bad_goto(bool flag) {
                uint32_t m = 0;
                if (flag) goto inside;
                for (int32_t i = 0; i < 12; ++i) { inside: m |= (1u << i); }
                return m;
            }
            int32_t bad_signed_shift31() {
                int32_t m = 0;
                for (int32_t i = 0; i < 32; ++i) m |= (1 << i);
                return m;
            }
        """, [
            (20, "shift-range"),
            (25, "shift-range"),
            (30, "shift-range"),
            (35, "shift-range"),
            (41, "shift-range"),
            (46, "signed-range"),
        ])

    def test_masked_and_local_shift_ranges(self):
        self.assert_range_findings("""
            #include <stdint.h>
            uint8_t good_rle(int32_t bitIdx, bool bitVal, uint8_t cur) {
                int32_t shift = 7 - (bitIdx & 7);
                return (uint8_t)((cur & ~(1 << shift)) | ((uint8_t)bitVal << shift));
            }
            uint32_t good_mask31(int32_t n) { return 1u << (n & 31); }
            uint64_t good_mask63(int32_t n) { return 1ULL << (n & 63); }
            uint32_t bad_mask32(int32_t n) { return 1u << (n & 32); }
            uint32_t bad_plus1(int32_t n) { return 1u << ((n & 31) + 1); }
            int32_t bad_signed_lhs(int32_t x, int32_t k) {
                int32_t shift = 7 - (k & 7);
                return x << shift;
            }
            int32_t bad_signed_one_31(int32_t k) {
                int32_t shift = k & 31;
                return 1 << shift;
            }
            uint32_t bad_addr_escape(int32_t k, int32_t *&out) {
                int32_t shift = 7 - (k & 7);
                out = &shift;
                return 1u << shift;
            }
            uint32_t bad_cond_mutate(int32_t k, bool c) {
                int32_t shift = 7 - (k & 7), other = 40;
                (c ? shift : other) = 40;
                return 1u << shift;
            }
        """, [
            (9, "shift-range"),
            (10, "shift-range"),
            (13, "signed-range"),
            (17, "signed-range"),
            (22, "shift-range"),
            (27, "shift-range"),
        ])

    def test_division_and_narrow_promotion_signed_muls(self):
        self.assert_range_findings("""
            #include <stdint.h>
            struct Iter {
                int32_t *p;
                Iter operator+(int32_t n) const;
                Iter operator-(int32_t n) const;
                int32_t operator-(Iter o) const;
            };
            struct Time { uint8_t hour, minute, second; };
            Iter good_median(Iter first, Iter last) {
                int32_t step = (last - first + 1) / 8;
                return first + 2 * step;
            }
            int32_t good_time(Time t) {
                return t.second + (t.minute + t.hour * 60) * 60;
            }
            int32_t bad_factor(int32_t x) {
                int32_t step = x / 8;
                return 9 * step;
            }
            int32_t bad_mutated(int32_t x, int32_t y) {
                int32_t step = x / 8;
                step = y;
                return 2 * step;
            }
            int32_t bad_wide_uint16(uint16_t a) {
                return a * 65536;
            }
            int32_t bad_unbounded(int32_t hole) {
                return 2 * hole;
            }
            struct RefMut { RefMut(int32_t &r) { r = 0x40000000; } };
            int32_t bad_ctor_ref(int32_t x) {
                int32_t step = x / 8;
                RefMut m(step);
                return 2 * step;
            }
        """, [
            (19, "signed-range"),
            (24, "signed-range"),
            (27, "signed-range"),
            (30, "signed-range"),
            (36, "signed-range"),
        ])


if __name__ == "__main__":
    unittest.main()
