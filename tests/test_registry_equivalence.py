"""Offline checks for field equivalence across independent registry sources."""
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import type_registry as registry


class EquivalenceTests(unittest.TestCase):
    def test_hex_padding_requires_a_matching_byte_offset(self):
        view = dict(fields=[dict(name=name, offset=pos) for name, pos in (
            ("m_padC0", 192), ("m_padEE", 238), ("m_padA2D", 2605), ("m_padC0", 8),
            ("m_padCD", None), ("m_padEnd", 0), ("padded_vertex_count", 0), ("m_padA8", 168))])
        self.assertEqual([f["name"] for f in registry.data_fields(view)],
                         ["m_padC0", "m_padCD", "m_padEnd", "padded_vertex_count"])

    def audit(self, headers, *rows):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name, text in headers.items():
                path = root / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(text, encoding="utf-8")
            symbols = root / registry.SYMBOLS
            symbols.parent.mkdir()
            symbols.write_text("".join(json.dumps(dict(struct_name=owner, name=name, offset=offset,
                                                       type=spelling, size=size)) + "\n"
                                       for owner, name, offset, spelling, size in rows), encoding="utf-8")
            data = registry.build_registry(root)
        self.assertNotIn("parse", data["summary"]["counts"], data["issues"][:3])
        return [i for i in data["issues"] if i["code"] != "assert.missing"]

    def test_included_typedefs_arrays_and_qualifiers_against_both_sources(self):
        issues = self.audit({
            "decomp/include/common.h": """
                #include <stdint.h>
                typedef uint8_t bool8_t;
                using AkGameObjectID = uint32_t;
            """,
            "decomp/include/view.h": """
                #include "common.h"
                struct View {
                    bool8_t m_isReady;
                    AkGameObjectID m_gameObjIds[2];
                    volatile AkGameObjectID m_currentId;
                    uint32_t m_otherId;
                };
            """,
            "types/include/view.h": """
                #include <stdint.h>
                typedef uint32_t OtherID;
                struct dsf_View {
                    uint8_t is_ready;
                    uint32_t game_obj_ids[2];
                    uint32_t current_id;
                    OtherID other_id;
                };
            """,
        }, ("View", "is_ready", 0, "uint8_t", 1),
           ("View", "game_obj_ids", 4, "uint32_t[0x2]", 8),
           ("View", "current_id", 12, "uint32_t", 4),
           ("View", "other_id", 16, "uint32_t", 4))
        self.assertCountEqual([(i["code"], i["field"], i["severity"]) for i in issues],
                              [("field.qualifier", "m_currentId", "warning")] * 2)

    def test_each_definition_uses_its_visible_target_without_changing_odr(self):
        issues = self.audit({
            "decomp/include/a.h": """
                #include <stdint.h>
                typedef uint32_t AkID;
                struct Same { AkID id; };
                struct Different { AkID id; };
            """,
            "decomp/include/b.h": """
                #include <stdint.h>
                typedef int32_t AkID;
                struct Same { AkID id; };
                struct Different { uint32_t id; };
            """,
        }, ("Same", "id", 0, "uint32_t", 4), ("Different", "id", 0, "uint32_t", 4))
        self.assertCountEqual([(i["code"], i["type"]) for i in issues],
                              [("odr.typedef", "AkID"), ("odr.layout", "Different"),
                               ("field.type", "Same")])
        conflict = next(i for i in issues if i["code"] == "field.type")
        self.assertTrue(conflict["location"].startswith("decomp/include/b.h:"))

    def test_same_storage_without_member_identity_stays_in_conflict(self):
        issues = self.audit({
            "decomp/include/view.h": """
                typedef unsigned char bool8_t;
                struct View { bool8_t m_playerGlowEnabled[2]; bool8_t m_flag; };
                struct Other { bool8_t m_flag; };
            """,
            "types/include/view.h": """
                #include <stdint.h>
                struct dsf_View { uint8_t player_vis_flags[2]; uint8_t flag; };
            """,
        }, ("Other", "other", 0, "uint8_t", 1))
        self.assertCountEqual([(i["field"], i["code"]) for i in issues],
                              [(name, code) for name in ("m_playerGlowEnabled", "m_flag")
                               for code in ("field.name", "field.type")])

    def test_no_implicit_or_transitive_domain_conversions(self):
        issues = self.audit({
            "decomp/include/unrelated.h": "typedef unsigned AkMissingID;",
            "decomp/include/view.h": """
                #include <stdint.h>
                typedef uint8_t bool8_t;
                typedef uint32_t AkID;
                typedef uint32_t ptr32_t;
                typedef ptr32_t Address;
                struct View {
                    bool8_t flag;
                    bool native;
                    bool8_t sign;
                    ptr32_t raw;
                    Address address;
                    uint32_t unknown;
                    AkID domain;
                    AkID *pointer;
                    AkID matrix[2][3];
                    AkID count[2];
                };
            """,
        }, ("View", "flag", 0, "bool", 1), ("View", "native", 1, "uint8_t", 1),
           ("View", "sign", 2, "int8_t", 1), ("View", "raw", 4, "uint32_t", 4),
           ("View", "address", 8, "uint32_t", 4), ("View", "unknown", 12, "AkMissingID", 4),
           ("View", "domain", 16, "OtherID", 4), ("View", "pointer", 20, "uint32_t *", 4),
           ("View", "matrix", 24, "uint32_t[6]", 24), ("View", "count", 48, "uint32_t[3]", 12))
        self.assertCountEqual([i["field"] for i in issues if i["code"] == "field.type"],
                              "flag native sign raw address unknown domain pointer matrix count".split())
        self.assertEqual([i["field"] for i in issues if i["code"] == "field.size"], ["count"])

    def test_distinct_aliases_and_record_lookalikes_do_not_collapse(self):
        issues = self.audit({
            "decomp/include/view.h": """
                #include <stdint.h>
                typedef uint32_t AkBankID;
                struct View { AkBankID id; AkBankID data; };
            """,
            "types/include/view.h": """
                #include <stdint.h>
                typedef uint32_t AkPlayingID;
                struct dsf_uint32_t { unsigned word; };
                struct dsf_View { AkPlayingID id; dsf_uint32_t data; };
            """,
        })
        self.assertCountEqual([(i["code"], i["field"]) for i in issues],
                              [("field.type", "id"), ("field.type", "data")])

    def test_primitive_counterpart_must_be_an_integer_in_its_own_header(self):
        conflicts = ("int", "float", "void *", "unsigned[1]", "unsigned[1][1]")
        aliases = "using AkID = unsigned;\n"
        primitives = "#include <stdint.h>\n"
        for i, target in enumerate((*conflicts, "unsigned")):
            aliases += f"struct View{i} {{ AkID id; }};\n"
            primitives += f"struct View{i} {{ using uint32_t = {target}; uint32_t id; }};\n"
        for local, portable in ((aliases, primitives), (primitives, aliases)):
            with self.subTest(local_alias=local == aliases):
                issues = self.audit({"decomp/include/local.h": local,
                                     "types/include/ref.h": portable.replace("struct View", "struct dsf_View")})
                self.assertCountEqual([(i["code"], i["type"]) for i in issues],
                                      [("field.type", f"View{i}") for i in range(len(conflicts))])

    def test_fixed_integer_spelling_cannot_hide_a_record_or_enum_target(self):
        for declaration in ("struct uint32_t { int word; };", "enum uint32_t { Value };"):
            with self.subTest(declaration=declaration):
                issues = self.audit({"decomp/include/local.h": declaration + """
                    using AkID = uint32_t;
                    struct View { AkID id; uint32_t word; uint32_t tagged; };
                """}, ("View", "id", 0, "uint32_t", 4), ("View", "word", 4, "uint32_t", 4),
                    ("View", "tagged", 8, declaration.split()[0] + " uint32_t", 4))
                self.assertCountEqual([(i["code"], i["field"]) for i in issues],
                                      [("field.type", "id"), ("field.type", "word")])

    def test_literal_bounds_require_the_claimed_integer_shape(self):
        local = "#include <stdint.h>\n"
        rows = []
        conflicts = ("unsigned *", "int", "unsigned[1]", "float")
        for i, target in enumerate((*conflicts, "unsigned")):
            local += f"struct View{i} {{ using uint32_t = {target}; uint32_t id[2]; }};\n"
            rows.append((f"View{i}", "id", 0, "uint32_t[0x2]", 8))
        issues = self.audit({"decomp/include/local.h": local}, *rows)
        self.assertCountEqual([(i["code"], i["type"]) for i in issues],
                              [("field.type", f"View{i}") for i in range(len(conflicts))])

    def test_pointer_array_bounds_do_not_erase_hidden_pointer_depth(self):
        issues = self.audit({"decomp/include/local.h": """
            #include <stdint.h>
            struct View { uint32_t *values[2]; };
            struct Shadow { using uint32_t = unsigned *; uint32_t *values[2]; };
        """}, ("View", "values", 0, "uint32_t *[0x2]", 8),
            ("Shadow", "values", 0, "uint32_t *[0x2]", 8))
        self.assertEqual([(i["code"], i["type"]) for i in issues], [("field.type", "Shadow")])

    def test_identical_alias_spelling_does_not_override_header_evidence(self):
        def header(namespace, prefix, targets):
            declarations = "".join(f"using ID{i} = {target};" for i, target in enumerate(targets))
            fields = "".join(f"ID{i} value{i};" for i in range(len(targets)))
            return (f"namespace {namespace} {{ {declarations} }} using namespace {namespace};"
                    f"struct {prefix}View {{ {fields} }};")

        conflicts = [("unsigned", "int"), ("unsigned", "unsigned *"), ("unsigned", "unsigned[1]"),
                     ("unsigned *", "unsigned **"), ("unsigned[2][3]", "unsigned[3][2]"),
                     ("unsigned *[1]", "unsigned (*)[1]")]
        local, portable = zip(*conflicts, ("unsigned", "unsigned"))
        issues = self.audit({"decomp/include/local.h": header("A", "", local),
                             "types/include/ref.h": header("B", "dsf_", portable)})
        self.assertCountEqual([(i["code"], i["field"]) for i in issues],
                              [("field.type", f"value{i}") for i in range(len(conflicts))])

    def test_only_literal_bounds_compare_numerically_without_typedef_evidence(self):
        self.assertIsNone(registry.type_difference("uint8_t[2][160]", "uint8_t [ 0X2 ][0xa0]"))
        self.assertEqual(registry.type_difference("uint8_t[2]", "uint8_t[0x2]", same_member=False), "type")
        for a, b in (("uint8_t[2][3]", "uint8_t[0x6]"), ("uint8_t[2]", "uint8_t[0x3]"),
                     ("uint8_t[2]", "uint8_t[0x1+1]"), ("uint8_t[N]", "uint8_t[0x2]"),
                     ("Box<2>", "Box<0x2>"), ("bool8_t", "uint8_t"), ("AkID", "uint32_t")):
            with self.subTest(a=a, b=b):
                self.assertEqual(registry.type_difference(a, b), "type")
        issues = self.audit({"decomp/include/a.h": "typedef unsigned AkID;"},
                            ("Data", "buffer", 0, "uint8_t[160]", 160),
                            ("Data", "buffer", 0, "uint8_t[0xA0]", 160),
                            ("Data", "id", 160, "AkID", 4),
                            ("Data", "id", 160, "uint32_t", 4))
        self.assertEqual([(i["code"], i["field"], i["differences"]) for i in issues],
                         [("symbol.conflict", "id", ["type"])])


if __name__ == "__main__":
    unittest.main(verbosity=2)
