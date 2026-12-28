# Lane A — Upstream Harvest Report (`pc-1.04`)

## 1. Verification Target

- **Binary**: `orig/Driver.exe` (`1.04 (4GB-patched)`, image base `0x00400000`)
- **SHA-256**: `847224A7DF8536E653A6D39C65D9A242E7A42F4E9D87F14A3D02DCABCF5DC34B` (matches `builds/pc-1.04.json`: **True**)
- **Baseline Ghidra functions indexed**: `47,752` (`work/exports/functions.jsonl`)
- **Baseline RTTI vtables indexed**: `850` (`work/exports/rtti_vtables.jsonl`)
- **Baseline Ghidra symbols audited** (`existing_ghidra_symbols.jsonl`): `436` `USER_DEFINED` + `147` Wwise SDK `ANALYSIS` functions kept; `10,198` CRT/Win32/MFC-FID/switch-label boilerplate records excluded.

## 2. Summary Counts

| Output File | Total | `confirmed-runtime` | `confirmed-static` | `imported-unverified` |
|---|---:|---:|---:|---:|
| `harvest_functions.jsonl` | 998 | 428 | 570 | 0 |
| `harvest_globals.jsonl` | 87 | 64 | 23 | 0 |
| `harvest_fields.jsonl` | 105 | 102 | 3 | 0 |
| **Total** | **1190** | **594** | **596** | **0** |

### Breakdown by Classification

- **`.text` records (`harvest_functions.jsonl`)**: `function_entry`=645, `mid_function_label`=136, `mid_function_patch`=104, `call_site`=78, `function_entry_unindexed`=35
- **`.rdata`/`.data` records (`harvest_globals.jsonl`)**: `global`=57, `vtable`=23, `vtable_slot`=7

### Counts by Upstream Source (deduplicated records referencing each source)

| Source | `.text` (Funcs/Sites) | `.rdata`/`.data` (Globals/Vtables) | Struct Fields | `confirmed-runtime` | `confirmed-static` | `imported-unverified` |
|---|---:|---:|---:|---:|---:|---:|
| `driversf-forza` | 294 | 41 | 75 | 362 | 48 | 0 |
| `driver-sf-mods` | 128 | 27 | 30 | 161 | 24 | 0 |
| `DriverNGToolkit` | 55 | 4 | 1 | 56 | 4 | 0 |
| `ghidra-baseline` | 558 | 20 | 0 | 51 | 527 | 0 |

## 3. Verification Anomalies & Unindexed Functions

- **0 byte/section/call-target verification failures** across all harvested claims against `Driver.exe` PC 1.04.

### Functions Present in `Driver.exe` But Missing from `work/exports/functions.jsonl` (35)

These VAs verify as valid `.text` code (e.g., callback prologues or thunks referenced via data pointers) that Ghidra's baseline auto-analysis did not create as separate functions:

| VA | RVA | Name | Bytes | Provenance |
|---|---|---|---|---|
| `0x0048F7D0` | `0x08F7D0` | `Provider7A_AcquireWrapper` | `51 56 57 8D 44 24 08 6A 7A 50 8B F1` | `import:driversf-forza:mod_archive.cpp` |
| `0x00494300` | `0x094300` | `UidTable_Reset` | `8B C1 56 33 D2 C7 80 A4 F0 19 00 00` | `import:driversf-forza:resource_usage.cpp` |
| `0x004946C0` | `0x0946C0` | `UidlManager_LoadTable` | `A1 28 72 FE 00 83 EC 08 56 57 8B F9` | `import:driversf-forza:gui_virtual.cpp` |
| `0x0050A120` | `0x10A120` | `Profile_SetVehicleDriven` | `53 56 8B 74 24 0C 8B D9 8B CE 57 83` | `import:driversf-forza:mod_garage.cpp` |
| `0x0050A170` | `0x10A170` | `Profile_SetVehicleTakeARide` | `8B D1 8B 4C 24 04 56 8B C1 83 E1 1F` | `import:driversf-forza:mod_garage.cpp` |
| `0x0050A500` | `0x10A500` | `Profile_GetVehicleOwnedSlot` | `81 C1 9C 0A 00 00 E9 B5 FF FF FF CC` | `import:driversf-forza:mod_garage.cpp` |
| `0x00538270` | `0x138270` | `Simulation_Tick120Hz` | `51 A1 28 72 FE 00 56 8B F1 85 C0 75` | `import:driversf-forza:mod_headlights.cpp` |
| `0x00556E30` | `0x156E30` | `ModelAudioProvider_Register` | `83 79 0C 2D 73 13 8D 44 24 08 50 83` | `import:driversf-forza:vehicle_maps.cpp` |
| `0x00556E90` | `0x156E90` | `ModelAudioProvider_Lookup` | `83 EC 08 56 57 8B F9 8D 44 24 14 50` | `import:driversf-forza:vehicle_maps.cpp` |
| `0x00556EE0` | `0x156EE0` | `ModelAudioProvider_Construct` | `8B C1 C7 00 24 38 DE 00 8D 48 10 89` | `import:driversf-forza:vehicle_maps.cpp` |
| `0x00557000` | `0x157000` | `ModelAudioProvider_Factory` | `68 F0 02 00 00 E8 76 17 6D 00 33 D2` | `import:driversf-forza:vehicle_maps.cpp` |
| `0x00598870` | `0x198870` | `Engine_FrameUpdate` | `A1 28 72 FE 00 85 C0 75 0A E8 12 1E` | `import:driversf-forza:mod_headlights.cpp` |
| `0x0059B6D0` | `0x19B6D0` | `SpolList_Load` | `8B 44 24 08 56 8B F1 8B 4C 24 08 50` | `import:driversf-forza:mod_archive.cpp` |
| `0x005A0B50` | `0x1A0B50` | `Spool_LoadSslp` | `8B 44 24 08 56 8B F1 8B 4C 24 08 50` | `import:driversf-forza:mod_archive.cpp` |
| `0x005E4AB0` | `0x1E4AB0` | `Game_LuaAlloc` | `8B 44 24 10 56 33 F6 6A 03 85 C0 74` | `import:driversf-forza:mod_lua.cpp` |
| `0x006113E0` | `0x2113E0` | `Lua_Camera_GetFov` | `51 53 56 8B 74 24 10 57 6A FF 56 33` | `import:driver-sf-mods:fov_sites.h` |
| `0x00678960` | `0x278960` | `Profile_CountBits304` | `55 56 57 33 ED 8B F9 8A 4C 24 10 8D` | `import:driversf-forza:mod_garage.cpp` |
| `0x0067C320` | `0x27C320` | `Lua_ProfileSettings_GetVehicleDriven` | `A1 28 72 FE 00 85 C0 75 0A E8 62 E3` | `import:driversf-forza:mod_garage.cpp` |
| `0x0067C3C0` | `0x27C3C0` | `Lua_ProfileSettings_GetNumVehiclesDrivenTakeARide` | `A1 28 72 FE 00 85 C0 75 0A E8 C2 E2` | `import:driversf-forza:mod_garage.cpp` |
| `0x00699950` | `0x299950` | `MovieContext_SubmitQuad` | `8B 49 08 8B 44 24 04 89 08 C2 08 00` | `import:driver-sf-mods:cinematic_movie_context.inl` |
| `0x00699CA0` | `0x299CA0` | `MovieContext_GetViewport` | `8B 44 24 28 8B 54 24 24 8B 49 08 6A` | `import:driver-sf-mods:cinematic_movie_context.inl` |
| `0x006AE160` | `0x2AE160` | `Provider00E18184_AcquireWrapper` | `51 56 57 8D 44 24 08 6A 7C 50 8B F1` | `import:driversf-forza:mod_archive.cpp` |
| `0x006AE1B0` | `0x2AE1B0` | `Provider00E18184_ReleaseWrapper` | `8B 81 B8 00 00 00 8D 51 04 56 8D 04` | `import:driversf-forza:mod_archive.cpp` |
| `0x006C55A0` | `0x2C55A0` | `Garage_GetGroupCar` | `8B 44 24 04 6B C0 1B 03 44 24 08 8B` | `import:driversf-forza:mod_garage.cpp` |
| `0x006C55C0` | `0x2C55C0` | `Garage_CopyGroup` | `8B 44 24 04 6B C0 6C 56 57 8B 7C 24` | `import:driversf-forza:mod_garage.cpp` |
| `0x006C63D0` | `0x2C63D0` | `VehicleDataMgr_GetVehicleInfo` | `A1 98 B4 22 01 81 EC 94 01 00 00 53` | `import:driversf-forza:mod_hud.cpp` |
| `0x006C6940` | `0x2C6940` | `Garage_FillMakers` | `81 EC 1C 01 00 00 53 56 8B F1 33 DB` | `import:driversf-forza:mod_garage.cpp` |
| `0x00719B50` | `0x319B50` | `MenuInput_Update` | `A1 28 72 FE 00 83 EC 14 53 8B D9 85` | `import:driver-sf-mods:dsf_enhanced.cpp` |
| `0x007EB3A0` | `0x3EB3A0` | `InterestingVehicleMgr_SetMinDistance` | `F3 0F 10 44 24 04 F3 0F 11 81 A0 29` | `import:driver-sf-mods:dsf_enhanced.cpp` |
| `0x007EB3C0` | `0x3EB3C0` | `InterestingVehicleMgr_SetMaxDistance` | `F3 0F 10 44 24 04 F3 0F 11 81 A4 29` | `import:driver-sf-mods:dsf_enhanced.cpp` |
| `0x007EB3E0` | `0x3EB3E0` | `InterestingVehicleMgr_SetSlotCount` | `8B 44 24 04 83 F8 0A 72 05 B8 0A 00` | `import:driver-sf-mods:dsf_enhanced.cpp` |
| `0x0085B030` | `0x45B030` | `FileLayer_FileExists` | `8B 44 24 04 6A 00 68 80 00 00 00 6A` | `import:driver-sf-mods:file_redirect.inl` |
| `0x008641C0` | `0x4641C0` | `Hamster_WndProc` | `81 EC E0 00 00 00 53 55 8B AC 24 F8` | `import:DriverNGToolkit:InputDevicesPatches.cpp` |
| `0x0086C070` | `0x46C070` | `VehicleSpecManager_Factory` | `68 A4 06 00 00 E8 06 C7 3B 00 83 C4` | `import:driversf-forza:vehicle_maps.cpp` |
| `0x0086C630` | `0x46C630` | `VehicleSpool_LoadVsct` | `8B 44 24 08 56 8B F1 8B 4C 24 08 50` | `import:driversf-forza:mod_archive.cpp` |

