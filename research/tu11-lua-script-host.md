# TU-11 — Lua 5.1 Script Host & Engine Reflection Bridge (`0x005E4000–0x005E91C0`)

**Campaign D Wave D2 Exhaustive Closure:** `50 / 50` functions (`100%` of TU-11 exported functions; `tu11_part1`).

## Architectural Overview
- **TU-10/TU-11 Boundary:** `0x005E4630` (`CityState_SetModePreset`) is the tail of TU-10 `CityState` (`Engine+0x334`); the Lua Script Host spans `0x005E4700..0x005E9190`.
- **Lifecycle & 92-Module Reflection Symmetry:**
  - `Lua_InitState` (`0x005E7D80`) polls `Engine+0x120` chunk readiness, creates `g_lua_State` (`0x0122B498`), executes `COM:luaScripts\loadFiles.lua`, and invokes `Lua_RegisterAllLibraries` (`0x005E4C70`, registering 38 standalone C libraries, `Engine+0x3D4`, and all 92 reflected module slots on `Engine`, then configuring `lua_gc` pause=150 / stepmul=1500).
  - `DeleteLuaState` (`0x005E7E40`) invokes symmetric teardown via `Lua_UnregisterAllLibraries` (`0x005E69C0`) and `Engine_DestroyLuaBindingManagerSlot` (`0x005E7ED0`).
  - Confirmed 4 previously generic `Engine` slots (`+0x53C`, `+0x54C`, `+0x570`, `+0x574`) are reflected Lua binding modules; `Engine+0x038` is passed to the fatal error reporter (`0x0086A560`) by all 3 Lua error handlers (`0x005E4B30`, `0x005E4B80`, `0x005E7D30`).
- **Virtual I/O & Reflection Marshalling:** `LuaIO_FOpen` (`0x005E7C90`) routes Lua `io.open`/`io.lines` through `Engine+0x000` (`0x0085B070` -> `_fopen`). `0x005E7FA0..0x005E9110` provide paired string-key and `lua_upvalueindex` (`-0x2712 - idx`) table getters/pushers for scalars, hex `uint64_t`, Lua function refs (`luaL_ref`), userdata, and Reflections vectors/matrices.

*Detailed catalog archived in `work/campaign_d/tu11_part1_report.md` and canonicalized in `symbols/*.jsonl`.*
