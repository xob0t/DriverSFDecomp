#!/usr/bin/env python3
"""
Promote Engine+0xNNN manager slots proven by >=2 Lua wrappers (>=75% dominant named module)
into symbols/fields.jsonl as confirmed-static, and regenerate types/include/Engine.h.
"""
from __future__ import annotations

import json
import re
from collections import Counter, defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
IMAGE_BASE = 0x00400000


def to_snake(name: str) -> str:
    s = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", name)
    s = re.sub(r"[^A-Za-z0-9]+", "_", s).strip("_").lower()
    if not s or s[0].isdigit():
        s = "mgr_" + s
    return s


def c_ident(name: str) -> str:
    s = re.sub(r"[^A-Za-z0-9_]", "_", name)
    if not s or s[0].isdigit():
        s = "f_" + s
    return s


def main() -> int:
    lua = [json.loads(l) for l in (REPO / "bindings" / "lua.jsonl").read_text(encoding="utf-8").splitlines() if l.strip()]
    fld_path = REPO / "symbols" / "fields.jsonl"
    fields = [json.loads(l) for l in fld_path.read_text(encoding="utf-8").splitlines() if l.strip()]
    fmap = {(r["struct_name"], int(r["offset"], 16)): r for r in fields}

    off_to_mods = defaultdict(Counter)
    off_to_sample_wva = {}
    for r in lua:
        tbl = r["lua_table"]
        if tbl.startswith(("ui_sub_", "reflected_", "direct_")) or tbl in ("_G", "math", "string", "table", "io", "os", "debug", "coroutine", "package", "vec", "initialise"):
            continue
        for eo in r.get("engine_offsets", []):
            off = int(eo, 16)
            off_to_mods[off][tbl] += 1
            off_to_sample_wva.setdefault(off, r["wrapper_rva"])

    promoted = 0
    for off, cnt in sorted(off_to_mods.items()):
        top_mod, top_n = cnt.most_common(1)[0]
        total = sum(cnt.values())
        if top_n < 2 or (top_n / total) < 0.75:
            continue
        key = ("Engine", off)
        cur = fmap.get(key)
        # Do not overwrite already confirmed-runtime or Phase 3 named slots (unless generic engine_slot_* or hypothesis)
        if cur and cur.get("status") == "confirmed-runtime":
            continue
        if cur and cur.get("status") == "confirmed-static" and not cur["name"].startswith("engine_slot_"):
            continue

        new_name = to_snake(top_mod)
        if not new_name.endswith(("manager", "system", "controller", "spooler", "tracker", "core", "settings", "reflection", "presence", "zone", "list", "hud", "camera", "launcher", "possessor")):
            new_name = new_name + "_manager"
        ev_note = f"wave1-lua-unwrap: {top_n}/{total} wrappers in '{top_mod}' access Engine+0x{off:03X}"

        if cur:
            aliases = list(cur.get("aliases", []))
            if cur["name"] != new_name and not cur["name"].startswith("engine_slot_") and cur["name"] not in aliases:
                aliases.append(cur["name"])
            cur["name"] = new_name
            cur["type"] = f"{top_mod} *"
            cur["status"] = "confirmed-static"
            cur["provenance"] = "wave1:lua-unwrap"
            ev_s = cur.setdefault("evidence", {}).setdefault("static", [])
            if ev_note not in ev_s:
                ev_s.append(ev_note)
            if aliases:
                cur["aliases"] = aliases
        else:
            rva = off_to_sample_wva[off]
            fmap[key] = {
                "build": "pc-1.04",
                "rva": rva,
                "va": f"0x{IMAGE_BASE + int(rva, 16):08X}",
                "kind": "field",
                "struct_name": "Engine",
                "offset": f"0x{off:X}",
                "size": 4,
                "name": new_name,
                "type": f"{top_mod} *",
                "notes": ev_note,
                "evidence": {"static": [ev_note], "runtime": []},
                "provenance": "wave1:lua-unwrap",
                "status": "confirmed-static",
            }
        promoted += 1

    all_fields = sorted(fmap.values(), key=lambda r: (r["struct_name"], int(r["offset"], 16), r["name"]))
    with fld_path.open("w", encoding="utf-8", newline="\n") as f:
        for r in all_fields:
            f.write(json.dumps(r, ensure_ascii=True) + "\n")

    # Regenerate types/include/Engine.h deterministically
    slots_by_off = {int(r["offset"], 16): r for r in all_fields if r["struct_name"] == "Engine" and 0 <= int(r["offset"], 16) < 0x7EC and int(r["offset"], 16) % 4 == 0}
    lines = [
        "#ifndef DSF_RE_ENGINE_H",
        "#define DSF_RE_ENGINE_H",
        "",
        "/*",
        " * Engine singleton service directory for Driver: San Francisco (PC 1.04).",
        " * Global pointer: g_Engine @ VA 0x00FE7228 (RVA 0xBE7228)",
        " * Backing storage: &DAT_00fe7234 .. &DAT_00fe7a20 (size 0x7EC = 2028 bytes = 507 DWORDs)",
        " * Initialized/cleared by Engine_GetSingleton @ VA 0x0040A690 (RVA 0x00A690).",
        " * Indexed slot lookup: Engine_GetSlot(out, slot_id) @ VA 0x004D1910 -> *(Engine + slot_id*4).",
        " * Generated deterministically from symbols/fields.jsonl.",
        " */",
        "",
        '#include "dsf_types.h"',
        "",
        "#define DSF_VA_G_ENGINE         0x00FE7228u",
        "#define DSF_VA_ENGINE_STORAGE   0x00FE7234u",
        "#define DSF_VA_ENGINE_GET       0x0040A690u",
        "#define DSF_VA_ENGINE_GET_SLOT  0x004D1910u",
        "#define DSF_ENGINE_SIZE         0x7ECu",
        "",
        "typedef struct dsf_Engine {",
    ]
    used_names = set()
    used_by_off = {}
    cur = 0
    for off in sorted(slots_by_off.keys()):
        if off > cur:
            lines.append(f"    uint8_t _pad_{cur:03X}[0x{off - cur:X}]; /* 0x{cur:03X}..0x{off - 1:03X} */")
        rec = slots_by_off[off]
        fname = c_ident(rec["name"])
        if fname in used_names:
            fname = f"{fname}_{off:03X}"
        used_names.add(fname)
        used_by_off[off] = fname
        lines.append(f"    ptr32_t {fname}; /* +0x{off:03X} [{rec.get('status')}] {rec.get('type', 'void *')} */")
        cur = off + 4
    if cur < 0x7EC:
        lines.append(f"    uint8_t _pad_{cur:03X}[0x{0x7EC - cur:X}]; /* 0x{cur:03X}..0x7EB */")
    lines.append("} dsf_Engine;")
    lines.append("")
    lines.append('DSF_STATIC_ASSERT(sizeof(dsf_Engine) == 0x7EC, "dsf_Engine size must be 0x7EC");')
    for koff in (0x008, 0x00C, 0x014, 0x01C, 0x064, 0x068, 0x07C, 0x148, 0x150, 0x1C8, 0x204, 0x210, 0x218, 0x22C, 0x230, 0x2A8, 0x334, 0x348, 0x34C, 0x36C, 0x3CC, 0x3D0, 0x56C, 0x658, 0x65C, 0x678, 0x688, 0x698, 0x778, 0x794):
        if koff in used_by_off:
            lines.append(f'DSF_STATIC_ASSERT(offsetof(dsf_Engine, {used_by_off[koff]}) == 0x{koff:03X}, "Engine+0x{koff:03X} mismatch");')
    lines.append("")
    lines.append("#endif /* DSF_RE_ENGINE_H */")
    (REPO / "types" / "include" / "Engine.h").write_text("\n".join(lines) + "\n", encoding="utf-8")

    print(f"Promoted {promoted} Engine manager slots from Wave 1 Lua wrappers and regenerated Engine.h!")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
