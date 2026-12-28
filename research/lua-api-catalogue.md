# Driver: San Francisco (PC 1.04) — Native Lua API Catalogue (Wave 1 Complete)

- **Total `confirmed-static` bindings:** **2,597** across **148** Lua tables/modules/metatables
  - Direct (`luaL_register` / `luaI_openlib` / `lua_pushcclosure`+`lua_setfield`): **1,149**
  - Custom 16-byte reflected module tables (`0x0063EB80` registrar): **1,448** (with **1,411** embedded developer docstrings)
- **Wave 1 Exhaustive Unwrapping Coverage (100% of 2,597 bindings statically analyzed via `ExportLuaWrappers.java`):**
  - `native_direct`: **1,067** (including **163** multi-hop forwarding thunk chains unwrapped to leaf C++ targets)
  - `native_multi`: **458** (ordered native call candidates preserved)
  - `inline_accessor`: **612** (direct `Engine+0xNNN` / `dsf_GameVehicle` / global field accessors)
  - `compiled_out_stub`: **285** (`0x006754A0` `PropertyNeverCalled` & trivial `return 0;` stubs)
  - `lua_runtime_or_meta`: **175** (Lua 5.1 stdlib, `vec`, metamethods)
- **Resolved to single primary native C++ leaf:** **1,144** (**+688** unambiguous C++ functions promoted into `symbols/functions.jsonl`)
- **Resolved `this`-pointer manager (`Engine+0xNNN` / `Engine_GetSlot` `0x004D1910` / `dsf_GameVehicle`):** **1,581** bindings (promoting **71** newly confirmed `Engine` manager slots into `symbols/fields.jsonl` & `types/include/Engine.h`)
- **Statically inferred Lua stack parameter/return signatures:** **1,763**
- **Joined to live script call sites (`Olanovski/DSF-Decompiled`, 1,590 `.lua` files):** **1,119**

Canonical machine-readable dataset: [bindings/lua.jsonl](../bindings/lua.jsonl).

## Top 40 Native Lua Modules

| Module / Table | Bindings | Primary Native | `this` Manager Resolved | Inferred Sig | Script-Called |
|---|---:|---:|---:|---:|---:|
| `particleSystem` | 221 | 111 | 0 | 218 | 5 |
| `ProfileSettings` | 218 | 63 | 216 | 122 | 175 |
| `zapcontroller` | 176 | 85 | 111 | 116 | 60 |
| `Network` | 125 | 44 | 66 | 51 | 64 |
| `minimap` | 105 | 52 | 94 | 97 | 45 |
| `ui_sub_0x00638810` | 87 | 25 | 70 | 64 | 0 |
| `GameVehicleResource` | 71 | 33 | 71 | 71 | 11 |
| `postprocess` | 69 | 0 | 0 | 57 | 3 |
| `player` | 46 | 20 | 29 | 20 | 12 |
| `performance` | 44 | 25 | 8 | 23 | 6 |
| `scoringSystem` | 44 | 29 | 42 | 42 | 16 |
| `Sound` | 43 | 31 | 41 | 34 | 32 |
| `ChaseManager` | 42 | 0 | 0 | 5 | 0 |
| `PropSystem` | 41 | 22 | 28 | 34 | 19 |
| `IntelligentCamera` | 40 | 3 | 33 | 26 | 21 |
| `simulation` | 32 | 5 | 2 | 4 | 13 |
| `_G` | 30 | 0 | 0 | 13 | 19 |
| `AbilityController.nitroSettings` | 28 | 28 | 28 | 28 | 24 |
| `AbilityController.ramSettings` | 28 | 28 | 28 | 28 | 22 |
| `camera` | 28 | 6 | 22 | 23 | 4 |
| `Commentary` | 28 | 17 | 24 | 17 | 21 |
| `handlingAssists` | 28 | 0 | 0 | 26 | 0 |
| `math` | 28 | 0 | 0 | 0 | 17 |
| `SNV` | 28 | 21 | 28 | 26 | 11 |
| `Development` | 26 | 0 | 0 | 3 | 10 |
| `characterManager` | 25 | 9 | 24 | 16 | 12 |
| `civilianTraffic` | 23 | 17 | 21 | 17 | 11 |
| `SNO` | 23 | 18 | 23 | 23 | 9 |
| `gamerTag` | 22 | 7 | 18 | 21 | 6 |
| `vehicle` | 22 | 0 | 0 | 10 | 15 |
| `localPlayerManagerReflection` | 19 | 6 | 4 | 17 | 18 |
| `RaceManager` | 19 | 2 | 19 | 19 | 16 |
| `vec.vector` | 19 | 0 | 0 | 1 | 9 |
| `CityLockManager` | 18 | 8 | 18 | 13 | 8 |
| `HeliCam` | 18 | 17 | 18 | 10 | 12 |
| `OneShotSound` | 18 | 17 | 18 | 16 | 8 |
| `PlayerGamePlay` | 18 | 14 | 18 | 14 | 15 |
| `spoolsystem` | 17 | 14 | 17 | 16 | 9 |
| `TrafficSpooler` | 17 | 13 | 16 | 8 | 11 |
| `TrafficSystem` | 17 | 0 | 1 | 3 | 1 |

