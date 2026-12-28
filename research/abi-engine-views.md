# Engine cache and free functions at `2e99a55`

The two global spellings reach one pointer cell. Each free function reaches one entry point. All **49 exact VC9 x86 names remain unresolved** in CI. The four confirmed ABI findings describe source disagreements. Address agreement alone cannot select a declaration.

| Name | ABI citations | Distinct types | VC9 names | Undefined fields | Mapped | Missing | Callers / units mapped | Base | v4 verdict |
|---|---:|---:|---:|---:|---:|---:|---:|---|---|
| `g_Engine` | 42 | 14 | 15 | 1,790 | 1,254 | 536 | 486 / 42 | `0x00FE7228` | verified |
| `g_EngineSingleton` | 20 | 8 | 10 | 463 | 377 | 86 | 152 / 19 | `0x00FE7228` | unproven |
| `Engine_GetSingleton` | 56 | 19 | 21 | 1,088 | 788 | 300 | 613 / 55 | `0x0040A690` | verified |
| `Engine_GetSlot` | 3 | 3 | 3 | 14 | 14 | 0 | 5 / 3 | `0x004D1910` | verified |

All 2,433 mapped fields have zero addends and a multiple-symbol review note. The other 922 lack a CI caller, CI target and v4 observation. The [global ledger](../symbols/globals.jsonl#L1120) names `g_Engine` and lists `EngineSingleton` as an alias. For `g_EngineSingleton` the [verifier](../tools/verify_relocs.py#L995) reports only the other DB label. The [directory backing storage](engine-manager-table.md#L9) starts at `0x00FE7234`.

## Pointer views and free initializer

Cells give mapped / total COFF fields. Replace `{T}` with the first column in `?g_Engine@@3PA{T}@@A`, `?g_EngineSingleton@@3PA{T}@@A` and `?Engine_GetSingleton@@YAPA{T}@@XZ`. VC9 distinguishes [`struct Engine`](../decomp/include/cockpit/CockpitOccupant.h#L107) (`U`) from [`class Engine`](../decomp/include/profile/ProfileManager.h#L152) (`V`). All pointers are four bytes.

| T | g_Engine | g_EngineSingleton | Engine_GetSingleton |
|---|---:|---:|---:|
| `UEngine` | 4/6 | 6/10 | 5/8 |
| `VEngine` | 567/797 | 170/196 | 340/458 |
| `UEngineDirectory` | 366/588 | 28/34 | 197/311 |
| `VEngineDirectory` | — | 14/16 | 7/8 |
| `UEngineInstance` | 2/4 | — | — |
| `UAIEngineDirectory` | — | 34/54 | 17/27 |
| `UAudioEngineDirectory` | 10/12 | — | 5/6 |
| `UCameraEngineDirectory` | 48/60 | — | 24/30 |
| `UCityLockEngine` | 26/28 | — | 13/14 |
| `UCityLockEngineDirectory` | 6/8 | — | 3/4 |
| `UCommentaryEngineDirectory` | — | 4/6 | 2/3 |
| `UCutsceneEngineDirectory` | — | 53/61 | 27/31 |
| `ULaneTrackEngineDirectory` | 6/8 | — | 3/4 |
| `VLuaEngine` | — | 26/32 | 13/16 |
| `UOrphanageEngine` | 11/15 | — | 6/8 |
| `UParticleEngineDirectory` | — | 24/32 | 12/16 |
| `UReplayEngineDirectory` | 24/30 | — | 12/15 |
| `USceneEngineDirectory` | 30/36 | — | 16/19 |
| `UScoringEngineDirectory` | 18/26 | — | 9/13 |
| `USimArbiterEngineDirectory` | 6/8 | — | 3/4 |
| `UUiEngineDirectory` | — | 18/22 | 9/11 |
| `UVehicleEngineDirectory` | 130/164 | — | 65/82 |

Both [Lua](../decomp/src/lua/lua_markers_props.cpp#L846) and [replay](../decomp/src/replay/replay_vehicle.cpp#L182) cache the free initializer's result on a null check. For all 788 mapped transfers, the nearest cache fields before and after in the same owner name the same global and encode the return pointer type. Of these, 627 use `g_Engine` and 161 use `g_EngineSingleton`. The next cache field follows by 5 bytes in 785 cases, 8 in two and 9 in one. [Vehicle specs](../decomp/src/vehicle/vehicle_spec_vsct.cpp#L30) use `Engine_GetInstanceSlow`.

The [member provider review](verification-v4.md#what-the-provider-declarations-establish) covers `?GetSingleton@Engine@@SAPAV1@XZ` separately. Its 28 accompanying `g_EngineSingleton` fields count in the global row only. Nine wrapper sections contribute 18 unmapped `g_Engine` fields and nine unmapped free initializer fields.

The [initializer ledger](../symbols/functions.jsonl#L322) says `Engine* __cdecl Engine_GetSingleton(void)`. The other 18 source return types produce uncertain signature comparisons. Even a common decoration can hide different layouts. The two `UEngineDirectory` views for [markers](../decomp/include/lua/LuaMarkersProps.h#L97) and [races](../decomp/include/lua/LuaRaceAtlasModules.h#L102) share the Lua binding manager at `+0x3D4` but expose different services. [Speech](../decomp/include/audio/SpeechParticleCommentary.h#L174) uses a struct with audio at `+0x50`, while [dialogs](../decomp/include/audio/DialogsLeaderboardOneShot.h#L209) use a class with online access at `+0x648`. A shared declaration needs an independently identified cache definition, initializer return contract and compatible field offsets, qualifiers and lifetimes across users.

## Free slot lookup

All three declarations take `int32_t` and return a one-pointer struct by value. Each caller's index times four agrees with its declared directory offset.

| Exact VC9 name | Fields | Index / offset | Use |
|---|---:|---|---|
| `?Engine_GetSlot@@YA?AUMarkerManagerHandle@@H@Z` | 12 | `0x1D9` / [`+0x764`](../decomp/include/lua/LuaMarkersProps.h#L114) | [Attach](../decomp/src/lua/lua_markers_props.cpp#L300), [set vehicle](../decomp/src/lua/lua_markers_props.cpp#L338) and [animate](../decomp/src/lua/lua_markers_props.cpp#L554), four branches each |
| `?Engine_GetSlot@@YA?AURaceManagerHandle@@H@Z` | 1 | `0x1AA` / [`+0x6A8`](../decomp/include/lua/LuaRaceAtlasModules.h#L114) | [Find a race before swapping racers](../decomp/src/lua/lua_race_atlas_modules.cpp#L210) |
| `?Engine_GetSlot@@YA?AUGameVehicleManagerHandle@@H@Z` | 1 | `0x1E5` / [`+0x794`](../decomp/include/vehicle/GameVehicleExt.h#L409) | [Release lights](../decomp/src/vehicle/game_vehicle_ext.cpp#L364) |

[Marker](../decomp/include/lua/LuaMarkersProps.h#L153) and [race](../decomp/include/lua/LuaRaceAtlasModules.h#L161) handles define copy constructors. The [vehicle handle](../decomp/include/vehicle/GameVehicleExt.h#L96) uses implicit copying and defaults to null. The [ledger](../symbols/functions.jsonl#L3226) describes `void __cdecl Engine_GetSlot(void **out_service, int32_t slot_index)`, yielding three uncertain result and arity comparisons. A hidden return buffer could explain the extra argument. Resolving this needs independent caller and callee evidence for argument order, output storage, EAX use and stack cleanup for each handle. Two [`Engine_GetSpoolSlot` references](../decomp/src/cutscene/cutscene_track_types.cpp#L477) also reach this base and remain outside the 14.

## Offline query

Under `build/`, select the four exact names from `abi_2e99a55.json` findings (`global-type`, `return`). Check `relocation_evidence.report_sha256` in `ci_v4_integrity23/report.json` against `relocs/v4_local_slots_5.json`. Group `units[].coff.undefined` by full symbol starting with `?` + name + `@@` and check CI resolution. [Join](../tools/ci_reloc_evidence.py#L56) to v4 `sites` by owner file, section index, `owner_offset + va - owner_va`, relocation (6 DIR32 or 20 REL32) and exact symbol. Check caller and target against `function` and `base`, count each field once and order by offset within each owner. REL32 alone cannot establish instruction semantics or a provider.
