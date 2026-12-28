#!/usr/bin/env python3
"""
Campaign A Adversarial Audit Remediation Script for dsf-re.
1. Restores clean Wave 1 symbols/{functions,globals,fields}.jsonl from commit a71873e
   so zero shifted (-0x400000) Wave 2/3 records survive.
2. Re-runs the fixed integrate_wave2.py and integrate_wave3.py.
3. Applies all verified Campaign A (A1-A4) canonical JSONL fixes:
   - Normalizes dsf_X vs X struct splits in symbols/fields.jsonl
   - Moves DynamicVehicleActor +0xA30/+0xAEC/+0x11D0/+0x1324 onto dsf_PhysicsVehicle
   - Fixes player_glow_enabled/player_vis_flags length [2] and GameVehicle+0x5BC vehicle_role_override
   - Fixes dsf_MinimapManager intra-struct overlaps and dsf_SingleplayerHUD::minimap_slots (+0x0FC)
   - Fixes duplicate Engine slot names (+0x728, +0x73C, +0x770, +0x7B0, +0x278)
   - Downgrades unverified fields flagged by A1/A3/A4 to hypothesis
   - Regenerates types/include/Engine.h
"""
from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
IMAGE_BASE = 0x00400000
STATUS_RANK = {
    "confirmed-runtime": 4,
    "confirmed-static": 3,
    "hypothesis": 2,
    "imported-unverified": 1,
}

STRUCT_CANON_MAP = {
    "dsf_Engine": "Engine",
    "DynamicVehicleActor": "dsf_DynamicVehicleActor",
    "GameVehicle": "dsf_GameVehicle",
    "InputMgr": "dsf_InputMgr",
    "PhysicsVehicle": "dsf_PhysicsVehicle",
    "PlayerVehicleMgr": "dsf_PlayerVehicleMgr",
    "VehicleSpec": "dsf_VehicleSpec",
}


def load_jsonl(p: Path) -> list[dict]:
    return [json.loads(l) for l in p.read_text(encoding="utf-8").splitlines() if l.strip()]


def write_jsonl(p: Path, recs: list[dict]) -> None:
    with p.open("w", encoding="utf-8", newline="\n") as f:
        for r in recs:
            f.write(json.dumps(r, ensure_ascii=True) + "\n")


def merge_field(a: dict, b: dict) -> dict:
    ra = STATUS_RANK.get(a.get("status", ""), 0)
    rb = STATUS_RANK.get(b.get("status", ""), 0)
    w, l = (b, a) if rb > ra else (a, b)
    out = dict(w)
    ev_w = dict(w.get("evidence", {"static": [], "runtime": []}))
    ev_w["static"] = list(ev_w.get("static", []))
    ev_w["runtime"] = list(ev_w.get("runtime", []))
    ev_l = l.get("evidence", {})
    for ch in ("static", "runtime"):
        for item in ev_l.get(ch, []):
            if item not in ev_w[ch]:
                ev_w[ch].append(item)
    out["evidence"] = ev_w
    return out


