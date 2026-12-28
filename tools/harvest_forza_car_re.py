#!/usr/bin/env python3
"""
Harvest binary-verified Driver.exe PC 1.04 car RE findings from
driversf-forza commits 227a9f16..12000e44 (vsct.md, vehiclestats-meta.md,
handling.md, host-free-mesh.md, active-aero.md, fh4-digital-gauges.md).
"""
from __future__ import annotations

import json
import struct
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
EXE_PATH = Path(__file__).resolve().parents[1] / "orig" / "Driver.exe"
FORZA_COMMIT = "12000e44080522dcd4021ced8005178a68d647ea"


def load_jsonl(path: Path) -> list[dict]:
    return [json.loads(l) for l in path.read_text(encoding="utf-8").splitlines() if l.strip()]


def save_jsonl(path: Path, rows: list[dict]) -> None:
    path.write_text(
        "\n".join(json.dumps(r, ensure_ascii=False) for r in rows) + "\n",
        encoding="utf-8",
        newline="\n",
    )


def build_pe_reader():
    exe = EXE_PATH.read_bytes()
    pe_off = struct.unpack_from("<I", exe, 0x3C)[0]
    nsec = struct.unpack_from("<H", exe, pe_off + 6)[0]
    opt_sz = struct.unpack_from("<H", exe, pe_off + 20)[0]
    sec_off = pe_off + 24 + opt_sz
    secs = []
    for i in range(nsec):
        o = sec_off + i * 40
        nm = exe[o : o + 8].rstrip(b"\x00").decode("latin1")
        vsz, va, rsz, rptr = struct.unpack_from("<IIII", exe, o + 8)
        secs.append((nm, 0x400000 + va, vsz, rptr, rsz))

    def read_va(va: int, n: int) -> tuple[str, bytes]:
        for nm, sva, vsz, rptr, rsz in secs:
            if sva <= va < sva + max(vsz, rsz):
                if va < sva + rsz:
                    off = rptr + (va - sva)
                    return nm, exe[off : off + n]
                return nm, b""
        raise ValueError(f"VA 0x{va:08X} outside PE sections")

    return read_va


