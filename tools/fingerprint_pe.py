#!/usr/bin/env python3
"""Generate builds/pc-1.04.json PE fingerprint and environment manifest."""
import datetime
import hashlib
import json
import os
import struct
import subprocess
import sys
from pathlib import Path

TARGET_EXE = Path(__file__).resolve().parents[1] / "orig" / "Driver.exe"
REPO_ROOT = Path(__file__).resolve().parent.parent
OUT_PATH = REPO_ROOT / "builds" / "pc-1.04.json"


def git_rev(path: Path) -> str | None:
    try:
        out = subprocess.check_output(
            ["git", "-C", str(path), "rev-parse", "HEAD"],
            stderr=subprocess.DEVNULL,
            text=True,
        ).strip()
        return out
    except Exception:
        return None


def parse_pe(data: bytes) -> dict:
    if data[:2] != b"MZ":
        raise ValueError("Not a valid MZ executable")
    pe_off = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe_off : pe_off + 4] != b"PE\x00\x00":
        raise ValueError("Missing PE signature")

    (
        machine,
        num_sections,
        timestamp,
        ptr_symtab,
        num_syms,
        opt_size,
        characteristics,
    ) = struct.unpack_from("<HHIIIHH", data, pe_off + 4)

    opt_off = pe_off + 24
    magic = struct.unpack_from("<H", data, opt_off)[0]
    if magic != 0x10B:
        raise ValueError(f"Expected PE32 (0x10b), got {hex(magic)}")

    (
        major_linker,
        minor_linker,
        size_of_code,
        size_of_init_data,
        size_of_uninit_data,
        entry_point_rva,
        base_of_code,
        base_of_data,
        image_base,
        section_align,
        file_align,
        os_major,
        os_minor,
        img_major,
        img_minor,
        subsys_major,
        subsys_minor,
        win32_ver,
        size_of_image,
        size_of_headers,
        checksum,
        subsystem,
        dll_characteristics,
    ) = struct.unpack_from("<BBIIIIIIIIIHHHHHHIIIIHH", data, opt_off + 2)

    sections = []
    sec_off = opt_off + opt_size
    for i in range(num_sections):
        off = sec_off + i * 40
        raw_name = data[off : off + 8]
        name = raw_name.split(b"\x00", 1)[0].decode("ascii", errors="replace")
        (
            virt_size,
            virt_addr,
            raw_size,
            raw_ptr,
            _,
            _,
            _,
            _,
            sec_chars,
        ) = struct.unpack_from("<IIIIIIHHI", data, off + 8)
        sec_bytes = data[raw_ptr : raw_ptr + raw_size] if raw_ptr and raw_size else b""
        sections.append(
            {
                "name": name,
                "virtual_address": f"0x{virt_addr:08X}",
                "va": f"0x{image_base + virt_addr:08X}",
                "virtual_size": virt_size,
                "raw_offset": f"0x{raw_ptr:08X}",
                "raw_size": raw_size,
                "characteristics": f"0x{sec_chars:08X}",
                "executable": bool(sec_chars & 0x20000000),
                "readable": bool(sec_chars & 0x40000000),
                "writable": bool(sec_chars & 0x80000000),
                "sha256": hashlib.sha256(sec_bytes).hexdigest() if sec_bytes else None,
            }
        )

    return {
        "machine": f"0x{machine:04X}",
        "architecture": "x86" if machine == 0x014C else f"unknown({hex(machine)})",
        "pe_timestamp": timestamp,
        "pe_timestamp_utc": datetime.datetime.fromtimestamp(
            timestamp, datetime.timezone.utc
        ).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "linker_version": f"{major_linker}.{minor_linker}",
        "image_base": f"0x{image_base:08X}",
        "entry_point_rva": f"0x{entry_point_rva:08X}",
        "entry_point_va": f"0x{image_base + entry_point_rva:08X}",
        "size_of_image": size_of_image,
        "characteristics": f"0x{characteristics:04X}",
        "large_address_aware": bool(characteristics & 0x0020),
        "dll_characteristics": f"0x{dll_characteristics:04X}",
        "aslr_enabled": bool(dll_characteristics & 0x0040),
        "nx_compat": bool(dll_characteristics & 0x0100),
        "subsystem": subsystem,
        "checksum": f"0x{checksum:08X}",
        "sections": sections,
    }


def main() -> int:
    data = TARGET_EXE.read_bytes()
    sha256 = hashlib.sha256(data).hexdigest().upper()
    pe = parse_pe(data)

    ref_root = REPO_ROOT.parent
    refs = {}
    for name in ("driversf-forza", "driver-sf-mods", "DriverNGToolkit", "driversf-recomp"):
        p = ref_root / name
        if p.exists():
            refs[name] = {"commit": git_rev(p)}
    lua_corpus = REPO_ROOT / "work" / "DSF-Decompiled"
    if lua_corpus.exists():
        refs["DSF-Decompiled"] = {
            "url": "https://github.com/Olanovski/DSF-Decompiled",
            "commit": git_rev(lua_corpus),
        }

    manifest = {
        "build_id": "pc-1.04",
        "game": "Driver: San Francisco",
        "platform": "PC (Windows x86)",
        "version": "1.04 (4GB-patched)",
        "binary_name": TARGET_EXE.name,
        "binary_size": len(data),
        "sha256": sha256,
        "pe": pe,
        "toolchain": {
            "ghidra_version": "12.1.4_PUBLIC",
            "jdk_version": "OpenJDK 21.0.13",
        },
        "references": refs,
    }

    OUT_PATH.parent.mkdir(parents=True, exist_ok=True)
    OUT_PATH.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"Wrote {OUT_PATH} (SHA-256={sha256}, sections={len(pe['sections'])})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
