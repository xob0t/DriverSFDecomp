#!/usr/bin/env python3
"""
Phase 2 Integrator for dsf-re (Driver: San Francisco PC 1.04).
1. Extracts ALL 16-byte-stride reflected Lua module tables (methods + properties + docstrings)
   directly from Driver.exe for all 92 reflected modules discovered by Lane B, resolves
   direct x86 CALL/JMP native callees, and joins against work/DSF-Decompiled/*.lua.
2. Merges Lane A (upstream harvest), Lane B (direct + reflected Lua bindings), and
   Lane C (RTTI vtables + Engine manager slots) into canonical JSONL files with strict
   provenance, evidence separation, and status precedence.
3. Generates initial C headers in types/include/ (dsf_types.h, Engine.h, LuaReflection.h).
"""
from __future__ import annotations

import json
import os
import re
import struct
from collections import Counter, defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
EXE_PATH = Path(__file__).resolve().parents[1] / "orig" / "Driver.exe"
BUILD_JSON = REPO / "builds" / "pc-1.04.json"

IMAGE_BASE = 0x00400000
STATUS_RANK = {
    "confirmed-runtime": 4,
    "confirmed-static": 3,
    "hypothesis": 2,
    "imported-unverified": 1,
}

# Verified Lua 5.1.2 / Reflections marshaler / CRT helper ranges (from Lane B)
def is_helper_va(va: int) -> bool:
    if 0x005E7F00 <= va <= 0x00608160 and not (0x00606450 <= va <= 0x006066F0):
        return True
    if 0x00C28000 <= va <= 0x00C60000:
        return True
    if va in {
        0x0040A690,  # Engine_GetSingleton
        0x0064FA80,  # GameVehicle check/push
        0x0064FB00,  # GameVehicle check
        0x005E4B80,  # Lua error helper
        0x0063EC30,  # Lua reflection lookup
        0x00C52670,  # GetIDFromString
        0x006754A0,  # PropertyNeverCalled stub
    }:
        return True
    return False


class PEImage:
    def __init__(self, path: Path, build_meta: dict):
        self.data = path.read_bytes()
        self.sections = []
        self.text_start = 0
        self.text_end = 0
        self.rdata_ranges = []
        for s in build_meta["pe"]["sections"]:
            va = int(s["va"], 16)
            raw_size = s["raw_size"]
            virt_size = s["virtual_size"]
            raw_off = int(s["raw_offset"], 16)
            self.sections.append((va, va + raw_size, va + virt_size, raw_off, s["name"], s["executable"]))
            if s["name"] == ".text":
                self.text_start = va
                self.text_end = va + raw_size
            if s["name"] in (".rdata", ".data"):
                self.rdata_ranges.append((va, va + raw_size))

    def va_to_off(self, va: int) -> int | None:
        for s, e_raw, _, ro, _, _ in self.sections:
            if s <= va < e_raw:
                return ro + (va - s)
        return None

    def is_code(self, va: int) -> bool:
        return self.text_start <= va < self.text_end

    def is_data(self, va: int) -> bool:
        return any(s <= va < e for s, e in self.rdata_ranges)

    def read_u32(self, va: int) -> int:
        o = self.va_to_off(va)
        if o is None or o + 4 > len(self.data):
            return 0
        return struct.unpack_from("<I", self.data, o)[0]

    def read_cstr(self, va: int, max_len: int = 512, allow_empty: bool = False) -> str | None:
        if not self.is_data(va):
            return None
        o = self.va_to_off(va)
        if o is None:
            return None
        end = self.data.find(b"\x00", o, min(len(self.data), o + max_len))
        if end < 0:
            return None
        if end == o:
            return "" if allow_empty else None
        raw = self.data[o:end]
        for b in raw:
            if b < 0x09 or (0x0D < b < 0x20) or b > 0x7E:
                return None
        return raw.decode("ascii")

    def scan_direct_calls(self, func_va: int, max_bytes: int = 512) -> list[int]:
        """Lightweight x86 E8 (CALL rel32) / E9 (JMP rel32) scan inside wrapper function bytes."""
        o = self.va_to_off(func_va)
        if o is None:
            return []
        end = min(len(self.data), o + max_bytes)
        buf = self.data[o:end]
        targets = []
        seen = set()
        # Stop scanning after first RET/INT3 padding boundary past 16 bytes
        for i in range(len(buf) - 5):
            if i > 8 and buf[i] == 0xCC and buf[i + 1] == 0xCC:
                break
            op = buf[i]
            if op in (0xE8, 0xE9):
                rel = struct.unpack_from("<i", buf, i + 1)[0]
                target = (func_va + i + 5 + rel) & 0xFFFFFFFF
                if self.is_code(target) and target != func_va and target not in seen:
                    # Quick prologue sanity check (avoid false E8 inside immediates)
                    to = self.va_to_off(target)
                    if to is not None and buf_looks_like_code_target(self.data, to):
                        seen.add(target)
                        targets.append(target)
        return targets