def main() -> int:
    # 1. Restore clean Wave 1 symbol tables from commit a71873e
    for rel in ("symbols/functions.jsonl", "symbols/globals.jsonl", "symbols/fields.jsonl"):
        raw = subprocess.check_output(
            ["git", "show", f"a71873e:{rel}"], cwd=REPO
        )
        (REPO / rel).write_bytes(raw)
    print("Restored clean Wave 1 baseline (a71873e) for functions/globals/fields.jsonl")

    # 2. Re-run fixed Wave 2 and Wave 3 integrators
    for script in ("tools/integrate_wave2.py", "tools/integrate_wave3.py"):
        r = subprocess.run([sys.executable, str(REPO / script)], cwd=REPO)
        if r.returncode != 0:
            return r.returncode

    # 3. Clean & reconcile symbols/fields.jsonl per Campaign A audit (A1-A4)
    fld_path = REPO / "symbols" / "fields.jsonl"
    fields = load_jsonl(fld_path)

    flmap: dict[tuple[str, int], dict] = {}
    for f in fields:
        s = STRUCT_CANON_MAP.get(f["struct_name"], f["struct_name"])
        f = dict(f)
        f["struct_name"] = s
        off = int(f["offset"], 16)

        # A1-05 / A3-002: Move misattributed PhysicsVehicle offsets off dsf_DynamicVehicleActor
        if s == "dsf_DynamicVehicleActor" and off in (0xA30, 0xAEC, 0x11D0, 0x1324):
            f["struct_name"] = "dsf_PhysicsVehicle"
            s = "dsf_PhysicsVehicle"
            if off == 0x1324:
                f["name"] = "player_glow_enabled"
                f["type"] = "bool8_t[2]"
                f["size"] = 2

        # A4-008: Move per-viewport MinimapManager fields onto dsf_MinimapViewport
        if s == "dsf_MinimapManager" and off in (0x19FA8, 0x19FAC):
            f["struct_name"] = "dsf_MinimapViewport"
            s = "dsf_MinimapViewport"
            off = off - 0x08
            f["offset"] = f"0x{off:X}"
            f["name"] = "marker_handle_a" if off == 0x19FA0 else "marker_handle_b"
        if s == "dsf_MinimapManager" and off == 0x11168:
            # Falls inside viewports[0] (0x08..0x1A127); move to viewport+0x11160
            f["struct_name"] = "dsf_MinimapViewport"
            s = "dsf_MinimapViewport"
            off = 0x11160
            f["offset"] = "0x11160"

        # A4-009: Fix dsf_SingleplayerHUD::minimap_slots (+0x100 -> +0xFC)
        if s == "dsf_SingleplayerHUD" and off == 0x100 and f.get("name") == "minimap_slots":
            off = 0x0FC
            f["offset"] = "0xFC"

        key = (s, off)
        if key in flmap:
            flmap[key] = merge_field(flmap[key], f)
        else:
            flmap[key] = f

    # Specific field corrections from A1/A2/A3/A4
    # A1-11 / A3-003: player_glow_enabled / player_vis_flags length [2]
    if ("dsf_PhysicsVehicle", 0x1324) in flmap:
        flmap[("dsf_PhysicsVehicle", 0x1324)]["type"] = "bool8_t[2]"
        flmap[("dsf_PhysicsVehicle", 0x1324)]["size"] = 2
    if ("dsf_GameVehicle", 0x5DD) in flmap:
        flmap[("dsf_GameVehicle", 0x5DD)]["type"] = "uint8_t[2]"
        flmap[("dsf_GameVehicle", 0x5DD)]["size"] = 2

    # A1-12: GameVehicle+0x5BC is vehicle_role_override (int32_t, sentinel 0x10)
    if ("dsf_GameVehicle", 0x5BC) in flmap:
        flmap[("dsf_GameVehicle", 0x5BC)]["name"] = "vehicle_role_override"
        flmap[("dsf_GameVehicle", 0x5BC)]["type"] = "int32_t"
        flmap[("dsf_GameVehicle", 0x5BC)]["notes"] = "Audit A1-12: role override (sentinel 0x10) for 24x24 collision damage table (0x00886370, 0x008D4B50)"

    # A3-001: dsf_ScheduledTask list_next (+0x04) / list_prev (+0x08)
    if ("dsf_ScheduledTask", 0x04) in flmap:
        flmap[("dsf_ScheduledTask", 0x04)]["name"] = "list_next"
    if ("dsf_ScheduledTask", 0x08) in flmap:
        flmap[("dsf_ScheduledTask", 0x08)]["name"] = "list_prev"

    # A3-005: dsf_InputMgr +0x654 / +0x656 uint16_t
    for off in (0x654, 0x656):
        if ("dsf_InputMgr", off) in flmap:
            flmap[("dsf_InputMgr", off)]["type"] = "uint16_t"

    # A4-006 / A4-007 / A4-003 / A4-005
    if ("dsf_MinimapManager", 0x34254) in flmap:
        flmap[("dsf_MinimapManager", 0x34254)]["type"] = "int32_t"
    if ("dsf_PlayerGamePlay", 0x04) in flmap:
        flmap[("dsf_PlayerGamePlay", 0x04)]["name"] = "local_player_ids"
        flmap[("dsf_PlayerGamePlay", 0x04)]["type"] = "uint8_t[2]"
        flmap[("dsf_PlayerGamePlay", 0x04)]["size"] = 2
    if ("dsf_AudioManager", 0x28) in flmap:
        flmap[("dsf_AudioManager", 0x28)]["type"] = "uint8_t[8]"
        flmap[("dsf_AudioManager", 0x28)]["size"] = 8
    if ("dsf_BinkPlayer", 0x504) in flmap:
        flmap[("dsf_BinkPlayer", 0x504)]["name"] = "audio_volume_a"
        flmap[("dsf_BinkPlayer", 0x504)]["status"] = "hypothesis"
    if ("dsf_BinkPlayer", 0x508) in flmap:
        flmap[("dsf_BinkPlayer", 0x508)]["name"] = "audio_volume_b"
        flmap[("dsf_BinkPlayer", 0x508)]["status"] = "hypothesis"

    # A2-013 / A2-014
    for off in (0x4E9A8, 0x4E9B0):
        if ("dsf_ReplaySystem", off) in flmap:
            flmap[("dsf_ReplaySystem", off)]["type"] = "float"

    # Downgrade unverified fields flagged by A1/A3/A4 to hypothesis
    downgrades = [
        ("dsf_InputMgr", 0x348),
        ("dsf_InputMgr", 0x4B4),
        ("dsf_SimClock120Hz", 0x04),
        ("dsf_PhysicsVehicle", 0x1390),
        ("dsf_PlayerZapController", 0x430),
        ("dsf_PlayerZapController", 0x434),
        ("dsf_PlayerZapController", 0x5F4),
        ("dsf_GameVehicle", 0x094),
    ]
    for key in downgrades:
        if key in flmap and flmap[key].get("status") != "confirmed-runtime":
            flmap[key]["status"] = "hypothesis"

    # A4-010 / A4-011: Fix Engine duplicate/stale slot names
    engine_overrides = {
        0x278: ("vehicleSirenAudioService", "dsf_VehicleSirenAudioService *", "Wave 3 P8 (0x0054EB10): VehicleSirenAudioService singleton (cleaned stale OneShotSound note)"),
        0x728: ("oneShotSoundManager", "dsf_OneShotSoundManager *", "Wave 3 P7/P8 (0x0072DA70, 0x0072E1E0, 0x00842C30): primary OneShotSound singleton (Engine slot 0x1CA)"),
        0x73C: ("playerGamePlayManager", "dsf_PlayerGamePlay *", "Wave 3 P9 (0x007823D0, 0x00783130): primary online PlayerGamePlay singleton"),
        0x770: ("onlineNameplateManager", "dsf_OnlineNameplateSlot *", "Wave 3 P7 (0x006D5100): 8-slot online player nameplate / gamerTag table (stride 0x5C)"),
        0x7B0: ("vehicleCollisionConfigMgr", "void *", "Wave 3 P5 (0x00886370): global vehicle collision/damage config & 24x24 role damage matrix (+0x7990)"),
    }
    for off, (ename, etype, enote) in engine_overrides.items():
        if ("Engine", off) in flmap:
            flmap[("Engine", off)]["name"] = ename
            flmap[("Engine", off)]["type"] = etype
            flmap[("Engine", off)]["notes"] = enote

    # Disambiguate remaining duplicate Engine slot names cleanly
    seen_eng_names: dict[str, int] = {}
    for off in sorted(o for (s, o) in flmap if s == "Engine"):
        rec = flmap[("Engine", off)]
        nm = rec["name"]
        if nm in seen_eng_names:
            rec["name"] = f"{nm}_0x{off:03X}"
        seen_eng_names[rec["name"]] = off

    # Write clean sorted fields.jsonl and regenerate Engine.h
    all_fields = sorted(flmap.values(), key=lambda r: (r["struct_name"], int(r["offset"], 16), r["name"]))
    write_jsonl(fld_path, all_fields)

    # Regenerate Engine.h using integrate_wave3's helper
    sys.path.insert(0, str(REPO / "tools"))
    import integrate_wave3  # type: ignore
    integrate_wave3.regenerate_engine_h(all_fields)

    print(f"Campaign A JSONL remediation complete: {len(all_fields)} fields, Engine.h regenerated.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