def main() -> None:
    read_va = build_pe_reader()

    # 1. Functions (11 verified Driver.exe functions missing from Ghidra auto-split)
    fn_path = REPO / "symbols" / "functions.jsonl"
    fns = load_jsonl(fn_path)
    fn_vas = {int(r["rva"], 16) + 0x400000 for r in fns}
    fn_names = {r["name"] for r in fns}

    new_fns = [
        (0x005B0A90, "DynamicVehicleChaseCamera_UpdateSpeedPullback", "void __thiscall DynamicVehicleChaseCamera_UpdateSpeedPullback(void *this, float dt)", "TU-10:Camera",
         "Applies camera_chase_speed_pullback_z (spec+0x35D0) to chase camera offset.", "driversf-forza:research/handling.md"),
        (0x006C4F80, "VehicleDataMgr_GetPictureHash", "uint32_t __thiscall VehicleDataMgr_GetPictureHash(void *this, uint32_t *outHash, int modelId)", "TU-15:GarageUI",
         "Vtable +0x138: calls Lua getVehicleStats(modelId) to read Selectable & Picture1 garage thumbnail hash.", "driversf-forza:research/vehiclestats-meta.md"),
        (0x006C57D0, "VehicleDataMgr_BuildMakerGroupList", "void __thiscall VehicleDataMgr_BuildMakerGroupList(void *this)", "TU-15:GarageUI",
         "Builds garage manufacturer car groups via Lua getVehicleStats and sorts within each maker by VehicleInfo+0x98 Price.", "driversf-forza:research/vehiclestats-meta.md"),
        (0x007EB5B0, "Vsct_GetVehicleTypeOrOne", "uint8_t __cdecl Vsct_GetVehicleTypeOrOne(int modelId)", "TU-22:VehicleUtils",
         "Uncalled helper reading VsctRecord+0x02 (vehicle_type) via FUN_0086C5B0, returning 1 if record is NULL.", "driversf-forza:research/vsct.md"),
        (0x007EC880, "VehicleList_FilterOutTrailers", "void __thiscall VehicleList_FilterOutTrailers(void *this)", "TU-22:VehicleUtils",
         "Strips trailer entries (VsctRecord+0x02 == 6) from a vehicle candidate list.", "driversf-forza:research/vsct.md"),
        (0x0086C500, "VsctChunk_GetFourCC", "uint32_t __thiscall VsctChunk_GetFourCC(void *this)", "TU-26:VehicleSpec",
         "VsctResourceLoader vtable[4]: returns 4CC 0x54435356 ('VSCT').", "driversf-forza:research/vsct.md"),
        (0x0086C540, "VehicleProvider_GetVsctCount", "uint16_t __thiscall VehicleProvider_GetVsctCount(void *this)", "TU-26:VehicleSpec",
         "Returns *(uint16_t*)(vsct + 6) record count (450 in vanilla; 3 callers in VEdit).", "driversf-forza:research/vsct.md"),
        (0x0086C600, "VehicleProvider_GetVsctRecordByIndex", "const VsctRecord * __thiscall VehicleProvider_GetVsctRecordByIndex(void *this, uint16_t idx)", "TU-26:VehicleSpec",
         "Returns vsct + 8 + idx * 0x1C (caller: VEdit.GetVehicleTypes at 0x00627195).", "driversf-forza:research/vsct.md"),
        (0x0086C670, "VehicleSpool_UnloadVsct", "void __thiscall VehicleSpool_UnloadVsct(void *this)", "TU-26:VehicleSpec",
         "VsctResourceLoader vtable[2]: clears [Engine+0x780]+0x2C on VSCT chunk unload.", "driversf-forza:research/vsct.md"),
        (0x00873B00, "PhysicsVehicle_ComputeRearSuspensionCamber", "void __thiscall PhysicsVehicle_ComputeRearSuspensionCamber(void *this)", "TU-26:VehiclePhysics",
         "Reads susp_rear_arm_length/camber_gain/camber_rest_y (spec+0x35AC..+0x35B4) to compute rear suspension camber.", "driversf-forza:research/handling.md"),
        (0x0088CFB0, "CVehicleSpecification_GetAiEvadeType", "uint32_t __thiscall CVehicleSpecification_GetAiEvadeType(dsf_VehicleSpec *this)", "TU-26:VehicleSpec",
         "Reads VsctRecord+0x1B (category) via this+0x4858 and indexes g_VsctCategoryToAiEvadeType[25] (0x00F3EDD0); backs Lua getAIEvadeType.", "driversf-forza:research/vsct.md"),
    ]

    added_fns = 0
    for va, name, sig, subsys, notes, prov in new_fns:
        if va in fn_vas:
            continue
        assert name not in fn_names, f"Duplicate function name {name}"
        sec, b = read_va(va, 16)
        assert sec == ".text", f"Expected .text for 0x{va:08X}, got {sec}"
        fns.append({
            "build": "pc-1.04",
            "rva": f"0x{va - 0x400000:06X}",
            "va": f"0x{va:08X}",
            "kind": "function",
            "name": name,
            "signature": sig,
            "subsystem": subsys,
            "notes": notes,
            "evidence": {
                "static": [
                    f"{prov} (commit {FORZA_COMMIT[:8]})",
                    f"Driver.exe .text @ 0x{va:08X} bytes={b[:12].hex(' ')}",
                ],
                "runtime": [],
            },
            "provenance": f"import:{prov}",
            "status": "confirmed-static",
        })
        fn_vas.add(va)
        fn_names.add(name)
        added_fns += 1

    fns.sort(key=lambda r: int(r["rva"], 16))
    save_jsonl(fn_path, fns)

    # 2. Vtables (2 binary-verified .rdata vtables)
    vt_path = REPO / "symbols" / "vtables.jsonl"
    vts = load_jsonl(vt_path)
    vt_vas = {int(r["rva"], 16) + 0x400000 for r in vts}
    new_vts = [
        (0x00E3967C, "vtable_VsctResourceLoader", "VsctResourceLoader",
         ["0x0086C630", "0x0086C4D0", "0x0086C670", "0x0086C4F0", "0x0086C500", "0x0048BA60"],
         "SSIC/NONR/VSCT resource loader vtable (LoadVsct, UnloadVsct, GetFourCC)."),
        (0x00E39694, "vtable_VehicleProvider", "VehicleProvider",
         ["0x00791990", "0x0086C700", "0x0086C770"],
         "VehicleProvider service vtable at Engine+0x780 holding VSCT payload pointer at +0x2C."),
    ]
    added_vts = 0
    for va, name, cls, slots, notes in new_vts:
        if va in vt_vas:
            continue
        sec, b = read_va(va, 12)
        assert sec == ".rdata", f"Expected .rdata for 0x{va:08X}, got {sec}"
        vts.append({
            "build": "pc-1.04",
            "rva": f"0x{va - 0x400000:06X}",
            "va": f"0x{va:08X}",
            "kind": "vtable",
            "name": name,
            "type": "void*[]",
            "section": ".rdata",
            "subsystem": "TU-26:VehicleSpec",
            "classification": "vtable",
            "bytes": b.hex(" ").upper(),
            "rtti_class": None,
            "class_name": cls,
            "base_classes": [],
            "slot_count": len(slots),
            "slots": slots,
            "evidence": {
                "static": [
                    f"driversf-forza:research/vsct.md (commit {FORZA_COMMIT[:8]})",
                    f"Driver.exe .rdata @ 0x{va:08X} slots={slots}",
                ],
                "runtime": [],
            },
            "provenance": "import:driversf-forza:research/vsct.md",
            "status": "confirmed-static",
            "notes": notes,
        })
        added_vts += 1
    vts.sort(key=lambda r: int(r["rva"], 16))
    save_jsonl(vt_path, vts)

    # 3. Globals (add 3 verified globals + promote 0x00F40118 hypothesis -> confirmed-static)
    gl_path = REPO / "symbols" / "globals.jsonl"
    gls = load_jsonl(gl_path)
    gl_by_va = {int(r["rva"], 16) + 0x400000: r for r in gls}
    promoted_gl = 0
    if 0x00F40118 in gl_by_va and gl_by_va[0x00F40118]["status"] == "hypothesis":
        g = gl_by_va[0x00F40118]
        g["status"] = "confirmed-static"
        g["evidence"]["static"].append(
            f"driversf-forza:research/host-free-mesh.md (commit {FORZA_COMMIT[:8]}): parameter hash 0xD2C46D9F uploaded at 0x008AAAEA..0x008AAB66"
        )
        promoted_gl += 1

    new_gls = [
        (0x00F3EDD0, "g_VsctCategoryToAiEvadeType", "uint32_t[25]", "TU-26:VehicleSpec",
         "25-entry table mapping VsctRecord.category (0..24) to AI evade type (0=civilian, 1=heavy/muscle, 2=fast/emergency), read by CVehicleSpecification_GetAiEvadeType (0x0088CFB0).",
         "driversf-forza:research/vsct.md"),
        (0x00F40108, "g_ShaderConstId_PerPanelData", "uint32_t", "TU-26:VehicleRender",
         "Shader parameter hash 0x469BB634 for g_v4PerPanelData (built per frame by Vehicle_BuildPerPanelData @ 0x008A3410).",
         "driversf-forza:research/host-free-mesh.md"),
        (0x01214C0C, "g_LegacyVehicleNameTable", "const char*[2]", "TU-08:Cockpit",
         "Legacy 2-entry vehicle name comparison table ('antillivo3', 'landroamer') checked at 0x005604B5.",
         "driversf-forza:research/vsct.md"),
    ]
    added_gls = 0
    for va, name, typ, subsys, notes, prov in new_gls:
        if va in gl_by_va:
            continue
        sec, b = read_va(va, 12)
        gls.append({
            "build": "pc-1.04",
            "rva": f"0x{va - 0x400000:06X}",
            "va": f"0x{va:08X}",
            "kind": "global",
            "name": name,
            "type": typ,
            "section": sec,
            "subsystem": subsys,
            "classification": "global",
            "bytes": b.hex(" ").upper(),
            "rtti_class": None,
            "aliases": [],
            "all_provenances": [f"import:{prov}"],
            "provenance": f"import:{prov}",
            "evidence": {
                "static": [
                    f"{prov} (commit {FORZA_COMMIT[:8]})",
                    f"Driver.exe section={sec} @ 0x{va:08X}",
                ],
                "runtime": [],
            },
            "status": "confirmed-static",
            "notes": notes,
        })
        added_gls += 1
    gls.sort(key=lambda r: int(r["rva"], 16))
    save_jsonl(gl_path, gls)

    # 4. Fields (VsctRecord, VehicleInfo, and newly-decoded dsf_VehicleSpec fields)
    fld_path = REPO / "symbols" / "fields.jsonl"
    flds = load_jsonl(fld_path)
    fld_keys = {(f["struct_name"], int(f["offset"], 16)) for f in flds}

    new_flds = [
        # VsctRecord (0x1C bytes, anchor 0x0086C550)
        ("VsctRecord", 0x00, "spool_id", "uint16_t", 2, 0x0086C550, "TU-26:VehicleSpec", "Vehicle spool ID (matched against id & 0xFFF in VehicleProvider_FindModelInfoIndex).", "driversf-forza:research/vsct.md"),
        ("VsctRecord", 0x02, "vehicle_type", "uint8_t", 1, 0x008908A0, "TU-26:VehicleSpec", "Vehicle type enum (5=semi-tractor, 6=trailer, 12=tow-truck; cached at dsf_VehicleSpec+0x48AC).", "driversf-forza:research/vsct.md"),
        ("VsctRecord", 0x03, "occupant_rig", "uint8_t", 1, 0x00559F50, "TU-26:VehicleSpec", "Driver/occupant animation rig selector (0=DriverSport, 1/2=DriverSaloon, 3=DriverTruck, 4=DriverSport_t).", "driversf-forza:research/vsct.md"),
        ("VsctRecord", 0x04, "reserved_04", "uint16_t", 2, 0x0086C550, "TU-26:VehicleSpec", "Zero-filled reserved word (unread in Driver.exe 1.04).", "driversf-forza:research/vsct.md"),
        ("VsctRecord", 0x06, "name", "char[16]", 16, 0x0048AF10, "TU-26:VehicleSpec", "ASCII vehicle model name (6..16 chars, zero-padded; read as C string by FUN_0048AF10 and FUN_0048C580).", "driversf-forza:research/vsct.md"),
        ("VsctRecord", 0x16, "name_nul", "uint8_t", 1, 0x0048AF10, "TU-26:VehicleSpec", "Mandatory NUL terminator for 16-char model names.", "driversf-forza:research/vsct.md"),
        ("VsctRecord", 0x17, "const_17", "uint8_t", 1, 0x0086C550, "TU-26:VehicleSpec", "Always 0x01 in vanilla VSCT (unread in Driver.exe 1.04).", "driversf-forza:research/vsct.md"),
        ("VsctRecord", 0x18, "shift_up", "uint8_t", 1, 0x005743E0, "TU-26:VehicleSpec", "Gear-shift up animation index into g_InCarArmsGearShiftEventTable (0x00F08024).", "driversf-forza:research/vsct.md"),
        ("VsctRecord", 0x19, "shift_down", "uint8_t", 1, 0x005743E0, "TU-26:VehicleSpec", "Gear-shift down animation index into g_InCarArmsGearShiftEventTable (0x00F08024).", "driversf-forza:research/vsct.md"),
        ("VsctRecord", 0x1A, "is_automatic", "uint8_t", 1, 0x005743E0, "TU-26:VehicleSpec", "1 for automatic transmission (suppresses forward gear-shift hand animation in FUN_00575150).", "driversf-forza:research/vsct.md"),
        ("VsctRecord", 0x1B, "category", "uint8_t", 1, 0x00809370, "TU-26:VehicleSpec", "Vehicle category 0x00..0x18 (25 fixed stack buckets in 0x00809370; emergency/siren/AI-evade lookup).", "driversf-forza:research/vsct.md"),
        # VehicleInfo (0x100 bytes, anchor 0x006C40C0)
        ("VehicleInfo", 0x00, "model_name", "char[64]", 64, 0x006C40C0, "TU-15:GarageUI", "Upper-cased ModelName string from Lua getVehicleStats.", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0x40, "power_str", "char[16]", 16, 0x006C40C0, "TU-15:GarageUI", "Formatted Power string ('%s bhp' / '%s kW').", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0x50, "torque_str", "char[16]", 16, 0x006C40C0, "TU-15:GarageUI", "Formatted Torque string ('%s lb-ft' / '%s N m').", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0x60, "weight_str", "char[16]", 16, 0x006C40C0, "TU-15:GarageUI", "Formatted Weight string ('%s lb' / vanilla bug 0x006C66C0 uses '%s N m' for metric).", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0x70, "cylinders", "char[16]", 16, 0x006C40C0, "TU-15:GarageUI", "Cylinders display string (max 15 ASCII chars + NUL).", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0x80, "year", "char[8]", 8, 0x006C40C0, "TU-15:GarageUI", "Model year string (max 7 chars + NUL).", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0x88, "drivetrain", "char[8]", 8, 0x006C40C0, "TU-15:GarageUI", "Drivetrain string e.g. 'RWD'/'AWD'/'FWD' (max 7 chars + NUL).", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0x90, "manufacturer_model_glyphs", "char[4]", 4, 0x006C40C0, "TU-15:GarageUI", "Single-character Manufacturer and Model font glyph bytes.", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0x94, "model_id", "uint32_t", 4, 0x006C40C0, "TU-15:GarageUI", "Vehicle model ID.", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0x98, "price", "uint32_t", 4, 0x006C40C0, "TU-15:GarageUI", "Garage purchase price (also sort key in FUN_006C57D0 and cost display in FUN_007113A0).", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0x9C, "tier", "uint32_t", 4, 0x006C40C0, "TU-15:GarageUI", "Vehicle tier (stored at 0x006C4122).", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0xA0, "unlock_mode_block", "uint8_t[80]", 80, 0x006C40C0, "TU-15:GarageUI", "Unlock mode (0=chapter, 1=activity, 2=garage, 3=none) and unlock metadata.", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0xF0, "strength", "float", 4, 0x006C40C0, "TU-15:GarageUI", "Garage/HUD Strength stat bar value.", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0xF4, "speed", "float", 4, 0x006C40C0, "TU-15:GarageUI", "Garage/HUD Speed stat bar value.", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0xF8, "drift", "float", 4, 0x006C40C0, "TU-15:GarageUI", "Garage/HUD Drift stat bar value.", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0xFC, "selectable", "uint8_t", 1, 0x006C40C0, "TU-15:GarageUI", "Garage selectable boolean flag.", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0xFD, "uplay", "uint8_t", 1, 0x006C40C0, "TU-15:GarageUI", "UPlay unlock requirement boolean flag.", "driversf-forza:research/vehiclestats-meta.md"),
        ("VehicleInfo", 0xFE, "unique_key", "uint8_t", 1, 0x006C40C0, "TU-15:GarageUI", "UniqueKey unlock boolean flag.", "driversf-forza:research/vehiclestats-meta.md"),
        # Newly decoded dsf_VehicleSpec VO3D/handling/camera/VSCT fields
        ("dsf_VehicleSpec", 0x3134, "camera1_z", "float", 4, 0x0088E230, "TU-26:VehicleSpec", "VO3D p305 camera1 Z offset (default -2.0 m).", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x3380, "camera_head_rear_y", "float", 4, 0x005B6420, "TU-26:VehicleSpec", "VO3D p452 driver-eye rear-view camera Y offset (default 0.8).", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x338C, "camera_head_rear_look_y", "float", 4, 0x005B6420, "TU-26:VehicleSpec", "VO3D p455 driver-eye rear-view look-target Y offset.", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x33C4, "susp_clamp_p469", "float", 4, 0x0088D620, "TU-26:VehicleSpec", "VO3D p469 suspension clamp parameter (default 100000).", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x344C, "engine_fire_damage_threshold", "float", 4, 0x00885E80, "TU-26:VehicleSpec", "VO3D p503 engine fire damage threshold (default 0.75; 0.9 on powered cars).", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x3534, "camera_head_speed_curve", "float", 4, 0x005B6660, "TU-26:VehicleSpec", "VO3D p561 cockpit head speed curve factor (read by DriverEyeCamera_ComputeSpeedFactor).", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x3550, "trailer_mass_ratio_p568", "float", 4, 0x008AF6A0, "TU-26:VehicleSpec", "VO3D p568 trailer mass ratio parameter (default 1.0).", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x35AC, "susp_rear_arm_length", "float", 4, 0x00873B00, "TU-26:VehicleSpec", "VO3D p591 rear suspension arm length.", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x35B0, "susp_rear_camber_gain", "float", 4, 0x00873B00, "TU-26:VehicleSpec", "VO3D p592 rear suspension camber gain.", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x35B4, "susp_rear_camber_rest_y", "float", 4, 0x00873B00, "TU-26:VehicleSpec", "VO3D p593 rear suspension camber rest Y.", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x35B8, "enable_tyre_smoke", "float", 4, 0x00877720, "TU-26:VehicleSpec", "VO3D p594 tyre smoke enable flag (propagated to spec+0x4930).", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x35C4, "engine_sound_param_p597", "float", 4, 0x008B2370, "TU-26:VehicleSpec", "VO3D p597 engine sound record parameter (default 1.0).", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x35CC, "camera_chase_pivot_y", "float", 4, 0x005B0400, "TU-26:VehicleSpec", "VO3D p599 chase camera pivot Y offset.", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x35D0, "camera_chase_speed_pullback_z", "float", 4, 0x005B0A90, "TU-26:VehicleSpec", "VO3D p600 chase camera speed-based Z pullback (default 1.0 m).", "driversf-forza:research/handling.md"),
        ("dsf_VehicleSpec", 0x4858, "vsct_record_ptr", "const VsctRecord*", 4, 0x008908A0, "TU-26:VehicleSpec", "Cached pointer to 28-byte SSIC/NONR/VSCT record (set at 0x00890949).", "driversf-forza:research/vsct.md"),
        ("dsf_VehicleSpec", 0x48AC, "vsct_vehicle_type", "uint32_t", 4, 0x008908A0, "TU-26:VehicleSpec", "Cached zero-extended VsctRecord.vehicle_type (5=semi-cab, 6=trailer, 12=tow-truck; set at 0x00890960).", "driversf-forza:research/vsct.md"),
        ("dsf_VehicleSpec", 0x4930, "enable_tyre_smoke_bool", "uint8_t", 1, 0x00877720, "TU-26:VehicleSpec", "Boolean tyre smoke enable derived from VO3D p594 (spec+0x35B8).", "driversf-forza:research/handling.md"),
    ]

    added_flds = 0
    for sname, off, fname, ftype, fsz, anchor, subsys, notes, prov in new_flds:
        if (sname, off) in fld_keys:
            continue
        flds.append({
            "build": "pc-1.04",
            "rva": f"0x{anchor - 0x400000:06X}",
            "va": f"0x{anchor:08X}",
            "kind": "field",
            "struct_name": sname,
            "offset": f"0x{off:X}",
            "name": fname,
            "type": ftype,
            "size": fsz,
            "subsystem": subsys,
            "aliases": [],
            "all_provenances": [f"import:{prov}"],
            "provenance": f"import:{prov}",
            "evidence": {
                "static": [
                    f"{prov} (commit {FORZA_COMMIT[:8]})",
                    f"anchor 0x{anchor:08X} verified in Driver.exe .text",
                ],
                "runtime": [],
            },
            "status": "confirmed-static",
            "notes": notes,
        })
        fld_keys.add((sname, off))
        added_flds += 1

    save_jsonl(fld_path, flds)

    # 5. Update builds/pc-1.04.json reference commit
    manifest_path = REPO / "builds" / "pc-1.04.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    if "reference_repos" in manifest and "driversf-forza" in manifest["reference_repos"]:
        manifest["reference_repos"]["driversf-forza"]["commit"] = FORZA_COMMIT
    elif "references" in manifest and "driversf-forza" in manifest["references"]:
        manifest["references"]["driversf-forza"]["commit"] = FORZA_COMMIT
    manifest_path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8", newline="\n")

    print(
        f"Harvest complete: +{added_fns} functions, +{added_vts} vtables, "
        f"+{added_gls} globals ({promoted_gl} promoted), +{added_flds} fields; "
        f"driversf-forza ref -> {FORZA_COMMIT[:8]}"
    )


if __name__ == "__main__":
    main()
