#!/usr/bin/env python3
"""
Zero-cost offline schema, provenance, RVA-bounds, and integrity validator
for the dsf-re canonical knowledge base.
"""
from __future__ import annotations

import json
import sys
from collections import Counter
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
VALID_STATUSES = {"imported-unverified", "confirmed-static", "confirmed-runtime", "hypothesis"}
VALID_KINDS = {"function", "global", "field", "vtable", "lua_binding"}


def is_hex_str(v) -> bool:
    if not isinstance(v, str) or not v.startswith("0x"):
        return False
    try:
        int(v, 16)
        return True
    except ValueError:
        return False


def main() -> int:
    errors = []
    warnings = []

    # 1. Validate builds/pc-1.04.json
    build_path = REPO / "builds" / "pc-1.04.json"
    build = json.loads(build_path.read_text(encoding="utf-8"))
    assert build["build_id"] == "pc-1.04"
    image_base = int(build["pe"]["image_base"], 16)
    size_of_image = int(build["pe"]["size_of_image"])
    assert image_base == 0x00400000
    assert build["sha256"] == "847224A7DF8536E653A6D39C65D9A242E7A42F4E9D87F14A3D02DCABCF5DC34B"

    # 2. Validate canonical JSONL files
    files_spec = [
        ("symbols/functions.jsonl", "function", lambda r: r["rva"]),
        ("symbols/globals.jsonl", "global", lambda r: r["rva"]),
        ("symbols/fields.jsonl", "field", lambda r: (r.get("struct_name"), int(r["offset"], 16))),
        ("symbols/vtables.jsonl", "vtable", lambda r: r["rva"]),
        ("bindings/lua.jsonl", "lua_binding", lambda r: (r["lua_table"], r["lua_name"], r.get("binding_role", ""), r["wrapper_rva"])),
    ]

    summary = {}
    for rel, expected_kind, key_fn in files_spec:
        p = REPO / rel
        if not p.exists():
            errors.append(f"Missing canonical file: {rel}")
            continue
        lines = [l for l in p.read_text(encoding="utf-8").splitlines() if l.strip()]
        seen_keys = set()
        status_counts = Counter()
        for lineno, line in enumerate(lines, 1):
            try:
                rec = json.loads(line)
            except Exception as exc:
                errors.append(f"{rel}:{lineno}: invalid JSON: {exc}")
                continue
            for req in ("build", "kind", "name", "evidence", "provenance", "status"):
                if req not in rec:
                    errors.append(f"{rel}:{lineno}: missing required field '{req}'")
            if rec.get("build") != "pc-1.04":
                errors.append(f"{rel}:{lineno}: unexpected build {rec.get('build')!r}")
            if rec.get("kind") != expected_kind:
                errors.append(f"{rel}:{lineno}: expected kind {expected_kind!r}, got {rec.get('kind')!r}")
            st = rec.get("status")
            if st not in VALID_STATUSES:
                errors.append(f"{rel}:{lineno}: invalid status {st!r}")
            status_counts[st] += 1

            # Check type or signature present
            if expected_kind in ("function", "lua_binding"):
                if not rec.get("signature") and not rec.get("type"):
                    errors.append(f"{rel}:{lineno}: missing signature/type")
            else:
                if not rec.get("type") and not rec.get("signature"):
                    errors.append(f"{rel}:{lineno}: missing type/signature")

            # Check RVA bounds (functions must lie in .text >= 0x1000, not PE header!)
            rva = rec.get("rva")
            if expected_kind != "field":
                if not is_hex_str(rva):
                    errors.append(f"{rel}:{lineno}: invalid rva {rva!r}")
                else:
                    rv = int(rva, 16)
                    min_rv = 0x1000 if expected_kind == "function" else 1
                    if not (min_rv <= rv < size_of_image):
                        errors.append(f"{rel}:{lineno}: rva 0x{rv:X} out of valid bounds [0x{min_rv:X}, 0x{size_of_image:X})")
                    va_str = rec.get("va")
                    if va_str is not None and is_hex_str(va_str):
                        if int(va_str, 16) != image_base + rv:
                            errors.append(f"{rel}:{lineno}: va {va_str} != image_base + rva (0x{image_base + rv:08X})")
            elif rva is not None and not is_hex_str(rva):
                errors.append(f"{rel}:{lineno}: invalid field anchor rva {rva!r}")

            # Check evidence separation
            ev = rec.get("evidence")
            if not isinstance(ev, dict) or "static" not in ev or "runtime" not in ev:
                errors.append(f"{rel}:{lineno}: evidence must be {{static: [...], runtime: [...]}}")
            elif st == "confirmed-runtime" and not ev.get("runtime"):
                errors.append(f"{rel}:{lineno}: confirmed-runtime record has empty evidence.runtime")

            # Check unique canonical key
            try:
                k = key_fn(rec)
                if k in seen_keys:
                    errors.append(f"{rel}:{lineno}: duplicate canonical key {k!r}")
                seen_keys.add(k)
            except Exception as exc:
                errors.append(f"{rel}:{lineno}: key error: {exc}")

        summary[rel] = {"total": len(lines), "statuses": dict(status_counts)}

    # 3. Validate crossmatch/pc104-to-x360.jsonl
    cm_path = REPO / "crossmatch" / "pc104-to-x360.jsonl"
    cm_lines = [l for l in cm_path.read_text(encoding="utf-8").splitlines() if l.strip()]
    for lineno, line in enumerate(cm_lines, 1):
        rec = json.loads(line)
        for req in ("pc_rva", "pc_va", "pc_name", "match_method", "confidence", "evidence", "status"):
            if req not in rec:
                errors.append(f"crossmatch:{lineno}: missing {req}")
        if not is_hex_str(rec.get("pc_rva")):
            errors.append(f"crossmatch:{lineno}: invalid pc_rva")
    summary["crossmatch/pc104-to-x360.jsonl"] = {"total": len(cm_lines)}

    # 4. Assert critical positive-control anchors exist and are confirmed!
    funcs = {json.loads(l)["rva"]: json.loads(l) for l in (REPO / "symbols/functions.jsonl").read_text(encoding="utf-8").splitlines() if l.strip()}
    fields = {(json.loads(l)["struct_name"], int(json.loads(l)["offset"], 16)): json.loads(l) for l in (REPO / "symbols/fields.jsonl").read_text(encoding="utf-8").splitlines() if l.strip()}
    lua = [json.loads(l) for l in (REPO / "bindings/lua.jsonl").read_text(encoding="utf-8").splitlines() if l.strip()]

    for req_rva in ("0x00A690", "0x202C60", "0x201540", "0x1EF6D0", "0x25A810", "0x3C3390", "0x3C1790", "0x4D5100", "0x4D88E0"):
        if req_rva not in funcs:
            errors.append(f"Missing critical verified function anchor {req_rva}")
        elif funcs[req_rva]["status"] not in ("confirmed-static", "confirmed-runtime"):
            errors.append(f"Critical anchor {req_rva} is not confirmed: {funcs[req_rva]['status']}")

    if ("Engine", 0x778) not in fields or fields[("Engine", 0x778)]["status"] not in ("confirmed-static", "confirmed-runtime"):
        errors.append("Positive control Engine+0x778 must be confirmed-static or confirmed-runtime")

    # 5. Check for dsf_X vs X duplicate struct splits in symbols/fields.jsonl
    struct_names = {s for (s, _) in fields}
    for s in sorted(struct_names):
        if s.startswith("dsf_") and s[4:] in struct_names and s[4:] != "Engine":
            errors.append(f"Duplicate struct naming split in fields.jsonl: '{s}' and '{s[4:]}'")

    # 6. Check Engine slot names are unique
    eng_names = Counter(rec["name"] for (s, _), rec in fields.items() if s == "Engine")
    for ename, cnt in eng_names.items():
        if cnt > 1:
            errors.append(f"Duplicate Engine field name '{ename}' ({cnt}x)")

    # 7. Validate builds/tu-atlas.jsonl (contiguous non-overlapping [0x00401000, 0x00DC9000))
    atlas_path = REPO / "builds" / "tu-atlas.jsonl"
    if atlas_path.exists():
        atlas_lines = [l for l in atlas_path.read_text(encoding="utf-8").splitlines() if l.strip()]
        atlas = [json.loads(l) for l in atlas_lines]
        valid_cats = {"reflections-engine", "middleware", "runtime-crt", "compiler-generated"}
        prev_end = 0x00401000
        total_atlas_funcs = 0
        for idx, rec in enumerate(atlas, 1):
            for req in ("build", "band_id", "start_va", "end_va", "function_count", "category", "subsystem", "status"):
                if req not in rec:
                    errors.append(f"tu-atlas:{idx}: missing '{req}'")
            sva = int(rec["start_va"], 16)
            eva = int(rec["end_va"], 16)
            if sva != prev_end:
                errors.append(f"tu-atlas:{idx} ({rec.get('band_id')}): gap/overlap start_va 0x{sva:08X} != expected 0x{prev_end:08X}")
            if eva <= sva:
                errors.append(f"tu-atlas:{idx}: end_va <= start_va")
            if rec.get("category") not in valid_cats:
                errors.append(f"tu-atlas:{idx}: invalid category {rec.get('category')!r}")
            prev_end = eva
            total_atlas_funcs += int(rec["function_count"])
        if prev_end != 0x00DC9000:
            errors.append(f"tu-atlas: final end_va 0x{prev_end:08X} != 0x00DC9000")
        summary["builds/tu-atlas.jsonl"] = {"bands": len(atlas), "total_text_functions": total_atlas_funcs}

    zap_names = {r["lua_name"] for r in lua if r["lua_table"] == "zapcontroller"}
    for req_zap in ("GetTargetedGameVehicle", "IsVehicleZappable", "zapFromIntoVehicle", "getZapLevel", "exitZapCB"):
        if req_zap not in zap_names:
            errors.append(f"Missing required zapcontroller binding: {req_zap}")

    print(json.dumps(summary, indent=2))
    if warnings:
        print(f"WARNINGS ({len(warnings)}):", *warnings[:10], sep="\n  ")
    if errors:
        print(f"ERRORS ({len(errors)}):", *errors[:20], sep="\n  ")
        return 1
    print("validate_db: ALL schema, provenance, RVA-bounds, and positive-control checks PASSED!")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
