#!/usr/bin/env python3
"""
Wave 1 Lua-to-C++ Exhaustive Unwrapper & Symbol Promoter for dsf-re (PC 1.04).
Consumes work/wave1/wrappers_analyzed.jsonl (from ExportLuaWrappers.java) and
updates bindings/lua.jsonl + symbols/functions.jsonl with:
  - Resolved thunk chains -> leaf native C++ function (native_va / native_rva)
  - Exact wrapper classification (native_direct, native_multi, virtual_dispatch,
    inline_accessor, compiled_out_stub, lua_runtime_or_meta)
  - Exact `this`-pointer manager ownership (Engine+0xNNN via direct loads AND
    Engine_GetSlot 0x004D1910(id) -> Engine + id*4, or GameVehicle* userdata)
  - Statically extracted Lua parameter/return type hints from observed Lua C-API calls
  - Promotion of unambiguous newly resolved native C++ targets into symbols/functions.jsonl
"""
from __future__ import annotations

import json
import re
from collections import Counter, defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
IMAGE_BASE = 0x00400000

LUA_STD_TABLES = {
    "_G", "base", "coroutine", "debug", "io", "math", "os", "package", "string", "table",
    "file", "ScriptLoader",
}

# Verified Lua C-API stack helpers -> argument / return type annotations
ARG_READERS = {
    0x0064FA80: "GameVehicle",
    0x0064FB00: "GameVehicle",
    0x005ED8E0: "int",
    0x005ED880: "number",
    0x005ED760: "number",
    0x005E94E0: "bool",
    0x005F2D20: "string",
    0x005E9480: "string",
    0x005E9110: "vec",
    0x005F6870: "userdata",
    0x005E9540: "userdata",
    0x005E8830: "table_field",
    0x005E8530: "callback_table",
    0x005F6960: "int",       # luaL_checkinteger
    0x005F69A0: "number",    # luaL_checknumber
    0x005F68F0: "string",    # luaL_checklstring
}

RET_PUSHERS = {
    0x006504E0: "GameVehicle",
    0x005E9660: "bool",
    0x005E9620: "number",
    0x005E9640: "int",
    0x005F2DD0: "string",
    0x005F2E70: "string",
    0x005E8A60: "vec",
    0x005E8AB0: "vec",
    0x005F2EA0: "table",
    0x005E9600: "nil",
}

BOILERPLATE_VAS = {
    0x0040A690,  # Engine_GetSingleton
    0x004D1910,  # Engine_GetSlot (Engine + id*4)
    0x005E4740,  # lua_stack_dump
    0x005E4B80,  # lua_error_helper
    0x0063EC30,  # lua_reflection_property_router
    0x0064FA80,  # Lua_IsGameVehicleUserdata
    0x0064FB00,  # Lua_UnwrapGameVehicle
    0x006504E0,  # Lua_PushGameVehicle
    0x006754A0,  # PropertyNeverCalled stub
    0x008CD230,  # GameVehicle_IsValid helper
    0x00C52670,  # GetIDFromString
}


def is_helper(va: int) -> bool:
    if va in BOILERPLATE_VAS:
        return True
    if 0x005E7F00 <= va <= 0x00608160 and not (0x00606450 <= va <= 0x006066F0):
        return True
    if 0x00C28000 <= va <= 0x00C60000:
        return True
    return False


def infer_lua_signature(ordered_calls: list[int]) -> tuple[list[str], list[str]]:
    args = []
    rets = []
    seen_arg_gv = False
    for va in ordered_calls:
        if va in ARG_READERS:
            t = ARG_READERS[va]
            if t == "GameVehicle":
                if va == 0x0064FB00 or not seen_arg_gv:
                    if not seen_arg_gv:
                        args.append(t)
                        seen_arg_gv = True
            elif t not in ("table_field",):
                if len(args) < 8:
                    args.append(t)
        if va in RET_PUSHERS:
            rt = RET_PUSHERS[va]
            if rt != "nil" and rt not in rets and len(rets) < 4:
                rets.append(rt)
    if not rets and 0x005E9600 in ordered_calls:
        rets.append("nil")
    return args, rets


def sanitize_c_name(s: str) -> str:
    out = re.sub(r"[^A-Za-z0-9_]", "_", s)
    if not out or out[0].isdigit():
        out = "fn_" + out
    return out