def buf_looks_like_code_target(data: bytes, off: int) -> bool:
    if off < 0 or off + 2 > len(data):
        return False
    b0 = data[off]
    # Common x86 function start bytes: PUSH/MOV/SUB/ECX/EAX/XOR/CMP/TEST/LEA/JMP/CALL/RET/FLD
    return b0 in (
        0x55, 0x53, 0x56, 0x57, 0x51, 0x52, 0x50,  # PUSH reg
        0x8B, 0x83, 0x81, 0x89, 0x8D, 0x8A, 0x80, 0x84, 0x85,  # MOV/SUB/ADD/LEA/CMP/TEST
        0xA1, 0xB8, 0xB9, 0xBA, 0xBB, 0xBE, 0xBF, 0xC7, 0xC6, 0x33, 0x31, 0x3B, 0x39,
        0x6A, 0x68, 0x64, 0xD9, 0xDD, 0xF3, 0xF2, 0x0F, 0xE9, 0xE8, 0xC3, 0xC2, 0xF6, 0xF7,
    )


IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]{0,80}$")


def parse_16byte_table(pe: PEImage, table_va: int) -> list[dict]:
    entries = []
    for idx in range(512):
        va = table_va + idx * 16
        w0 = pe.read_u32(va)
        w1 = pe.read_u32(va + 4)
        w2 = pe.read_u32(va + 8)
        w3 = pe.read_u32(va + 12)
        if w0 == 0 and w1 == 0 and w2 == 0:
            break
        name = pe.read_cstr(w0, 128)
        if not name or not IDENT_RE.match(name):
            break
        fn1_ok = (w1 == 0) or pe.is_code(w1)
        fn2_ok = (w2 == 0) or pe.is_code(w2)
        if not (fn1_ok and fn2_ok) or (w1 == 0 and w2 == 0):
            break
        doc = pe.read_cstr(w3, 512, allow_empty=True) if w3 != 0 else ""
        if w3 != 0 and doc is None:
            break
        entries.append(
            {
                "name": name,
                "fn1": w1,
                "fn2": w2,
                "doc": doc or "",
                "entry_va": va,
            }
        )
    return entries


