#!/usr/bin/env python3
"""Offline registry tests. Requires the libclang wheel, no SDK or game files."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools/type_registry.py"
SYMBOLS = "symbols/fields.jsonl"


def field(owner, name, offset, spelling, size=4, **extra):
    return dict(struct_name=owner, name=name, offset=hex(offset), type=spelling, size=size, **extra)


class FixtureTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.write(SYMBOLS, "")

    def write(self, relative, text):
        path = self.root / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")

    def symbols(self, *rows):
        self.write(SYMBOLS, "".join(json.dumps(row) + "\n" for row in rows))

    def cli(self, *args, status):
        result = subprocess.run([sys.executable, str(SCRIPT),
                                 "--root", str(self.root), *args], capture_output=True, text=True)
        self.assertEqual(result.returncode, status, result.stderr or result.stdout[:1000])
        return result.stdout

    def check(self, status=1):
        data = json.loads(self.cli("--check", "--json", status=status))
        self.assertNotIn("parse", data["summary"]["counts"], data["issues"][:3])
        return data

    def test_odr_size_alignment_bases_enum_and_typedef(self):
        self.write("decomp/include/a.h", """
            struct Left { int n; };
            struct View : public Left { char value; };
            enum State { Ready = 1 };
            typedef unsigned int Id;
        """)
        self.write("decomp/include/sub/b.h", """
            struct Right { int n; };
            struct __declspec(align(16)) View : public Right { int value[4]; };
            enum State { Ready = 2 };
            typedef float Id;
        """)
        data = self.check()
        odr = {i["type"]: i for i in data["issues"] if i["code"].startswith("odr.")}
        self.assertEqual(odr["View"]["code"], "odr.layout")
        self.assertEqual(set(odr["View"]["differences"]), {"size", "align", "bases", "fields"})
        self.assertEqual(odr["State"]["code"], "odr.enum")
        self.assertEqual(odr["Id"]["code"], "odr.typedef")
        self.assertEqual(len(odr["View"]["sites"]), 2)

    def test_conflicting_layout_even_when_size_matches(self):
        self.write("decomp/include/a.h", "struct Pair { int x, y; };")
        self.write("decomp/include/b.h", "struct Pair { int y, x; };")
        issue = next(i for i in self.check()["issues"] if i["code"] == "odr.layout")
        self.assertEqual(issue["differences"], ["fields"])

    def test_virtual_base_even_when_size_and_alignment_match(self):
        for header, spec in (("a", "E"), ("b", "virtual E")):
            self.write(f"decomp/include/{header}.h",
                       "struct E {}; struct __declspec(align(8)) D : " + spec + " {};")
        data = self.check()
        issue = next(i for i in data["issues"] if i["type"] == "D")
        self.assertEqual((issue["code"], issue["differences"]), ("odr.layout", ["bases"]))
        plain, virtual = data["types"]["D"]["definitions"]
        self.assertEqual([d["size"] for d in (plain, virtual)], [8, 8])
        self.assertEqual([d["align"] for d in (plain, virtual)], [8, 8])
        self.assertEqual(plain["bases"], ["public E"])
        self.assertEqual(virtual["bases"], ["public virtual E"])
        self.assertEqual(plain["base_layout"], {"offsets": {"E": 0}, "vbptrs": []})
        self.assertEqual(virtual["base_layout"], {"offsets": {"virtual E": 4}, "vbptrs": [0]})

    def test_same_base_names_different_offsets(self):
        for header, member in (("a", "int x;"), ("b", "int x[2];")):
            self.write(f"decomp/include/{header}.h",
                       "struct A {" + member + "}; struct B {int y;}; "
                       "struct __declspec(align(16)) D : A, B {};")
        data = self.check()
        issue = next(i for i in data["issues"] if i["type"] == "D")
        self.assertEqual(issue["differences"], ["bases"])
        self.assertEqual([d["base_layout"]["offsets"]["B"]
                          for d in data["types"]["D"]["definitions"]], [4, 8])

    def test_inherited_vbptr_excludes_embedded_members(self):
        self.write("decomp/include/derived.h", """
            struct E {};
            struct Base : virtual E { int x; };
            struct Derived : Base { Base embedded; };
        """)
        record = self.check(0)["types"]["Derived"]["definitions"][0]
        self.assertEqual(record["base_layout"]["vbptrs"], [0])
        self.assertIn("virtual E", record["base_layout"]["offsets"])

    def test_bitfield_width_and_bit_position_against_canonical_header(self):
        self.write("decomp/include/local.h", "struct Flags { unsigned flag:1; unsigned next:1; };")
        self.write("types/include/Flags.h", "struct dsf_Flags { unsigned flag:7; unsigned next:1; };")
        issues = [(i["code"], i["field"]) for i in self.check()["issues"] if "field" in i]
        self.assertCountEqual(issues, [("field.width", "flag"), ("field.bit_offset", "next")])
        self.write("decomp/include/local.h", "struct Flags { unsigned flag:7; unsigned next:1; };")
        data = self.check(0)
        self.assertEqual(data["types"]["Flags"]["definitions"][0]["coverage"]["types/include/Flags.h"],
                         {"claimed": 2, "total": 2})

    def test_vc9_stl_layouts(self):
        self.write("decomp/include/layout.h", """
            #include <bitset>
            #include <string>
            #include <vector>
            #include <fstream>
            struct X { std::wstring w; std::ifstream f; int z; };
            struct Y { std::vector<int> v; std::string s; std::bitset<32> bits; std::bitset<0> empty; };
        """)
        types = self.check(0)["types"]
        fields = [f for name in ("X", "Y") for f in types[name]["definitions"][0]["fields"]]
        self.assertEqual([f["size"] for f in fields], [28, 140, 4, 24, 28, 4, 4])
        self.assertEqual(fields[2]["offset"], 168)

    def test_common_headers_reject_pack_one(self):
        for name in ("dsf_decomp.h", "common/PointerArgHandle.h", "common/dsf_integer_types.h",
                     "common/dsf_base.h", "common/dsf_math.h"):
            path = "decomp/include/" + name
            self.write(path, (ROOT / path).read_text(encoding="utf-8"))
        self.check(0)
        for header, token in (("base", "service_slot_ref_align"), ("math", "vec4f_words_align")):
            self.write("decomp/include/packed.h", '#pragma pack(push, 1)\n'
                       f'#include "common/dsf_{header}.h"\n#pragma pack(pop)\n')
            data = json.loads(self.cli("--check", "--json", status=1))
            self.assertTrue(any(i["code"] == "parse" and token in i["message"] for i in data["issues"]))

    def test_moved_field_and_wrong_width_against_both_sources(self):
        self.write("types/include/Vehicle.h", """
            typedef struct dsf_Vehicle { int value; float speed; } dsf_Vehicle;
        """)
        self.write("decomp/include/local.h", """
            struct Vehicle { char m_pad_00[4]; short m_value; int m_speed; };
        """)
        self.symbols(field("dsf_Vehicle", "value", 0, "int32_t"), field("Vehicle", "speed", 4, "float"))
        data = self.check()
        for code in ("field.offset", "field.type", "field.size"):
            refs = {i["reference"].split(":")[0] for i in data["issues"] if i["code"] == code}
            self.assertEqual(refs, {"types/include/Vehicle.h", "symbols/fields.jsonl"})
        self.assertIn("layout.size", data["summary"]["counts"])

    def test_portable_prefix_does_not_merge_namespace_owners(self):
        self.write("decomp/include/local.h", "namespace dsf_net { struct Frame { float value; }; }")
        self.write("types/include/portable.h", "namespace net { struct Frame { int value; }; }")
        self.symbols(field("net::Frame", "value", 0, "int"),
                     field("dsf_net::Frame", "value", 0, "float"))
        types = self.check(0)["types"]
        for owner in ("net::Frame", "dsf_net::Frame"):
            entry = types[owner]
            self.assertEqual([r["owner"] for r in entry["symbols"]], [owner])
            self.assertEqual([d["name"] for d in entry["definitions"]], [owner])
            self.assertEqual(entry["definitions"][0]["coverage"], {SYMBOLS: {"claimed": 1, "total": 1}})

    def test_qualified_pointees_keep_portable_looking_identifiers(self):
        self.write("decomp/include/local.h", """
            namespace dsf_net { struct Frame; }
            namespace net { struct dsf_Frame; }
            struct Frame;
            struct View { dsf_net::Frame *input; net::dsf_Frame *output; Frame *other; };
        """)
        self.write("types/include/portable.h", """
            namespace net { struct Frame; }
            struct dsf_Frame;
            struct dsf_View { net::Frame *input; net::Frame *output; dsf_Frame *other; };
        """)
        errors = [i for i in self.check()["issues"] if i["severity"] == "error"]
        self.assertCountEqual([(i["code"], i["field"]) for i in errors],
                              [("field.type", "input"), ("field.type", "output")])

    def test_template_scope_keeps_qualified_portable_looking_names(self):
        self.write("decomp/include/local.h", """
            template<class T> struct Box { struct dsf_Node; struct Node; };
            struct View { Box<int>::dsf_Node *child; Box<int>::Node *other; };
        """)
        self.symbols(field("View", "child", 0, "Box<int>::Node *"),
                     field("View", "other", 4, "Box<int> :: Node *"))
        errors = [i for i in self.check()["issues"] if i["severity"] == "error"]
        self.assertEqual([(i["code"], i["field"]) for i in errors], [("field.type", "child")])

    def test_name_collisions_cannot_hide_displaced_primary(self):
        for member, occupant in (
                ("m_trackId", field("Gauge", "distance", 0, "int", aliases=["track_id"])),
                ("m_trackId", field("Gauge", "track_id", 0, "int")),
                ("track_id", field("Gauge", "trackId", 0, "int"))):
            with self.subTest(occupant=occupant["name"]):
                self.write("decomp/include/view.h", f"struct Gauge {{ int {member}; }};")
                self.symbols(occupant, field("dsf_Gauge", "track_id", 4, "float", aliases=["trackId"]))
                data = self.check()
                errors = [i for i in data["issues"] if i["severity"] == "error"]
                conflicts = [i for i in errors if i["code"] == "symbol.conflict"]
                self.assertEqual(len(conflicts), int(occupant["name"] == "track_id"))
                errors = [i for i in errors if i not in conflicts]
                self.assertCountEqual([(i["code"], i["reference"]) for i in errors],
                                      [("field.offset", SYMBOLS + ":2"), ("field.type", SYMBOLS + ":2")])
                view = data["types"]["Gauge"]["definitions"][0]
                self.assertEqual(view["coverage"][SYMBOLS], {"claimed": 1, "total": 2})

    def test_distinct_primary_spellings_can_share_a_normalized_name(self):
        self.write("decomp/include/view.h", "struct Gauge { int track_id; float m_trackId; int old; };")
        self.symbols(field("Gauge", "track_id", 0, "int"), field("Gauge", "trackId", 4, "float"),
                     field("Gauge", "current", 8, "int", aliases=["old"]))
        view = self.check(0)["types"]["Gauge"]["definitions"][0]
        self.assertEqual(view["coverage"][SYMBOLS], {"claimed": 3, "total": 3})

    def test_x86_reference_fields_occupy_pointer_slots(self):
        self.write("decomp/include/view.h", "struct Opaque; typedef double &Ref; "
                   "struct View { char &tag; Ref value; Opaque &item; int (&items)[3]; };")
        fields = self.check(0)["types"]["View"]["definitions"][0]["fields"]
        self.assertEqual([(f["offset"], f["size"]) for f in fields], [(n, 4) for n in (0, 4, 8, 12)])

    def test_distinct_engine_suffix_owner_takes_precedence(self):
        self.write("decomp/include/a.h", "struct VoiceChatEngine { int m_services; float mixer; };")
        self.symbols(field("Engine", "host", 0, "void *"),
                     field("dsf_VoiceChatEngine", "services", 0, "int"),
                     field("dsf_VoiceChatEngine", "mixer", 4, "float"))
        data = self.check(0)
        self.assertEqual(data["engine"]["views"], 0)
        view = data["types"]["VoiceChatEngine"]["definitions"][0]
        self.assertEqual(view["coverage"][SYMBOLS], {"claimed": 2, "total": 2})
        self.assertFalse([i for i in data["issues"] if i["code"].startswith("engine.")])

    def test_portable_typedef_outranks_engine_suffix_and_supplies_layout(self):
        self.write("types/include/audio.h",
                   "typedef struct dsf_AudioState { float m_level; } dsf_AudioEngine;")
        self.write("decomp/include/local.h",
                   "struct AudioEngine { int m_level; }; struct DebugEngine { int m_level; };")
        self.symbols(field("Engine", "level", 0, "int"))
        data = self.check()
        self.assertEqual(data["engine"]["views"], 1)
        errors = [i for i in data["issues"] if i["severity"] == "error"]
        self.assertEqual([(i["code"], i["canonical"], i["reference"]) for i in errors],
                         [("field.type", "AudioEngine", "types/include/audio.h:1")])
        view = data["types"]["AudioEngine"]["definitions"][0]
        self.assertEqual(view["coverage"], {"types/include/audio.h": {"claimed": 1, "total": 1}})

    def test_engine_backing_array_exemption_excludes_scalars(self):
        self.write("decomp/include/local.h", """
            typedef void *Slots[2];
            struct Engine { union { Slots m_serviceSlots; struct { int m_services; int count; }; }; };
            struct DebugEngine { void *m_services[2]; };
            struct TestEngine { int (*m_services)[2]; };
        """)
        self.symbols(field("Engine", "services", 0, "float"), field("Engine", "count", 4, "int"))
        data = self.check()
        self.assertEqual(data["engine"]["claims"], 3)
        self.assertCountEqual([(i["code"], i["type"], i["field"]) for i in data["issues"] if "field" in i],
                              [("engine.type", "Engine", "m_services"), ("engine.type", "TestEngine", "m_services")])

    def test_contradictory_primary_records_without_header_occupant(self):
        self.write("decomp/include/a.h", "struct Gauge;")
        self.symbols(field("Gauge", "value", 0, "int"),
                     field("dsf_Gauge", "value", 4, "float"),
                     field("Gauge", "old", 8, "int", aliases=["value"]),
                     field("Gauge", "flags", 12, "int", width=1, bit_offset=96),
                     field("Gauge", "flags", 12, "int", width=2, bit_offset=97),
                     field("Gauge", "unrelated", 0, "float"),
                     field("Gauge", "old", 8, "int32_t"),
                     field("Other", "value", 16, "float", build="pc-1.04"),
                     field("Other", "value", 8, "int", build="x360"))
        data = self.check()
        self.assertEqual(data["summary"]["symbols"], 8)
        self.assertEqual([(i["field"], i["differences"], i["sites"]) for i in data["issues"]],
                         [("value", ["offset", "type"], [SYMBOLS + ":1", SYMBOLS + ":2"]),
                          ("flags", ["bit_offset", "width"], [SYMBOLS + ":4", SYMBOLS + ":5"])])

    def test_duplicate_integer_spellings_preserve_signedness_and_width(self):
        self.write("decomp/include/local.h", "struct View;")
        equivalent = [("unsigned", "unsigned int"), ("int", "signed int"), ("short", "short int"),
                      ("unsigned short int", "uint16_t"), ("signed short", "int16_t")]
        distinct = [("unsigned", "int"), ("short", "unsigned short"), ("short", "int"),
                    ("char", "signed char"), ("unsigned long", "unsigned int")]
        self.symbols(*(field("View", f"value{i}", i * 4, spelling)
                       for i, pair in enumerate(distinct + equivalent) for spelling in pair))
        issues = self.check()["issues"]
        self.assertEqual([(i["code"], i["field"], i["differences"]) for i in issues],
                         [("symbol.conflict", f"value{i}", ["type"]) for i in range(len(distinct))])

    def test_void_pointer_callback_refinements_and_scalar_alias(self):
        self.write("decomp/include/local.h", "typedef void (__cdecl *Callback)(int); typedef unsigned Handle; "
                   "typedef void **Table; struct Entry { Callback start; void *stop; Handle handle; "
                   "Callback notify; Table entries; };")
        self.symbols(field("Entry", "start", 0, "void *"), field("Entry", "stop", 4, "void (*)(int)"),
                     field("Entry", "handle", 8, "void *"), field("Entry", "notify", 12, "ptr32_t"),
                     field("Entry", "entries", 16, "void *"))
        self.assertCountEqual([(i["field"], i["code"]) for i in self.check()["issues"] if "field" in i],
                              [("start", "field.refinement"), ("stop", "field.refinement"),
                               ("handle", "field.type"), ("entries", "field.type")])

    def test_invalid_field_evidence_cannot_claim_storage(self):
        self.write("decomp/include/view.h", "struct View { int count; };")
        for change in (dict(offset=False), dict(size=4.0), dict(size=-1), dict(aliases="count"),
                       dict(aliases=[None]), dict(width=True), dict(bit_offset=0.5)):
            with self.subTest(change=change):
                self.symbols(dict(field("View", "count", 0, "int"), **change))
                self.cli("--check", status=2)

    def test_chained_portable_typedef_uses_record_layout(self):
        self.write("types/include/audio.h",
                   "struct dsf_Audio { float level; }; typedef dsf_Audio Mix; typedef Mix dsf_MixEngine;")
        self.write("decomp/include/local.h", "struct MixEngine { int level; };")
        self.assertEqual(self.check()["summary"]["counts"]["field.type"], 1)

    def test_void_pointer_refinement_requires_another_pointer(self):
        self.write("decomp/include/local.h", "struct View { void *raw; void *typed; void *handle; };")
        self.symbols(field("View", "raw", 0, "void *"), field("View", "raw", 0, "uint32_t"),
                     field("View", "typed", 4, "Node *"), field("View", "typed", 4, "void *"),
                     field("View", "handle", 8, "ptr32_t"), field("View", "handle", 8, "Node *"),
                     field("View", "scalar", 12, "uint32_t"), field("View", "scalar", 12, "ptr32_t"))
        issues = [i for i in self.check()["issues"] if "field" in i]
        self.assertCountEqual([(i["code"], i["field"], i["severity"]) for i in issues],
                              [("symbol.conflict", "raw", "error"), ("symbol.conflict", "scalar", "error"),
                               ("field.type", "raw", "error"), ("field.refinement", "typed", "warning"),
                               ("field.refinement", "handle", "warning")])

    def test_engine_union_slot_metadata_and_scalar_pointer_conflict(self):
        self.write("types/include/Engine.h", """
            typedef unsigned int ptr32_t;
            struct dsf_Engine { ptr32_t audio; unsigned int count; };
        """)
        self.write("decomp/include/directory.h", """
            struct Audio;
            struct AudioEngineDirectory {
                union {
                    void *m_serviceSlots[3];
                    struct { unsigned m_pad_000; Audio *m_audio; void *extra; };
                };
            };
        """)
        self.symbols(field("Engine", "audio", 0, "Audio*", slot_index=1, engine_global_va="0xFE7228"),
                     field("Engine", "count", 4, "uint32_t"),
                     field("Engine", "missing", 12, "void *"))
        data = self.check()
        self.assertEqual(data["summary"]["counts"]["engine.slot"], 2)
        self.assertIn("engine.missing", data["summary"]["counts"])
        self.assertIn("engine.unmapped", data["summary"]["counts"])
        for code in ("engine.offset", "engine.type"):
            self.assertTrue(any(i["code"] == code and i["offset"] == 4 for i in data["issues"]))
        self.assertEqual(data["engine"]["claims"], 2)

    def test_canonical_header_drift_without_local_definition(self):
        self.write("types/include/Stream.h", "struct dsf_Stream { float state; };")
        self.symbols(field("Stream", "state", 8, "uint16_t", 2))
        counts = self.check()["summary"]["counts"]
        for code in ("field.offset", "field.type", "field.size"):
            self.assertEqual(counts[code], 1)

    def test_canonical_engine_without_any_slot_rows(self):
        self.write("types/include/Engine.h", "struct dsf_Engine { int audio; int _pad_004; };")
        self.symbols(field("Other", "audio", 0, "int"))
        data = self.check()
        errors = [i for i in data["issues"] if i["severity"] == "error"]
        self.assertEqual([(i["code"], i["field"]) for i in errors], [("engine.unmapped", "audio")])
        engine = data["types"]["Engine"]["definitions"][0]
        self.assertEqual(engine["coverage"][SYMBOLS], {"claimed": 0, "total": 0})

    def test_pointer_representation_and_qualifiers(self):
        self.write("types/include/Engine.h",
                   "typedef unsigned int ptr32_t; struct dsf_Engine { ptr32_t camera; };")
        self.write("decomp/include/view.h",
                   "class Camera; struct Engine { Camera * volatile m_camera; };")
        self.symbols(field("Engine", "camera", 0, "dsf_Camera *",
                           slot_index=0, engine_global_va="0x00FE7234"))
        counts = self.check(0)["summary"]["counts"]
        self.assertEqual(counts["engine.qualifier"], 1)
        self.assertNotIn("engine.type", counts)

    def test_valid_packed_layout_aliases_and_assertion_scope(self):
        self.write("decomp/include/view.h", """
            #include <stdint.h>
            #include <stddef.h>
            #pragma pack(push, 1)
            struct Packed { char tag; uint32_t m_trackId; float points[2][3]; };
            #pragma pack(pop)
            static_assert(offsetof(Packed, m_trackId) == 1, "id");
            typedef char assert_packed[sizeof(Packed) == 29 ? 1 : -1];
            // static_assert(sizeof(Other) == 4, "ignored");
            struct Other { int x; };
            inline int size() { return sizeof(Other); }
            namespace left { struct Other { short x; }; }
            class Opaque;
            template<class T> struct Ref { T *ptr; };
        """)
        self.symbols(field("Packed", "track_id", 1, "uint32_t"),
                     field("Packed", "coords", 5, "float[2][3]", 24, aliases=["points"]))
        data = self.check(0)
        packed = data["types"]["Packed"]["definitions"][0]
        self.assertEqual((packed["size"], packed["align"]), (29, 1))
        self.assertEqual(packed["checks"], ["m_trackId", "sizeof"])
        self.assertEqual(data["types"]["Opaque"]["definitions"], [])
        self.assertEqual(data["types"]["Ref"]["definitions"][0]["size"], None)
        missing = {i["type"] for i in data["issues"] if i["code"] == "assert.missing"}
        self.assertEqual(missing, {"Other", "left::Other", "Ref"})
        self.assertNotIn("field.name", data["summary"]["counts"])

    def test_clean_repeats_anonymous_fields_and_reports(self):
        header = """
            struct Vec4f { float x, y, z, w; };
            struct Vec4fWords { union { Vec4f v; unsigned words[4]; }; };
            struct Nested { int n; struct { int value; } entry; };
            typedef struct { int tag; } Pod;
        """
        self.write("decomp/include/a.h", header + "namespace { struct Internal { int x; }; }")
        self.write("decomp/include/b.h", header + "namespace { struct Internal { char x; }; }")
        data = self.check(0)
        self.assertIn("dsf::Vec4f", {g["target"] for g in data["aliases"]})
        nested = data["types"]["Nested"]["definitions"][0]
        self.assertEqual([f["name"] for f in nested["fields"]], ["n", "entry"])
        output = self.root / "reports/audit.md"
        self.cli("--markdown", "--out", str(output), status=0)
        self.assertIn("Vec4fWords", output.read_text(encoding="utf-8"))

    def test_nested_member_type_change_preserves_odr_evidence(self):
        for name, spelling in (("a", "int"), ("b", "float")):
            self.write(f"decomp/include/{name}.h",
                       "struct Outer { struct { " + spelling + " value; } element; };")
        issue = next(i for i in self.check()["issues"] if i["code"] == "odr.layout")
        self.assertEqual(issue["type"], "Outer")

    def test_explicit_template_specializations_do_not_collide_in_odr(self):
        self.write("decomp/include/a.h", """
            template<class T, int N> struct Pool {
                typedef T Entry;
                T items[N];
            };
            template<class T> struct Box { T value; };
        """)
        self.write("decomp/include/b.h", """
            template<class T, int N> struct Pool;
            template<> struct Pool<int, 4> {
                typedef int Entry;
                int items[4];
            };
            static_assert(sizeof(Pool<int, 4>) == 16, "pool4");
            template<class T> struct Box;
            template<> struct Box<short> { short value; };
            static_assert(offsetof(Box<short>, value) == 0, "box_short");
        """)
        self.write("decomp/include/c.h", """
            template<class T, int N> struct Pool;
            template<> struct Pool<short, 2> {
                typedef short Entry;
                short items[2];
            };
            static_assert(sizeof(Pool<short, 2>) == 4, "pool2");
        """)
        data = self.check(0)
        self.assertIn("Pool<int, 4>", data["types"])
        self.assertIn("Pool<short, 2>", data["types"])
        self.assertIn("Box<short>", data["types"])
        self.assertEqual(data["types"]["Pool<int, 4>"]["definitions"][0]["checks"], ["sizeof"])
        self.assertEqual(data["types"]["Box<short>"]["definitions"][0]["checks"], ["value"])
        self.assertFalse([i for i in data["issues"] if i["code"].startswith("odr.")])
        # Negative check: conflicting definitions of the same explicit specialization still report ODR.
        self.write("decomp/include/d.h", """
            template<class T, int N> struct Pool;
            template<> struct Pool<int, 4> {
                typedef int Entry;
                int items[8];
            };
            static_assert(sizeof(Pool<int, 4>) == 32, "pool4_conflict");
        """)
        conflict = [i for i in self.check(1)["issues"] if i["code"] == "odr.layout"]
        self.assertEqual([i["type"] for i in conflict], ["Pool<int, 4>"])

    def test_nested_template_arguments_in_layout_checks(self):
        self.write("decomp/include/nested.h", """
            template<class T> struct Node { T value; };
            template<class T, int N, class NodeT> struct Ring { NodeT nodes[N]; };
            static_assert(sizeof(Ring<int, 4, Node<int> >) == 16, "ring");
            static_assert(offsetof(Node<int>, value) == 0, "node");
        """)
        data = self.check(0)
        self.assertEqual(data["types"]["Ring"]["definitions"][0]["checks"], ["sizeof"])
        self.assertEqual(data["types"]["Node"]["definitions"][0]["checks"], ["value"])
        self.assertNotIn("assert.missing", data["summary"]["counts"])

    def test_dsf_check_size_and_direct_typedef_predicate_enforcement(self):
        self.write("decomp/include/checks.h", """
            #include <stddef.h>
            #define DSF_CHECK_SIZE(T, sz) typedef char dsf_chk_sz_##T[(sizeof(T) == (sz)) ? 1 : -1]
            #define DSF_CHECK_OFF(T, f, off) typedef char dsf_chk_off_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
            struct Plain { int x; };
            struct PlainExpr { int x; int y; };
            template<class T> struct Box { T value; };
            struct MsgOk { int x; };
            struct UncheckedBuf { int x; };
            template<class T> struct UncheckedTpl { T x; };
            struct Commented { int x; };
            struct PtrOnly { int x; };
            struct AlignOnly { int x; };
            DSF_CHECK_SIZE(Plain, 4);
            DSF_CHECK_OFF(Plain, x, 0);
            DSF_CHECK_SIZE(PlainExpr, (4 + 4));
            typedef char dsf_chk_box_sz[(sizeof(Box<int>) == (2 + 2)) ? 1 : -1];
            typedef char dsf_chk_box_off[(offsetof(Box<int>, value) == 0) ? 1 : -1];
            static_assert(sizeof(MsgOk) == 4, "msg);still_valid");
            typedef char plain_buf[sizeof(UncheckedBuf)];
            typedef char tpl_buf[sizeof(UncheckedTpl<int>)];
            // DSF_CHECK_SIZE(Commented, 4);
            typedef char ptr_only_chk[(sizeof(PtrOnly *) == 4) ? 1 : -1];
            typedef char align_only_chk[(__alignof(AlignOnly) == 4) ? 1 : -1];
        """)
        data = self.check(0)
        self.assertEqual(data["types"]["Plain"]["definitions"][0]["checks"], ["sizeof", "x"])
        self.assertEqual(data["types"]["PlainExpr"]["definitions"][0]["checks"], ["sizeof"])
        self.assertEqual(data["types"]["Box"]["definitions"][0]["checks"], ["sizeof", "value"])
        self.assertEqual(data["types"]["MsgOk"]["definitions"][0]["checks"], ["sizeof"])
        missing = {i["type"] for i in data["issues"] if i["code"] == "assert.missing"}
        self.assertEqual(missing, {"UncheckedBuf", "UncheckedTpl", "Commented", "PtrOnly", "AlignOnly"})

    def test_header_scoped_assertion_typedefs_excluded_without_hiding_real_char1(self):
        self.write("decomp/include/a.h", """
            #define DSF_MOD_A_STATIC_ASSERT(cond, name) typedef char dsf_mod_a_sa_##name[(cond) ? 1 : -1]
            #define DSF_CHECK_SIZE(T, sz) typedef char dsf_chk_sz_##T[(sizeof(T) == (sz)) ? 1 : -1]
            struct Alpha { int x; };
            template<class T> struct DepBox {
                T x;
                typedef char dep_assert[sizeof(T) == 4 ? 1 : -1];
            };
            DSF_MOD_A_STATIC_ASSERT(sizeof(Alpha) == 4, alpha_size);
            DSF_CHECK_SIZE(Alpha, 4);
            typedef char SharedAssertName[(sizeof(Alpha) == 4) ? 1 : -1];
            typedef char FlippedAssert[!(sizeof(Alpha) == 4) ? -1 : 1];
            typedef char check_real[1];
            typedef char real_plus[true ? +1 : +1];
            typedef char real_zero[true ? 1 : 0];
        """)
        self.write("decomp/include/b.h", """
            struct Beta { short x; };
            typedef char SharedAssertName[(sizeof(Beta) == 2) ? 1 : -1];
            typedef char check_real[2];
        """)
        data = self.check(1)
        assert_names = {d["name"] for d in data["assertion_typedefs"]}
        self.assertTrue({"dsf_mod_a_sa_alpha_size", "dsf_chk_sz_Alpha",
                         "SharedAssertName", "FlippedAssert", "DepBox::dep_assert"} <= assert_names)
        for hidden in ("dsf_mod_a_sa_alpha_size", "dsf_chk_sz_Alpha",
                       "SharedAssertName", "FlippedAssert", "DepBox::dep_assert"):
            self.assertNotIn(hidden, data["types"])
        for kept in ("check_real", "real_plus", "real_zero"):
            self.assertIn(kept, data["types"])
        odr = [i for i in data["issues"] if i["code"].startswith("odr.")]
        self.assertEqual([(i["code"], i["type"]) for i in odr], [("odr.typedef", "check_real")])

    def test_same_header_typedef_alias_layout_checks(self):
        self.write("decomp/include/base.h", "struct CrossHdr { int x; };")
        self.write("decomp/include/aliases.h", """
            #include <stddef.h>
            #include "base.h"
            #define DSF_ALIAS_STATIC_ASSERT(cond, name) typedef char dsf_alias_sa_##name[(cond) ? 1 : -1]
            template<class T, int N> struct FixedList { T items[N]; int count; };
            typedef FixedList<int, 4> IntList4;
            struct Holder {
                int tag;
                typedef FixedList<short, 2> ShortList2;
            };
            DSF_ALIAS_STATIC_ASSERT(sizeof(Holder) == 4, holder_sz);
            DSF_ALIAS_STATIC_ASSERT(sizeof(IntList4) == 20, list_sz);
            DSF_ALIAS_STATIC_ASSERT(offsetof(IntList4, count) == 16, list_cnt);
            DSF_ALIAS_STATIC_ASSERT(sizeof(Holder::ShortList2) == 8, short_list_sz);

            struct Named { int x; };
            typedef Named NamedAlias;
            DSF_ALIAS_STATIC_ASSERT(sizeof(NamedAlias) == 4, named_sz);

            struct PtrOnly { int x; };
            typedef PtrOnly *PtrAlias;
            DSF_ALIAS_STATIC_ASSERT(sizeof(PtrAlias) == 4, ptr_sz);

            struct ArrOnly { int x; };
            typedef ArrOnly ArrAlias[2];
            DSF_ALIAS_STATIC_ASSERT(sizeof(ArrAlias) == 8, arr_sz);

            struct GlobalDup { int x; };
            namespace ns {
                struct GlobalDup { short x; };
                typedef GlobalDup NsAlias;
            }
            DSF_ALIAS_STATIC_ASSERT(sizeof(ns::NsAlias) == 2, ns_dup_sz);

            template<class T> struct SpecBox { T v; };
            template<> struct SpecBox<short> { short v; };
            typedef SpecBox<short> ShortSpecBox;
            DSF_ALIAS_STATIC_ASSERT(sizeof(ShortSpecBox) == 2, spec_sz);

            typedef CrossHdr CrossAlias;
            DSF_ALIAS_STATIC_ASSERT(sizeof(CrossAlias) == 4, cross_sz);
        """)
        data = self.check(0)
        self.assertEqual(data["types"]["FixedList"]["definitions"][0]["checks"], ["count", "sizeof"])
        self.assertEqual(data["types"]["Named"]["definitions"][0]["checks"], ["sizeof"])
        self.assertEqual(data["types"]["ns::GlobalDup"]["definitions"][0]["checks"], ["sizeof"])
        self.assertEqual(data["types"]["SpecBox<short>"]["definitions"][0]["checks"], ["sizeof"])
        missing = {i["type"] for i in data["issues"] if i["code"] == "assert.missing"}
        self.assertEqual(missing, {"PtrOnly", "ArrOnly", "GlobalDup", "SpecBox", "CrossHdr"})

    def test_void_pointer_array_refinements_and_negative_bounds(self):
        self.write("decomp/include/arrays.h", """
            #include <stdint.h>
            struct Node;
            typedef int *IntPtr;
            struct View {
                Node *items[4];
                Node *grid[2][4];
                void *raw_items[4];
                Node **double_ptrs[4];
                IntPtr *hidden_double[4];
                Node (*ptr_to_arr)[4];
                uint32_t scalars[4];
                Node *wrong_len[2];
                Node *flat_len[8];
            };
            static_assert(sizeof(View) == 156, "view");
        """)
        self.symbols(
            field("View", "items", 0, "void *[4]", 16),
            field("View", "grid", 16, "void *[0x2][0x4]", 32),
            field("View", "raw_items", 48, "Node *[4]", 16),
            field("View", "double_ptrs", 64, "void *[4]", 16),
            field("View", "hidden_double", 80, "void *[4]", 16),
            field("View", "ptr_to_arr", 96, "void *[4]", 16),
            field("View", "scalars", 100, "void *[4]", 16),
            field("View", "wrong_len", 116, "void *[4]", 16),
            field("View", "flat_len", 124, "void *[2][4]", 32),
        )
        data = self.check(1)
        by_field = [(i["field"], i["code"], i["severity"])
                    for i in data["issues"] if i["code"].startswith("field.")]
        self.assertCountEqual(by_field, [
            ("items", "field.refinement", "warning"),
            ("grid", "field.refinement", "warning"),
            ("raw_items", "field.refinement", "warning"),
            ("double_ptrs", "field.type", "error"),
            ("hidden_double", "field.type", "error"),
            ("ptr_to_arr", "field.type", "error"),
            ("ptr_to_arr", "field.size", "error"),
            ("scalars", "field.type", "error"),
            ("wrong_len", "field.type", "error"),
            ("wrong_len", "field.size", "error"),
            ("flat_len", "field.type", "error"),
        ])

    def test_partial_specialization_layout_checks_and_negative_controls(self):
        self.write("decomp/include/primary.h", """
            template<class T, int N> struct Pool { T items[N]; int count; };
            template<class T> struct Box { T value; int tag; };
        """)
        # Checked partial specialization (mirrors ZapVehiclePool.h): must NOT be in headers_without_checks.
        self.write("decomp/include/checked_partial.h", """
            #include "primary.h"
            #define DSF_LAYOUT_ASSERT(cond, name) typedef char dsf_la_##name[(cond) ? 1 : -1]
            struct Vehicle;
            template<int Capacity> struct Pool<Vehicle *, Capacity> {
                Vehicle *items[Capacity];
                int count;
            };
            DSF_LAYOUT_ASSERT(sizeof(Pool<Vehicle *, 15>) == 64, veh_pool_15);
            DSF_LAYOUT_ASSERT(sizeof(Pool<Vehicle *, 16>) == 68, veh_pool_16);
        """)
        # Unchecked partial specialization: MUST stay flagged in headers_without_checks & assert.missing.
        self.write("decomp/include/unchecked_partial.h", """
            #include "primary.h"
            struct Ghost;
            template<int Capacity> struct Pool<Ghost *, Capacity> {
                Ghost *items[Capacity];
                int count;
            };
            typedef char plain_buf[sizeof(Pool<Ghost *, 4>)];
            typedef char ptr_only[(sizeof(Pool<Ghost *, 4> *) == 4) ? 1 : -1];
            // static_assert(sizeof(Pool<Ghost *, 4>) == 20, "commented");
            #if 0
            static_assert(sizeof(Pool<Ghost *, 4>) == 20, "disabled");
            #endif
        """)
        # Partial ordering, explicit spec, primary-only assert, typedef alias, and namespaces.
        self.write("decomp/include/ordering_partial.h", """
            #include <stddef.h>
            #include "primary.h"
            template<class T, int N> struct Pool<T *, N> { T *items[N]; int count; };
            template<int N> struct Pool<int *, N> { int *items[N]; int count; };
            template<int N> struct Pool<short *, N> { short *items[N]; int count; };
            template<int N> struct Pool<char *, N> { char *items[N]; int count; };
            template<> struct Pool<char *, 4> { char *items[4]; int count; };
            // Instantiates Pool<int *, N> ONLY (more specialized than Pool<T *, N>).
            static_assert(sizeof(Pool<int *, 4>) == 20, "int_ptr_partial");
            // Instantiates primary Pool<float, 4> ONLY (no partial specialization).
            static_assert(sizeof(Pool<float, 4>) == 20, "primary_only");
            // Instantiates explicit specialization Pool<char *, 4> ONLY (not Pool<char *, N>).
            static_assert(sizeof(Pool<char *, 4>) == 20, "explicit_only");
            // Typedef alias to partial specialization.
            typedef Pool<short *, 3> ShortPool3;
            static_assert(sizeof(ShortPool3) == 16, "short_alias");
            // Namespaced partial specialization with offsetof check vs unchecked global sibling.
            template<class T> struct Box<T *> { T *value; int tag; };
            namespace ns {
                template<class T> struct Box { T value; int tag; };
                template<class T> struct Box<T *> { T *value; int tag; };
                static_assert(offsetof(Box<int *>, tag) == 4, "ns_box_off");
            }
        """)
        data = self.check(0)
        self.assertEqual(data["summary"]["headers_without_checks"],
                         ["decomp/include/primary.h", "decomp/include/unchecked_partial.h"])
        self.assertEqual(data["types"]["Pool<Vehicle *, Capacity>"]["definitions"][0]["checks"], ["sizeof"])
        self.assertEqual(data["types"]["Pool<int *, N>"]["definitions"][0]["checks"], ["sizeof"])
        self.assertEqual(data["types"]["Pool<short *, N>"]["definitions"][0]["checks"], ["sizeof"])
        self.assertEqual(data["types"]["Pool<char *, 4>"]["definitions"][0]["checks"], ["sizeof"])
        self.assertEqual(data["types"]["ns::Box<T *>"]["definitions"][0]["checks"], ["tag"])
        missing = {i["type"] for i in data["issues"] if i["code"] == "assert.missing"}
        self.assertTrue({
            "Pool<Ghost *, Capacity>",
            "Pool<T *, N>",
            "Pool<char *, N>",
            "Box<T *>",
        } <= missing, missing)
        for checked in ("Pool<Vehicle *, Capacity>", "Pool<int *, N>", "Pool<short *, N>",
                        "Pool<char *, 4>", "ns::Box<T *>"):
            self.assertNotIn(checked, missing)

    def test_parse_errors_fail_closed(self):
        self.write("decomp/include/broken.h", 'struct X { int value; }; static_assert(sizeof(X)==8, "x");')
        data = json.loads(self.cli("--check", "--json", status=1))
        self.assertIn("parse", data["summary"]["counts"])


class RepositoryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        with tempfile.TemporaryDirectory() as tmp:
            output = Path(tmp) / "registry.json"
            subprocess.run([sys.executable, str(SCRIPT), "--json", "--out", str(output)], check=True)
            cls.data = json.loads(output.read_text(encoding="utf-8"))

    def test_all_inputs_accounted_for(self):
        paths = [p.relative_to(ROOT).as_posix() for tree in ("decomp", "types")
                 for p in (ROOT / tree / "include").rglob("*.h")]
        self.assertCountEqual(self.data["headers"], paths)
        with (ROOT / SYMBOLS).open(encoding="utf-8") as src:
            self.assertEqual(self.data["summary"]["symbols"], sum(bool(line.strip()) for line in src))
        self.assertNotIn("parse", self.data["summary"]["counts"])
        self.assertNotIn(json.dumps(str(ROOT))[1:-1], json.dumps(self.data))
        for name in ("GameVehicle", "PlayerZapController", "ProfileBlob", "ReplayStream",
                     "Camera", "AudioManager"):
            entry = self.data["types"][name]
            self.assertTrue(entry["symbols"], name)
            self.assertTrue(any(d["path"].startswith("decomp/") for d in entry["definitions"]), name)

        self.assertEqual(self.data["summary"]["headers_without_checks"], [])
        self.assertEqual(
            self.data["types"]["FixedPoolList<GameVehicle *, Capacity>"]["definitions"][0]["checks"],
            ["sizeof"],
        )

    def test_all_engine_slots_and_constants(self):
        engine = self.data["types"]["Engine"]
        self.assertEqual(len(engine["symbols"]), 448)
        portable = next(d for d in engine["definitions"] if d["name"] == "dsf_Engine" and "fields" in d)
        self.assertEqual(portable["size"], 0x800)
        self.assertEqual(portable["coverage"][SYMBOLS], {"claimed": 448, "total": 448})
        self.assertEqual(next(f["offset"] for f in portable["fields"]
                              if f["name"] == "vehicle_spec_manager"), 0x778)
        self.assertIn("dsf::engine::Offset", self.data["types"])
        self.assertFalse([i for i in self.data["issues"] if i["type"] == "dsf_Engine"
                          or i["code"] in ("engine.constant", "engine.slot")])


if __name__ == "__main__":
    unittest.main(verbosity=2)
