# Pass 520 resource providers, scoring and input

The PC 1.04 landing gate verified 6,808 functions and 519,496 bytes. All 45 additions belong to Reflections engine bands. All 49 new relocation sites verified, with no changes to previous function verdicts. The totals are 6,425 verified functions, 383 unproven and zero failed.

## Shared layouts

The recovered `UidlManager` view extends from 0xE4 to 0x150 bytes. Its free list holds 26 wrapper pointers at +0xE4. The hash tables remain at +0x10 and the table count at +0xE0. Cross-unit tests check those offsets alongside the model and advertising resource pools and the traffic overtaking scorer.

| Translation unit | New functions |
| --- | ---: |
| `decomp/src/audio/commentary_management.cpp` | 8 |
| `decomp/src/common/active_viewport.cpp` | 1 |
| `decomp/src/common/input_codes.cpp` | 6 |
| `decomp/src/common/input_evaluator.cpp` | 2 |
| `decomp/src/scoring/jump_and_overtaking.cpp` | 7 |
| `decomp/src/scoring/simulation_callbacks.cpp` | 2 |
| `decomp/src/world/billboard_unload.cpp` | 1 |
| `decomp/src/world/provider_listeners.cpp` | 4 |
| `decomp/src/world/resource_provider_pools.cpp` | 10 |
| `decomp/src/world/sound_provider_dispatch.cpp` | 1 |
| `decomp/src/zap/zap_transition_completion.cpp` | 3 |

## Storage evidence

The PC global ledger supplies the six addresses below. Isolated and live VC9 objects each provide one external non-COMDAT definition per symbol. The enum receivers, spawn cache and replay registry use zero-filled storage. Both simulation floats occupy initialized data with the bytes `00 00 80 3F` (1.0f). The translation units are chosen owners for this reconstruction. Original object ownership remains unknown.

The Lua module bindings now use the existing `g_lua_State` declaration. All 163 relocation sites with base 0x0122B498 verify against that symbol. The ledger records the former `g_luaState` spelling as an alias.

| Ledger name | Address | Bytes | Verified sites |
| --- | --- | ---: | ---: |
| `g_SimBaseRateScale` | 0x00F2D3EC | 4 | 1 |
| `g_SimSpeed` | 0x00F2D3F0 | 4 | 1 |
| `g_LuaModule_Spawn_CachedPtr` | 0x0123C5D8 | 4 | 1 |
| `g_OnlineRaceManager_RoadDirectionEnums` | 0x0123CC80 | 8 | 1 |
| `g_ProfileSettings_UnitsEnums` | 0x0123CF20 | 8 | 1 |
| `g_EngineSlotRegistry` | 0x0144984C | 4 | 3 |

All 8 references to the six objects verified. The diagnostic link resolved seven previously missing symbols and introduced five dependencies. Its 1,696 remaining names include 1,368 native names, 273 import or library names and 55 synthetic names. The link remains incomplete.

The cutscene candidates remain outside this pass because their virtual dispatch conflicts with existing slot evidence. Commentary and route candidates with unproven targets also remain outside the verified set.
