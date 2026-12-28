# Driver: San Francisco (`pc-1.04`) — `Engine` Singleton Manager Table (`0x000..0x7E8`)

> Generated deterministically by `work/lanes/lane_c/analyze_rtti_engine.py` from `work/exports/engine_offsets.jsonl`, `existing_ghidra_symbols.jsonl`, `lua_registrations.jsonl`, `strings.jsonl`, `callgraph.jsonl`, and `rtti_vtables.jsonl`.
> Canonical field records are emitted in `work/lanes/lane_c/engine_fields.jsonl`.

## 1. `Engine` Singleton Architecture

- **Global pointer:** `g_Engine` (`EngineSingleton`) at `0x00FE7228` (RVA `0xBE7228`, `.data`).
- **Singleton backing struct:** `&DAT_00fe7234` through `0x00FE7A20` — exact size **`0x7EC` bytes = 507 four-byte service/manager pointer slots** (`slot_id = offset / 4`, `0x000..0x1FA`), zero-initialized in `Engine_GetSingleton` (`0x0040A690`, RVA `0x00A690`).
- **Access-site totals (`engine_offsets.jsonl`):**
  - Total `g_Engine` / `GetEngine` access sites scanned: **23,310** (`7,533` with immediate offset dereferences; `7,942` raw offset hits).
  - **448 unique 4-byte-aligned slots** observed in `0x000..0x7DC` (`7,532` deduplicated reads, `408` writes, `0` LEA addrs).
  - **388 slots** have constant-displacement writes (`MOV [reg + 0xNNN], val`), while **60 slots** are read-only in constant-displacement scans because they are published via indexed service registration helpers (`Engine + slot_id * 4`, e.g., service `0x55` at `Engine+0x154`).
  - **2 unaligned scanner artifacts excluded from `engine_fields.jsonl`:** `0x001` (`LEA EBP,[EAX + 0x1]` @ `0x005D5BFA`) and `0x002` (`LEA EDX,[EAX + 0x2]` @ `0x005D5C09`) inside `FUN_005d5bc0` (`0x005D5BC0`), where `EAX` is reused after `CALL 0x0040a690`.

## 2. Positive Control Verification: `Engine+0x778` (Slot `0x1DE`)

- **Offset:** `Engine+0x778` (slot `0x1DE`, global VA `0x00FE79AC`).
- **Sole constant-displacement writer (confirmed-static):** `SceneModelProviderRegistry_Initialize` (`0x0059FD00`, RVA `0x19FD00`) at instruction **`0x005A018E`** (`MOV dword ptr [EAX + 0x778],EDI`).
- **Read footprint (confirmed-static):** **42 distinct read sites** across 32 functions, including `ShiftSecondaryFrameOwner_Construct` (`0x008C8670` @ `0x008C8BC8`), `ShiftSecondaryFrameOwner_Destruct` (`0x008C8C10`), vehicle-swap/model paths (`0x008DA2F0` `HUD_Online_CarSwap_Play`, `0x008D88E0` callers `zapSwapComplete`/`swapFinished`), and vehicle physics/spawning functions (`0x006708C0`, `0x00670A20`, `0x007EBB20..0x007F4C70`).
- **Status policy:** The slot offset, write site (`0x005A018E` in `0x0059FD00`), and 42 read sites are statically confirmed. Because Reflections compiled core game classes with `/GR-` (no RTTI) and `0x0059FD00` has not yet been decompiled in this pass to prove the exact class name string, the semantic name `vehicle_spec_manager` is conservatively tagged `status: "hypothesis"` in `engine_fields.jsonl` per `SCHEMA.md`.

## 3. Coverage & Status Summary

| Classification Tier | Status | Count | Description |
|---|---|---:|---|
| `named-confirmed` | `confirmed-static` | 65 | Directly proven via Ghidra `[confirmed-static]` comments, direct Lua library bindings, C++ source paths, class asserts, or 1-hop writer RTTI |
| `structural-confirmed` | `confirmed-static` | 117 | Structurally named strictly by confirmed bootstrapper owner (`0x005E4C70` Lua binding slots, `0x0059FD00` scene providers, `0x008C8670`/`0x006981B0` Shift render slots, `0x004DE720` Quazal slots) |
| `named-hypothesis` | `hypothesis` | 51 | Semantic manager name inferred from strong reader strings / callgraph / upstream anchor (`Engine+0x778` etc.) |
| `raw-unnamed` | `confirmed-static` | 215 | Statically confirmed `Engine+0xNNN` pointer slot (`void *`) with no unverified semantic name claimed |
| **Total Aligned Slots** | **397 confirmed-static / 51 hypothesis** | **448** | Out of 507 possible DWORD slots in `0x000..0x7E8` |

### Subsystem Breakdown

| Subsystem | Slots |
|---|---:|
| Lua/Script | 87 |
| Unknown | 80 |
| Gameplay/World | 68 |
| Shift/Spool | 54 |
| OnlineServices | 42 |
| Audio | 21 |
| Core/App | 18 |
| Shift/Render | 15 |
| Network/Quazal | 7 |
| Vehicle/Shift | 4 |
| Felony/AI | 2 |
| Gameplay/Scoring | 2 |
| Profile/Stats | 2 |
| Shift/UI | 2 |
| Shift/Zap | 2 |
| UI/Localization | 2 |
| UI/Menu | 2 |
| UI/Minimap | 2 |
| UI/Profile | 2 |
| Audio/Commentary | 1 |
| Audio/Replay | 1 |
| Audio/UI | 1 |
| Characters | 1 |
| Core/IO | 1 |
| Core/Memory | 1 |
| Cutscene | 1 |
| Cutscene/Render | 1 |
| Gameplay/Abilities | 1 |
| Input | 1 |
| Mission | 1 |
| Network/SNO | 1 |
| Network/SNV | 1 |
| Network/Traffic | 1 |
| Network/Vehicle | 1 |
| Particles/FX | 1 |
| Player | 1 |
| Player/Profile | 1 |
| Profile/UI | 1 |
| Render | 1 |
| Replay | 1 |
| Shift/World | 1 |
| UI/Flow | 1 |
| UI/Mission | 1 |
| UI/Online | 1 |
| UI/Render | 1 |
| UI/Spool | 1 |
| UI/World | 1 |
| Vehicle | 1 |
| Vehicle/AI | 1 |
| Vehicle/Gameplay | 1 |
| Vehicle/Garage | 1 |
| Video/UI | 1 |
| World/Replay | 1 |

## 4. Major `Engine` Bootstrapper / Initializer Functions

| Writer Function | VA | Slots Written | Offset Span | Architectural Role |
|---|---|---:|---|---|
| `FUN_00536e80` | `0x00536E80` | 96 | `0x138..0x7DC` | Core gameplay/world/vehicle/network service slot written by 0x00536E80. |
| `FUN_005e4c70` | `0x005E4C70` | 86 | `0x3D4..0x564` | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitCallSite 0x005E7D80) and torn down in 0x005E69C0. |
| `SceneModelProviderRegistry_Initialize` | `0x0059FD00` | 33 | `0x160..0x784` | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize (0x0059FD00). |
| `FUN_004c4a70` | `0x004C4A70` | 30 | `0x364..0x634` | OnlineServices/Uplay/Gator service slot written by 0x004C4A70. |
| `FUN_0079ae10` | `0x0079AE10` | 29 | `0x024..0x770` | Core application/audio/replay/profile slot written by 0x0079AE10. |
| `FUN_0048a5a0` | `0x0048A5A0` | 19 | `0x078..0x3C0` | Media/FX/AI chunk service slot written by 0x0048A5A0 (references AUDIO/ACTIVELIFEAI/VISUALS/CHARACTERS fchunks). |
| `FUN_005453a0` | `0x005453A0` | 13 | `0x264..0x7CC` | Audio subsystem service slot written by 0x005453A0 (called by 0x0079AE10). |
| `FUN_004a9fb0` | `0x004A9FB0` | 9 | `0x57C..0x64C` | Online session/matchmaking service slot written by 0x004A9FB0. |
| `ShiftSecondaryFrameOwner_Construct` | `0x008C8670` | 8 | `0x798..0x7C0` | Secondary frame owner sub-service slot written by ShiftSecondaryFrameOwner_Construct (0x008C8670) and cleared by Destruct (0x008C8C10). |
| `ShiftSecondaryFrameOwner_Destruct` | `0x008C8C10` | 8 | `0x798..0x7C0` | ShiftSecondaryFrameOwner destructor (zeros the 8 slots written by 0x008C8670). |
| `FUN_0059d1c0` | `0x0059D1C0` | 7 | `0x15C..0x390` | Shift provider/UI service slot written by 0x0059D1C0. |
| `FUN_004de720` | `0x004DE720` | 6 | `0x580..0x5A4` | GameNetwork/Quazal service slot written by 0x004DE720 (1-hop RTTI Quazal::CallContext/RefCountedObject). |
| `ShiftRenderOwner_Construct` | `0x006981B0` | 6 | `0x018..0x344` | Render owner sub-service slot written by ShiftRenderOwner_Construct (0x006981B0). |
| `FUN_0059dba0` | `0x0059DBA0` | 4 | `0x214..0x3DC` | Outer caller of SceneModelProviderRegistry_Initialize (0x0059FD00). |
| `FUN_00796f40` | `0x00796F40` | 4 | `0x22C..0x754` | Audio/Cutscene/Script launch bootstrapper (`launchScripts`). |
| `FUN_00499f40` | `0x00499F40` | 3 | `0x23C..0x3B8` | Targeted service initializer/teardown. |
| `FUN_004c5cd0` | `0x004C5CD0` | 3 | `0x364..0x608` | Targeted service initializer/teardown. |
| `FUN_00538b00` | `0x00538B00` | 3 | `0x654..0x688` | Targeted service initializer/teardown. |

## 5. Complete `Engine` Offset Map (`0x000..0x7DC`, All 448 Aligned Slots)

