"""Offline C++ fixtures for union lifetimes and pointer provenance."""
import unittest

if __package__:
    from .test_audit_ub_false_positives import scan
else:
    from test_audit_ub_false_positives import scan


class FlowTests(unittest.TestCase):
    def test_nonstatic_method_receivers_are_pointer_uses(self):
        self.assert_flow("""
            struct A { int x; };
            struct B { int x; int read() const { return x; } static int stat(); };
            int arrow(A *a) { return reinterpret_cast<B*>(a)->read(); }
            int star(A *a) { return (*reinterpret_cast<B*>(a)).read(); }
            int stat(A *a) { return reinterpret_cast<B*>(a)->stat(); }
            int saved(A *a) { B *b = reinterpret_cast<B*>(a); return b->read(); }
        """, [(4, "alias", "MEDIUM"), (5, "alias", "MEDIUM"), (7, "alias", "MEDIUM")])

    def test_unused_address_preserves_union_state_but_output_is_uncertain(self):
        self.assert_flow("""
            union U { int i; float f; };
            void write(float *);
            float bad(U &u) { u.i=1; int *unused=&u.i; return u.f; }
            float inactive(U &u) { u.i=1; float *unused=(&(u.f)); return u.f; }
            float reset(U &u) { u.i=1; int *unused=&u.i; u.f=2; return u.f; }
            float passed(U &u) { u.i=1; write(&u.f); return u.f; }
            float saved(U &u) { u.i=1; float *p=&u.f; write(p); return u.f; }
            float store(U &u) { u.i=1; float *p=&u.f; *p=2; return u.f; }
        """, [(4, "union", "HIGH"), (5, "union", "HIGH")])

    def assert_flow(self, source, expected):
        result = scan(source)
        self.assertEqual(result["parse_errors"], {})
        actual = [(f["line"], f["rule"], f["severity"]) for f in result["findings"]
                  if f["rule"] in ("union", "alias")]
        self.assertCountEqual(actual, expected, result["findings"])

    def test_ternary_reads_see_only_their_own_arm(self):
        self.assert_flow("""
            union U { int i; float f; };
            float good(U &u, bool c) { u.f=1; return c ? (u.i=1) : u.f; }
            float bad(U &u, bool c) { u.i=1; return c ? (u.f=1) : u.f; }
            float first(U &u, bool c) { u.i=1; return c ? u.f : (u.f=1); }
            float condition(U &u, bool c) { u.i=1; return (u.f=2,c) ? u.f : u.f; }
        """, [(4, "union", "HIGH"), (5, "union", "HIGH")])

    def test_union_states_after_ternary(self):
        self.assert_flow("""
            union U { int i; float f; };
            float left(U &u, bool c) { c ? (u.i=1) : (u.f=2); return u.f; }
            float right(U &u, bool c) { c ? (u.f=2) : (u.i=1); return u.f; }
            float maybe(U &u, bool c) { c ? (u.i=1) : 0; return u.f; }
            float safe(U &u, bool c) { u.i=1; c ? (u.f=2) : (u.f=3); return u.f; }
        """, [(3, "union", "MEDIUM"), (4, "union", "MEDIUM"), (5, "union", "MEDIUM")])

    def test_ternary_pointer_reassignments(self):
        self.assert_flow("""
            float good(bool c, int *x, float *p) { return c ? ((p=(float*)x),0) : *p; }
            float bad(bool c, int *x, float *s) { float *p=(float*)x; return c ? ((p=s),0) : *p; }
            float after(bool c, int *x, float *p) { c ? (p=(float*)x) : (p=0); return *p; }
            float both(bool c, int *x, float *s) { float *p=(float*)x; c ? (p=s) : (p=s+1); return *p; }
        """, [(3, "alias", "HIGH"), (4, "alias", "HIGH")])

    def test_ternary_pointer_values_use_the_state_in_each_arm(self):
        self.assert_flow("""
            float direct(bool c, int *x, float *p) { return *(c ? (p=(float*)x,p) : p); }
            float copy(bool c, int *x, float *p) { float *q=c ? (p=(float*)x,p) : p; return *q; }
            float safe(bool c, int *x, float *p, float *s) {
                float *q; q=c ? (p=(float*)x,s) : p; return *q;
            }
            float reset(bool c, int *x, float *s) { float *p=(float*)x; return *((p=s,c) ? p : s); }
            float set(bool c, int *x, float *p) { return *((p=(float*)x,c) ? p : p); }
        """, [(2, "alias", "HIGH"), (3, "alias", "HIGH"), (8, "alias", "HIGH")])

    def test_index_mutations_forget_the_old_element(self):
        for change in ("++k", "k++", "k+=1", "k=1"):
            with self.subTest(change=change):
                self.assert_flow("""
                    union U { int i; float f; };
                    float good(U *a) { a[1].f=1; int k=0; a[k].i=1; CHANGE; return a[k].f; }
                    float other(U *a, int k, int j) { a[j].i=1; CHANGE; return a[j].f; }
                    float fixed(U *a, int k) { a[0].i=1; CHANGE; return a[0].f; }
                    float ptr(float **a, int *x) { int k=0; a[k]=(float*)x; CHANGE; return *a[k]; }
                """.replace("CHANGE", change), [(4, "union", "HIGH"), (5, "union", "HIGH")])

    def test_pointer_arithmetic_forgets_fields_but_keeps_the_cast(self):
        for change in ("++p", "p--", "p+=1", "p-=1"):
            with self.subTest(change=change):
                self.assert_flow("""
                    union U { int i; float f; };
                    struct S { float *v; };
                    float member(U *p) { p->i=1; CHANGE; return (*p).f; }
                    float sub(U *p) { p[0].i=1; CHANGE; return p[0].f; }
                    float slot(S *p, int *x) { p->v=(float*)x; CHANGE; return *p->v; }
                    float cast(int *x) { float *p=(float*)x; CHANGE; return *p; }
                    float direct(int *x) { float *p=(float*)x; return *(CHANGE); }
                    float *unused(int *x) { float *p=(float*)x; return CHANGE; }
                """.replace("CHANGE", change), [(7, "alias", "HIGH"), (8, "alias", "HIGH")])

    def test_pointer_values_from_stored_objects(self):
        self.assert_flow("""
            float bad(int *x) { float *p[1]; p[0]=(float*)x; return *p[0]; }
            float indirect(int *x, float **p) { *p=(float*)x; return **p; }
            float copied(int *x, float **p, int k) { p[k]=(float*)x; float *q=p[k]; return q[0]; }
            float other(int *x, float **p) { p[0]=(float*)x; return *p[1]; }
            float replaced(int *x, float **p, float *s) { p[0]=(float*)x; p[0]=s; return *p[0]; }
            float *unused(int *x, float **p) { p[0]=(float*)x; return p[0]; }
        """, [(2, "alias", "HIGH"), (3, "alias", "HIGH"), (4, "alias", "HIGH")])


if __name__ == "__main__":
    unittest.main()