def extract_reflected_lua_bindings(pe: PEImage, functions_by_va: dict, callgraph_by_va: dict, script_usage: dict) -> tuple[list[dict], dict]:
    ref_mods = json.loads((REPO / "work" / "lanes" / "lane_b" / "reflected_modules.json").read_text(encoding="utf-8"))
    records = []
    seen_keys = set()
    module_stats = {}

    for mod in ref_mods:
        mod_name = mod["module_name"]
        reg_va = int(mod["registration_va"], 16)
        reg_fn = functions_by_va.get(f"0x{reg_va:08X}")
        scan_len = max(int(reg_fn["size"]) if reg_fn else 0, 0x300)
        scan_len = min(scan_len, 0x1000)

        off = pe.va_to_off(reg_va)
        if off is None:
            continue
        chunk = pe.data[off : off + scan_len]

        # Collect candidate 16-byte tables referenced as imm32 inside registration function
        tables_found = []
        seen_tvas = set()
        for i in range(len(chunk) - 4):
            cand = struct.unpack_from("<I", chunk, i)[0]
            if cand in seen_tvas or not pe.is_data(cand) or (cand & 3) != 0:
                continue
            entries = parse_16byte_table(pe, cand)
            if len(entries) >= 1:
                seen_tvas.add(cand)
                # Classify table: property tables have setters (fn2 != 0) or majority PropertyNeverCalled
                has_setter = any(e["fn2"] != 0 for e in entries)
                pnc_count = sum(1 for e in entries if e["doc"] == "PropertyNeverCalled")
                is_prop = has_setter or (pnc_count > 0 and pnc_count * 2 >= len(entries))
                tables_found.append((cand, "property" if is_prop else "method", entries))

        # Deduplicate overlapping sub-tables (keep outermost start address)
        tables_found.sort(key=lambda x: x[0])
        filtered_tables = []
        covered_end = 0
        for tva, tkind, ents in tables_found:
            if tva < covered_end:
                continue
            filtered_tables.append((tva, tkind, ents))
            covered_end = tva + len(ents) * 16

        mod_count = 0
        for tva, tkind, ents in filtered_tables:
            for e in ents:
                # Determine wrapper(s): methods have fn1; properties can have getter (fn1) and/or setter (fn2)
                pairs = []
                if tkind == "method":
                    if e["fn1"] and e["fn1"] != 0x006754A0:
                        pairs.append(("method", e["fn1"]))
                    elif e["fn1"] == 0x006754A0:
                        pairs.append(("compiled_out_stub", e["fn1"]))
                else:
                    if e["fn1"] and e["fn1"] != 0x006754A0:
                        pairs.append(("getter", e["fn1"]))
                    if e["fn2"] and e["fn2"] != 0x006754A0:
                        pairs.append(("setter", e["fn2"]))
                    if not pairs and e["fn1"]:
                        pairs.append(("property_stub", e["fn1"]))

                for role, wva in pairs:
                    key = (mod_name, e["name"], role, wva)
                    if key in seen_keys:
                        continue
                    seen_keys.add(key)
                    mod_count += 1

                    wva_hex = f"0x{wva:08X}"
                    wrva_hex = f"0x{wva - IMAGE_BASE:06X}"

                    # Native callees: prefer callgraph.jsonl if indexed, else direct x86 E8/E9 scan
                    cg = callgraph_by_va.get(wva_hex)
                    if cg:
                        raw_callees = [int(c, 16) for c in cg.get("callees", [])]
                    else:
                        raw_callees = pe.scan_direct_calls(wva)
                    native_cands = [c for c in raw_callees if not is_helper_va(c)]
                    native_va = f"0x{native_cands[0]:08X}" if len(native_cands) == 1 else None
                    native_rva = f"0x{native_cands[0] - IMAGE_BASE:06X}" if len(native_cands) == 1 else None

                    # Script call sites
                    su = script_usage.get((mod_name, e["name"])) or script_usage.get(("*", e["name"]))
                    call_sites = {
                        "count": su["count"] if su else 0,
                        "files": su["files"][:8] if su else [],
                    }

                    rec = {
                        "build": "pc-1.04",
                        "rva": wrva_hex,
                        "va": wva_hex,
                        "kind": "lua_binding",
                        "name": f"{mod_name}.{e['name']}",
                        "signature": "int __cdecl (lua_State *L)",
                        "lua_table": mod_name,
                        "lua_name": e["name"],
                        "lua_full_name": f"{mod_name}.{e['name']}",
                        "binding_role": role,
                        "wrapper_rva": wrva_hex,
                        "wrapper_va": wva_hex,
                        "native_rva": native_rva,
                        "native_va": native_va,
                        "native_candidates": [f"0x{c:08X}" for c in native_cands[:12]],
                        "registration_rva": f"0x{reg_va - IMAGE_BASE:06X}",
                        "registration_va": f"0x{reg_va:08X}",
                        "registration_kind": "reflected_16b_table",
                        "table_va": f"0x{tva:08X}",
                        "docstring": e["doc"],
                        "script_call_sites": call_sites,
                        "evidence": {
                            "static": [
                                f"16-byte reflected Lua table @ 0x{tva:08X} entry @ 0x{e['entry_va']:08X} registered by 0x{reg_va:08X}",
                                f"verified code target 0x{wva:08X} in .text",
                            ],
                            "runtime": [],
                        },
                        "provenance": "static-scan:reflected-lua-16b",
                        "status": "confirmed-static",
                    }
                    records.append(rec)
        module_stats[mod_name] = {
            "registration_va": f"0x{reg_va:08X}",
            "tables": len(filtered_tables),
            "bindings": mod_count,
        }
    return records, module_stats