def main() -> int:
    analyzed_path = REPO / "work" / "wave1" / "wrappers_analyzed.jsonl"
    by_wva = {}
    for line in analyzed_path.read_text(encoding="utf-8").splitlines():
        if line.strip():
            rec = json.loads(line)
            by_wva[rec["wrapper_va"]] = rec

    # Load Engine slot names from symbols/fields.jsonl
    engine_slot_names = {}
    for line in (REPO / "symbols" / "fields.jsonl").read_text(encoding="utf-8").splitlines():
        if not line.strip():
            continue
        r = json.loads(line)
        if r.get("struct_name") == "Engine":
            off = int(r["offset"], 16)
            engine_slot_names[off] = (r["name"], r.get("type", "void *"), r.get("status", ""))

    # Load existing canonical functions
    fn_path = REPO / "symbols" / "functions.jsonl"
    funcs_by_rva = {}
    for line in fn_path.read_text(encoding="utf-8").splitlines():
        if line.strip():
            r = json.loads(line)
            funcs_by_rva[r["rva"]] = r

    # Process every binding in bindings/lua.jsonl
    lua_path = REPO / "bindings" / "lua.jsonl"
    lua_recs = [json.loads(l) for l in lua_path.read_text(encoding="utf-8").splitlines() if l.strip()]

    kind_counts = Counter()
    manager_resolved = 0
    sig_inferred = 0
    native_resolved = 0
    thunk_unwrapped = 0

    # Track unambiguous native targets -> list of (table, method, wrapper_va, engine_off_info, args, rets)
    native_claims = defaultdict(list)

    for rec in lua_recs:
        wva_hex = rec["wrapper_va"]
        info = by_wva.get(wva_hex)
        if not info:
            continue

        ordered_calls = [int(x, 16) for x in info.get("ordered_calls", [])]
        thunk_chains = info.get("thunk_chains", {})
        vcalls = info.get("vcalls", [])
        is_stub = bool(info.get("is_stub", False))

        # Collect Engine offsets from both direct loads and Engine_GetSlot(service_id)
        eng_offs = set()
        for eo in info.get("engine_offsets", []):
            eng_offs.add(int(eo, 16))
        for sid in info.get("service_ids", []):
            off = sid * 4
            if 0 <= off < 0x7EC:
                eng_offs.add(off)
        eng_offs_sorted = sorted(eng_offs)

        # Determine this_manager
        this_managers = []
        if 0x0064FA80 in ordered_calls or 0x0064FB00 in ordered_calls or rec["lua_table"] == "GameVehicleResource":
            this_managers.append("dsf_GameVehicle")
        for off in eng_offs_sorted:
            if off in engine_slot_names:
                sname, stype, _ = engine_slot_names[off]
                this_managers.append(f"Engine+0x{off:03X}({sname})")
            else:
                this_managers.append(f"Engine+0x{off:03X}")
        if this_managers:
            manager_resolved += 1

        # Infer Lua arg & return types
        in_args, out_rets = infer_lua_signature(ordered_calls)
        if in_args or out_rets:
            sig_inferred += 1
        inferred_sig = f"({', '.join(in_args)}) -> {', '.join(out_rets) if out_rets else 'void'}"

        # Filter ordered calls to native C++ targets and follow thunk chains to leaf!
        native_leaves = []
        native_chains = {}
        seen_leaves = set()
        for cva in ordered_calls:
            if is_helper(cva):
                continue
            cva_hex = f"0x{cva:08X}"
            chain = thunk_chains.get(cva_hex, [cva_hex])
            leaf_hex = chain[-1]
            leaf_int = int(leaf_hex, 16)
            if is_helper(leaf_int):
                continue
            if leaf_hex not in seen_leaves:
                seen_leaves.add(leaf_hex)
                native_leaves.append(leaf_hex)
                if len(chain) > 1:
                    native_chains[leaf_hex] = chain

        # Classify wrapper_kind
        tbl = rec["lua_table"]
        role = rec.get("binding_role") or ""
        if is_stub or role == "compiled_out_stub":
            wkind = "compiled_out_stub"
            primary_va = None
        elif tbl in LUA_STD_TABLES or rec["lua_name"].startswith("__") or tbl == "vec":
            wkind = "lua_runtime_or_meta"
            primary_va = native_leaves[0] if len(native_leaves) == 1 else None
        elif len(native_leaves) == 1:
            wkind = "native_direct"
            primary_va = native_leaves[0]
            if primary_va in native_chains:
                thunk_unwrapped += 1
        elif len(native_leaves) > 1:
            wkind = "native_multi"
            # If exactly one leaf lies outside the 0x00600000..0x0068FFFF Lua-wrapper band, it's the primary native!
            core_leaves = [v for v in native_leaves if not (0x00600000 <= int(v, 16) < 0x00690000)]
            if len(core_leaves) == 1:
                primary_va = core_leaves[0]
                if primary_va in native_chains:
                    thunk_unwrapped += 1
            else:
                primary_va = None
        elif vcalls:
            wkind = "virtual_dispatch"
            primary_va = None
        else:
            wkind = "inline_accessor"
            primary_va = None

        kind_counts[wkind] += 1
        if primary_va:
            native_resolved += 1
            rec["native_va"] = primary_va
            rec["native_rva"] = f"0x{int(primary_va, 16) - IMAGE_BASE:06X}"
            native_claims[primary_va].append((tbl, rec["lua_name"], wva_hex, this_managers, inferred_sig))
        else:
            rec["native_va"] = None
            rec["native_rva"] = None

        rec["wrapper_kind"] = wkind
        rec["native_candidates"] = native_leaves[:12]
        if native_chains:
            rec["thunk_chains"] = native_chains
        if this_managers:
            rec["this_manager"] = this_managers[:4]
        if vcalls:
            rec["vcalls"] = vcalls[:6]
        if eng_offs_sorted:
            rec["engine_offsets"] = [f"0x{o:03X}" for o in eng_offs_sorted[:8]]
        rec["inferred_lua_sig"] = inferred_sig

        # Record Wave 1 static evidence cleanly without duplicating
        ev_static = rec.setdefault("evidence", {}).setdefault("static", [])
        tag = f"wave1-unwrap:{wkind} size={info['size']}B"
        if primary_va:
            tag += f" native={primary_va}"
        elif vcalls:
            tag += f" vcall={vcalls[0]}"
        elif this_managers:
            tag += f" mgr={this_managers[0]}"
        ev_static = [e for e in ev_static if not e.startswith("wave1-unwrap:")]
        ev_static.append(tag)
        rec["evidence"]["static"] = ev_static

    # Write updated bindings/lua.jsonl
    with lua_path.open("w", encoding="utf-8", newline="\n") as f:
        for r in lua_recs:
            f.write(json.dumps(r, ensure_ascii=True) + "\n")

    # Promote unambiguous 1-to-1 newly resolved native targets into symbols/functions.jsonl!
    promoted = 0
    for nva_hex, claims in native_claims.items():
        nva = int(nva_hex, 16)
        nrva_hex = f"0x{nva - IMAGE_BASE:06X}"
        if nrva_hex in funcs_by_rva:
            continue
        # Require all bindings pointing here to belong to the same Lua module (prevents naming shared utility helpers!)
        tables = sorted({c[0] for c in claims})
        if len(tables) != 1 or tables[0] in LUA_STD_TABLES:
            continue
        tbl = tables[0]
        # Skip unnamed synthetic ui_sub_* modules for function naming (keep only semantic module names)
        if tbl.startswith("ui_sub_"):
            continue
        # Only promote if 1 or 2 closely-related bindings (e.g. getter/setter pair or single method)
        names = sorted({c[1] for c in claims})
        if len(names) > 2:
            continue
        cname = sanitize_c_name(f"{tbl}_{names[0]}")
        if len(names) == 2:
            cname = sanitize_c_name(f"{tbl}_{names[0]}_or_{names[1]}")
        mgrs = claims[0][3]
        sig_hint = claims[0][4]
        this_str = f"{mgrs[0]} *this" if mgrs else "void *this"
        note = f"Wave 1 unwrapped native target of {tbl}.{', '.join(names)} (wrapper {claims[0][2]}, Lua sig {sig_hint})"
        funcs_by_rva[nrva_hex] = {
            "build": "pc-1.04",
            "rva": nrva_hex,
            "va": nva_hex,
            "kind": "function",
            "name": cname,
            "signature": f"/* lua:{sig_hint} */ void {cname}({this_str})",
            "subsystem": tbl,
            "notes": note,
            "evidence": {"static": [note], "runtime": []},
            "provenance": "wave1:lua-unwrap",
            "status": "confirmed-static",
        }
        promoted += 1

    # Also add Engine_GetSlot (0x004D1910) as confirmed-static!
    if "0x0D1910" not in funcs_by_rva:
        funcs_by_rva["0x0D1910"] = {
            "build": "pc-1.04",
            "rva": "0x0D1910",
            "va": "0x004D1910",
            "kind": "function",
            "name": "Engine_GetSlot",
            "signature": "void ** __cdecl Engine_GetSlot(void **out, uint32_t slot_id)",
            "subsystem": "engine",
            "notes": "Returns *(Engine + slot_id * 4); verified across ZapShieldZone (0x1A6 -> +0x698), ZapController (0x19E -> +0x678), ReplaySystem (0x8C -> +0x230), ProfileManager (0xDB -> +0x36C)",
            "evidence": {"static": ["Verified across P0-P4 decompiles and Wave 1 Lua wrapper unwrapping"]},
            "provenance": "wave1:lua-unwrap",
            "status": "confirmed-static",
        }
        funcs_by_rva["0x0D1910"]["evidence"]["runtime"] = []
        promoted += 1

    all_funcs = sorted(funcs_by_rva.values(), key=lambda r: (int(r["rva"], 16), r["name"]))
    with fn_path.open("w", encoding="utf-8", newline="\n") as f:
        for r in all_funcs:
            f.write(json.dumps(r, ensure_ascii=True) + "\n")

    summary = {
        "total_bindings": len(lua_recs),
        "wrapper_kinds": dict(kind_counts),
        "primary_native_resolved": native_resolved,
        "thunk_chains_unwrapped": thunk_unwrapped,
        "this_manager_resolved": manager_resolved,
        "lua_sig_inferred": sig_inferred,
        "native_functions_promoted": promoted,
        "total_canonical_functions": len(all_funcs),
    }
    (REPO / "work" / "wave1" / "unwrap_summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(summary, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
