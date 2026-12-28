# dsf-re Canonical Knowledge Base Schema

All canonical records in `symbols/*.jsonl` and `bindings/lua.jsonl` are UTF-8 newline-delimited JSON (`.jsonl`), sorted deterministically by `(rva, kind, name)` or `(lua_table, lua_name, rva)`.

## Required Fields (Every Record)

| Field | Type | Description |
|---|---|---|
| `build` | string | Build identifier, e.g. `"pc-1.04"` (must match `builds/<build>.json`). |
| `rva` | string | Hex RVA relative to image base `0x00400000`, formatted as `"0xXXXXXX"` (or `null` only for unmapped abstract fields/types where `struct_name` + `offset` identifies the record). |
| `va` | string | Optional convenience virtual address (`image_base + rva`), formatted as `"0x00XXXXXX"`. |
| `kind` | string | One of: `"function"`, `"global"`, `"field"`, `"vtable"`, `"lua_binding"`. |
| `name` | string | Canonical C/C++ or Lua identifier. |
| `type` / `signature` | string | C/C++ type or function signature (use `signature` for functions/bindings, `type` for globals/fields/vtables). |
| `evidence` | object / array | Static or runtime evidence supporting this record. Must keep `static` and `runtime` evidence clearly separated (`{"static": [...], "runtime": [...]}`). |
| `provenance` | string | Source of record (e.g. `"ghidra-export:rtti"`, `"ghidra-decompile:phase3"`, `"import:driversf-forza:game_addrs.h"`, `"import:DriverNGToolkit:DriverLuaShim.c"`). |
| `status` | string | Strict verification status: `"imported-unverified"` \| `"confirmed-static"` \| `"confirmed-runtime"` \| `"hypothesis"`. |

## Status Rules

1. **`imported-unverified`**: Harvested from an upstream repo (`driversf-forza`, `driver-sf-mods`, `DriverNGToolkit`) before byte/disassembly verification against `pc-1.04`.
2. **`confirmed-static`**: Verified directly against `Driver.exe` (`pc-1.04`) via PE bytes, Ghidra disassembly/decompilation, RTTI/vtable inspection, or string/xref graph.
3. **`confirmed-runtime`**: Backed by documented runtime/live-memory verification (e.g., an explicitly tested ASI hook or debugger trace in an upstream repo, or a future runtime probe). Static analysis alone never sets `confirmed-runtime`.
4. **`hypothesis`**: Inferred from call patterns, naming, or indirect context without direct static confirmation yet. Never mark an LLM inference as `confirmed-static` without disassembly/decompilation proof.

## File-Specific Additional Fields

- `symbols/functions.jsonl`: `calling_conv` (`__cdecl`, `__thiscall`, `__stdcall`, `__fastcall`), `size`, `class_name` (optional), `subsystem` (optional), `notes`.
- `symbols/globals.jsonl`: `section`, `subsystem`, `notes`.
- `symbols/fields.jsonl`: `struct_name`, `offset` (`"0x..."`), `size`, `subsystem`, `notes` (`rva` is the anchor function RVA where the access was observed, or `null` if composite).
- `symbols/vtables.jsonl`: `class_name`, `base_classes` (array), `slot_count`, `slots` (array of `{index, rva, va, name}`), `rtti_col_rva`, `rtti_td_rva`.
- `bindings/lua.jsonl`: `lua_table`, `lua_name`, `lua_full_name`, `wrapper_rva`, `wrapper_va`, `native_rva` (nullable), `native_va` (nullable), `registration_rva`, `registration_kind` (`luaL_register` \| `lua_pushcclosure` \| `lua_setfield` \| `metatable`), `script_call_sites` (count + sample files from `Olanovski/DSF-Decompiled`).
- `crossmatch/pc104-to-x360.jsonl`: `pc_rva`, `pc_va`, `pc_name`, `x360_va` (nullable), `x360_name` (nullable), `match_method`, `confidence`, `evidence`, `status`.