| Offset | Slot | Global VA | R | W | Name | Subsystem | Status | Primary Writer(s) | Key Evidence (RTTI / Lua / Ghidra / Strings) |
|---|---:|---|---:|---:|---|---|---|---|---|
| `0x000` | `0x000` | `0x00FE7234` | 22 | 0 | `filesystem_io_service` | Core/IO | `confirmed-static` | *(indexed/none)* | Lua: `1h:io.lines`, `1h:io.open`, `1h:lines`; Str: `%s\%s`, `126059`, `AUDIO=` |
| `0x008` | `0x002` | `0x00FE723C` | 12 | 0 | `engine_slot_0x008` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x008 pointer slot (12 reads; no constant-displacement wri |
| `0x00C` | `0x003` | `0x00FE7240` | 158 | 1 | `graphics_manager` | Render | `confirmed-static` | `ShiftRenderService_Start` (0x00866670) | Lua: `renderer.loadModelContainer`, `~renderer.loadModelContainer`; Ghidra: 0X008666A3 GraphicsManager_StartCall; Str: `PC_GraphicsQuality`, `PC_Anti_Aliasing`, `PC_Full_Screen` |
| `0x014` | `0x005` | `0x00FE7248` | 132 | 1 | `shift_render_owner` | Shift/Render | `confirmed-static` | `ShiftRenderService_Start` (0x00866670) | Lua: `1h:renderer.loadModelContainer`, `1h:~renderer.loadModelContainer`; Ghidra: 0X00866670 ShiftRenderService_Start; Str: `g_dataTexture`, `g_diffuseTexture`, `g_lightDirection` |
| `0x018` | `0x006` | `0x00FE724C` | 22 | 1 | `shift_render_owner_slot_0x018` | Shift/Render | `confirmed-static` | `ShiftRenderOwner_Construct` (0x006981B0) | Render owner sub-service slot written by ShiftRenderOwner_Construct (0x006981B0). |
| `0x01C` | `0x007` | `0x00FE7250` | 183 | 1 | `memory_buffer_allocator` | Core/Memory | `confirmed-static` | `FUN_00864ce0` (0x00864CE0) | Str: `Memory: Trying to allocate a buffer whic`, `Memory: Trying to free a non-allocated b`, `%.f%ls` |
| `0x020` | `0x008` | `0x00FE7254` | 14 | 0 | `engine_slot_0x020` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x020 pointer slot (14 reads; no constant-displacement wri |
| `0x024` | `0x009` | `0x00FE7258` | 2 | 1 | `debug_font_manager` | UI/Render | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Lua: `font.DebugPrint`; Str: `XScale`, `YScale`, `colour` |
| `0x028` | `0x00A` | `0x00FE725C` | 2 | 1 | `engine_slot_0x028` | Unknown | `confirmed-static` | `FUN_00864ce0` (0x00864CE0) | Str: `%d %d %d %d`, `-offline`, `Common` |
| `0x02C` | `0x00B` | `0x00FE7260` | 11 | 1 | `engine_slot_0x02C` | Unknown | `confirmed-static` | `FUN_0085d390` (0x0085D390) | Str: `Bootup`, `FilePackagesPool`, `Media/WWiseDefault.pck` |
| `0x030` | `0x00C` | `0x00FE7264` | 37 | 0 | `pause_menu_flow_manager` | UI/Menu | `confirmed-static` | *(indexed/none)* | Lua: `PauseMenu.allow`, `allow`; Str: `BinkOpen_Handler`, `Bootup`, `FilePackagesPool` |
| `0x034` | `0x00D` | `0x00FE7268` | 2 | 0 | `engine_slot_0x034` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x034 pointer slot (2 reads; no constant-displacement writ |
| `0x038` | `0x00E` | `0x00FE726C` | 7 | 0 | `engine_slot_0x038` | Unknown | `confirmed-static` | *(indexed/none)* | Lua: `1h:~GameVehicleResource.__index`, `1h:~GameVehicleResource.__newindex`, `1h:~Shop.__index`; Str: `%s %s`, `Unknown Lua Error`, `Couldn't Open Spool File '%s'` |
| `0x040` | `0x010` | `0x00FE7274` | 2 | 1 | `engine_slot_0x040` | Unknown | `confirmed-static` | `FUN_00864ce0` (0x00864CE0) | Str: `126059`, `TEMP:dfroot`, `TEMP:dftemp` |
| `0x044` | `0x011` | `0x00FE7278` | 1 | 1 | `engine_slot_0x044` | Unknown | `confirmed-static` | `FUN_008616a0` (0x008616A0) | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x048` | `0x012` | `0x00FE727C` | 6 | 1 | `engine_slot_0x048` | Unknown | `confirmed-static` | `FUN_008616a0` (0x008616A0) | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x04C` | `0x013` | `0x00FE7280` | 9 | 0 | `engine_slot_0x04C` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x04C pointer slot (9 reads; no constant-displacement writ |
| `0x050` | `0x014` | `0x00FE7284` | 125 | 0 | `audio_speech_state_manager` | Audio | `hypothesis` | *(indexed/none)* | Lua: `Commentary.DisableSpeech`, `Music.SetState`, `SetState`; Str: `Loading`, `iLoading`, `BinkOpen_Handler` |
| `0x054` | `0x015` | `0x00FE7288` | 25 | 1 | `freedrive_music_track_manager` | Audio | `hypothesis` | `FUN_0079ae10` (0x0079AE10) | Str: `FreeDriveTrack` |
| `0x05C` | `0x017` | `0x00FE7290` | 3 | 0 | `engine_slot_0x05C` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `ACTIVELIFEAI`, `AUDIO`, `Bootup` |
| `0x060` | `0x018` | `0x00FE7294` | 2 | 1 | `engine_slot_0x060` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x060 pointer slot; Core application/audio/replay/profile  |
| `0x064` | `0x019` | `0x00FE7298` | 16 | 1 | `engine_slot_0x064` | Unknown | `confirmed-static` | `FUN_0084a3b0` (0x0084A3B0) | Str: `enterEngineCutscene` |
| `0x068` | `0x01A` | `0x00FE729C` | 49 | 0 | `input_controller_manager` | Input | `confirmed-static` | *(indexed/none)* | Lua: `checkControllerStatus`, `controller.checkControllerStatus`, `~controller.setstatus`; Str: `ButtonBCircle`, `Input\0x%04x\0x%04x\ControlSet3.txt`, `%c%c%c%c` |
| `0x06C` | `0x01B` | `0x00FE72A0` | 15 | 1 | `engine_slot_0x06C` | Unknown | `confirmed-static` | `FUN_00505420` (0x00505420) | Str: `??? Retry ???` |
| `0x070` | `0x01C` | `0x00FE72A4` | 7 | 1 | `engine_slot_0x070` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Str: `PC_centeringForce`, `PC_feedbackEnabled`, `PC_feedbackStrength` |
| `0x074` | `0x01D` | `0x00FE72A8` | 12 | 0 | `engine_slot_0x074` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `Keyboard_UpArrow`, `Button list`, `Keyboard_DownArrow` |
| `0x078` | `0x01E` | `0x00FE72AC` | 1 | 1 | `engine_slot_0x078` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x07C` | `0x01F` | `0x00FE72B0` | 161 | 0 | `world_render_frame_context` | Shift/Render | `hypothesis` | *(indexed/none)* | Lua: `1h:global.RemoveVehicleFromCarrier`; Str: `GameVehicle`, `Online_HUD`, `SplitscreenMenus` |
| `0x080` | `0x020` | `0x00FE72B4` | 1 | 0 | `engine_slot_0x080` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x080 pointer slot (1 reads; no constant-displacement writ |
| `0x094` | `0x025` | `0x00FE72C8` | 1 | 0 | `engine_slot_0x094` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x094 pointer slot (1 reads; no constant-displacement writ |
| `0x0A0` | `0x028` | `0x00FE72D4` | 1 | 0 | `engine_slot_0x0A0` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x0A0 pointer slot (1 reads; no constant-displacement writ |
| `0x0B0` | `0x02C` | `0x00FE72E4` | 1 | 0 | `engine_slot_0x0B0` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x0B0 pointer slot (1 reads; no constant-displacement writ |
| `0x0C0` | `0x030` | `0x00FE72F4` | 5 | 0 | `engine_slot_0x0C0` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `enterEngineCutscene` |
| `0x0C8` | `0x032` | `0x00FE72FC` | 1 | 0 | `engine_slot_0x0C8` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x0C8 pointer slot (1 reads; no constant-displacement writ |
| `0x0CC` | `0x033` | `0x00FE7300` | 3 | 0 | `engine_slot_0x0CC` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `enterEngineCutscene` |
| `0x0E8` | `0x03A` | `0x00FE731C` | 2 | 0 | `engine_slot_0x0E8` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x0E8 pointer slot (2 reads; no constant-displacement writ |
| `0x0EC` | `0x03B` | `0x00FE7320` | 9 | 0 | `engine_slot_0x0EC` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `Loading`, `iLoading`, `MinimapZoomIn` |
| `0x0F0` | `0x03C` | `0x00FE7324` | 3 | 0 | `engine_slot_0x0F0` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `%c%c%c%c`, `%c/%c%c`, `ButtonBCircle` |
| `0x0F4` | `0x03D` | `0x00FE7328` | 4 | 0 | `engine_slot_0x0F4` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `Loading`, `iLoading`, `InGarage` |
| `0x0F8` | `0x03E` | `0x00FE732C` | 5 | 0 | `engine_slot_0x0F8` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x0F8 pointer slot (5 reads; no constant-displacement writ |
| `0x11C` | `0x047` | `0x00FE7350` | 61 | 0 | `localization_vehicle_string_table` | UI/Localization | `hypothesis` | *(indexed/none)* | Str: `-------`, `%.2f%ls`, `itemStateChanged` |
| `0x120` | `0x048` | `0x00FE7354` | 7 | 1 | `script_loader_service` | Lua/Script | `confirmed-static` | `FUN_005e4bf0` (0x005E4BF0) | Lua: `1h:ScriptLoader.ri_dofile`, `1h:ScriptLoader.ri_loadfile`, `1h:~ScriptLoader.ri_dofile`; Str: `Error: Script file not found in script p`, `COM:luaScripts\loadFiles.lua`, `Cannot run file: luaScripts\loadFiles.lu` |
| `0x124` | `0x049` | `0x00FE7358` | 1 | 1 | `engine_slot_0x124` | Unknown | `confirmed-static` | `FUN_0085d2e0` (0x0085D2E0) | Statically verified Engine+0x124 pointer slot (1 write(s), 1 read(s)). |
| `0x128` | `0x04A` | `0x00FE735C` | 1 | 1 | `engine_slot_0x128` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x12C` | `0x04B` | `0x00FE7360` | 1 | 1 | `engine_slot_0x12C` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x138` | `0x04E` | `0x00FE736C` | 121 | 1 | `gameplay_vehicle_cutscene_controller` | Vehicle/Gameplay | `hypothesis` | `FUN_00536e80` (0x00536E80) | Str: `enterEngineCutscene`, `stopScriptController`, `vehicleDestroyed` |
| `0x144` | `0x051` | `0x00FE7378` | 57 | 1 | `engine_slot_0x144` | Unknown | `confirmed-static` | `FUN_0040db40` (0x0040DB40) | Statically verified Engine+0x144 pointer slot (1 write(s), 57 read(s)). |
| `0x148` | `0x052` | `0x00FE737C` | 24 | 1 | `network_orphan_vehicle_manager` | Network/Vehicle | `hypothesis` | `FUN_00536e80` (0x00536E80) | Lua: `Network.setMaxTimeToKeepWreckedOrphan`, `~Network.setMaxTimeToKeepWreckedOrphan`; Str: `vehicleOrphaned`, `GetTargetAttackType`, `IsZapAttackInTolerance` |
| `0x14C` | `0x053` | `0x00FE7380` | 5 | 1 | `engine_slot_0x14C` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `CleanOnlineMissionSync`, `ExitSession`, `UnregisterPlayer` |
| `0x150` | `0x054` | `0x00FE7384` | 11 | 1 | `engine_slot_0x150` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `%s %s `, `%s%02d`, `active_vehicle_name_text_` |
| `0x154` | `0x055` | `0x00FE7388` | 14 | 0 | `shift_asrd_atrd_owner` | Shift/Spool | `confirmed-static` | *(indexed/none)* | Ghidra: 0X00488EA0 AsrdProvider_AcquireWrapper |
| `0x15C` | `0x057` | `0x00FE7390` | 3 | 1 | `shift_provider_registry_root` | Shift/Spool | `confirmed-static` | `FUN_0059d1c0` (0x0059D1C0) | Ghidra: 0X0059D398 ShiftProviderRegistryRoot_EnginePublish |
| `0x160` | `0x058` | `0x00FE7394` | 1 | 1 | `gepm_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X0048BD10 GepmProvider_Create |
| `0x164` | `0x059` | `0x00FE7398` | 4 | 1 | `jnr_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X0048BA20 JnrProvider_Create |
| `0x168` | `0x05A` | `0x00FE739C` | 7 | 1 | `scene_model_provider_slot_0x168` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x16C` | `0x05B` | `0x00FE73A0` | 5 | 1 | `grtd_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X0048B8C0 ResourceRegistry_DispatchAdd |
| `0x170` | `0x05C` | `0x00FE73A4` | 7 | 1 | `anod_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X0048DC50 AnodProvider_Create |
| `0x174` | `0x05D` | `0x00FE73A8` | 8 | 1 | `prop_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X0048D910 PropProvider_Create |
| `0x178` | `0x05E` | `0x00FE73AC` | 0 | 1 | `asrd_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X00488E40 AsrdProvider_Create |
| `0x17C` | `0x05F` | `0x00FE73B0` | 0 | 1 | `atrd_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X00488E70 AtrdProvider_Create |
| `0x180` | `0x060` | `0x00FE73B4` | 0 | 1 | `scnd_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X0048E3B0 ScndProvider_Create |
| `0x184` | `0x061` | `0x00FE73B8` | 7 | 2 | `scnd_provider_owner` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00), `ShiftProviderRegistryOwner_Destruct` (0x005A0610) | Ghidra: 0X0048E3E0 ScndProvider_AcquireWrapper |
| `0x188` | `0x062` | `0x00FE73BC` | 0 | 1 | `prjt_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X0048FE20 PrjtProvider_Create |
| `0x18C` | `0x063` | `0x00FE73C0` | 0 | 1 | `pvsr_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X004902E0 PvsrProvider_Create |
| `0x190` | `0x064` | `0x00FE73C4` | 5 | 2 | `pvsr_provider_owner` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00), `ShiftProviderRegistryOwner_Destruct` (0x005A0610) | Ghidra: 0X00490310 PvsrProvider_AcquireWrapper |
| `0x194` | `0x065` | `0x00FE73C8` | 13 | 0 | `modl_provider` | Shift/Spool | `confirmed-static` | *(indexed/none)* | Ghidra: 0X00DDA2B0 ModlResourceWrapper_Vtable; Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x198` | `0x066` | `0x00FE73CC` | 32 | 1 | `uidl_provider` | Shift/Spool | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Ghidra: 0X00494510 UidlPool_Acquire; Str: `itemStateChanged`, `Header_Sprite_%02u`, `%d,%03d` |
| `0x19C` | `0x067` | `0x00FE73D0` | 0 | 1 | `advh_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X00493BE0 AdvhProvider_Create |
| `0x1A0` | `0x068` | `0x00FE73D4` | 0 | 1 | `engine_slot_0x1A0` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x1A0 pointer slot; Media/FX/AI chunk service slot written |
| `0x1A4` | `0x069` | `0x00FE73D8` | 2 | 1 | `scene_model_provider_slot_0x1A4` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x1A8` | `0x06A` | `0x00FE73DC` | 6 | 0 | `engine_slot_0x1A8` | Unknown | `confirmed-static` | *(indexed/none)* | Lua: `1h:Commentary.StartLIABDebug`, `1h:~Commentary.StartLIABDebug` |
| `0x1AC` | `0x06B` | `0x00FE73E0` | 2 | 0 | `engine_slot_0x1AC` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x1AC pointer slot (2 reads; no constant-displacement writ |
| `0x1B0` | `0x06C` | `0x00FE73E4` | 3 | 1 | `scene_model_provider_slot_0x1B0` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Lua: `1h:Sound.OverrideAmbience`, `1h:~Sound.OverrideAmbience` |
| `0x1B4` | `0x06D` | `0x00FE73E8` | 4 | 2 | `engine_slot_0x1B4` | Unknown | `confirmed-static` | `FUN_0053ec30` (0x0053EC30), `FUN_0053f130` (0x0053F130) | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x1B8` | `0x06E` | `0x00FE73EC` | 3 | 2 | `engine_slot_0x1B8` | Unknown | `confirmed-static` | `FUN_0053ec30` (0x0053EC30), `FUN_0053f130` (0x0053F130) | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x1BC` | `0x06F` | `0x00FE73F0` | 5 | 0 | `engine_slot_0x1BC` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `scratch1`, `scratch2`, `scratch3` |
| `0x1C4` | `0x071` | `0x00FE73F8` | 0 | 1 | `scene_model_provider_slot_0x1C4` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x1C8` | `0x072` | `0x00FE73FC` | 5 | 1 | `engine_slot_0x1C8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `context`, `instanceIndex`, `modelUID` |
| `0x1CC` | `0x073` | `0x00FE7400` | 0 | 1 | `scene_model_provider_slot_0x1CC` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x1D0` | `0x074` | `0x00FE7404` | 6 | 1 | `scene_model_provider_slot_0x1D0` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x1D4` | `0x075` | `0x00FE7408` | 5 | 1 | `scene_model_provider_slot_0x1D4` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x1D8` | `0x076` | `0x00FE740C` | 1 | 1 | `scene_model_provider_slot_0x1D8` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x1DC` | `0x077` | `0x00FE7410` | 2 | 1 | `media_fchunk_spooler` | Shift/Spool | `hypothesis` | `FUN_0048a5a0` (0x0048A5A0) | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x1E0` | `0x078` | `0x00FE7414` | 0 | 1 | `scene_model_provider_slot_0x1E0` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x1E4` | `0x079` | `0x00FE7418` | 2 | 1 | `bill_provider` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Ghidra: 0X0048C130 BillProvider_Create |
| `0x1E8` | `0x07A` | `0x00FE741C` | 17 | 1 | `speech_dialogue_manager` | Audio | `hypothesis` | `FUN_0079ae10` (0x0079AE10) | Str: `Speech Default %d` |
| `0x1EC` | `0x07B` | `0x00FE7420` | 1 | 1 | `engine_slot_0x1EC` | Unknown | `confirmed-static` | `FUN_0059fbf0` (0x0059FBF0) | Statically verified Engine+0x1EC pointer slot (1 write(s), 1 read(s)). |
| `0x1F0` | `0x07C` | `0x00FE7424` | 1 | 1 | `engine_slot_0x1F0` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x1F4` | `0x07D` | `0x00FE7428` | 29 | 1 | `frontend_sprite_fchunk_manager` | UI/Spool | `hypothesis` | `ShiftRenderOwner_Construct` (0x006981B0) | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x1F8` | `0x07E` | `0x00FE742C` | 7 | 1 | `engine_slot_0x1F8` | Unknown | `confirmed-static` | `FUN_00698c40` (0x00698C40) | Statically verified Engine+0x1F8 pointer slot (1 write(s), 7 read(s)). |
| `0x1FC` | `0x07F` | `0x00FE7430` | 6 | 1 | `scene_model_provider_slot_0x1FC` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Str: `Loading`, `MinimapZoomIn`, `activity` |
| `0x200` | `0x080` | `0x00FE7434` | 40 | 1 | `city_zone_shift_grid_manager` | Shift/World | `hypothesis` | `FUN_0059d1c0` (0x0059D1C0) | Str: `L_iCurrent_City_Zone`, `iRoad_Sign` |
| `0x204` | `0x081` | `0x00FE7438` | 73 | 0 | `shift_terrain_loading_manager` | Shift/Spool | `hypothesis` | *(indexed/none)* | Lua: `1h:Cutscene.HintNext`, `1h:HintNext`; Str: `Loading`, `iLoading` |
| `0x208` | `0x082` | `0x00FE743C` | 4 | 1 | `engine_slot_0x208` | Unknown | `confirmed-static` | `ShiftTerrainManager_Initialize` (0x005A3490) | Statically verified Engine+0x208 pointer slot (1 write(s), 4 read(s)). |
| `0x20C` | `0x083` | `0x00FE7440` | 2 | 1 | `engine_slot_0x20C` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x20C pointer slot; Core application/audio/replay/profile  |
| `0x210` | `0x084` | `0x00FE7444` | 42 | 0 | `zap_helicam_controller` | Shift/Zap | `hypothesis` | *(indexed/none)* | Str: `FastZap`, `ZapBackToHeliCam` |
| `0x214` | `0x085` | `0x00FE7448` | 44 | 1 | `engine_slot_0x214` | Unknown | `confirmed-static` | `FUN_0059dba0` (0x0059DBA0) | Str: `OnlineMissionVehicleIsEqualTo` |
| `0x218` | `0x086` | `0x00FE744C` | 29 | 2 | `car_swap_hud_display_manager` | Shift/UI | `hypothesis` | `FUN_0059d3e0` (0x0059D3E0), `FUN_0059dba0` (0x0059DBA0) | Str: `OnlineMissionVehicleIsEqualTo`, `setActiveCarSwapDisplayOne`, `setActiveCarSwapDisplayTwo` |
| `0x21C` | `0x087` | `0x00FE7450` | 5 | 1 | `engine_slot_0x21C` | Unknown | `confirmed-static` | `FUN_0059dba0` (0x0059DBA0) | Statically verified Engine+0x21C pointer slot (1 write(s), 5 read(s)). |
| `0x220` | `0x088` | `0x00FE7454` | 51 | 1 | `player_progression_abilities_hud` | Profile/UI | `hypothesis` | `FUN_0059d1c0` (0x0059D1C0) | Str: `Abilities_Tier1`, `PC_Experience_Holder`, `PC_Level_Holder` |
| `0x224` | `0x089` | `0x00FE7458` | 2 | 1 | `scene_model_provider_slot_0x224` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x228` | `0x08A` | `0x00FE745C` | 3 | 1 | `scene_model_provider_slot_0x228` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Str: `Loading`, `iLoading` |
| `0x22C` | `0x08B` | `0x00FE7460` | 143 | 1 | `audio_replay_mixer_manager` | Audio/Replay | `hypothesis` | `FUN_00796f40` (0x00796F40) | Lua: `1h:Sound.DoZapAmbience`, `1h:Sound.ResetReplace`, `1h:~Sound.DoZapAmbience`; Str: `HDD:%s\replays\dng.replay`, `        %s`, `Menu has %i total nodes` |
| `0x230` | `0x08C` | `0x00FE7464` | 18 | 1 | `replay_system` | Replay | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Str: `HDD:%s\replays\dng.replay`, `HDD:%s\replays\loaded.replay`, `HDD:%s\replays\saved.replay` |
| `0x234` | `0x08D` | `0x00FE7468` | 11 | 1 | `engine_slot_0x234` | Unknown | `confirmed-static` | `FUN_00795ee0` (0x00795EE0) | Str: `enterEngineCutscene` |
| `0x238` | `0x08E` | `0x00FE746C` | 2 | 1 | `engine_slot_0x238` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x238 pointer slot; Core application/audio/replay/profile  |
| `0x23C` | `0x08F` | `0x00FE7470` | 1 | 1 | `engine_slot_0x23C` | Unknown | `confirmed-static` | `FUN_00499f40` (0x00499F40) | Statically verified Engine+0x23C pointer slot (1 write(s), 1 read(s)). |
| `0x240` | `0x090` | `0x00FE7474` | 17 | 1 | `engine_slot_0x240` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x240 pointer slot; Core gameplay/world/vehicle/network se |
| `0x244` | `0x091` | `0x00FE7478` | 38 | 1 | `world_prop_replay_manager` | World/Replay | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `ReplayPropEventClient: Unknown event typ`, `attachVehicle`, `impulse` |
| `0x248` | `0x092` | `0x00FE747C` | 23 | 1 | `engine_slot_0x248` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `gameVehicle`, `position`, `radius` |
| `0x24C` | `0x093` | `0x00FE7480` | 2 | 1 | `engine_slot_0x24C` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x24C pointer slot; Core gameplay/world/vehicle/network se |
| `0x250` | `0x094` | `0x00FE7484` | 21 | 1 | `engine_slot_0x250` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x250 pointer slot; Core gameplay/world/vehicle/network se |
| `0x254` | `0x095` | `0x00FE7488` | 1 | 1 | `engine_slot_0x254` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x254 pointer slot; Core gameplay/world/vehicle/network se |
| `0x258` | `0x096` | `0x00FE748C` | 1 | 1 | `scene_model_provider_slot_0x258` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x25C` | `0x097` | `0x00FE7490` | 44 | 1 | `sound_mission_music_manager` | Audio | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Lua: `Commentary.LoadMission`, `Music.StartFreeDriveMusic`, `Sound.LoadMission`; Str: `Challengers`, `Collision`, `FreeDriveTrack` |
| `0x260` | `0x098` | `0x00FE7494` | 10 | 1 | `sound_loading_screen_service` | Audio | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `Sound.setLoadingScreen`, `~Sound.setLoadingScreen`, `1h:Music.StartFreeDriveMusic`; Str: `Loading`, `iLoading`, `stopScriptController` |
| `0x264` | `0x099` | `0x00FE7498` | 22 | 1 | `sound_control_service` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Lua: `Sound.TurnOff`, `~Sound.TurnOff`, `1h:Sound.DoZapAmbience` |
| `0x268` | `0x09A` | `0x00FE749C` | 15 | 1 | `engine_slot_0x268` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Lua: `1h:Sound.SetAttenuationFactor`, `1h:~Sound.SetAttenuationFactor`; Str: `Collision` |
| `0x26C` | `0x09B` | `0x00FE74A0` | 4 | 1 | `sound_ambience_override_service` | Audio | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `Sound.OverrideAmbience`, `~Sound.OverrideAmbience`; Str: `stopScriptController` |
| `0x270` | `0x09C` | `0x00FE74A4` | 9 | 1 | `sound_environment_override_service` | Audio | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `Sound.OverrideEnvironment`, `~Sound.OverrideEnvironment`; Str: `stopScriptController` |
| `0x274` | `0x09D` | `0x00FE74A8` | 2 | 1 | `sound_replace_service` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Lua: `Sound.ResetReplace`, `~Sound.ResetReplace`; Str: `AmbulanceSiren`, `Whooshes` |
| `0x278` | `0x09E` | `0x00FE74AC` | 4 | 1 | `engine_slot_0x278` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Statically verified Engine+0x278 pointer slot; Audio subsystem service slot written b |
| `0x27C` | `0x09F` | `0x00FE74B0` | 5 | 1 | `engine_slot_0x27C` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Statically verified Engine+0x27C pointer slot; Audio subsystem service slot written b |
| `0x280` | `0x0A0` | `0x00FE74B4` | 5 | 1 | `engine_slot_0x280` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Statically verified Engine+0x280 pointer slot; Audio subsystem service slot written b |
| `0x284` | `0x0A1` | `0x00FE74B8` | 29 | 1 | `sound_transition_ambience_service` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Lua: `Sound.DoChapterTransition`, `Sound.DoTutorialPrompt`, `Sound.DoZapAmbience`; Str: `localID`, `score_feedback_stunt`, `ForceInsideProgressionBoundaries` |
| `0x288` | `0x0A2` | `0x00FE74BC` | 9 | 1 | `engine_slot_0x288` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Lua: `1h:Sound.DoZapAmbience`, `1h:~Sound.DoZapAmbience` |
| `0x28C` | `0x0A3` | `0x00FE74C0` | 0 | 1 | `engine_slot_0x28C` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Statically verified Engine+0x28C pointer slot; Audio subsystem service slot written b |
| `0x290` | `0x0A4` | `0x00FE74C4` | 1 | 1 | `engine_slot_0x290` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Statically verified Engine+0x290 pointer slot; Audio subsystem service slot written b |
| `0x294` | `0x0A5` | `0x00FE74C8` | 14 | 1 | `sound_engine_rev_service` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Lua: `Sound.RevLimitingSteps`, `~Sound.RevLimitingSteps` |
| `0x298` | `0x0A6` | `0x00FE74CC` | 2 | 1 | `sound_preview_service` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Lua: `Sound.LoadPreview`, `Sound.RemovePreview`, `~Sound.LoadPreview` |
| `0x29C` | `0x0A7` | `0x00FE74D0` | 16 | 1 | `sound_audio_state_service` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Lua: `Sound.ExitAudioState`, `~Sound.ExitAudioState`, `1h:Sound.DoChapterTransition`; Str: `ActivityPreview`, `AuxAmbience`, `ChapterIntro` |
| `0x2A0` | `0x0A8` | `0x00FE74D4` | 1 | 0 | `engine_slot_0x2A0` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x2A0 pointer slot (1 reads; no constant-displacement writ |
| `0x2A4` | `0x0A9` | `0x00FE74D8` | 22 | 1 | `engine_slot_0x2A4` | Unknown | `confirmed-static` | `FUN_0055a710` (0x0055A710) | Statically verified Engine+0x2A4 pointer slot (1 write(s), 22 read(s)). |
| `0x2A8` | `0x0AA` | `0x00FE74DC` | 82 | 1 | `character_manager` | Characters | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `characterManager.InCarArmsDisplayTanner`, `characterManager.OutdoorCharacter_ActivateCharacters`, `characterManager.OutdoorCharacter_DeactivateCharacters`; Str: `BINMANFIVE`, `CHARACTER1`, `CHARACTER2` |
| `0x2AC` | `0x0AB` | `0x00FE74E0` | 11 | 0 | `engine_slot_0x2AC` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x2AC pointer slot (11 reads; no constant-displacement wri |
| `0x2B0` | `0x0AC` | `0x00FE74E4` | 16 | 0 | `asset_fchunk_registry` | Shift/Spool | `hypothesis` | *(indexed/none)* | Str: `ACTIVELIFEAI`, `AUDIO`, `CHARACTERS` |
| `0x2B4` | `0x0AD` | `0x00FE74E8` | 10 | 1 | `engine_slot_0x2B4` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x2B4 pointer slot; Core gameplay/world/vehicle/network se |
| `0x2B8` | `0x0AE` | `0x00FE74EC` | 2 | 1 | `engine_slot_0x2B8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `stopScriptController` |
| `0x2BC` | `0x0AF` | `0x00FE74F0` | 9 | 1 | `engine_slot_0x2BC` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x2BC pointer slot; Core gameplay/world/vehicle/network se |
| `0x2C0` | `0x0B0` | `0x00FE74F4` | 10 | 1 | `engine_slot_0x2C0` | Unknown | `confirmed-static` | `FUN_005aa3c0` (0x005AA3C0) | Statically verified Engine+0x2C0 pointer slot (1 write(s), 10 read(s)). |
| `0x2C4` | `0x0B1` | `0x00FE74F8` | 54 | 0 | `minimap_legend_ui_manager` | UI/Minimap | `hypothesis` | *(indexed/none)* | Str: `Button list`, `Menu_move`, `Spr.Img.loading_icon (2)` |
| `0x2C8` | `0x0B2` | `0x00FE74FC` | 8 | 1 | `engine_slot_0x2C8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x2C8 pointer slot; Core gameplay/world/vehicle/network se |
| `0x2CC` | `0x0B3` | `0x00FE7500` | 0 | 1 | `engine_slot_0x2CC` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x2CC pointer slot; Core gameplay/world/vehicle/network se |
| `0x2D8` | `0x0B6` | `0x00FE750C` | 12 | 1 | `scoring_system_overtaking` | Gameplay/Scoring | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `~scoringSystem.EnableOvertaking`, `~scoringSystem.trafficOvertakingFlashGraphicsOn`, `~scoringSystem.trafficOvertakingMaxDistanceToTrigger`; Str: `enterEngineCutscene` |
| `0x2DC` | `0x0B7` | `0x00FE7510` | 28 | 1 | `scoring_system_stunts` | Gameplay/Scoring | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `global.SetDareJumpBarProgression`, `global.SetGameVehicle`, `~scoringSystem.UpdateDriftStuntText`; Str: `GameVehicle`, `enterEngineCutscene`, `scoringJumpedCar` |
| `0x2E0` | `0x0B8` | `0x00FE7514` | 0 | 1 | `engine_slot_0x2E0` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x2E0 pointer slot; Core gameplay/world/vehicle/network se |
| `0x2E8` | `0x0BA` | `0x00FE751C` | 0 | 1 | `engine_slot_0x2E8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x2E8 pointer slot; Core gameplay/world/vehicle/network se |
| `0x2EC` | `0x0BB` | `0x00FE7520` | 4 | 1 | `engine_slot_0x2EC` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `Middle` |
| `0x2F0` | `0x0BC` | `0x00FE7524` | 9 | 1 | `engine_slot_0x2F0` | Unknown | `confirmed-static` | `FUN_00499f40` (0x00499F40) | Str: `Distances:	%.2f,	%.2f,	%.2f Values   :	%` |
| `0x2F4` | `0x0BD` | `0x00FE7528` | 3 | 1 | `engine_slot_0x2F4` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x2F4 pointer slot; Core gameplay/world/vehicle/network se |
| `0x2F8` | `0x0BE` | `0x00FE752C` | 7 | 1 | `engine_slot_0x2F8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x2F8 pointer slot; Core gameplay/world/vehicle/network se |
| `0x2FC` | `0x0BF` | `0x00FE7530` | 47 | 1 | `particle_system_manager` | Particles/FX | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Lua: `ParticleSystem.setLightTrails`, `ParticleSystem.setSparks`, `ParticleSystem.setWheelFx`; Str: `emissionRateScaleConstant`, `emissionRateScaleLinear`, `emissionVelocityScaleConstant` |
| `0x300` | `0x0C0` | `0x00FE7534` | 1 | 1 | `engine_slot_0x300` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x300 pointer slot; Media/FX/AI chunk service slot written |
| `0x304` | `0x0C1` | `0x00FE7538` | 3 | 1 | `engine_slot_0x304` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x304 pointer slot; Media/FX/AI chunk service slot written |
| `0x308` | `0x0C2` | `0x00FE753C` | 9 | 1 | `engine_slot_0x308` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x308 pointer slot; Core gameplay/world/vehicle/network se |
| `0x30C` | `0x0C3` | `0x00FE7540` | 2 | 1 | `engine_slot_0x30C` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x30C pointer slot; Media/FX/AI chunk service slot written |
| `0x310` | `0x0C4` | `0x00FE7544` | 3 | 1 | `engine_slot_0x310` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x310 pointer slot; Media/FX/AI chunk service slot written |
| `0x314` | `0x0C5` | `0x00FE7548` | 5 | 1 | `engine_slot_0x314` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x314 pointer slot; Media/FX/AI chunk service slot written |
| `0x31C` | `0x0C7` | `0x00FE7550` | 0 | 1 | `engine_slot_0x31C` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x31C pointer slot; Media/FX/AI chunk service slot written |
| `0x320` | `0x0C8` | `0x00FE7554` | 5 | 1 | `engine_slot_0x320` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x320 pointer slot; Media/FX/AI chunk service slot written |
| `0x324` | `0x0C9` | `0x00FE7558` | 2 | 1 | `engine_slot_0x324` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x324 pointer slot; Media/FX/AI chunk service slot written |
| `0x328` | `0x0CA` | `0x00FE755C` | 3 | 1 | `engine_slot_0x328` | Unknown | `confirmed-static` | `FUN_00510010` (0x00510010) | Statically verified Engine+0x328 pointer slot (1 write(s), 3 read(s)). |
| `0x330` | `0x0CC` | `0x00FE7564` | 5 | 1 | `shift_render_owner_slot_0x330` | Shift/Render | `confirmed-static` | `ShiftRenderOwner_Construct` (0x006981B0) | Str: `Loading`, `iLoading` |
| `0x334` | `0x0CD` | `0x00FE7568` | 68 | 2 | `shift_sector_state_storage_owner` | Shift/Render | `confirmed-static` | `FUN_00698c40` (0x00698C40), `ShiftSectorStateStorageOwner_Destruct` (0x006991D0) | Str: `iSplashScreen`, `AddCutsceneMood`, `CS_%d` |
| `0x338` | `0x0CE` | `0x00FE756C` | 3 | 1 | `shift_render_owner_slot_0x338` | Shift/Render | `confirmed-static` | `ShiftRenderOwner_Construct` (0x006981B0) | Render owner sub-service slot written by ShiftRenderOwner_Construct (0x006981B0). |
| `0x33C` | `0x0CF` | `0x00FE7570` | 2 | 1 | `shift_render_owner_slot_0x33C` | Shift/Render | `confirmed-static` | `ShiftRenderOwner_Construct` (0x006981B0) | Render owner sub-service slot written by ShiftRenderOwner_Construct (0x006981B0). |
| `0x344` | `0x0D1` | `0x00FE7578` | 4 | 1 | `shift_render_owner_slot_0x344` | Shift/Render | `confirmed-static` | `ShiftRenderOwner_Construct` (0x006981B0) | Render owner sub-service slot written by ShiftRenderOwner_Construct (0x006981B0). |
| `0x348` | `0x0D2` | `0x00FE757C` | 159 | 0 | `mission_activity_manager` | Mission | `hypothesis` | *(indexed/none)* | Str: `MinimapZoomIn`, `activity`, `challenge` |
| `0x34C` | `0x0D3` | `0x00FE7580` | 40 | 1 | `engine_slot_0x34C` | Unknown | `confirmed-static` | `FUN_005aa3c0` (0x005AA3C0) | Statically verified Engine+0x34C pointer slot (1 write(s), 40 read(s)). |
| `0x350` | `0x0D4` | `0x00FE7584` | 20 | 1 | `engine_slot_0x350` | Unknown | `confirmed-static` | `FUN_005aa3c0` (0x005AA3C0) | Str: `SplineBuffer`, `cameraMatrix`, `duration` |
| `0x354` | `0x0D5` | `0x00FE7588` | 21 | 1 | `engine_slot_0x354` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Str: `enterEngineCutscene`, `everything but vocals`, `music` |
| `0x358` | `0x0D6` | `0x00FE758C` | 2 | 1 | `engine_slot_0x358` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x358 pointer slot; Media/FX/AI chunk service slot written |
| `0x35C` | `0x0D7` | `0x00FE7590` | 2 | 1 | `engine_slot_0x35C` | Shift/Spool | `confirmed-static` | `FUN_0048a5a0` (0x0048A5A0) | Statically verified Engine+0x35C pointer slot; Media/FX/AI chunk service slot written |
| `0x360` | `0x0D8` | `0x00FE7594` | 6 | 1 | `engine_slot_0x360` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x360 pointer slot; Core application/audio/replay/profile  |
| `0x364` | `0x0D9` | `0x00FE7598` | 4 | 2 | `engine_slot_0x364` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70), `FUN_004c5cd0` (0x004C5CD0) | Str: `SocialMedia_Profanity`, `SocialMedia_Verifying_Subtitle`, `SocialMedia_logInSuccessful` |
| `0x368` | `0x0DA` | `0x00FE759C` | 14 | 0 | `engine_slot_0x368` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `Loading`, `ShowLANBrowser`, `iLoading` |
| `0x36C` | `0x0DB` | `0x00FE75A0` | 214 | 0 | `localization_text_manager` | UI/Localization | `hypothesis` | *(indexed/none)* | Lua: `1h:Commentary.StartLIABDebug`, `1h:~Commentary.StartLIABDebug`; Str: `Header_Sprite_%02u`, `%s %s`, `InGarage` |
| `0x370` | `0x0DC` | `0x00FE75A4` | 55 | 0 | `engine_slot_0x370` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `WWWWWWWWWWWWW`, `enableExtras`, `iSplashScreen` |
| `0x374` | `0x0DD` | `0x00FE75A8` | 22 | 0 | `engine_slot_0x374` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `UnlockRewards`, `PauseMenu_Options`, `QUIT_MATCH` |
| `0x378` | `0x0DE` | `0x00FE75AC` | 0 | 1 | `engine_slot_0x378` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x378 pointer slot; Core application/audio/replay/profile  |
| `0x37C` | `0x0DF` | `0x00FE75B0` | 2 | 1 | `engine_slot_0x37C` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x37C pointer slot; Core application/audio/replay/profile  |
| `0x380` | `0x0E0` | `0x00FE75B4` | 48 | 1 | `pause_dialog_prompt_manager` | UI/Menu | `hypothesis` | `FUN_0079ae10` (0x0079AE10) | Str: `Pause_menu`, `message_text`, `Competitive_Lobby` |
| `0x384` | `0x0E1` | `0x00FE75B8` | 6 | 1 | `vehicle_pack_unlock_ui_manager` | UI/Profile | `hypothesis` | `FUN_0059d1c0` (0x0059D1C0) | Str: `Button list`, `Menu_Back`, `Online` |
| `0x388` | `0x0E2` | `0x00FE75BC` | 6 | 1 | `vehicle_pack_status_ui_manager` | UI/Profile | `hypothesis` | `FUN_0059d1c0` (0x0059D1C0) | Str: `Spr.Img.loading_icon (2)`, `Button list`, `Menu_move` |
| `0x38C` | `0x0E3` | `0x00FE75C0` | 35 | 1 | `mission_header_icon_manager` | UI/Mission | `hypothesis` | `FUN_0059d1c0` (0x0059D1C0) | Str: `Spr.mission_header_icon`, `SplitscreenMenus`, `Online` |
| `0x390` | `0x0E4` | `0x00FE75C4` | 19 | 1 | `engine_slot_0x390` | Shift/UI | `confirmed-static` | `FUN_0059d1c0` (0x0059D1C0) | Str: `Online`, `iconsNumRows`, `CoreStatsReceived` |
| `0x394` | `0x0E5` | `0x00FE75C8` | 0 | 1 | `engine_slot_0x394` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x394 pointer slot; Core application/audio/replay/profile  |
| `0x398` | `0x0E6` | `0x00FE75CC` | 0 | 1 | `engine_slot_0x398` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x398 pointer slot; Core application/audio/replay/profile  |
| `0x39C` | `0x0E7` | `0x00FE75D0` | 9 | 1 | `engine_slot_0x39C` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Str: `Profile`, `Text.manage_profile`, `Text.options` |
| `0x3A0` | `0x0E8` | `0x00FE75D4` | 1 | 1 | `engine_slot_0x3A0` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Str: `%s(%d)`, `Competitive_Lobby`, `Msh.new_star.gck ` |
| `0x3A4` | `0x0E9` | `0x00FE75D8` | 0 | 1 | `engine_slot_0x3A4` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x3A4 pointer slot; Core application/audio/replay/profile  |
| `0x3A8` | `0x0EA` | `0x00FE75DC` | 5 | 1 | `engine_slot_0x3A8` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Str: `Hor_1`, `Hor_3`, `Hor_4` |
| `0x3AC` | `0x0EB` | `0x00FE75E0` | 93 | 1 | `online_party_mission_state` | OnlineServices | `hypothesis` | `FUN_0079ae10` (0x0079AE10) | Lua: `Network.setPartyPrivacyType`, `~Network.setPartyPrivacyType`; Str: `Online`, `%s%02d`, `MissionObjective` |
| `0x3B0` | `0x0EC` | `0x00FE75E4` | 82 | 0 | `unique_session_id_manager` | OnlineServices | `confirmed-static` | *(indexed/none)* | Str: `SplitscreenMenus`, `LaunchSplitScreenGame`, `enableSplitScreen` |
| `0x3B4` | `0x0ED` | `0x00FE75E8` | 14 | 1 | `engine_slot_0x3B4` | Unknown | `confirmed-static` | `FUN_00796f40` (0x00796F40) | Str: `garageCanAwardWillpower` |
| `0x3B8` | `0x0EE` | `0x00FE75EC` | 44 | 1 | `engine_slot_0x3B8` | Unknown | `confirmed-static` | `FUN_00499f40` (0x00499F40) | Str: `MinimapZoomIn`, `activity`, `challenge` |
| `0x3BC` | `0x0EF` | `0x00FE75F0` | 2 | 1 | `scene_model_provider_slot_0x3BC` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x3C0` | `0x0F0` | `0x00FE75F4` | 63 | 1 | `gadget_marker_manager` | Gameplay/World | `hypothesis` | `FUN_0048a5a0` (0x0048A5A0) | Str: `Marker_mt`, `animationType`, `colour` |
| `0x3C4` | `0x0F1` | `0x00FE75F8` | 0 | 1 | `scene_model_provider_slot_0x3C4` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x3C8` | `0x0F2` | `0x00FE75FC` | 19 | 0 | `engine_slot_0x3C8` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `chapter`, `AddCutsceneMood`, `CS_%d` |
| `0x3CC` | `0x0F3` | `0x00FE7600` | 5 | 1 | `engine_slot_0x3CC` | Unknown | `confirmed-static` | `FUN_0062cbc0` (0x0062CBC0) | Str: `CollidedGameVehicle`, `CollidedNormalDotVehicleY`, `CollidedNormalY` |
| `0x3D0` | `0x0F4` | `0x00FE7604` | 1 | 1 | `engine_slot_0x3D0` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `global.RemoveVehicleFromCarrier` |
| `0x3D4` | `0x0F5` | `0x00FE7608` | 200 | 1 | `lua_script_binding_manager` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Written by 0x005E4C70 (called by ScriptLoaderInitCallSite 0x005E7D80 / COM:luaScripts |
| `0x3D8` | `0x0F6` | `0x00FE760C` | 2 | 1 | `engine_slot_0x3D8` | Unknown | `confirmed-static` | `FUN_0063eac0` (0x0063EAC0) | Statically verified Engine+0x3D8 pointer slot (1 write(s), 2 read(s)). |
| `0x3DC` | `0x0F7` | `0x00FE7610` | 2 | 1 | `engine_slot_0x3DC` | Unknown | `confirmed-static` | `FUN_0059dba0` (0x0059DBA0) | Statically verified Engine+0x3DC pointer slot (1 write(s), 2 read(s)). |
| `0x3E0` | `0x0F8` | `0x00FE7614` | 1 | 1 | `engine_slot_0x3E0` | Unknown | `confirmed-static` | `FUN_00796f40` (0x00796F40) | Statically verified Engine+0x3E0 pointer slot (1 write(s), 1 read(s)). |
| `0x3E4` | `0x0F9` | `0x00FE7618` | 2 | 1 | `lua_binding_module_slot_0x3E4` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x3E8` | `0x0FA` | `0x00FE761C` | 2 | 1 | `lua_binding_module_slot_0x3E8` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x3EC` | `0x0FB` | `0x00FE7620` | 2 | 1 | `lua_binding_module_slot_0x3EC` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x3F0` | `0x0FC` | `0x00FE7624` | 2 | 1 | `lua_binding_module_slot_0x3F0` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x3F4` | `0x0FD` | `0x00FE7628` | 2 | 1 | `lua_binding_module_slot_0x3F4` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x3FC` | `0x0FF` | `0x00FE7630` | 2 | 1 | `lua_binding_module_slot_0x3FC` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x400` | `0x100` | `0x00FE7634` | 2 | 1 | `engine_slot_0x400` | Unknown | `confirmed-static` | `FUN_005a6d20` (0x005A6D20) | Statically verified Engine+0x400 pointer slot (1 write(s), 2 read(s)). |
| `0x404` | `0x101` | `0x00FE7638` | 2 | 1 | `lua_binding_module_slot_0x404` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x408` | `0x102` | `0x00FE763C` | 2 | 1 | `lua_binding_module_slot_0x408` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x40C` | `0x103` | `0x00FE7640` | 2 | 1 | `lua_binding_module_slot_0x40C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x414` | `0x105` | `0x00FE7648` | 2 | 1 | `lua_binding_module_slot_0x414` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x418` | `0x106` | `0x00FE764C` | 2 | 1 | `lua_binding_module_slot_0x418` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x41C` | `0x107` | `0x00FE7650` | 2 | 1 | `lua_binding_module_slot_0x41C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x420` | `0x108` | `0x00FE7654` | 2 | 1 | `lua_binding_module_slot_0x420` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x424` | `0x109` | `0x00FE7658` | 2 | 1 | `lua_binding_module_slot_0x424` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x428` | `0x10A` | `0x00FE765C` | 2 | 1 | `lua_binding_module_slot_0x428` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x434` | `0x10D` | `0x00FE7668` | 2 | 1 | `lua_binding_module_slot_0x434` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x438` | `0x10E` | `0x00FE766C` | 2 | 1 | `lua_binding_module_slot_0x438` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x43C` | `0x10F` | `0x00FE7670` | 2 | 1 | `lua_binding_module_slot_0x43C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x440` | `0x110` | `0x00FE7674` | 2 | 1 | `lua_binding_module_slot_0x440` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x444` | `0x111` | `0x00FE7678` | 2 | 1 | `lua_binding_module_slot_0x444` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x448` | `0x112` | `0x00FE767C` | 2 | 1 | `lua_binding_module_slot_0x448` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x44C` | `0x113` | `0x00FE7680` | 2 | 1 | `lua_binding_module_slot_0x44C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x450` | `0x114` | `0x00FE7684` | 2 | 1 | `lua_binding_module_slot_0x450` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x458` | `0x116` | `0x00FE768C` | 2 | 1 | `lua_binding_module_slot_0x458` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x45C` | `0x117` | `0x00FE7690` | 2 | 1 | `lua_binding_module_slot_0x45C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x460` | `0x118` | `0x00FE7694` | 2 | 1 | `lua_binding_module_slot_0x460` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x464` | `0x119` | `0x00FE7698` | 2 | 1 | `lua_binding_module_slot_0x464` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x468` | `0x11A` | `0x00FE769C` | 2 | 1 | `lua_binding_module_slot_0x468` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x46C` | `0x11B` | `0x00FE76A0` | 2 | 1 | `lua_binding_module_slot_0x46C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x470` | `0x11C` | `0x00FE76A4` | 2 | 1 | `lua_binding_module_slot_0x470` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x474` | `0x11D` | `0x00FE76A8` | 2 | 1 | `lua_binding_module_slot_0x474` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x478` | `0x11E` | `0x00FE76AC` | 2 | 1 | `lua_binding_module_slot_0x478` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x47C` | `0x11F` | `0x00FE76B0` | 2 | 1 | `lua_binding_module_slot_0x47C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x480` | `0x120` | `0x00FE76B4` | 2 | 1 | `lua_binding_module_slot_0x480` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x484` | `0x121` | `0x00FE76B8` | 2 | 1 | `lua_binding_module_slot_0x484` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x488` | `0x122` | `0x00FE76BC` | 2 | 1 | `lua_binding_module_slot_0x488` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x48C` | `0x123` | `0x00FE76C0` | 2 | 1 | `lua_binding_module_slot_0x48C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x490` | `0x124` | `0x00FE76C4` | 2 | 1 | `lua_binding_module_slot_0x490` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x494` | `0x125` | `0x00FE76C8` | 2 | 1 | `lua_binding_module_slot_0x494` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x498` | `0x126` | `0x00FE76CC` | 2 | 1 | `lua_binding_module_slot_0x498` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x49C` | `0x127` | `0x00FE76D0` | 2 | 1 | `lua_binding_module_slot_0x49C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4A4` | `0x129` | `0x00FE76D8` | 2 | 1 | `engine_slot_0x4A4` | Unknown | `confirmed-static` | `FUN_0040add0` (0x0040ADD0) | Str: `mt_shortcut_02a AI Road 0`, `mt_shortcut_02b AI Road 0` |
| `0x4A8` | `0x12A` | `0x00FE76DC` | 2 | 1 | `engine_slot_0x4A8` | Unknown | `confirmed-static` | `FUN_0040add0` (0x0040ADD0) | Str: `mt_shortcut_02a AI Road 0`, `mt_shortcut_02b AI Road 0` |
| `0x4AC` | `0x12B` | `0x00FE76E0` | 2 | 1 | `lua_binding_module_slot_0x4AC` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4B0` | `0x12C` | `0x00FE76E4` | 2 | 1 | `lua_binding_module_slot_0x4B0` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4B4` | `0x12D` | `0x00FE76E8` | 2 | 1 | `lua_binding_module_slot_0x4B4` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4B8` | `0x12E` | `0x00FE76EC` | 2 | 1 | `lua_binding_module_slot_0x4B8` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4BC` | `0x12F` | `0x00FE76F0` | 2 | 1 | `lua_binding_module_slot_0x4BC` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4C0` | `0x130` | `0x00FE76F4` | 2 | 1 | `lua_binding_module_slot_0x4C0` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4C4` | `0x131` | `0x00FE76F8` | 2 | 1 | `lua_binding_module_slot_0x4C4` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4C8` | `0x132` | `0x00FE76FC` | 2 | 1 | `lua_binding_module_slot_0x4C8` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4CC` | `0x133` | `0x00FE7700` | 2 | 1 | `lua_binding_module_slot_0x4CC` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4D0` | `0x134` | `0x00FE7704` | 2 | 1 | `lua_binding_module_slot_0x4D0` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4D4` | `0x135` | `0x00FE7708` | 2 | 1 | `lua_binding_module_slot_0x4D4` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4D8` | `0x136` | `0x00FE770C` | 2 | 1 | `lua_binding_module_slot_0x4D8` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4DC` | `0x137` | `0x00FE7710` | 2 | 1 | `lua_binding_module_slot_0x4DC` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4E0` | `0x138` | `0x00FE7714` | 2 | 1 | `lua_binding_module_slot_0x4E0` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4E4` | `0x139` | `0x00FE7718` | 2 | 1 | `lua_binding_module_slot_0x4E4` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4E8` | `0x13A` | `0x00FE771C` | 2 | 1 | `lua_binding_module_slot_0x4E8` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4EC` | `0x13B` | `0x00FE7720` | 2 | 1 | `lua_binding_module_slot_0x4EC` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4F0` | `0x13C` | `0x00FE7724` | 2 | 1 | `lua_binding_module_slot_0x4F0` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4F4` | `0x13D` | `0x00FE7728` | 2 | 1 | `lua_binding_module_slot_0x4F4` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4F8` | `0x13E` | `0x00FE772C` | 2 | 1 | `lua_binding_module_slot_0x4F8` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x4FC` | `0x13F` | `0x00FE7730` | 2 | 1 | `lua_binding_module_slot_0x4FC` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x500` | `0x140` | `0x00FE7734` | 2 | 1 | `lua_binding_module_slot_0x500` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x504` | `0x141` | `0x00FE7738` | 2 | 1 | `lua_binding_module_slot_0x504` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x508` | `0x142` | `0x00FE773C` | 2 | 1 | `lua_binding_module_slot_0x508` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x50C` | `0x143` | `0x00FE7740` | 2 | 1 | `lua_binding_module_slot_0x50C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x510` | `0x144` | `0x00FE7744` | 2 | 1 | `engine_slot_0x510` | Unknown | `confirmed-static` | `FUN_00495480` (0x00495480) | Statically verified Engine+0x510 pointer slot (1 write(s), 2 read(s)). |
| `0x514` | `0x145` | `0x00FE7748` | 2 | 1 | `lua_binding_module_slot_0x514` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x518` | `0x146` | `0x00FE774C` | 2 | 1 | `lua_binding_module_slot_0x518` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x51C` | `0x147` | `0x00FE7750` | 2 | 1 | `lua_binding_module_slot_0x51C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x520` | `0x148` | `0x00FE7754` | 2 | 1 | `lua_binding_module_slot_0x520` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x524` | `0x149` | `0x00FE7758` | 2 | 1 | `lua_binding_module_slot_0x524` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x528` | `0x14A` | `0x00FE775C` | 2 | 1 | `lua_binding_module_slot_0x528` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x52C` | `0x14B` | `0x00FE7760` | 2 | 1 | `lua_binding_module_slot_0x52C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x530` | `0x14C` | `0x00FE7764` | 2 | 1 | `lua_binding_module_slot_0x530` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x534` | `0x14D` | `0x00FE7768` | 2 | 1 | `lua_binding_module_slot_0x534` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x538` | `0x14E` | `0x00FE776C` | 2 | 1 | `lua_binding_module_slot_0x538` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x53C` | `0x14F` | `0x00FE7770` | 2 | 0 | `engine_slot_0x53C` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x53C pointer slot (2 reads; no constant-displacement writ |
| `0x540` | `0x150` | `0x00FE7774` | 2 | 1 | `lua_binding_module_slot_0x540` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x544` | `0x151` | `0x00FE7778` | 2 | 1 | `lua_binding_module_slot_0x544` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x548` | `0x152` | `0x00FE777C` | 2 | 1 | `lua_binding_module_slot_0x548` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x54C` | `0x153` | `0x00FE7780` | 2 | 0 | `engine_slot_0x54C` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x54C pointer slot (2 reads; no constant-displacement writ |
| `0x550` | `0x154` | `0x00FE7784` | 2 | 1 | `lua_binding_module_slot_0x550` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x554` | `0x155` | `0x00FE7788` | 2 | 1 | `lua_binding_module_slot_0x554` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x558` | `0x156` | `0x00FE778C` | 2 | 1 | `lua_binding_module_slot_0x558` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x55C` | `0x157` | `0x00FE7790` | 2 | 1 | `lua_binding_module_slot_0x55C` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x560` | `0x158` | `0x00FE7794` | 2 | 1 | `lua_binding_module_slot_0x560` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x564` | `0x159` | `0x00FE7798` | 2 | 1 | `lua_binding_module_slot_0x564` | Lua/Script | `confirmed-static` | `FUN_005e4c70` (0x005E4C70) | Lua script-binding module slot initialized in 0x005E4C70 (called by ScriptLoaderInitC |
| `0x568` | `0x15A` | `0x00FE779C` | 13 | 0 | `engine_slot_0x568` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x568 pointer slot (13 reads; no constant-displacement wri |
| `0x56C` | `0x15B` | `0x00FE77A0` | 8 | 0 | `engine_slot_0x56C` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `__index`, `multiplayerBus`, `onlineRequiredVehicle` |
| `0x570` | `0x15C` | `0x00FE77A4` | 3 | 0 | `engine_slot_0x570` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x570 pointer slot (3 reads; no constant-displacement writ |
| `0x574` | `0x15D` | `0x00FE77A8` | 3 | 0 | `engine_slot_0x574` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x574 pointer slot (3 reads; no constant-displacement writ |
| `0x578` | `0x15E` | `0x00FE77AC` | 2 | 0 | `engine_slot_0x578` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x578 pointer slot (2 reads; no constant-displacement writ |
| `0x57C` | `0x15F` | `0x00FE77B0` | 33 | 1 | `online_matchmaking_service` | OnlineServices | `confirmed-static` | `FUN_004a9fb0` (0x004A9FB0) | Lua: `1h:Network.setConnection`, `1h:SNO.deleteSNO`, `1h:~Network.setConnection`; Str: `showNatMessage`, `showWelcomeMessage`, `Competitive_Lobby` |
| `0x580` | `0x160` | `0x00FE77B4` | 26 | 1 | `quazal_network_service_slot_0x580` | Network/Quazal | `confirmed-static` | `FUN_004de720` (0x004DE720) | Str: `EnterSession`, `Free_drive`, `UnregisterPlayer` |
| `0x584` | `0x161` | `0x00FE77B8` | 170 | 1 | `network_quazal_pulse_manager` | Network/Quazal | `confirmed-static` | `FUN_004de720` (0x004DE720) | Lua: `Network.setPulseDelay`, `Network.setPulseSize`, `~Network.setPulseDelay`; Str: `PlayerZappedOut`, `iii>b`, `PlayerZappedIn` |
| `0x588` | `0x162` | `0x00FE77BC` | 66 | 1 | `network_quazal_sync_manager` | Network/Quazal | `confirmed-static` | `FUN_004de720` (0x004DE720) | Lua: `SNV.setScriptedState`, `~SNV.setScriptedState`, `1h:SNO.createSNO`; Str: `PlayerZappedOut`, `iii>b`, `PlayerZappedIn` |
| `0x58C` | `0x163` | `0x00FE77C0` | 0 | 1 | `quazal_network_service_slot_0x58C` | Network/Quazal | `confirmed-static` | `FUN_004de720` (0x004DE720) | GameNetwork/Quazal service slot written by 0x004DE720 (1-hop RTTI Quazal::CallContext |
| `0x590` | `0x164` | `0x00FE77C4` | 0 | 1 | `quazal_network_service_slot_0x590` | Network/Quazal | `confirmed-static` | `FUN_004de720` (0x004DE720) | GameNetwork/Quazal service slot written by 0x004DE720 (1-hop RTTI Quazal::CallContext |
| `0x598` | `0x166` | `0x00FE77CC` | 41 | 1 | `online_mission_sync_manager` | OnlineServices | `hypothesis` | `FUN_004a9fb0` (0x004A9FB0) | Str: `CleanOnlineMissionSync`, `ExitSession`, `GetMissionSyncData` |
| `0x59C` | `0x167` | `0x00FE77D0` | 11 | 1 | `engine_slot_0x59C` | OnlineServices | `confirmed-static` | `FUN_004a9fb0` (0x004A9FB0) | Statically verified Engine+0x59C pointer slot; Online session/matchmaking service slo |
| `0x5A4` | `0x169` | `0x00FE77D8` | 19 | 1 | `network_voice_chat_manager` | Network/Quazal | `confirmed-static` | `FUN_004de720` (0x004DE720) | Lua: `Network.setBitRate`, `Network.setPlayerVoiceMuting`, `Network.setSpeakerMuting`; Str: `Online`, `Button list`, `GetMissionSyncData` |
| `0x5A8` | `0x16A` | `0x00FE77DC` | 8 | 1 | `matchmaking_search_attempt_manager` | OnlineServices | `hypothesis` | `FUN_004a9fb0` (0x004A9FB0) | Str: `CoreStatsReceived`, `Matchmaking`, `MaxSearchAttempts` |
| `0x5AC` | `0x16B` | `0x00FE77E0` | 15 | 1 | `engine_slot_0x5AC` | Unknown | `confirmed-static` | `FUN_004f78a0` (0x004F78A0) | Lua: `1h:Network.setPlayerVoiceMuting`, `1h:~Network.setPlayerVoiceMuting` |
| `0x5B0` | `0x16C` | `0x00FE77E4` | 0 | 1 | `engine_slot_0x5B0` | OnlineServices | `confirmed-static` | `FUN_004a9fb0` (0x004A9FB0) | Statically verified Engine+0x5B0 pointer slot; Online session/matchmaking service slo |
| `0x5B4` | `0x16D` | `0x00FE77E8` | 44 | 1 | `uplay_win_services` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `s:\dng-code\kiev\game\network\onlineserv`, `%c,%s,%x,%X`, `(ASSERT IN DEBUG) %s ` |
| `0x5B8` | `0x16E` | `0x00FE77EC` | 24 | 1 | `engine_slot_0x5B8` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `message_text`, `Online`, `$Leaderboard` |
| `0x5BC` | `0x16F` | `0x00FE77F0` | 37 | 1 | `multiplayer_bus_session_manager` | OnlineServices | `hypothesis` | `FUN_004c4a70` (0x004C4A70) | Str: `CLIENT`, `CONTEXT`, `GAMETYPE` |
| `0x5C0` | `0x170` | `0x00FE77F4` | 7 | 1 | `engine_slot_0x5C0` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Str: `Competitive_Lobby`, `IsPlayersFirstTimeInMP`, `MinimapZoomIn` |
| `0x5C4` | `0x171` | `0x00FE77F8` | 11 | 1 | `player_stats_ranking_service` | Profile/Stats | `hypothesis` | `FUN_004c4a70` (0x004C4A70) | Str: `Boost_GetLongest`, `Boost_GetNumBoosts`, `Challenges_GetFavouriteChallengeID` |
| `0x5C8` | `0x172` | `0x00FE77FC` | 9 | 1 | `engine_slot_0x5C8` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Statically verified Engine+0x5C8 pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x5CC` | `0x173` | `0x00FE7800` | 69 | 1 | `online_lobby_connection_manager` | OnlineServices | `hypothesis` | `FUN_004c4a70` (0x004C4A70) | Lua: `1h:Network.setPartyPrivacyType`, `1h:~Network.setPartyPrivacyType`; Str: `Online`, `Button list`, `Button list_H` |
| `0x5D0` | `0x174` | `0x00FE7804` | 7 | 1 | `engine_slot_0x5D0` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `RegisterPlayer`, `migrate` |
| `0x5D4` | `0x175` | `0x00FE7808` | 12 | 1 | `unique_keys_uplay_manager` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `s:\dng-code\kiev\game\network\onlineserv`, `rundll32.exe`, `url.dll,FileProtocolHandler %s` |
| `0x5D8` | `0x176` | `0x00FE780C` | 12 | 1 | `engine_slot_0x5D8` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `UnlockRewards` |
| `0x5DC` | `0x177` | `0x00FE7810` | 13 | 2 | `bonus_content_sku_manager` | OnlineServices | `hypothesis` | `FUN_004c4a70` (0x004C4A70), `FUN_004c5cd0` (0x004C5CD0) | Str: `%s %s `, `%s%02d`, `BonusContent` |
| `0x5E0` | `0x178` | `0x00FE7814` | 15 | 1 | `social_media_service` | OnlineServices | `hypothesis` | `FUN_004c4a70` (0x004C4A70) | Str: `SocialMedia_Verifying_Subtitle`, `socialMedia_Verifying`, `SocialMedia_Profanity` |
| `0x5E4` | `0x179` | `0x00FE7818` | 4 | 1 | `engine_slot_0x5E4` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `Main Menu`, `NewsTickerScroller`, `PC_Reset` |
| `0x5E8` | `0x17A` | `0x00FE781C` | 3 | 1 | `engine_slot_0x5E8` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Statically verified Engine+0x5E8 pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x5EC` | `0x17B` | `0x00FE7820` | 0 | 1 | `engine_slot_0x5EC` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Statically verified Engine+0x5EC pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x5F0` | `0x17C` | `0x00FE7824` | 9 | 1 | `engine_slot_0x5F0` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `(ASSERT IN DEBUG) %s `, `RegisterPlayer`, `Vector[] index out of range` |
| `0x5F4` | `0x17D` | `0x00FE7828` | 1 | 1 | `engine_slot_0x5F4` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Statically verified Engine+0x5F4 pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x5F8` | `0x17E` | `0x00FE782C` | 9 | 0 | `engine_slot_0x5F8` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `AchievementsProgress`, `AchievementsStatus`, `AchievementsTrophies` |
| `0x5FC` | `0x17F` | `0x00FE7830` | 1 | 1 | `engine_slot_0x5FC` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Statically verified Engine+0x5FC pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x600` | `0x180` | `0x00FE7834` | 3 | 1 | `engine_slot_0x600` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Statically verified Engine+0x600 pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x604` | `0x181` | `0x00FE7838` | 27 | 1 | `online_account_service` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `Matchmaking`, `MatchBanding_NumBandsToUse_Search`, `Missions` |
| `0x608` | `0x182` | `0x00FE783C` | 2 | 2 | `engine_slot_0x608` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70), `FUN_004c5cd0` (0x004C5CD0) | Statically verified Engine+0x608 pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x60C` | `0x183` | `0x00FE7840` | 7 | 1 | `engine_slot_0x60C` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `%s=%i%i.3&`, `%s=%i&`, `%s=%.2f&` |
| `0x610` | `0x184` | `0x00FE7844` | 9 | 1 | `engine_slot_0x610` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `Investigation`, `Loading`, `PauseMenu` |
| `0x614` | `0x185` | `0x00FE7848` | 3 | 1 | `engine_slot_0x614` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Statically verified Engine+0x614 pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x618` | `0x186` | `0x00FE784C` | 14 | 1 | `engine_slot_0x618` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `showConnectionScreen` |
| `0x61C` | `0x187` | `0x00FE7850` | 1 | 1 | `engine_slot_0x61C` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Statically verified Engine+0x61C pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x620` | `0x188` | `0x00FE7854` | 5 | 1 | `engine_slot_0x620` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Statically verified Engine+0x620 pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x624` | `0x189` | `0x00FE7858` | 1 | 1 | `engine_slot_0x624` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Statically verified Engine+0x624 pointer slot; OnlineServices/Uplay/Gator service slo |
| `0x628` | `0x18A` | `0x00FE785C` | 6 | 1 | `engine_slot_0x628` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `Hor_1`, `Hor_3`, `Hor_4` |
| `0x62C` | `0x18B` | `0x00FE7860` | 1 | 0 | `engine_slot_0x62C` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x62C pointer slot (1 reads; no constant-displacement writ |
| `0x630` | `0x18C` | `0x00FE7864` | 125 | 1 | `online_session_base_manager` | OnlineServices | `confirmed-static` | `FUN_004a9fb0` (0x004A9FB0) | Lua: `Network.setConnection`, `PauseMenu.allow`, `allow`; Str: `LaunchSplitScreenGame`, `enableSplitScreen`, `(ASSERT IN DEBUG) %s ` |
| `0x634` | `0x18D` | `0x00FE7868` | 13 | 1 | `engine_slot_0x634` | OnlineServices | `confirmed-static` | `FUN_004c4a70` (0x004C4A70) | Str: `%s=%.2f&`, `%s=%i&`, `%s %s` |
| `0x638` | `0x18E` | `0x00FE786C` | 27 | 1 | `stat_metadata_registry` | Profile/Stats | `hypothesis` | `FUN_0079ae10` (0x0079AE10) | Str: `MissionNameFromNetworkID`, `getStatID`, `getStatIDByStatName` |
| `0x63C` | `0x18F` | `0x00FE7870` | 4 | 1 | `engine_slot_0x63C` | Unknown | `confirmed-static` | `FUN_004faa30` (0x004FAA30) | Str: `%s%01d`, `Button list`, `Msh.online_LA2_black_bar.gck (9)` |
| `0x640` | `0x190` | `0x00FE7874` | 1 | 1 | `engine_slot_0x640` | OnlineServices | `confirmed-static` | `FUN_004a9fb0` (0x004A9FB0) | Statically verified Engine+0x640 pointer slot; Online session/matchmaking service slo |
| `0x644` | `0x191` | `0x00FE7878` | 8 | 1 | `engine_slot_0x644` | OnlineServices | `confirmed-static` | `FUN_004a9fb0` (0x004A9FB0) | Str: `RegisterPlayer` |
| `0x648` | `0x192` | `0x00FE787C` | 18 | 0 | `challenge_leaderboards_service` | OnlineServices | `hypothesis` | *(indexed/none)* | Str: `showChallengeLeaderboards` |
| `0x64C` | `0x193` | `0x00FE7880` | 38 | 1 | `online_lobby_welcome_service` | OnlineServices | `hypothesis` | `FUN_004a9fb0` (0x004A9FB0) | Str: `Competitive_Lobby`, `IsPlayersFirstTimeInMP`, `MissionNameFromNetworkID` |
| `0x650` | `0x194` | `0x00FE7884` | 1 | 1 | `engine_slot_0x650` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x650 pointer slot; Core application/audio/replay/profile  |
| `0x654` | `0x195` | `0x00FE7888` | 13 | 2 | `engine_slot_0x654` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80), `FUN_00538b00` (0x00538B00) | Lua: `1h:SNO.createBuffer`, `1h:SNV.setScriptedState`, `1h:~SNO.createBuffer`; Str: `stopScriptController` |
| `0x658` | `0x196` | `0x00FE788C` | 88 | 1 | `snv_manager` | Network/SNV | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `SNV.getSNVFromGameVehicle`, `SNV.isLocal`, `SNV.resetFlashColour`; Str: `PlayerZappedOut`, `iii>b`, `PlayerZappedIn` |
| `0x65C` | `0x197` | `0x00FE7890` | 8 | 1 | `sno_manager` | Network/SNO | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `SNO.createBuffer`, `SNO.createSNO`, `SNO.deleteSNO` |
| `0x660` | `0x198` | `0x00FE7894` | 25 | 1 | `engine_slot_0x660` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `PlayerZappedOut`, `iii>b`, `PlayerZappedIn` |
| `0x664` | `0x199` | `0x00FE7898` | 13 | 1 | `engine_slot_0x664` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `Network.createEvent`, `~Network.createEvent`; Str: `PlayerZappedOut`, `iii>b` |
| `0x66C` | `0x19B` | `0x00FE78A0` | 16 | 1 | `engine_slot_0x66C` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `PlayerZappedIn`, `RegisterPlayer` |
| `0x670` | `0x19C` | `0x00FE78A4` | 8 | 1 | `engine_slot_0x670` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `CleanOnlineMissionSync`, `Driver`, `ExitSession` |
| `0x674` | `0x19D` | `0x00FE78A8` | 1 | 1 | `engine_slot_0x674` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x674 pointer slot; Core gameplay/world/vehicle/network se |
| `0x678` | `0x19E` | `0x00FE78AC` | 165 | 1 | `felony_getaway_manager` | Felony/AI | `hypothesis` | `FUN_00536e80` (0x00536E80) | Lua: `1h:Sound.DoZapAmbience`, `1h:~Sound.DoZapAmbience`; Str: `gameVehicle`, `felony_getaway`, `escapingStarted` |
| `0x67C` | `0x19F` | `0x00FE78B0` | 0 | 1 | `engine_slot_0x67C` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x67C pointer slot; Core gameplay/world/vehicle/network se |
| `0x680` | `0x1A0` | `0x00FE78B4` | 4 | 2 | `engine_slot_0x680` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80), `FUN_00538b00` (0x00538B00) | Str: `TransitionCallback`, `stopScriptController` |
| `0x684` | `0x1A1` | `0x00FE78B8` | 188 | 1 | `player_gameplay_control_manager` | Player | `hypothesis` | `FUN_00536e80` (0x00536E80) | Lua: `Network.createEvent`, `~Network.createEvent`, `~addPlayer.autoDowngrade`; Str: `escapingStarted`, `escapingStopped`, `GUI_PipAudio_Play` |
| `0x688` | `0x1A2` | `0x00FE78BC` | 44 | 2 | `ability_nitro_ram_tuning_manager` | Gameplay/Abilities | `confirmed-static` | `FUN_00536e80` (0x00536E80), `FUN_00538b00` (0x00538B00) | Lua: `allowedHopDistance`, `attackTime`, `cameraDistanceMax`; Str: `Player_Car`, `shouldVehicleHaveHighPhysicsPriority`, `stopScriptController` |
| `0x68C` | `0x1A3` | `0x00FE78C0` | 31 | 1 | `garage_selection_manager` | Vehicle/Garage | `hypothesis` | `FUN_00536e80` (0x00536E80) | Lua: `1h:ZAPSHIELDZONE.create`, `1h:~ZAPSHIELDZONE.create`; Str: `GarageSelect`, `minimap_Garage`, `stopScriptController` |
| `0x690` | `0x1A4` | `0x00FE78C4` | 7 | 1 | `engine_slot_0x690` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `ended` |
| `0x694` | `0x1A5` | `0x00FE78C8` | 0 | 1 | `engine_slot_0x694` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x694 pointer slot; Core gameplay/world/vehicle/network se |
| `0x698` | `0x1A6` | `0x00FE78CC` | 3 | 1 | `zap_shield_zone_manager` | Shift/Zap | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `ZAPSHIELDZONE.create`, `ZAPSHIELDZONE.updateRadius`, `~ZAPSHIELDZONE.create`; Str: `zapSpawnFailed` |
| `0x69C` | `0x1A7` | `0x00FE78D0` | 1 | 1 | `engine_slot_0x69C` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `HUD_PauseMenu_Exit_Play`, `Menu_back` |
| `0x6A4` | `0x1A9` | `0x00FE78D8` | 7 | 1 | `engine_slot_0x6A4` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6A4 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6A8` | `0x1AA` | `0x00FE78DC` | 18 | 1 | `engine_slot_0x6A8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6A8 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6AC` | `0x1AB` | `0x00FE78E0` | 9 | 1 | `engine_slot_0x6AC` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6AC pointer slot; Core gameplay/world/vehicle/network se |
| `0x6B0` | `0x1AC` | `0x00FE78E4` | 2 | 1 | `engine_slot_0x6B0` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `checkpointID`, `heading`, `position` |
| `0x6B4` | `0x1AD` | `0x00FE78E8` | 18 | 1 | `player_xp_zap_attacker_manager` | Player/Profile | `hypothesis` | `FUN_00536e80` (0x00536E80) | Str: `getLocalPlayerLevel`, `CLIENT`, `CONTEXT` |
| `0x6B8` | `0x1AE` | `0x00FE78EC` | 14 | 0 | `engine_slot_0x6B8` | Unknown | `confirmed-static` | *(indexed/none)* | Str: `CleanOnlineMissionSync`, `ExitSession`, `SocialMedia_Verifying_Subtitle` |
| `0x6BC` | `0x1AF` | `0x00FE78F0` | 1 | 1 | `engine_slot_0x6BC` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6BC pointer slot; Core gameplay/world/vehicle/network se |
| `0x6C0` | `0x1B0` | `0x00FE78F4` | 1 | 1 | `engine_slot_0x6C0` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6C0 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6C4` | `0x1B1` | `0x00FE78F8` | 3 | 1 | `engine_slot_0x6C4` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6C4 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6C8` | `0x1B2` | `0x00FE78FC` | 4 | 1 | `engine_slot_0x6C8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6C8 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6CC` | `0x1B3` | `0x00FE7900` | 3 | 1 | `engine_slot_0x6CC` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `LaunchAngle`, `LaunchVelocity`, `PrelaunchTime` |
| `0x6D0` | `0x1B4` | `0x00FE7904` | 0 | 1 | `engine_slot_0x6D0` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6D0 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6D4` | `0x1B5` | `0x00FE7908` | 3 | 1 | `network_traffic_nomansland_manager` | Network/Traffic | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `Network.createTrafficNoMansLand`, `Network.createTrafficNoMansLandExclusionZone`, `Network.createTrafficNoMansLandTrigger` |
| `0x6D8` | `0x1B6` | `0x00FE790C` | 3 | 1 | `engine_slot_0x6D8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6D8 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6DC` | `0x1B7` | `0x00FE7910` | 11 | 1 | `engine_slot_0x6DC` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6DC pointer slot; Core gameplay/world/vehicle/network se |
| `0x6E0` | `0x1B8` | `0x00FE7914` | 2 | 1 | `engine_slot_0x6E0` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6E0 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6E4` | `0x1B9` | `0x00FE7918` | 0 | 1 | `engine_slot_0x6E4` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6E4 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6E8` | `0x1BA` | `0x00FE791C` | 0 | 1 | `engine_slot_0x6E8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6E8 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6EC` | `0x1BB` | `0x00FE7920` | 23 | 1 | `pursuit_escape_state_manager` | Felony/AI | `hypothesis` | `FUN_00536e80` (0x00536E80) | Str: `ended`, `escaped`, `escapingStarted` |
| `0x6F0` | `0x1BC` | `0x00FE7924` | 3 | 1 | `engine_slot_0x6F0` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `GarageSelect`, `garages_lockedList`, `garages_newList` |
| `0x6F4` | `0x1BD` | `0x00FE7928` | 1 | 1 | `engine_slot_0x6F4` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6F4 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6F8` | `0x1BE` | `0x00FE792C` | 24 | 1 | `engine_slot_0x6F8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x6F8 pointer slot; Core gameplay/world/vehicle/network se |
| `0x6FC` | `0x1BF` | `0x00FE7930` | 1 | 1 | `engine_slot_0x6FC` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `%ls `, `Abilities_Tier1`, `itemStateChanged` |
| `0x700` | `0x1C0` | `0x00FE7934` | 15 | 1 | `vehicle_chaser_manager` | Vehicle/AI | `hypothesis` | `FUN_00536e80` (0x00536E80) | Str: `CheckVehicleChaser`, `GarageSelect`, `minimap_Garage` |
| `0x704` | `0x1C1` | `0x00FE7938` | 12 | 1 | `engine_slot_0x704` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `StartChaseFromTrafficEvent`, `StartGetawayFromTrafficEvent`, `felony_getaway` |
| `0x708` | `0x1C2` | `0x00FE793C` | 4 | 1 | `engine_slot_0x708` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `ended` |
| `0x70C` | `0x1C3` | `0x00FE7940` | 4 | 1 | `engine_slot_0x70C` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x70C pointer slot; Core gameplay/world/vehicle/network se |
| `0x710` | `0x1C4` | `0x00FE7944` | 2 | 1 | `engine_slot_0x710` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `ended` |
| `0x714` | `0x1C5` | `0x00FE7948` | 5 | 1 | `engine_slot_0x714` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x714 pointer slot; Core gameplay/world/vehicle/network se |
| `0x718` | `0x1C6` | `0x00FE794C` | 189 | 0 | `loading_splash_screen_manager` | UI/Flow | `hypothesis` | *(indexed/none)* | Str: `Loading`, `iLoading`, `iSplashScreen` |
| `0x71C` | `0x1C7` | `0x00FE7950` | 72 | 0 | `online_pass_store_manager` | OnlineServices | `hypothesis` | *(indexed/none)* | Str: `SplitscreenMenus`, `310_game_%d`, `310_gamemode_1` |
| `0x720` | `0x1C8` | `0x00FE7954` | 7 | 1 | `engine_slot_0x720` | Unknown | `confirmed-static` | `FUN_006c7a60` (0x006C7A60) | Str: `switch` |
| `0x724` | `0x1C9` | `0x00FE7958` | 2 | 0 | `engine_slot_0x724` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x724 pointer slot (2 reads; no constant-displacement writ |
| `0x728` | `0x1CA` | `0x00FE795C` | 103 | 1 | `one_shot_sound_manager` | Audio | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Lua: `IsPlaying`, `OneShotSound.IsPlaying`, `OneShotSound.Stop`; Str: `Menu_move`, `Button list`, `Menu_Back` |
| `0x72C` | `0x1CB` | `0x00FE7960` | 17 | 1 | `subtitle_dialogue_manager` | Audio/UI | `hypothesis` | `FUN_00536e80` (0x00536E80) | Lua: `1h:Commentary.StartLIABDebug`, `1h:Commentary.TriggerEvent`, `1h:~Commentary.StartLIABDebug`; Str: `%s_%02d`, `DriTanner`, `SUB:subtitles.astd` |
| `0x730` | `0x1CC` | `0x00FE7964` | 22 | 1 | `commentary_manager` | Audio/Commentary | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `Commentary.BlockAI`, `Commentary.DisableCommentaryTrigger`, `Commentary.DisablePips`; Str: `EVI%i`, `stopScriptController` |
| `0x734` | `0x1CD` | `0x00FE7968` | 5 | 1 | `engine_slot_0x734` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `stopScriptController` |
| `0x738` | `0x1CE` | `0x00FE796C` | 93 | 1 | `network_controller` | Network/Quazal | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `Network.setPlayerVoiceMuting`, `~Network.setPlayerVoiceMuting`, `1h:SNO.sendMessage`; Str: `Button list`, `Online`, `%s %s ` |
| `0x73C` | `0x1CF` | `0x00FE7970` | 88 | 1 | `online_hud_voicechat_overlay` | UI/Online | `hypothesis` | `FUN_00536e80` (0x00536E80) | Lua: `1h:SNO.sendMessage`, `1h:~SNO.sendMessage`; Str: `Online_HUD`, `Online`, `%s%02d` |
| `0x740` | `0x1D0` | `0x00FE7974` | 9 | 1 | `engine_slot_0x740` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `Online`, `GetMissionSyncData`, `Menu_select` |
| `0x744` | `0x1D1` | `0x00FE7978` | 93 | 1 | `cutscene_mood_shift_manager` | Cutscene/Render | `hypothesis` | `FUN_00536e80` (0x00536E80) | Lua: `1h:Sound.DoZapAmbience`, `1h:~Sound.DoZapAmbience`; Str: `AddCutsceneMood`, `CS_%d`, `Loading` |
| `0x748` | `0x1D2` | `0x00FE797C` | 41 | 1 | `fmv_bink_pip_video_manager` | Video/UI | `hypothesis` | `FUN_0079ae10` (0x0079AE10) | Lua: `1h:Commentary.TriggerEvent`, `1h:renderer.loadModelContainer`, `1h:~Commentary.TriggerEvent`; Str: `%s_%02d`, `COM:FMV\%s`, `COM:fmv/cinematics/evidence_intro_splash` |
| `0x74C` | `0x1D3` | `0x00FE7980` | 4 | 1 | `engine_slot_0x74C` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `1h:Commentary.TriggerEvent`, `1h:~Commentary.TriggerEvent`; Str: `%s_%02d`, `PIP_Left`, `PIP_Preview_Left` |
| `0x754` | `0x1D5` | `0x00FE7988` | 23 | 1 | `cutscene_manager` | Cutscene | `confirmed-static` | `FUN_00796f40` (0x00796F40) | Lua: `Cutscene.HintNext`, `HintNext` |
| `0x758` | `0x1D6` | `0x00FE798C` | 91 | 1 | `vehicle_model_override_manager` | Vehicle | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Lua: `global.ResetVehicleModelOverride`, `global.SetVehicleModelOverride`, `1h:global.RemoveVehicleFromCarrier`; Str: `CleanOnlineMissionSync`, `ExitSession`, `PlayerZappedOut` |
| `0x75C` | `0x1D7` | `0x00FE7990` | 13 | 1 | `engine_slot_0x75C` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Statically verified Engine+0x75C pointer slot; Core application/audio/replay/profile  |
| `0x760` | `0x1D8` | `0x00FE7994` | 31 | 1 | `minimap_vehicle_icon_manager` | UI/Minimap | `hypothesis` | `FUN_00536e80` (0x00536E80) | Str: `minimap`, `alpha`, `green` |
| `0x764` | `0x1D9` | `0x00FE7998` | 145 | 1 | `world_marker_manager` | UI/World | `hypothesis` | `FUN_00536e80` (0x00536E80) | Lua: `1h:ZAPSHIELDZONE.create`, `1h:ZAPSHIELDZONE.updateRadius`, `1h:~ZAPSHIELDZONE.create`; Str: `Marker_mt`, `animationType`, `colour` |
| `0x768` | `0x1DA` | `0x00FE799C` | 14 | 1 | `engine_slot_0x768` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `isMissionActive`, `markerFadeBeginDist`, `markerFadeEndDist` |
| `0x76C` | `0x1DB` | `0x00FE79A0` | 1 | 1 | `engine_slot_0x76C` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `animationLength`, `colour`, `position` |
| `0x770` | `0x1DC` | `0x00FE79A4` | 12 | 1 | `engine_slot_0x770` | Core/App | `confirmed-static` | `FUN_0079ae10` (0x0079AE10) | Str: `Back_`, `Online`, `Player_name` |
| `0x774` | `0x1DD` | `0x00FE79A8` | 4 | 0 | `engine_slot_0x774` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x774 pointer slot (4 reads; no constant-displacement writ |
| `0x778` | `0x1DE` | `0x00FE79AC` | 42 | 1 | `vehicle_spec_manager` | Vehicle/Shift | `hypothesis` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Str: `HUD_Online_CarSwap_Play`, `direction`, `offset` |
| `0x77C` | `0x1DF` | `0x00FE79B0` | 1 | 1 | `scene_model_provider_slot_0x77C` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x780` | `0x1E0` | `0x00FE79B4` | 9 | 1 | `vehicle_racer_model_provider` | Vehicle/Shift | `hypothesis` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Str: `racer`, `skel_if`, `unknown` |
| `0x784` | `0x1E1` | `0x00FE79B8` | 1 | 1 | `scene_model_provider_slot_0x784` | Shift/Spool | `confirmed-static` | `SceneModelProviderRegistry_Initialize` (0x0059FD00) | Scene-model resource provider slot populated by SceneModelProviderRegistry_Initialize |
| `0x788` | `0x1E2` | `0x00FE79BC` | 1 | 0 | `engine_slot_0x788` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x788 pointer slot (1 reads; no constant-displacement writ |
| `0x78C` | `0x1E3` | `0x00FE79C0` | 21 | 0 | `engine_slot_0x78C` | Unknown | `confirmed-static` | *(indexed/none)* | Statically verified Engine+0x78C pointer slot (21 reads; no constant-displacement wri |
| `0x790` | `0x1E4` | `0x00FE79C4` | 3 | 1 | `engine_slot_0x790` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x790 pointer slot; Core gameplay/world/vehicle/network se |
| `0x794` | `0x1E5` | `0x00FE79C8` | 209 | 1 | `shift_secondary_frame_vehicle_owner` | Vehicle/Shift | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Ghidra: 0X00536F46 ShiftSecondaryFrameOwner_ConstructCall; Str: `HUD_Online_CarSwap_Stop`, `Chapter 1`, `HUD_Online_CarSwap_Play` |
| `0x798` | `0x1E6` | `0x00FE79CC` | 7 | 2 | `shift_secondary_frame_slot_0x798` | Shift/Render | `confirmed-static` | `ShiftSecondaryFrameOwner_Construct` (0x008C8670), `ShiftSecondaryFrameOwner_Destruct` (0x008C8C10) | Secondary frame owner sub-service slot written by ShiftSecondaryFrameOwner_Construct  |
| `0x79C` | `0x1E7` | `0x00FE79D0` | 7 | 2 | `shift_secondary_frame_slot_0x79C` | Shift/Render | `confirmed-static` | `ShiftSecondaryFrameOwner_Construct` (0x008C8670), `ShiftSecondaryFrameOwner_Destruct` (0x008C8C10) | Secondary frame owner sub-service slot written by ShiftSecondaryFrameOwner_Construct  |
| `0x7A0` | `0x1E8` | `0x00FE79D4` | 30 | 2 | `shift_secondary_frame_slot_0x7A0` | Shift/Render | `confirmed-static` | `ShiftSecondaryFrameOwner_Construct` (0x008C8670), `ShiftSecondaryFrameOwner_Destruct` (0x008C8C10) | Secondary frame owner sub-service slot written by ShiftSecondaryFrameOwner_Construct  |
| `0x7A4` | `0x1E9` | `0x00FE79D8` | 24 | 2 | `shift_secondary_frame_vehicle_lights` | Vehicle/Shift | `confirmed-static` | `ShiftSecondaryFrameOwner_Construct` (0x008C8670), `ShiftSecondaryFrameOwner_Destruct` (0x008C8C10) | Lua: `VehicleSystem.lights_LightPattern` |
| `0x7A8` | `0x1EA` | `0x00FE79DC` | 12 | 2 | `shift_secondary_frame_slot_0x7A8` | Shift/Render | `confirmed-static` | `ShiftSecondaryFrameOwner_Construct` (0x008C8670), `ShiftSecondaryFrameOwner_Destruct` (0x008C8C10) | Secondary frame owner sub-service slot written by ShiftSecondaryFrameOwner_Construct  |
| `0x7AC` | `0x1EB` | `0x00FE79E0` | 3 | 2 | `shift_secondary_frame_slot_0x7AC` | Shift/Render | `confirmed-static` | `ShiftSecondaryFrameOwner_Construct` (0x008C8670), `ShiftSecondaryFrameOwner_Destruct` (0x008C8C10) | Secondary frame owner sub-service slot written by ShiftSecondaryFrameOwner_Construct  |
| `0x7B0` | `0x1EC` | `0x00FE79E4` | 26 | 2 | `shift_secondary_frame_slot_0x7B0` | Shift/Render | `confirmed-static` | `ShiftSecondaryFrameOwner_Construct` (0x008C8670), `ShiftSecondaryFrameOwner_Destruct` (0x008C8C10) | Secondary frame owner sub-service slot written by ShiftSecondaryFrameOwner_Construct  |
| `0x7B4` | `0x1ED` | `0x00FE79E8` | 12 | 1 | `engine_slot_0x7B4` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `RegisterPlayer` |
| `0x7B8` | `0x1EE` | `0x00FE79EC` | 7 | 1 | `engine_slot_0x7B8` | Unknown | `confirmed-static` | `FUN_008e59e0` (0x008E59E0) | Statically verified Engine+0x7B8 pointer slot (1 write(s), 7 read(s)). |
| `0x7BC` | `0x1EF` | `0x00FE79F0` | 1 | 1 | `engine_slot_0x7BC` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x7BC pointer slot; Core gameplay/world/vehicle/network se |
| `0x7C0` | `0x1F0` | `0x00FE79F4` | 1 | 2 | `shift_secondary_frame_slot_0x7C0` | Shift/Render | `confirmed-static` | `ShiftSecondaryFrameOwner_Construct` (0x008C8670), `ShiftSecondaryFrameOwner_Destruct` (0x008C8C10) | Secondary frame owner sub-service slot written by ShiftSecondaryFrameOwner_Construct  |
| `0x7C4` | `0x1F1` | `0x00FE79F8` | 5 | 1 | `engine_slot_0x7C4` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `HUD_Online_CarSwap_Stop`, `swapFinished`, `zapSwapComplete` |
| `0x7C8` | `0x1F2` | `0x00FE79FC` | 2 | 1 | `engine_slot_0x7C8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Statically verified Engine+0x7C8 pointer slot; Core gameplay/world/vehicle/network se |
| `0x7CC` | `0x1F3` | `0x00FE7A00` | 4 | 1 | `engine_slot_0x7CC` | Audio | `confirmed-static` | `FUN_005453a0` (0x005453A0) | Statically verified Engine+0x7CC pointer slot; Audio subsystem service slot written b |
| `0x7D8` | `0x1F6` | `0x00FE7A0C` | 5 | 1 | `engine_slot_0x7D8` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `stopScriptController` |
| `0x7DC` | `0x1F7` | `0x00FE7A10` | 3 | 1 | `engine_slot_0x7DC` | Gameplay/World | `confirmed-static` | `FUN_00536e80` (0x00536E80) | Str: `stopScriptController` |

## 6. Excluded Unaligned Scanner Artifacts

The following 2 `addr` (`LEA`) hits in `engine_offsets.jsonl` are not 4-byte-aligned `Engine` slots; they reflect `EAX` register reuse after `CALL 0x0040a690` inside `FUN_005d5bc0`:

- Offset `0x001` at `0x005D5BFA` in `FUN_005d5bc0` (`0x005D5BC0`): `LEA EBP,[EAX + 0x1]`
- Offset `0x002` at `0x005D5C09` in `FUN_005d5bc0` (`0x005D5BC0`): `LEA EDX,[EAX + 0x2]`