def scan_lua_scripts() -> dict:
    """Scan all .lua files in work/DSF-Decompiled for table.method and :method occurrences."""
    lua_root = REPO / "work" / "DSF-Decompiled"
    pair_counts = defaultdict(lambda: {"count": 0, "files": []})
    pair_files_seen = defaultdict(set)
    pat_dot = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*[.:]\s*([A-Za-z_][A-Za-z0-9_]*)\b")
    for p in lua_root.rglob("*.lua"):
        rel = str(p.relative_to(lua_root)).replace("\\", "/")
        try:
            txt = p.read_text(encoding="utf-8", errors="ignore")
        except Exception:
            continue
        for m in pat_dot.finditer(txt):
            tbl, meth = m.group(1), m.group(2)
            k = (tbl, meth)
            pair_counts[k]["count"] += 1
            if rel not in pair_files_seen[k]:
                pair_files_seen[k].add(rel)
                if len(pair_counts[k]["files"]) < 10:
                    pair_counts[k]["files"].append(rel)
    return pair_counts


def load_jsonl(path: Path) -> list[dict]:
    out = []
    if not path.exists():
        return out
    with path.open("r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if line:
                out.append(json.loads(line))
    return out


def write_jsonl(path: Path, records: list[dict]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="\n") as f:
        for r in records:
            f.write(json.dumps(r, ensure_ascii=True) + "\n")


def normalize_evidence(ev) -> dict:
    if isinstance(ev, dict):
        return {
            "static": list(ev.get("static", [])),
            "runtime": list(ev.get("runtime", [])),
        }
    if isinstance(ev, list):
        return {"static": list(ev), "runtime": []}
    return {"static": [str(ev)] if ev else [], "runtime": []}


def merge_records(existing: dict, incoming: dict) -> dict:
    """Merge two canonical records for the same key using strict status precedence."""
    r_ex = STATUS_RANK.get(existing.get("status", ""), 0)
    r_in = STATUS_RANK.get(incoming.get("status", ""), 0)
    winner, loser = (incoming, existing) if r_in > r_ex else (existing, incoming)
    merged = dict(winner)
    ev_w = normalize_evidence(winner.get("evidence"))
    ev_l = normalize_evidence(loser.get("evidence"))
    for ch in ("static", "runtime"):
        for item in ev_l[ch]:
            if item not in ev_w[ch]:
                ev_w[ch].append(item)
    merged["evidence"] = ev_w

    aliases = list(merged.get("aliases", []))
    for cand_name in [loser.get("name")] + list(loser.get("aliases", [])):
        if cand_name and cand_name != merged.get("name") and cand_name not in aliases:
            aliases.append(cand_name)
    if aliases:
        merged["aliases"] = aliases
    return merged


def c_ident(name: str) -> str:
    s = re.sub(r"[^A-Za-z0-9_]", "_", name)
    if not s or s[0].isdigit():
        s = "f_" + s
    return s


def generate_headers(engine_fields: list[dict], lua_bindings: list[dict]) -> None:
    inc = REPO / "types" / "include"
    inc.mkdir(parents=True, exist_ok=True)

    # 1. dsf_types.h
    (inc / "dsf_types.h").write_text(
        """#ifndef DSF_RE_TYPES_H
#define DSF_RE_TYPES_H

/*
 * Portable 32-bit target layout primitives for Driver: San Francisco (PC 1.04, x86).
 * Uses explicit uint32_t target pointers (ptr32_t) so static_assert offset/size
 * checks compile and pass identically on both 32-bit and 64-bit host compilers.
 */

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
  #define DSF_STATIC_ASSERT(cond, msg) static_assert(cond, msg)
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
  #define DSF_STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#else
  #define DSF_STATIC_ASSERT(cond, msg) typedef char dsf_static_assert_##__LINE__[(cond) ? 1 : -1]
#endif

typedef uint32_t ptr32_t;   /* 32-bit x86 virtual address / pointer in Driver.exe */
typedef uint32_t dsf_uid_t; /* 32-bit FNV/CRC or sequential entity/resource UID */
typedef uint8_t  bool8_t;

typedef struct dsf_vec3f {
    float x;
    float y;
    float z;
} dsf_vec3f;

typedef struct dsf_vec4f {
    float x;
    float y;
    float z;
    float w;
} dsf_vec4f;

typedef struct dsf_mat44f {
    dsf_vec4f row[4];
} dsf_mat44f;

DSF_STATIC_ASSERT(sizeof(ptr32_t) == 4, "ptr32_t must be 4 bytes");
DSF_STATIC_ASSERT(sizeof(dsf_vec3f) == 12, "dsf_vec3f must be 12 bytes");
DSF_STATIC_ASSERT(sizeof(dsf_vec4f) == 16, "dsf_vec4f must be 16 bytes");
DSF_STATIC_ASSERT(sizeof(dsf_mat44f) == 64, "dsf_mat44f must be 64 bytes");

#endif /* DSF_RE_TYPES_H */
""",
        encoding="utf-8",
    )

    # 2. Engine.h (0x7EC bytes, 507 DWORD service slots anchored at 0x00FE7234 via g_Engine @ 0x00FE7228)
    slots_by_off = {}
    for f in engine_fields:
        if f.get("struct_name") != "Engine":
            continue
        off = int(f["offset"], 16)
        if 0 <= off < 0x7EC and (off % 4 == 0):
            slots_by_off[off] = f

    lines = [
        "#ifndef DSF_RE_ENGINE_H",
        "#define DSF_RE_ENGINE_H",
        "",
        "/*",
        " * Engine singleton service directory for Driver: San Francisco (PC 1.04).",
        " * Global pointer: g_Engine @ VA 0x00FE7228 (RVA 0xBE7228)",
        " * Backing storage: &DAT_00fe7234 .. &DAT_00fe7a20 (size 0x7EC = 2028 bytes = 507 DWORDs)",
        " * Initialized/cleared by Engine_GetSingleton @ VA 0x0040A690 (RVA 0x00A690).",
        " * Generated deterministically from symbols/fields.jsonl.",
        " */",
        "",
        '#include "dsf_types.h"',
        "",
        "#define DSF_VA_G_ENGINE         0x00FE7228u",
        "#define DSF_VA_ENGINE_STORAGE   0x00FE7234u",
        "#define DSF_VA_ENGINE_GET       0x0040A690u",
        "#define DSF_ENGINE_SIZE         0x7ECu",
        "",
        "typedef struct dsf_Engine {",
    ]

    used_names = set()
    cur = 0
    for off in sorted(slots_by_off.keys()):
        if off > cur:
            pad_len = off - cur
            lines.append(f"    uint8_t _pad_{cur:03X}[0x{pad_len:X}]; /* 0x{cur:03X}..0x{off - 1:03X} */")
        rec = slots_by_off[off]
        raw_name = rec["name"]
        fname = c_ident(raw_name)
        if fname in used_names:
            fname = f"{fname}_{off:03X}"
        used_names.add(fname)
        st = rec.get("status", "unknown")
        ctype = rec.get("type", "void *")
        lines.append(f"    ptr32_t {fname}; /* +0x{off:03X} [{st}] {ctype} */")
        cur = off + 4

    if cur < 0x7EC:
        lines.append(f"    uint8_t _pad_{cur:03X}[0x{0x7EC - cur:X}]; /* 0x{cur:03X}..0x7EB */")

    lines.append("} dsf_Engine;")
    lines.append("")
    lines.append('DSF_STATIC_ASSERT(sizeof(dsf_Engine) == 0x7EC, "dsf_Engine size must be 0x7EC");')

    # Emit key anchor offset static_asserts
    key_offs = [0x00C, 0x014, 0x01C, 0x068, 0x07C, 0x22C, 0x230, 0x2A8, 0x334, 0x348, 0x34C, 0x658, 0x65C, 0x678, 0x688, 0x698, 0x778, 0x794]
    used_names_by_off = {}
    used_check = set()
    for off in sorted(slots_by_off.keys()):
        fn = c_ident(slots_by_off[off]["name"])
        if fn in used_check:
            fn = f"{fn}_{off:03X}"
        used_check.add(fn)
        used_names_by_off[off] = fn

    for koff in key_offs:
        if koff in used_names_by_off:
            fn = used_names_by_off[koff]
            lines.append(f'DSF_STATIC_ASSERT(offsetof(dsf_Engine, {fn}) == 0x{koff:03X}, "Engine+0x{koff:03X} mismatch");')

    lines.append("")
    lines.append("#endif /* DSF_RE_ENGINE_H */")
    (inc / "Engine.h").write_text("\n".join(lines) + "\n", encoding="utf-8")

    # 3. LuaReflection.h
    (inc / "LuaReflection.h").write_text(
        """#ifndef DSF_RE_LUA_REFLECTION_H
#define DSF_RE_LUA_REFLECTION_H

/*
 * Lua 5.1.2 C-API and Reflections 16-byte reflected module registration layouts
 * verified statically in Driver.exe (PC 1.04).
 */

#include "dsf_types.h"

#define DSF_VA_G_LUA_STATE        0x0122B498u
#define DSF_VA_LUAL_REGISTER      0x00602C60u
#define DSF_VA_LUAI_OPENLIB       0x00601780u
#define DSF_VA_LUA_PUSHCCLOSURE   0x00601540u
#define DSF_VA_LUA_SETFIELD       0x005EF6D0u
#define DSF_VA_OPEN_SCRIPT_LOADER 0x0065A810u
#define DSF_VA_LUA_MASTER_INIT    0x005E4C70u
#define DSF_VA_REFLECTED_REG_CORE 0x0063EB80u
#define DSF_VA_CALL_LUA_FUNCTION  0x005E47A0u

/* Standard Lua 5.1 luaL_Reg (8 bytes) */
typedef struct dsf_luaL_Reg {
    ptr32_t name; /* const char* */
    ptr32_t func; /* int (__cdecl *)(lua_State*) */
} dsf_luaL_Reg;

/* Reflections 16-byte reflected method/property entry (16 bytes) */
typedef struct dsf_ReflectedLuaEntry {
    ptr32_t name;       /* +0x00 const char* identifier */
    ptr32_t fn_or_get;  /* +0x04 lua_CFunction (method or property getter; 0x006754A0 = PropertyNeverCalled) */
    ptr32_t setter;     /* +0x08 lua_CFunction (NULL for methods; setter for properties) */
    ptr32_t docstring;  /* +0x0C const char* embedded developer help string */
} dsf_ReflectedLuaEntry;

DSF_STATIC_ASSERT(sizeof(dsf_luaL_Reg) == 8, "dsf_luaL_Reg must be 8 bytes");
DSF_STATIC_ASSERT(sizeof(dsf_ReflectedLuaEntry) == 16, "dsf_ReflectedLuaEntry must be 16 bytes");
DSF_STATIC_ASSERT(offsetof(dsf_ReflectedLuaEntry, fn_or_get) == 0x04, "fn_or_get offset");
DSF_STATIC_ASSERT(offsetof(dsf_ReflectedLuaEntry, setter) == 0x08, "setter offset");
DSF_STATIC_ASSERT(offsetof(dsf_ReflectedLuaEntry, docstring) == 0x0C, "docstring offset");

#endif /* DSF_RE_LUA_REFLECTION_H */
""",
        encoding="utf-8",
    )


def main() -> int:
    build_meta = json.loads(BUILD_JSON.read_text(encoding="utf-8"))
    pe = PEImage(EXE_PATH, build_meta)

    print("Loading exported function & callgraph indexes...")
    functions_by_va = {r["va"]: r for r in load_jsonl(REPO / "work" / "exports" / "functions.jsonl")}
    callgraph_by_va = {r["va"]: r for r in load_jsonl(REPO / "work" / "exports" / "callgraph.jsonl")}

    print("Scanning Lua script corpus for call sites...")
    script_usage = scan_lua_scripts()

    print("Extracting 16-byte reflected Lua module bindings from Driver.exe...")
    reflected_bindings, reflected_stats = extract_reflected_lua_bindings(pe, functions_by_va, callgraph_by_va, script_usage)
    print(f"  Extracted {len(reflected_bindings)} reflected bindings across {sum(1 for v in reflected_stats.values() if v['bindings'] > 0)}/92 modules!")

    # Merge direct Lane B bindings + reflected bindings
    direct_bindings = load_jsonl(REPO / "work" / "lanes" / "lane_b" / "lua_bindings.jsonl")
    lua_map = {}
    for rec in direct_bindings + reflected_bindings:
        # Ensure canonical required fields
        rec.setdefault("build", "pc-1.04")
        rec.setdefault("kind", "lua_binding")
        rec["evidence"] = normalize_evidence(rec.get("evidence"))
        key = (rec["lua_table"], rec["lua_name"], rec.get("binding_role", "function"), rec["wrapper_rva"])
        if key in lua_map:
            lua_map[key] = merge_records(lua_map[key], rec)
        else:
            lua_map[key] = rec

    all_lua = sorted(lua_map.values(), key=lambda r: (r["lua_table"].lower(), r["lua_name"].lower(), r.get("binding_role", ""), int(r["wrapper_rva"], 16)))
    write_jsonl(REPO / "bindings" / "lua.jsonl", all_lua)
    print(f"Wrote bindings/lua.jsonl: {len(all_lua)} total confirmed-static bindings!")

    # Merge Lane A functions + verified anchors + Lua wrappers? Keep functions.jsonl focused on native/harvested functions (Lua wrappers live in bindings/lua.jsonl; ImportSymbols reads both!)
    lane_a_funcs = load_jsonl(REPO / "work" / "lanes" / "lane_a" / "harvest_functions.jsonl")
    func_map = {}
    for rec in lane_a_funcs:
        rec["evidence"] = normalize_evidence(rec.get("evidence"))
        key = rec["rva"]
        func_map[key] = merge_records(func_map[key], rec) if key in func_map else rec

    # Add Phase 2 verified core anchors if not already present
    core_anchors = [
        ("0x00A690", "Engine_GetSingleton", "Engine * __cdecl Engine_GetSingleton(void)", "engine", "confirmed-static", "phase2:verify-anchors", "Initializes/clears Engine[0x7EC] at 0x00FE7234 and returns singleton pointer"),
        ("0x202C60", "luaL_register", "void __cdecl luaL_register(lua_State *L, const char *libname, const luaL_Reg *l)", "lua", "confirmed-static", "phase2:verify-anchors", "Calls luaI_openlib(L, libname, l, 0) at 0x00601780"),
        ("0x201780", "luaI_openlib", "void __cdecl luaI_openlib(lua_State *L, const char *libname, const luaL_Reg *l, int nup)", "lua", "confirmed-static", "phase2:verify-anchors", "Lua 5.1.2 internal library registrar"),
        ("0x201540", "lua_pushcclosure", "void __cdecl lua_pushcclosure(lua_State *L, lua_CFunction fn, int n)", "lua", "confirmed-static", "phase2:verify-anchors", "Lua 5.1.2 C closure constructor"),
        ("0x1EF6D0", "lua_setfield", "void __cdecl lua_setfield(lua_State *L, int idx, const char *k)", "lua", "confirmed-static", "phase2:verify-anchors", "Lua 5.1.2 table field setter"),
        ("0x25A810", "OpenScriptLoader", "void __cdecl OpenScriptLoader(lua_State *L)", "lua", "confirmed-static", "phase2:verify-anchors", "Registers ScriptLoader Lua library via luaL_register"),
        ("0x1E4C70", "Lua_RegisterAllLibraries", "void __cdecl Lua_RegisterAllLibraries(lua_State *L)", "lua", "confirmed-static", "phase2:lane-b-c", "Master Lua registrar writing 85 module slots in Engine+0x3E4..0x564"),
        ("0x23EB80", "LuaReflection_RegisterModule", "void __thiscall LuaReflection_RegisterModule(dsf_LuaFunctionTable *this, lua_State *L, const dsf_ReflectedLuaEntry *entries)", "lua", "confirmed-static", "phase2:lane-b-d", "16-byte reflected Lua module registrar called by 92 engine modules"),
        ("0x136E80", "Engine_BootstrapSubsystems", "void __cdecl Engine_BootstrapSubsystems(void)", "engine", "confirmed-static", "phase2:lane-d", "5032-byte subsystem bootstrap touching 97 distinct Engine slots"),
        ("0x1E47A0", "Lua_CallFunction", "int __cdecl Lua_CallFunction(const char *name, ...)", "lua", "confirmed-static", "phase2:lane-d", "Script callback invoker with 185 native callers"),
    ]
    for rva, name, sig, subsys, st, prov, note in core_anchors:
        va_int = IMAGE_BASE + int(rva, 16)
        rec = {
            "build": "pc-1.04",
            "rva": rva,
            "va": f"0x{va_int:08X}",
            "kind": "function",
            "name": name,
            "signature": sig,
            "subsystem": subsys,
            "notes": note,
            "evidence": {"static": [note], "runtime": []},
            "provenance": prov,
            "status": st,
        }
        func_map[rva] = merge_records(func_map[rva], rec) if rva in func_map else rec

    all_funcs = sorted(func_map.values(), key=lambda r: (int(r["rva"], 16), r["name"]))
    write_jsonl(REPO / "symbols" / "functions.jsonl", all_funcs)
    print(f"Wrote symbols/functions.jsonl: {len(all_funcs)} functions")

    # Globals (Lane A)
    lane_a_globals = load_jsonl(REPO / "work" / "lanes" / "lane_a" / "harvest_globals.jsonl")
    glob_map = {}
    for rec in lane_a_globals:
        rec["evidence"] = normalize_evidence(rec.get("evidence"))
        key = rec["rva"]
        glob_map[key] = merge_records(glob_map[key], rec) if key in glob_map else rec
    all_globals = sorted(glob_map.values(), key=lambda r: (int(r["rva"], 16), r["name"]))
    write_jsonl(REPO / "symbols" / "globals.jsonl", all_globals)
    print(f"Wrote symbols/globals.jsonl: {len(all_globals)} globals")

    # Fields (Lane A + Lane C Engine slots)
    lane_a_fields = load_jsonl(REPO / "work" / "lanes" / "lane_a" / "harvest_fields.jsonl")
    lane_c_fields = load_jsonl(REPO / "work" / "lanes" / "lane_c" / "engine_fields.jsonl")
    field_map = {}
    for rec in lane_a_fields + lane_c_fields:
        rec["evidence"] = normalize_evidence(rec.get("evidence"))
        key = (rec["struct_name"], int(rec["offset"], 16))
        field_map[key] = merge_records(field_map[key], rec) if key in field_map else rec
    all_fields = sorted(field_map.values(), key=lambda r: (r["struct_name"], int(r["offset"], 16), r["name"]))
    write_jsonl(REPO / "symbols" / "fields.jsonl", all_fields)
    print(f"Wrote symbols/fields.jsonl: {len(all_fields)} fields")

    # Vtables (Lane C)
    lane_c_vtables = load_jsonl(REPO / "work" / "lanes" / "lane_c" / "vtables.jsonl")
    for rec in lane_c_vtables:
        rec["evidence"] = normalize_evidence(rec.get("evidence"))
    all_vtables = sorted(lane_c_vtables, key=lambda r: int(r["rva"], 16))
    write_jsonl(REPO / "symbols" / "vtables.jsonl", all_vtables)
    print(f"Wrote symbols/vtables.jsonl: {len(all_vtables)} vtables")

    # Generate initial C headers
    generate_headers(all_fields, all_lua)
    print("Generated types/include/{dsf_types.h,Engine.h,LuaReflection.h}")

    # Save summary stats for report generation
    tables = Counter(r["lua_table"] for r in all_lua)
    with_doc = sum(1 for r in all_lua if r.get("docstring"))
    with_native = sum(1 for r in all_lua if r.get("native_rva"))
    with_scripts = sum(1 for r in all_lua if (r.get("script_call_sites") or {}).get("count", 0) > 0)
    summary = {
        "functions": len(all_funcs),
        "globals": len(all_globals),
        "fields": len(all_fields),
        "vtables": len(all_vtables),
        "lua_bindings_total": len(all_lua),
        "lua_bindings_direct": len(direct_bindings),
        "lua_bindings_reflected": len(reflected_bindings),
        "lua_tables": len(tables),
        "lua_with_docstring": with_doc,
        "lua_with_primary_native": with_native,
        "lua_with_script_calls": with_scripts,
        "top_lua_tables": tables.most_common(30),
        "reflected_modules": reflected_stats,
    }
    (REPO / "work" / "phase2_integration_summary.json").write_text(
        json.dumps(summary, indent=2) + "\n", encoding="utf-8"
    )
    print(json.dumps({k: v for k, v in summary.items() if k not in ("reflected_modules", "top_lua_tables")}, indent=2))
    print("Top 15 Lua tables:", summary["top_lua_tables"][:15])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