## 4. Conflicts, Aliases & Overlapping Runtime Patch Sites

- **Same VA with differing names/kinds/calling conventions**: `16`
- **Same canonical name mapped to multiple VAs**: `17`
- **Overlapping runtime patch byte ranges across plugins**: `8`
- **Same `(struct_name, offset)` with differing field names**: `1`

### 4.1 Same VA — Different Names / Kinds / Calling Conventions

| VA | RVA | Severity | Claims (Name · Kind · CC · Provenance · Status) |
|---|---|---|---|
| `0x00493FD0` | `0x093FD0` | `name-alias` | `ModlProvider_AcquireRecord` (function, `__thiscall`, `import:driversf-forza:mod_archive.cpp`, `confirmed-runtime`)<br>`ModlPool_Acquire` (function, `ghidra-export:existing_user_defined`, `confirmed-runtime`) |
| `0x00494090` | `0x094090` | `name-alias` | `ModlProvider_ReleaseRecord` (function, `__thiscall`, `import:driversf-forza:mod_archive.cpp`, `confirmed-runtime`)<br>`ModlPool_Release` (function, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x006B82A3` | `0x2B82A3` | `name-alias` | `ShiftRequest_LocalTileGate` (function, `ghidra-export:existing_user_defined`, `confirmed-static`)<br>`ShiftRequest_FocusedSectorLookupGate` (function, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x006B8459` | `0x2B8459` | `name-alias` | `ShiftRequest_EmptyVisibilityMaskReject` (function, `ghidra-export:existing_user_defined`, `confirmed-static`)<br>`ShiftRequest_EmptyVisibilityMaskCompare` (function, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x006BD6B0` | `0x2BD6B0` | `name-alias` | `ShiftSceneSnapshot_RecordLoopExit` (function, `ghidra-export:existing_user_defined`, `confirmed-runtime`)<br>`ShiftSceneSnapshot_RecordLoopAdvance` (function, `ghidra-export:existing_user_defined`, `confirmed-runtime`) |
| `0x00BAE6B0` | `0x7AE6B0` | `name-alias` | `ResourceReleaseList_Drain` (function, `__thiscall`, `import:driver-sf-mods:dsf_enhanced.cpp`, `confirmed-static`)<br>`ResourceManager_DrainReleaseQueue` (function, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x00BAE930` | `0x7AE930` | `name-alias` | `ResourceManager_Reset` (function, `__thiscall`, `import:driver-sf-mods:dsf_enhanced.cpp`, `confirmed-static`)<br>`ResourceManager_InitializeArenas` (function, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x00BAECA0` | `0x7AECA0` | `name-alias` | `ResourceManager_Release` (function, `__thiscall`, `import:driver-sf-mods:dsf_enhanced.cpp`, `confirmed-static`)<br>`ResourceManager_ReleaseHandlePair` (function, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x00BAEE50` | `0x7AEE50` | `name-alias` | `ResourceHash_Construct` (function, `__thiscall`, `import:driversf-forza:mod_render.cpp`, `confirmed-static`)<br>`ResourceHashArena_Initialize` (function, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x00BB5A95` | `0x7B5A95` | `name-alias` | `DrawQueue_FullTrapJump` (function, `import:driver-sf-mods:dsf_enhanced.cpp`, `confirmed-runtime`)<br>`DrawQueue_FullTrapJump` (function, `import:driversf-forza:mod_render.cpp`, `confirmed-runtime`)<br>`GraphicsModelMetadata_EmptyListBranch` (function, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x00BBC134` | `0x7BC134` | `name-alias` | `FilterOutput_BeginPatchSite` (function, `import:driver-sf-mods:dsf_enhanced.cpp`, `confirmed-runtime`)<br>`RenderQueue_FilterArena_Init` (function, `ghidra-export:existing_user_defined`, `confirmed-runtime`) |
| `0x00C28780` | `0x828780` | `name-alias` | `Game_OperatorNew` (function, `__cdecl`, `import:driversf-forza:mod_archive.cpp`, `confirmed-runtime`)<br>`GameAllocator_Allocate` (function, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x00DD64F0` | `0x9D64F0` | `name-alias` | `Provider67_Vtable` (vtable, `ghidra-export:existing_user_defined`, `confirmed-static`)<br>`SharedEmbeddedProvider_Vtable` (vtable, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x00DDA228` | `0x9DA228` | `name-alias` | `Provider67ResourceWrapper_Vtable` (vtable, `ghidra-export:existing_user_defined`, `confirmed-static`)<br>`AdvhResourceWrapper_Vtable` (vtable, `ghidra-export:existing_user_defined`, `confirmed-static`) |
| `0x00FE7228` | `0xBE7228` | `name-alias` | `g_Engine` (global, `import:driver-sf-mods:dsf_enhanced.cpp`, `confirmed-runtime`)<br>`g_Engine` (global, `import:driversf-forza:game_addrs.h`, `confirmed-runtime`)<br>`EngineSingleton` (global, `ghidra-export:existing_user_defined`, `confirmed-runtime`) |
| `0x019B6434` | `0x15B6434` | `name-alias` | `g_DrawQueueHolder` (global, `import:driver-sf-mods:dsf_enhanced.cpp`, `confirmed-runtime`)<br>`ShiftRenderQueueHolder_GlobalPointer` (global, `ghidra-export:existing_user_defined`, `confirmed-static`) |

### 4.2 Same Name — Different VAs

| Name | Severity | VAs & Provenances |
|---|---|---|
| `ShiftRequest_EmptyVisibilityMaskReject` | `name-collision` | `0x006B8459` (`function`, `ghidra-export:existing_user_defined`), `0x006B845F` (`function`, `ghidra-export:existing_user_defined`) |
| `ShiftSceneSnapshot_RecordLoopExit` | `name-collision` | `0x006BD6B0` (`function`, `ghidra-export:existing_user_defined`), `0x006BD6BF` (`function`, `ghidra-export:existing_user_defined`) |
| `AK::DynamicDialogue::ResolveDialogueEvent` | `wwise-cpp-overload` | `0x00C54400` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C54450` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C544E0` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::ExecuteActionOnEvent` | `wwise-cpp-overload` | `0x00C541B0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C54230` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C54250` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::GetIDFromString` | `wwise-cpp-overload` | `0x00C525F0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52670` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::LoadBank` | `wwise-cpp-overload` | `0x00C51D50` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C51DE0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C51E70` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C51ED0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52F30` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52FD0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53070` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C530E0` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::PostEvent` | `wwise-cpp-overload` | `0x00C54090` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C54120` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C54DA0` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::PostTrigger` | `wwise-cpp-overload` | `0x00C51370` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52B10` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52B60` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::PrepareBank` | `wwise-cpp-overload` | `0x00C52050` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53270` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C532D0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C532F0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53D90` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53DB0` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::PrepareEvent` | `wwise-cpp-overload` | `0x00C520B0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52110` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53310` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53410` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53510` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53610` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::PrepareGameSyncs` | `wwise-cpp-overload` | `0x00C521C0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52200` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53710` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53850` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53990` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53AC0` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::ResetRTPCValue` | `wwise-cpp-overload` | `0x00C51410` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52C80` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52CD0` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::SeekOnEvent` | `wwise-cpp-overload` | `0x00C54270` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C542E0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C54300` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C54320` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C543A0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C543D0` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::SetRTPCValue` | `wwise-cpp-overload` | `0x00C512D0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C529D0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52A30` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::SetState` | `wwise-cpp-overload` | `0x00C52BB0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52C00` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52C40` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::SetSwitch` | `wwise-cpp-overload` | `0x00C51320` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52A90` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C52AD0` (`function`, `ghidra-export:existing_wwise_fid`) |
| `AK::SoundEngine::UnloadBank` | `wwise-cpp-overload` | `0x00C51F20` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C51FD0` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53150` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53170` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53190` (`function`, `ghidra-export:existing_wwise_fid`), `0x00C53200` (`function`, `ghidra-export:existing_wwise_fid`) |

### 4.3 Overlapping Runtime Patch Sites Across Plugins (Interoperability Map)

| Site A | Repo A | Site B | Repo B |
|---|---|---|---|
| `0x005E7E04` (+5B) `OpenScriptLoader_CallSite` | `DriverNGToolkit` | `0x005E7E04` (+5B) `OpenScriptLoader_CallSite` | `driversf-forza` |
| `0x00BAED90` (+6B) `ResourceHashPool_Acquire` | `driver-sf-mods` | `0x00BAED90` (+6B) `ResourceHashPool_Acquire` | `driversf-forza` |
| `0x00BAEDB2` (+30B) `ResourceHashPool_AllocBlock` | `driversf-forza` | `0x00BAEDB6` (+9B) `ResourceHashPool_BumpSite` | `driver-sf-mods` |
| `0x00BB5A95` (+6B) `DrawQueue_FullTrapJump` | `driver-sf-mods` | `0x00BB5A95` (+6B) `DrawQueue_FullTrapJump` | `driversf-forza` |
| `0x00BB5B4C` (+5B) `DrawQueue_PushCall_A` | `driver-sf-mods` | `0x00BB5B4C` (+5B) `DrawQueue_PushCall_A` | `driversf-forza` |
| `0x00BB5BB5` (+5B) `DrawQueue_PushCall_B` | `driver-sf-mods` | `0x00BB5BB5` (+5B) `DrawQueue_PushCall_B` | `driversf-forza` |
| `0x00BB7301` (+5B) `DrawQueue_PushCall_CacheReplay` | `driver-sf-mods` | `0x00BB7301` (+5B) `DrawQueue_PushCall_CacheReplay` | `driversf-forza` |
| `0x00BBBE9B` (+5B) `SubmodelHash_NodeAllocCall` | `driver-sf-mods` | `0x00BBBE9B` (+5B) `SubmodelHash_NodeAllocCall` | `driversf-forza` |

### 4.4 Same Struct Field Offset — Different Names Across Sources

| Struct | Offset | Claims |
|---|---|---|
| `Engine` | `0x22C` | `replaySystem` (`Replay::System*`, `import:driver-sf-mods:replay_film.inl`), `replayMgr` (`ReplayMgr*`, `import:driversf-forza:mod_headlights.cpp`) |

## 5. Notable High-Value Cross-Repo Corroborated Anchors

`39` addresses are corroborated across 2+ sources:

| VA | RVA | Kind | Canonical Name | Status | Sources |
|---|---|---|---|---|---|
| `0x0040A690` | `0x00A690` | `function` | `Engine_GetSingleton` | `confirmed-runtime` | `import:driversf-forza:game_addrs.h`, `ghidra-export:existing_user_defined` |
| `0x00493FD0` | `0x093FD0` | `function` | `ModlProvider_AcquireRecord` | `confirmed-runtime` | `import:driversf-forza:mod_archive.cpp`, `ghidra-export:existing_user_defined` |
| `0x00494090` | `0x094090` | `function` | `ModlProvider_ReleaseRecord` | `confirmed-runtime` | `import:driversf-forza:mod_archive.cpp`, `ghidra-export:existing_user_defined` |
| `0x005E7E04` | `0x1E7E04` | `function` | `OpenScriptLoader_CallSite` | `confirmed-runtime` | `import:DriverNGToolkit:LuaPatches.cpp`, `import:driversf-forza:mod_lua.cpp` |
| `0x005E9300` | `0x1E9300` | `function` | `lua_gettop` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_lua.cpp` |
| `0x005E9310` | `0x1E9310` | `function` | `lua_settop` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_lua.cpp` |
| `0x005E93E0` | `0x1E93E0` | `function` | `lua_pushvalue` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_lua.cpp` |
| `0x005E9660` | `0x1E9660` | `function` | `lua_pushboolean` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_garage.cpp` |
| `0x005EF640` | `0x1EF640` | `function` | `lua_getfield` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_lua.cpp` |
| `0x005EF6D0` | `0x1EF6D0` | `function` | `lua_setfield` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_lua.cpp` |
| `0x005F1CA0` | `0x1F1CA0` | `function` | `lua_pcall` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_lua.cpp` |
| `0x005F2D20` | `0x1F2D20` | `function` | `lua_tolstring` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_lua.cpp` |
| `0x005F6BE0` | `0x1F6BE0` | `function` | `luaL_checkinteger` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_garage.cpp` |
| `0x00601540` | `0x201540` | `function` | `lua_pushcclosure` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_lua.cpp` |
| `0x00607730` | `0x207730` | `function` | `luaD_protectedparser` | `confirmed-runtime` | `import:DriverNGToolkit:DriverLuaShim.c`, `import:driversf-forza:mod_lua.cpp` |
| `0x0065A810` | `0x25A810` | `function` | `OpenScriptLoader` | `confirmed-runtime` | `import:DriverNGToolkit:LuaPatches.cpp`, `import:driversf-forza:mod_lua.cpp` |
| `0x006BA880` | `0x2BA880` | `function` | `ShiftDrawMetadata_Enqueue` | `confirmed-runtime` | `import:driver-sf-mods:world_base.inl`, `ghidra-export:existing_user_defined` |
| `0x006BACB0` | `0x2BACB0` | `function` | `ShiftSector_EmitDrawMetadata` | `confirmed-runtime` | `import:driver-sf-mods:world_base.inl`, `ghidra-export:existing_user_defined` |
| `0x00ACBE20` | `0x6CBE20` | `function` | `MmDk_Menu_FindVariable` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `import:driversf-forza:mod_garage.cpp` |
| `0x00BAE6B0` | `0x7AE6B0` | `function` | `ResourceReleaseList_Drain` | `confirmed-static` | `import:driver-sf-mods:dsf_enhanced.cpp`, `ghidra-export:existing_user_defined` |
| `0x00BAE930` | `0x7AE930` | `function` | `ResourceManager_Reset` | `confirmed-static` | `import:driver-sf-mods:dsf_enhanced.cpp`, `ghidra-export:existing_user_defined` |
| `0x00BAECA0` | `0x7AECA0` | `function` | `ResourceManager_Release` | `confirmed-static` | `import:driver-sf-mods:dsf_enhanced.cpp`, `ghidra-export:existing_user_defined` |
| `0x00BAED90` | `0x7AED90` | `function` | `ResourceHashPool_Acquire` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `import:driversf-forza:mod_render.cpp`, `ghidra-export:existing_user_defined` |
| `0x00BAEE50` | `0x7AEE50` | `function` | `ResourceHash_Construct` | `confirmed-static` | `import:driversf-forza:mod_render.cpp`, `ghidra-export:existing_user_defined` |
| `0x00BAEEA0` | `0x7AEEA0` | `function` | `ResourceHashPool_Remove` | `confirmed-static` | `import:driversf-forza:mod_render.cpp`, `ghidra-export:existing_user_defined` |
| `0x00BB5960` | `0x7B5960` | `function` | `RenderQueueManager_Construct` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `ghidra-export:existing_user_defined` |
| `0x00BB5A95` | `0x7B5A95` | `function` | `DrawQueue_FullTrapJump` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `import:driversf-forza:mod_render.cpp`, `ghidra-export:existing_user_defined` |
| `0x00BB5B4C` | `0x7B5B4C` | `function` | `DrawQueue_PushCall_A` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `import:driversf-forza:mod_render.cpp` |
| `0x00BB5BB5` | `0x7B5BB5` | `function` | `DrawQueue_PushCall_B` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `import:driversf-forza:mod_render.cpp` |
| `0x00BB6580` | `0x7B6580` | `function` | `RenderQueueHolder_Construct` | `confirmed-static` | `import:driversf-forza:mod_render.cpp`, `ghidra-export:existing_user_defined` |
| `0x00BB6DA0` | `0x7B6DA0` | `function` | `ShiftRenderCache_FinalizeEntry` | `confirmed-static` | `import:driversf-forza:mod_render.cpp`, `ghidra-export:existing_user_defined` |
| `0x00BB7301` | `0x7B7301` | `function` | `DrawQueue_PushCall_CacheReplay` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `import:driversf-forza:mod_render.cpp` |
| `0x00BBBE9B` | `0x7BBE9B` | `function` | `SubmodelHash_NodeAllocCall` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `import:driversf-forza:mod_render.cpp` |
| `0x00BBC134` | `0x7BC134` | `function` | `RenderQueue_FilterArena_Init` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `ghidra-export:existing_user_defined` |
| `0x00C28780` | `0x828780` | `function` | `Game_OperatorNew` | `confirmed-runtime` | `import:driversf-forza:mod_archive.cpp`, `ghidra-export:existing_user_defined` |
| `0x00DDA2B0` | `0x9DA2B0` | `vtable` | `ModlResourceWrapper_Vtable` | `confirmed-runtime` | `import:driversf-forza:mod_archive.cpp`, `ghidra-export:existing_user_defined` |
| `0x00FE7228` | `0xBE7228` | `global` | `g_Engine` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `import:driversf-forza:game_addrs.h`, `ghidra-export:existing_user_defined` |
| `0x0122B498` | `0xE2B498` | `global` | `g_lua_State` | `confirmed-runtime` | `import:DriverNGToolkit:LuaPatches.cpp`, `import:driversf-forza:game_addrs.h` |
| `0x019B6434` | `0x15B6434` | `global` | `g_DrawQueueHolder` | `confirmed-runtime` | `import:driver-sf-mods:dsf_enhanced.cpp`, `ghidra-export:existing_user_defined` |

## 6. Index of Already-Solved Subsystems in Upstream Repos (Do Not Duplicate in Phase 3)

### 6.1 `driversf-forza/research/*.md` (62 documents)

#### Archives, Spool Limits, ASI Runtime, Lua & GUI (11 docs)

- **`asi.md`** (1129L): dsfcars.asi: runtime patches of Driver.exe 1.04
- **`batch.md`** (669L): Batch porting, model IDs and the installer
- **`car-packages.md`** (375L): Car packages: cars from per-car files beside the vanilla dngvehicles.sp
- **`dngvehicles.md`** (205L): dngvehicles.sp
- **`exe-vehicles.md`** (121L): Driver.exe: vehicle loading
- **`game-lua.md`** (372L): The game's Lua: how vehicles are registered and used
- **`gui-assets.md`** (1095L): Garage pictures, HUD badge and model name
- **`in-game-tests.md`** (396L): In-game tests
- **`roster-2k.md`** (109L): A 2048-car package roster
- **`spool-limits.md`** (1276L): Vehicle spool size limits
- **`web-builder.md`** (487L): Web builder: the converter in the player's browser (Pyodide)

#### Engine Audio & Wwise (1 docs)

- **`engine-sound.md`** (1340L): Engine sound: giving ports their own Forza engine

#### Forza Source Format / Importer (FH1/FM4/FH4) (23 docs)

- **`fh4-audio.md`** (414L): FH4 car audio references
- **`fh4-dials.md`** (643L): FH4 printed dial faces (#986, confirmed-static)
- **`fh4-digital-gauges.md`** (879L): FH4 digital instrument layout (#935)
- **`fh4-doors.md`** (49L): FH4 Front-Door Bone Ownership and 3D Source Hinges
- **`fh4-emitters.md`** (474L): FH4 lamp controllers (#926)
- **`fh4-gamedb.md`** (376L): Forza Horizon 4 `gamedbRC.slt` and string tables
- **`fh4-gauges.md`** (515L): FH4 analogue gauge endpoints (#924)
- **`fh4-glass.md`** (1145L): FH4 rear windows and opaque tinted glass
- **`fh4-handling.md`** (76L): FH4 stock handling
- **`fh4-import.md`** (737L): FH4 Steam importer
- **`fh4-lenses.md`** (414L): FH4 lamp lenses
- **`fh4-native.md`** (109L): FH4 stock RX-7 to DSF
- **`fh4-paint.md`** (700L): FH4 scene paint and solid wheels (#919)
- **`fh4-skeleton.md`** (120L): FH4 scene skeletons
- **`fh4-tyres.md`** (910L): FH4 wheel bindings and tyre pairs
- **`fh4-views.md`** (1035L): FH4 driving views
- **`forza-animation.md`** (184L): Stock FH1 and FM4 animated panels
- **`forza-decal-re.md`** (1044L): Forza decals, badges, emblems and paint-through shaders
- **`forza-lamps-blur-re.md`** (703L): Clear-glass tail lamps and the wheel blur disc (reverse engineering, round 4)
- **`forza-lenses-re.md`** (1155L): What Forza draws for lamp lenses, covers and glass (reverse engineering, round 3)
- **`forza-materials.md`** (1013L): Forza materials and textures, and their DSF counterparts
- **`forza-recomp.md`** (504L): Native recompilations of Forza as a runtime probe and reference renderer (spike)
- **`forza-sources.md`** (494L): Forza sources: what is on the user's discs

#### Traffic Spooler, Pools & Felony (3 docs)

- **`felony-rework.md`** (310L): Felony Rework 2.3 Hotfix 1 alongside the Forza cars
- **`runtime-traffic-pools.md`** (618L): Live chapter traffic pools
- **`traffic.md`** (1321L): Traffic: what decides which cars the player meets

#### Vehicle Model, Hierarchy (UPVH), Physics/Handling & Cockpit (15 docs)

- **`active-aero.md`** (276L): Active rear wings (#823)
- **`cockpit.md`** (3069L): Cockpit view: interior entry, steering wheel, gauges, head camera
- **`damage.md`** (650L): Damage: panels, crush morph, hinges
- **`exhaust-mounts.md`** (132L): Exhausts without donor anchors (#64)
- **`handling.md`** (1678L): Handling (VO3D) and generating it from Forza data
- **`hierarchy.md`** (428L): Assembling vehicle hierarchies
- **`host-free.md`** (500L): Removing dependencies on the host vehicle
- **`hosts.md`** (413L): Hosts: which vanilla car a port is built on
- **`marker-roles.md`** (324L): DSF marker consumers (#394)
- **`panel-playback.md`** (271L): Native panel playback in DSF PC 1.04
- **`pdl.md`** (449L): Collision shapes in the two vehicle formats
- **`plates.md`** (676L): Licence plates
- **`upvh.md`** (794L): UPVH vehicle hierarchy, and why converted cars crashed
- **`vehicle-model.md`** (771L): Vehicle model format (VEHC -> MDXN/NONR)
- **`wheels.md`** (1833L): Wheels: the Forza wheel model in DSF

#### Vehicle Rendering, Lamps, Paint & Draw Distance (9 docs)

- **`draw-distance.md`** (745L): Car draw distance, pop-in and distant lamps
- **`lamp-audit-baseline.md`** (490L): Lamp Audit Baseline (721-Car Roster)
- **`lamp-sources.md`** (130L): Source lamps and DSF switches
- **`lights-re.md`** (652L): How DSF draws car lamps: the formulas (reverse engineering, round 1)
- **`lights.md`** (1702L): Lamps and paint
- **`mixed-lights.md`** (452L): Lamp groups with conflicting damage parents (#146)
- **`paint-re.md`** (1589L): How DSF draws car paint, and what Forza's paint data means (reverse engineering, round 2)
- **`pop-up-headlamps.md`** (511L): Pop-up headlamps in the 721-car build
- **`render-compare.md`** (590L): Render comparison: every port against Forza's own look

### 6.2 `driver-sf-mods/research/*.md` & `worldlod/research/world-lod.md`

- **`driver-sf-mods/cockpit_passengers.md`** (85L): Passengers in the in-car camera
- **`driver-sf-mods/dlaa.md`** (862L): DLAA for Driver SF: research and design
- **`driver-sf-mods/dlss5-helper.md`** (157L): DLSS 5 for Driver: San Francisco: the helper (phase 0)
- **`driver-sf-mods/dlss5-renderer.md`** (663L): DLSS 5 for Driver SF: the renderer, the bring-up routes and the game side
- **`driver-sf-mods/replay-film.md`** (81L): Film Director's "old film" look
- **`driver-sf-mods/worldlod/world-lod.md`** (553L): World LOD: replacing the upper-Shift base mesh

### 6.3 `DriverNGToolkit`

- **Lua 5.1.2 C-API table** (`DriverLuaShim/DriverLuaShim.c`): 37 functions + `luaT_typenames` (`0x00DE71F0`). Note: `kluaIndex2adrAddr` (`0x005E91C0`) uses custom MSVC WPO register convention (`idx@ecx`, `L@edx`) rather than `__cdecl`, explaining the upstream crash comment.
- **Lua lifecycle & RPC hooks** (`DriverNGHook/Patches/All/LuaPatches.cpp`): `OpenScriptLoader` (`0x005E7E04` -> `0x0065A810`), `StepLua` (`0x0079B811` -> `0x005E4A70`), `DeleteLuaState` (`0x0078E975` -> `0x005E7E40`), `CallLuaFunction` (`0x005E47A0`), `Profile_GetName` (`0x008534C2` -> `0x00503C60`), `safe_vsprintf` (`0x00903EBA` -> `_vsnprintf`).
- **D3D9 / DirectInput / Window / Hermes hooks** (`Direct3D9DevicePatches.cpp`, `InputDevicesPatches.cpp`, `OnlinePatches.cpp`, `DriverNGHook.cpp`): `Direct3DCreate9` (`0x00BB036F`), `DirectInput8Create` (`0x00853268`), `Hamster_WndProc` (`0x008641C0`), `RegisterClassA` (`0x00864FBE`), `Hermes::SetLogCallback` (`0x004C4ACE` -> `0x009583D0`, global `0x016DB558`), build string `1.04.1114` (`0x00DD6480`).

### 6.4 Baseline Ghidra DB (`work/exports/existing_ghidra_symbols.jsonl`)

- **Shift / World / Terrain Streaming & Provider Registries** (`436` `USER_DEFINED` symbols): Full provider/wrapper ecosystem (`ASRD`, `ATRD`, `JNR!`, `GEPM`, `BILL`, `GEBI`, `GRTD`, `PROP`, `ANOD`, `ADVH`, `MODL`, `UIDL`), `ShiftMap`, `ShiftTerrainManager`, `ShiftRequestManager`, `ShiftRenderOwner`, `ShiftFrameBatch`, `SceneModelType1`/`2`, `GraphicsManager`, `MdxnResource`.
- **Wwise AudioKinetic SDK** (`147` `ANALYSIS` FID functions): `AK::SoundEngine` (100), `AK::MemoryMgr` (18), `AK::DynamicSequence` (9), `AK::StreamMgr` (7), `AK::MotionEngine` (5), `AK::MusicEngine` (4), `AK::DynamicDialogue` (3), `AK::Monitor::PostCode` (1).