## Key Shift / Zap (`zapcontroller`) Unwrapped Bindings

| Method | Kind | Wrapper VA | Leaf Native VA | Inferred Lua Sig | Script Hits |
|---|---|---:|---:|---|---:|
| `AddChallengeVehicle` | `native_direct` | `0x0065DC80` | `0x007BBB80` | `(int, GameVehicle) -> void` | 2 |
| `AddLockedVehicle` | `native_direct` | `0x0065E2D0` | `0x007BBBF0` | `(int, GameVehicle) -> void` | 47 |
| `AutoZap` | `native_multi` | `0x0065C650` | `-` | `(bool, bool) -> bool` | 1 |
| `carSwap` | `native_direct` | `0x0065ED20` | `0x007A7CD0` | `(GameVehicle, bool, number, int) -> void` | 1 |
| `EnableZapInput` | `native_direct` | `0x0065B210` | `0x007CC1B0` | `(bool, int) -> void` | 46 |
| `exitZapCB` | `native_direct` | `0x0065F180` | `0x007AD360` | `(bool, int, GameVehicle) -> void` | 1 |
| `getClosestCameraZapLevel` | `inline_accessor` | `0x0065F120` | `-` | `(int) -> number` | 7 |
| `GetTargetedGameVehicle` | `native_direct` | `0x0065EDD0` | `0x007C28E0` | `(int) -> GameVehicle` | 18 |
| `getTargetZapLevel` | `native_direct` | `0x0065F0A0` | `0x007BAA90` | `(int) -> number` | 14 |
| `getZapLevel` | `native_direct` | `0x0065F020` | `0x007BAA80` | `(int) -> number` | 35 |
| `IsChallengeVehicle` | `native_direct` | `0x0065DDC0` | `0x007BBBC0` | `(int, GameVehicle) -> bool` | 0 |
| `IsLockedVehicle` | `native_direct` | `0x0065E410` | `0x007BBC30` | `(int, GameVehicle) -> bool` | 1 |
| `IsSwappingVehicle` | `native_direct` | `0x0065DE80` | `0x008D9F30` | `(int, GameVehicle) -> bool` | 1 |
| `IsUnlockedVehicle` | `native_direct` | `0x0065E610` | `0x007BBC60` | `(int, GameVehicle) -> bool` | 0 |
| `IsVehicleZappable` | `native_direct` | `0x0065FDC0` | `0x007C3390` | `(GameVehicle, number, number) -> bool` | 5 |
| `RemoveLockedVehicle` | `native_direct` | `0x0065E370` | `0x007BBAA0` | `(int, GameVehicle) -> void` | 27 |
| `SetAllVehiclesLockedByDefault` | `native_direct` | `0x0065E6D0` | `0x007CBF90` | `(int, bool) -> void` | 0 |
| `setZapTransitionTargetVehicle` | `native_direct` | `0x0065E7A0` | `0x007C1880` | `(number, GameVehicle) -> void` | 1 |
| `ShowZapInLockedIcon` | `native_direct` | `0x0065D9B0` | `0x007CBE20` | `(number, int, bool) -> void` | 12 |
| `zapFromIntoVehicle` | `native_multi` | `0x0065F470` | `-` | `(number, number, GameVehicle, bool, bool, bool, bool, bool) -> void` | 2 |
| `ZapInPressed` | `native_direct` | `0x0065B370` | `0x0065B020` | `(int) -> bool` | 3 |
| `ZapSettings` | `native_multi` | `0x00660030` | `-` | `(number, number, int) -> void` | 59 |
