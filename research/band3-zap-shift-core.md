# Campaign C Band 3 — Exhaustive Closure: Shift / Zap Core Subsystem (159 / 159 = 100%)

Combines verified 100% static closures of `0x007BAA80–0x007CA1F0` (complete `0xEE4`-byte `dsf_PlayerZapController` embedded component hierarchy, all 6 `IZapTransitionTask` classes `0xBD..0xC2`, exact transition curve equations, spool cell raymarch, and `IZapEvent` commands; resolves Audit A1-14 and A1-15).

---

# Campaign C — Band 3A Exhaustive Closure Report (`work/band3/zap_part1.c`)

- **Target**: `Driver.exe` (PC 1.04, image base `0x00400000`)
- **Slice**: `0x007BAA80` – `0x007BDF80` (first third of Zap / Shift Core `0x007BAA80–0x007CA1F0`)
- **Coverage**: **53 / 53 functions (100%)**, **92 statically proven struct fields**, **17 verified globals/vtables**
- **Machine-readable output**: `work/band3/b3a_findings.json`

---

## Key Architectural & Audit Discoveries

### 1. Audit A1-14 **RESOLVED** — `dsf_ZapVehicleListMgr` Embedding Offset Is `+0x5FC` (Not `+0x5F4`)
- Disassembly of `PlayerZapController_Ctor` (`0x007CD0FC`: `lea ecx, [esi + 0x5fc]; call 0x7bbc90`), `PlayerZapController_Dtor` (`0x007CCD08`: `lea ecx, [esi + 0x5fc]; call 0x7bb910`), and **all 10 forwarding thunks** (`0x007CBE60`, `0x007CBE80`, `0x007CBEC0`, `0x007CBEE0`, `0x007CBF00`, `0x007CBF20`, `0x007CBF40`, `0x007CBF60`, `0x007CBF80`, `0x007CBF90`: `add ecx, 0x5fc`) proves that `dsf_ZapVehicleListMgr` is embedded at **`PlayerZapController+0x5FC`**, size **`0x4E4`** (`+0x5FC..+0xADF`).
- **Root cause of the prior 8-byte discrepancy**: each `FixedList<GameVehicle*, N>` starts with an 8-byte `{free_head, free_count}` header *before* `count` (`+0x08`). Prior `ZapController.h` started `challenge_pool_a` at `+0x020` (`count`) instead of `+0x018` (`free_head`), shifting all four pools by `+0x08` and leaving `+0x4DC` (`float mission_audio_preview_range_sq = 10000.0f`) and `+0x4E0` (`bool8_t all_vehicles_locked_by_default`) outside the struct. With `+0x5FC`, `0x5FC + 0x4E0 = 0xADC` (`all_vehicles_locked_by_default`) and `0x5FC + 0x4E4 = 0xAE0` (`dsf_ZapTimeController`) — exact byte-for-byte closure with zero gap.
- Additionally, `ZapVehicleListMgr_Update` (`0x007BBD80`) proves why two 32-slot challenge pools exist: `challenge_pool_a` (`+0x018`) tracks active challenge vehicles (`IsChallengeVehicle`), while `challenge_pool_b` (`+0x1AC`) tracks pending audio-preview vehicles, popping the closest vehicle within `100.0m` (`dist_sq < 10000.0f` at `+0x4DC`) every 30 frames to call Lua `activeChallenges.triggerMissionAudioPreview(gv)`.

### 2. Audit A1-15 **RESOLVED** — `PlayerZapController+0x430` and `+0x434` Confirmed `float`
- `PlayerZapController+0x3CC` is an embedded `0x88`-byte camera movement sub-object (ctor `0x007C0080`), so `+0x430` = `SubObj_3CC+0x64` and `+0x434` = `SubObj_3CC+0x68`.
- Disassembly of `0x007C0010` proves both fields are single-precision IEEE-754 `float` via explicit SSE and x87 FP instructions:
  - `0x007C002C: movss xmm0, dword ptr [esp + 4]` (loads `vec4f.y` from `owner+0x68`)
  - `0x007C0032: movss dword ptr [ecx + 0x68], xmm0` (`PlayerZapController+0x434`)
  - `0x007C0037: fld dword ptr [ecx + 0x68]`
  - `0x007C003A: fstp dword ptr [ecx + 0x64]` (`PlayerZapController+0x430`)

### 3. Major Layout Corrections on `dsf_PlayerZapController` (Ctor `0x007CD010` / Dtor `0x007CCCD0`)
- **`+0xAE0` (size `0x2C`)** is **`dsf_ZapTimeController`** (ctor `0x007BD900`, dtor `0x007BD960`, vtable `0x00E2E194`), correcting prior `hud_element_ae0_vtbl` label.
- **`+0xB0C` (size `0x2C`)** is **`dsf_ZapSpawnController`** (ctor `0x007BE3C0`, dtor `0x007BE780`, vtable `0x00E2E204`), correcting prior `online_controller_b_vtbl` label.
- **`+0xB58` (size `0x380`)** is **`dsf_ZapSettings`** (ctor `0x007CD320`, init `0x007BD820` -> `0x007BC3B0`), containing `dsf_ZapLevelSettings levels[9]` at **`+0xB58..+0xE4B`** (stride `0x54`, correcting the prior `+0xB74` base which skipped the first `0x1C` bytes of `levels[0]` — `+0xB74` is actually `levels[0].pitch_angle_rad` at `+0x1C`!). Its trailing fields cover `+0xEB8` (`leave_level0_param`), `+0xEC0` (`angle_rate_clamp`), `+0xEC4` (`owner_player_zap`), and `+0xEC8..+0xED4` (`boost_*`).
- **`+0x39C` (size `0x30`)** is **`dsf_PlayerZapState`** (ctor `0x007BAA20`, dtor `0x007BAAB0`, vtable `0x00E2E038`), placing `current_level` at `+0x3B0`, `requested_level` at `+0x3B4`, `camera_level_float` at `+0x3BC`, `committed_level` at `+0x3C0`, and `transition_progress` at `+0x3C4`.
- All Zap sub-components inherit a shared `0x14`-byte **`dsf_ZapComponentBase`** (`vftable 0x00E2DDD0`, `owner_player_zap +0x04`, `enabled +0x08`, `update_counter +0x0C`, `update_period +0x10`).

---

## Exhaustive Table of All 53 Functions (`0x007BAA80` – `0x007BDF80`)

| # | VA | RVA | Size | CC | Class | Confirmed Name | Summary |
|---:|---|---|---:|---|---|---|---|
| 1 | `0x007BAA80` | `0x3BAA80` | 12 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_GetCurrentLevel` | Returns this->current_level (+0x14, PlayerZapController+0x3B0) via hidden RVO out-pointer *out_level and returns out_level in EAX (ret 4). |
| 2 | `0x007BAA90` | `0x3BAA90` | 12 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_GetRequestedLevel` | Returns this->requested_level (+0x18, PlayerZapController+0x3B4) via hidden RVO out-pointer *out_level and returns out_level in EAX (ret 4). |
| 3 | `0x007BAAA0` | `0x3BAAA0` | 4 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_GetTransitionProgress` | Returns this->transition_progress (+0x28, PlayerZapController+0x3C4) in ST(0) (0. |
| 4 | `0x007BAAB0` | `0x3BAAB0` | 11 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_Dtor` | Non-deleting destructor for dsf_PlayerZapState. |
| 5 | `0x007BAAE0` | `0x3BAAE0` | 347 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_StepRequestedLevelUp` | Steps this->requested_level (+0x18) upward by one valid unlocked level. |
| 6 | `0x007BAC40` | `0x3BAC40` | 309 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_StepRequestedLevelDown` | Steps this->requested_level (+0x18) downward by one valid unlocked level. |
| 7 | `0x007BAD80` | `0x3BAD80` | 171 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_ForceLevelAndProgress` | Directly assigns current_level (+0x14) and requested_level (+0x18) with ZapLevel domain validation (0. |
| 8 | `0x007BAE30` | `0x3BAE30` | 156 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_ForceLevelsExact` | Directly assigns current_level (+0x14), requested_level (+0x18), camera_level_float (+0x20) = camera_level_float, and transition_progress (+0x28) = progress, optionally cancelling active transition on owner+0x364 via 0x007C20D0 (ret 0x14). |
| 9 | `0x007BAED0` | `0x3BAED0` | 281 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_ProcessZoomInput` | Handles per-frame zoom-out/zoom-in input while in Shift (called by PlayerZapState_Update when requested_level != 0). |
| 10 | `0x007BAFF0` | `0x3BAFF0` | 244 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_SnapToLevel` | Immediately snaps Zap state to target_level (no-op if requested_level == 0 or target_level == 0). |
| 11 | `0x007BB150` | `0x3BB150` | 143 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_SetCurrentLevel` | Commits arrival at new_level (called by 6 transition-completion call sites: 0x007C2428, 0x007C5265, 0x007C5280, 0x007C5967, 0x007C5CD5, 0x007C66B7). |
| 12 | `0x007BB1E0` | `0x3BB1E0` | 131 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_RequestLevel` | Requests transition to target_level (called by ZapController_EnterZapLevel 0x007CCA40 and 0x007C7940). |
| 13 | `0x007BB270` | `0x3BB270` | 349 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_ForceExitToLevel0` | Forces immediate return to ZapLevel_Zero (0) when not already settled at level 0 or when skip_cancel_and_force != 0. |
| 14 | `0x007BB3D0` | `0x3BB3D0` | 1078 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_UpdateTransitionMetrics` | Computes per-frame transition_progress (+0x28, 0. |
| 15 | `0x007BB810` | `0x3BB810` | 58 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_Update` | Virtual slot 3 (+0x0C) of dsf_PlayerZapState vtable 0x00E2E038. |
| 16 | `0x007BB850` | `0x3BB850` | 36 | `__thiscall` | `dsf_PlayerZapState` | `PlayerZapState_ScalarDeletingDtor` | Virtual slot 1 (+0x04) of dsf_PlayerZapState vtable 0x00E2E038. |
| 17 | `0x007BB880` | `0x3BB880` | 98 | `__thiscall` | `dsf_ZapLevel` | `ZapLevel_PostIncrement` | Post-increment operator++(int) on validated ZapLevel integer wrapper. |
| 18 | `0x007BB8F0` | `0x3BB8F0` | 7 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_GetAllVehiclesLocked` | Returns this->all_vehicles_locked_by_default (+0x4E0, which is PlayerZapController+0xADC via +0x5FC embedding). |
| 19 | `0x007BB910` | `0x3BB910` | 166 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_Dtor` | Non-deleting destructor for dsf_ZapVehicleListMgr. |
| 20 | `0x007BBA60` | `0x3BBA60` | 52 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_RemoveChallengeVehicle` | Removes gv from both challenge_pool_a (+0x018) and challenge_pool_b (+0x1AC) via FixedList32_Remove (0x0064E130). |
| 21 | `0x007BBAA0` | `0x3BBAA0` | 77 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_RemoveLockedVehicle` | Removes gv from locked_pool (+0x340) via ZapFixedList15_Remove (0x007BBF70). |
| 22 | `0x007BBAF0` | `0x3BBAF0` | 77 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_RemoveUnlockedVehicle` | Removes gv from unlocked_pool (+0x408) via ZapFixedList16_Remove (0x007BBFC0). |
| 23 | `0x007BBB80` | `0x3BBB80` | 50 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_AddChallengeVehicle` | If challenge_pool_a. |
| 24 | `0x007BBBC0` | `0x3BBBC0` | 44 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_IsChallengeVehicle` | Linearly scans challenge_pool_a intrusive list (sentinel +0x1A4, head +0x1A8) for node->game_vehicle (+0x08) == gv. |
| 25 | `0x007BBBF0` | `0x3BBBF0` | 59 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_AddLockedVehicle` | If locked_pool. |
| 26 | `0x007BBC30` | `0x3BBC30` | 44 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_IsLockedVehicle` | Linearly scans locked_pool intrusive list (sentinel +0x400, head +0x404) for node->game_vehicle (+0x08) == gv. |
| 27 | `0x007BBC60` | `0x3BBC60` | 44 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_IsUnlockedVehicle` | Linearly scans unlocked_pool intrusive list (sentinel +0x4D4, head +0x4D8) for node->game_vehicle (+0x08) == gv. |
| 28 | `0x007BBC90` | `0x3BBC90` | 236 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_Ctor` | Constructor for dsf_ZapVehicleListMgr (size 0x4E4, embedded at PlayerZapController+0x5FC). |
| 29 | `0x007BBF00` | `0x3BBF00` | 95 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_AddUnlockedVehicle` | Deduplicates gv against unlocked_pool (sentinel +0x4D4, head +0x4D8); if already present returns 1. |
| 30 | `0x007BBF70` | `0x3BBF70` | 67 | `__thiscall` | `dsf_ZapFixedList15` | `ZapFixedList15_Remove` | Removes every node with node->value (+0x08) == *value_ptr from the 15-slot FixedList intrusive doubly-linked list (size 0xC8: free_head +0x00, free_count +0x04, count +0x08, nodes[15] +0x0C. |
| 31 | `0x007BBFC0` | `0x3BBFC0` | 67 | `__thiscall` | `dsf_ZapFixedList16` | `ZapFixedList16_Remove` | Removes every node with node->value (+0x08) == *value_ptr from the 16-slot FixedList intrusive doubly-linked list (size 0xD4: free_head +0x00, free_count +0x04, count +0x08, nodes[16] +0x0C. |
| 32 | `0x007BC010` | `0x3BC010` | 81 | `__thiscall` | `dsf_ZapFixedList15` | `ZapFixedList15_PushBack` | Allocates a 12-byte node from the 15-slot FixedList pool (popping free_head if free_count != 0, else bumping free_head by 0x0C), writes *value_ptr to node+0x08, increments count (+0x08), and links the node before sentinel (+0xC0). |
| 33 | `0x007BC070` | `0x3BC070` | 30 | `__thiscall` | `dsf_ZapVehicleListMgr` | `ZapVehicleListMgr_ScalarDeletingDtor` | Virtual slot 1 (+0x04) of vtable 0x00E2E088 (and target of adjustor thunk 0x007BC090 sub ecx,0x14 for secondary vtable 0x00E2E098). |
| 34 | `0x007BC0A0` | `0x3BC0A0` | 102 | `__thiscall` | `dsf_ZapSettings` | `ZapSettings_GetInterpolatedMinHeight` | Linearly interpolates levels[curr]. |
| 35 | `0x007BC110` | `0x3BC110` | 102 | `__thiscall` | `dsf_ZapSettings` | `ZapSettings_GetInterpolatedPanSpeed` | Linearly interpolates levels[i]. |
| 36 | `0x007BC180` | `0x3BC180` | 102 | `__thiscall` | `dsf_ZapSettings` | `ZapSettings_GetInterpolatedZoomRate34` | Linearly interpolates levels[i]. |
| 37 | `0x007BC1F0` | `0x3BC1F0` | 102 | `__thiscall` | `dsf_ZapSettings` | `ZapSettings_GetInterpolatedZoomRate38` | Linearly interpolates levels[i]. |
| 38 | `0x007BC260` | `0x3BC260` | 102 | `__thiscall` | `dsf_ZapSettings` | `ZapSettings_GetInterpolatedMaxRange3C` | Linearly interpolates levels[i]. |
| 39 | `0x007BC2D0` | `0x3BC2D0` | 102 | `__thiscall` | `dsf_ZapSettings` | `ZapSettings_GetInterpolatedPitchAngle` | Linearly interpolates levels[i]. |
| 40 | `0x007BC340` | `0x3BC340` | 102 | `__thiscall` | `dsf_ZapSettings` | `ZapSettings_GetInterpolatedReticleScale` | Linearly interpolates levels[i]. |
| 41 | `0x007BC3B0` | `0x3BC3B0` | 5232 | `__thiscall` | `dsf_ZapSettings` | `ZapSettings_PopulateDefaultLevelTable` | Populates all 9 dsf_ZapLevelSettings entries (levels[0. |
| 42 | `0x007BD820` | `0x3BD820` | 221 | `__thiscall` | `dsf_ZapSettings` | `ZapSettings_Initialize` | Calls ZapSettings_PopulateDefaultLevelTable (0x007BC3B0), stores this->owner_player_zap (+0x36C, PlayerZapController+0xEC4) = owner, and writes scalar Zap tuning parameters at +0x2F4 (15. |
| 43 | `0x007BD900` | `0x3BD900` | 82 | `__thiscall` | `dsf_ZapTimeController` | `ZapTimeController_Ctor` | Constructor for dsf_ZapTimeController (size 0x2C, embedded at PlayerZapController+0xAE0, correcting prior hud_element_ae0_vtbl label). |
| 44 | `0x007BD960` | `0x3BD960` | 11 | `__thiscall` | `dsf_ZapTimeController` | `ZapTimeController_Dtor` | Non-deleting destructor for dsf_ZapTimeController. |
| 45 | `0x007BD970` | `0x3BD970` | 62 | `__thiscall` | `dsf_ZapTimeController` | `ZapTimeController_ApplySpeed` | Applies simulation speed via Sim_SetSpeed (0x0079DAE0) and caches applied_sim_speed (+0x1C) iff time_control_disabled (+0x28) == 0 and (speed != applied_sim_speed || force_apply_speed (+0x29) != 0). |
| 46 | `0x007BD9C0` | `0x3BD9C0` | 145 | `__thiscall` | `dsf_ZapTimeController` | `ZapTimeController_SetTimeControlDisabled` | Sets time_control_disabled (+0x28) = disable (note inverted semantics vs Lua wrapper name zapcontroller_setEnableZapTimeControl) and arms force_apply_speed (+0x29) = 1 when re-enabling (old==1 && disable==0). |
| 47 | `0x007BDA60` | `0x3BDA60` | 262 | `__thiscall` | `dsf_ZapTimeController` | `ZapTimeController_Update` | Virtual slot 3 (+0x0C) of dsf_ZapTimeController vtable 0x00E2E194. |
| 48 | `0x007BDB70` | `0x3BDB70` | 36 | `__thiscall` | `dsf_ZapTimeController` | `ZapTimeController_ScalarDeletingDtor` | Virtual slot 1 (+0x04) of dsf_ZapTimeController vtable 0x00E2E194. |
| 49 | `0x007BDBB0` | `0x3BDBB0` | 222 | `__thiscall` | `dsf_ZapSpawnController` | `ZapSpawnController_IsTargetNearValidRoad` | Virtual slot 5 (+0x14) of dsf_ZapSpawnController vtable 0x00E2E204 (embedded at PlayerZapController+0xB0C, correcting prior online_controller_b_vtbl label). |
| 50 | `0x007BDC90` | `0x3BDC90` | 525 | `__stdcall` | `dsf_ZapSpawnController` | `ZapSpawn_ComputeClosestApproachDistSq` | Free/static __stdcall math helper (ret 0x14, no ECX) called by ZapSpawn traffic clearance check 0x007BE870. |
| 51 | `0x007BDEA0` | `0x3BDEA0` | 37 | `__thiscall` | `dsf_ZapSpawnController` | `ZapSpawnController_IsZapSpawnActive` | Called via PlayerZapController thunk 0x007CC3C0 (add ecx, 0xB0C; jmp 0x007BDEA0). |
| 52 | `0x007BDED0` | `0x3BDED0` | 170 | `__thiscall` | `dsf_ZapSpawnController` | `ZapSpawnController_InvokeLuaStartZap` | Invokes global Lua callback zapSpawnStartZap({ GameVehicle = gv, localID = this->owner_player_zap->local_id (+0xED8) }) via g_lua_State (0x0122B498) and protected call 0x005E4760. |
| 53 | `0x007BDF80` | `0x3BDF80` | 543 | `__stdcall` | `dsf_ZapSpawnController` | `ZapSpawn_BuildOrthonormalBasisFromForward` | Free/static __stdcall math helper (ret 0x18, no ECX) called by 0x007BE1A0 to build a 4x4 vehicle spawn orientation matrix. |

---

## Complete `dsf_PlayerZapController` Embedded Sub-Object Map (from `0x007CD010` / `0x007CCCD0`, stride `0xEE4`)

| Offset | Size | Ctor | Dtor | Sub-Object / Field |
|---|---:|---|---|---|
| `+0x000` | `0x004` | inline (`0x00E2E904`) | inline | `vftable` |
| `+0x004` | `0x0C0` | `0x007B7CC0` | `0x007B7B90` | Sub-object `+0x004` (road/camera state; `vec4f` at `+0x64`, road query params `+0x5C..+0x88`) |
| `+0x0C4` | `0x044` | `0x007BA440` | `0x007BA970` | `dsf_ZapInputController` (`0x007BA2D0`/`0x007BA2E0`/`0x007BA410`) |
| `+0x108` | `0x230` | `0x007CD420` | inline+`0x007B6E40` | Sub-object `+0x108` (contains `zap_mode_state` at `+0x18C`) |
| `+0x338` | `0x02C` | inline (`0x00E2E3D0`) | `0x007C2830` | `dsf_ZapTargetSelector` |
| `+0x364` | `0x038` | `0x007C18C0` | `0x007C2110` | `dsf_PlayerZapTransitionMgr` (`state` at `+0x378`) |
| `+0x39C` | `0x030` | `0x007BAA20` | `0x007BAAB0` | **`dsf_PlayerZapState`** (`current_level +0x3B0`, `requested_level +0x3B4`, `transition_progress +0x3C4`) |
| `+0x3CC` | `0x088` | `0x007C0080` | `0x007C0160` | `dsf_ZapCameraMovementCtrl` (`approach_velocity +0x420`, **Audit A1-15 `float` `+0x430/+0x434`**) |
| `+0x454` | `0x0F0` | `0x007B8BC0` | `0x007B8EF0` | `dsf_ZapVisualController` (`+0x51C`, `+0x520`) |
| `+0x544` | `0x028` | `0x007AD2E0` | `0x007AD310` | `dsf_ZapCallbackMgr` (`0x007AD320/3A0/3F0/450/510`) |
| `+0x56C` | `0x03C` | `0x007B5FC0` | `0x007B6010` | Sub-object `+0x56C` (`current_height_590`, `max_height_594`, `reticle_active_598`, `+0x599`) |
| `+0x5A8` | `0x030` | `0x007B6620` | `0x007B6640` | Sub-object `+0x5A8` (zoom/height controller, `0x007B6970`) |
| `+0x5D8` | `0x024` | `0x007B6DC0` | `0x007B6D10` | Sub-object `+0x5D8` (`timer_5ec`, `timer_5f0`) |
| **`+0x5FC`** | **`0x4E4`** | **`0x007BBC90`** | **`0x007BB910`** | **`dsf_ZapVehicleListMgr`** (**Audit A1-14 RESOLVED**; `mission_audio_preview_range_sq +0xAD8`, `all_vehicles_locked_by_default +0xADC`) |
| **`+0xAE0`** | **`0x02C`** | **`0x007BD900`** | **`0x007BD960`** | **`dsf_ZapTimeController`** |
| **`+0xB0C`** | **`0x02C`** | **`0x007BE3C0`** | **`0x007BE780`** | **`dsf_ZapSpawnController`** |
| `+0xB38` | `0x020` | `0x007B6E50` | `0x007B6E80` | Sub-object `+0xB38` |
| **`+0xB58`** | **`0x380`** | **`0x007CD320`** | (POD) | **`dsf_ZapSettings`** (`levels[9] +0xB58..+0xE4B`, `leave_level0_param +0xEB8`, `owner_player_zap +0xEC4`, `boost_* +0xEC8..+0xED4`) |
| `+0xED8` | `0x004` | inline | — | `int32_t local_id` |
| `+0xEDC` | `0x004` | inline | — | `ptr32_t zap_camera` |
| `+0xEE0` | `0x004` | inline | — | `bool8_t flag_ee0` + 3-byte pad -> total stride **`0xEE4`** |

---

## Newly Verified Struct Layouts & Fields

| Struct | Offset | Size | Type | Field | Notes |
|---|---|---:|---|---|---|
| `dsf_ZapComponentBase` | `0x0` | `0x4` | `ptr32_t` | `vftable` | Base vtable 0x00E2DDD0 (slots: +0x00 Initialize(owner), +0x04 scalar_deleting_dtor(flags), +0x08 SetEnabled(bool)=0x007B5340, +0x0C Update()). |
| `dsf_ZapComponentBase` | `0x4` | `0x4` | `dsf_PlayerZapController *` | `owner_player_zap` | Back-pointer to owning dsf_PlayerZapController, initialized to 0 in ctor and set by vtable slot 0 Initialize(owner). |
| `dsf_ZapComponentBase` | `0x8` | `0x1` | `bool8_t` | `enabled` | Enable flag toggled by ZapComponentBase_SetEnabled (0x007B5340). |
| `dsf_ZapComponentBase` | `0xC` | `0x4` | `uint32_t` | `update_counter` | Frame cadence counter (init 1; reset to update_period in SetEnabled 0x007B5340). |
| `dsf_ZapComponentBase` | `0x10` | `0x4` | `uint32_t` | `update_period` | Frame update cadence divisor (init 1). |
| `dsf_PlayerZapState` | `0x14` | `0x4` | `int32_t` | `current_level` | Current active ZapLevel (0..8; init DAT_00F2DD88=7 in ctor 0x007BAA20). Maps to PlayerZapController+0x3B0. |
| `dsf_PlayerZapState` | `0x18` | `0x4` | `int32_t` | `requested_level` | Target/requested ZapLevel (0..8; init 7 in ctor 0x007BAA20). Maps to PlayerZapController+0x3B4. |
| `dsf_PlayerZapState` | `0x1C` | `0x4` | `int32_t` | `level_1c` | ZapLevel field initialized to DAT_00F2DD88 (7) in PlayerZapState_Ctor (0x007BAA20). Maps to PlayerZapController+0x3B8. |
| `dsf_PlayerZapState` | `0x20` | `0x4` | `float` | `camera_level_float` | Continuous altitude-interpolated Zap level float (init 1.0f in ctor 0x007BAA20; updated by 0x007BB3D0, 0x007BAD80, 0x007BAE30). Maps to PlayerZapController+0x3BC. |
| `dsf_PlayerZapState` | `0x24` | `0x4` | `int32_t` | `committed_level` | Last notified ZapLevel (init DAT_00F2DD78=3 in ctor 0x007BAA20; compared against requested_level in Update 0x007BB810 to fire OnLevelChanged 0x007AD320). Maps to PlayerZapController+0x3C0. |
| `dsf_PlayerZapState` | `0x28` | `0x4` | `float` | `transition_progress` | Normalized [0.0f..1.0f] transition progress between current_level and requested_level (init 0.0f; returned by 0x007BAAA0). Maps to PlayerZapController+0x3C4. |
| `dsf_PlayerZapState` | `0x2C` | `0x1` | `bool8_t` | `flag_2c` | Boolean flag initialized to 0 in PlayerZapState_Ctor (0x007BAA20). Maps to PlayerZapController+0x3C8. |
| `dsf_PlayerZapState` | `0x2D` | `0x1` | `bool8_t` | `override_altitude_flag` | When non-zero, PlayerZapState_UpdateTransitionMetrics (0x007BB3D0) substitutes level-1 min_height instead of camera altitude minus target Y. Maps to PlayerZapController+0x3C9. |
| `dsf_ZapVehicleListMgr` | `0x14` | `0x4` | `ptr32_t` | `vehicle_listener_vt` | Secondary IVehicleDeletionListener vtable (0x00E2E098: slot 0 thunk 0x007BC090 sub ecx,0x14; slot 1 OnVehicleDeleted 0x007BBB40). |
| `dsf_ZapVehicleListMgr` | `0x18` | `0x194` | `dsf_ZapFixedList32` | `challenge_pool_a` | FixedList<GameVehicle*, 32> of active challenge vehicles (free_head +0x18, free_count +0x1C, count +0x20, nodes[32] +0x24..+0x1A3, sentinel +0x1A4/+0x1A8). Corrects prior +0x020 start offset in ZapController.h (which skipped 8-byte free_head/free_count). |
| `dsf_ZapVehicleListMgr` | `0x1AC` | `0x194` | `dsf_ZapFixedList32` | `challenge_pool_b` | FixedList<GameVehicle*, 32> of pending mission audio-preview challenge vehicles (free_head +0x1AC, free_count +0x1B0, count +0x1B4, nodes[32] +0x1B8..+0x337, sentinel +0x338/+0x33C). Consumed by ZapVehicleListMgr_Update (0x007BBD80). |
| `dsf_ZapVehicleListMgr` | `0x340` | `0xC8` | `dsf_ZapFixedList15` | `locked_pool` | FixedList<GameVehicle*, 15> of locked vehicles (free_head +0x340, free_count +0x344, count +0x348, nodes[15] +0x34C..+0x3FF, sentinel +0x400/+0x404). |
| `dsf_ZapVehicleListMgr` | `0x408` | `0xD4` | `dsf_ZapFixedList16` | `unlocked_pool` | FixedList<GameVehicle*, 16> of unlocked whitelist vehicles (free_head +0x408, free_count +0x40C, count +0x410, nodes[16] +0x414..+0x4D3, sentinel +0x4D4/+0x4D8). |
| `dsf_ZapVehicleListMgr` | `0x4DC` | `0x4` | `float` | `mission_audio_preview_range_sq` | Squared distance threshold (init 10000.0f = 100m^2) compared in ZapVehicleListMgr_Update (0x007BBD80) before popping closest challenge_pool_b vehicle and firing Lua activeChallenges.triggerMissionAudioPreview. Maps to PlayerZapController+0xAD8. |
| `dsf_ZapVehicleListMgr` | `0x4E0` | `0x1` | `bool8_t` | `all_vehicles_locked_by_default` | Global lock default flag (init 0; read by 0x007BB8F0, written by 0x007BB900). Maps to PlayerZapController+0xADC (0x5FC + 0x4E0 = 0xADC), resolving Audit A1-14. |
| `dsf_ZapLevelSettings` | `0x0` | `0x4` | `float` | `cam_altitude_param_00` | Level float +0x00 (defaults: 1, 6, 75, 380, 2000, 6000 for levels 0..5). Maps to PlayerZapController+0xB58. |
| `dsf_ZapLevelSettings` | `0x4` | `0x4` | `float` | `cam_param_04` | Level float +0x04 (defaults: 1.0, 0.0125, 0.0125, 0.06, 0.07, 0.08). |
| `dsf_ZapLevelSettings` | `0x8` | `0x4` | `float` | `cam_param_08` | Level float +0x08 (default 0.2f for all levels). |
| `dsf_ZapLevelSettings` | `0xC` | `0x4` | `float` | `transition_time_0c` | Level float +0x0C (defaults: 1.0, 0.5, 0.5, 0.5, 2.0, 2.0; 0.01 for level 8). |
| `dsf_ZapLevelSettings` | `0x10` | `0x4` | `float` | `transition_time_10` | Level float +0x10 (defaults: 1.0, 1.0, 1.0, 2.0, 1.0, 1.0; 0.01 for level 8). |
| `dsf_ZapLevelSettings` | `0x14` | `0x4` | `float` | `transition_time_14` | Level float +0x14 (defaults: 1.0, 0.5, 0.5, 0.5, 2.0, 2.0; 0.01 for level 7). |
| `dsf_ZapLevelSettings` | `0x18` | `0x4` | `float` | `transition_time_18` | Level float +0x18 (defaults: 1.0, 0.3, 1.0, 1.0, 2.0, 2.0; 0.01 for level 7). |
| `dsf_ZapLevelSettings` | `0x1C` | `0x4` | `float` | `pitch_angle_rad` | Camera pitch angle in radians (defaults: pi/2, pi/2, 1.309=75deg, 1.134=65deg, 1.309=75deg, 1.222=70deg). Interpolated by 0x007BC2D0. Maps to PlayerZapController+0xB74 (previously misidentified as levels[0]+0x00 fov_deg). |
| `dsf_ZapLevelSettings` | `0x20` | `0x1` | `bool8_t` | `is_locked_or_skipped` | When == 1, StepRequestedLevelUp (0x007BAAE0) and StepRequestedLevelDown (0x007BAC40) skip over this level (default 0). Maps to PlayerZapController+0xB78. |
| `dsf_ZapLevelSettings` | `0x21` | `0x1` | `bool8_t` | `flag_21` | Level flag +0x21 (default 1 for level 1, 0 for all others). |
| `dsf_ZapLevelSettings` | `0x22` | `0x1` | `bool8_t` | `flag_22` | Level flag +0x22 (default 1 for level 1, 0 for all others). |
| `dsf_ZapLevelSettings` | `0x23` | `0x1` | `bool8_t` | `flag_23` | Level flag +0x23 (default 1 for levels 2, 3, 4; 0 for levels 0, 1, 5). |
| `dsf_ZapLevelSettings` | `0x24` | `0x4` | `float` | `min_height` | Base camera altitude in meters (defaults: 1, 6, 75, 380, 2000, 3500, 75, 380, 1). Interpolated by 0x007BC0A0, bracketed in 0x007BB3D0, snapped in 0x007BAFF0. Maps to PlayerZapController+0xB7C. |
| `dsf_ZapLevelSettings` | `0x28` | `0x4` | `float` | `target_height` | Secondary camera height / zoom ceiling parameter (defaults: 5, 25, 30, 100, 835.073, 3100, 30, 100, 5). Written to zap_camera+0x4BC in 0x007BAFF0. Maps to PlayerZapController+0xB80. |
| `dsf_ZapLevelSettings` | `0x2C` | `0x4` | `float` | `pan_speed` | Horizontal Zap camera pan speed (defaults: 1, 44.44, 52.78, 71.11, 555.56, 1805.56, 71.11, 71.11, 71.11). Interpolated by 0x007BC110 for 0x007BF900/0x007C0180. Maps to PlayerZapController+0xB84. |
| `dsf_ZapLevelSettings` | `0x30` | `0x4` | `float` | `fov_or_spool_30` | Level float +0x30 (default 71.5264f = 0x428F0D84 for all levels). Maps to PlayerZapController+0xB88. |
| `dsf_ZapLevelSettings` | `0x34` | `0x4` | `float` | `zoom_rate_34` | Camera zoom/height rate A (defaults: 0.15, 0.12, 0.12, 0.12, 0.12, 0, 0, 0, 0). Interpolated by 0x007BC180 for 0x007B6970. Maps to PlayerZapController+0xB8C. |
| `dsf_ZapLevelSettings` | `0x38` | `0x4` | `float` | `zoom_rate_38` | Camera zoom/height rate B (defaults: 0.2, 0.12, 0.12, 0.12, 0.12, 0.12, 0, 0, 0). Interpolated by 0x007BC1F0 for 0x007B6970. Maps to PlayerZapController+0xB90. |
| `dsf_ZapLevelSettings` | `0x3C` | `0x4` | `float` | `range_3c` | Per-level range/distance threshold (defaults: 400, 400, 400, 3000, 8000, 20000, 400, 3000, 400). Interpolated by 0x007BC260. Maps to PlayerZapController+0xB94. |
| `dsf_ZapLevelSettings` | `0x40` | `0x4` | `float` | `reticle_scale` | Vehicle reticle/highlight radius scale factor (defaults: 0, 1.2, 1.4, 2.5, 0, 0, 0, 0, 0). Interpolated by 0x007BC340 and multiplied by GameVehicle radius in 0x007B91A7. Maps to PlayerZapController+0xB98. |
| `dsf_ZapLevelSettings` | `0x44` | `0x4` | `float` | `param_44` | Level float +0x44 (defaults: 0, 3.0, 3.0, 3.0, 3.0, 3.0, 0, 0, 0). Maps to PlayerZapController+0xB9C. |
| `dsf_ZapLevelSettings` | `0x48` | `0x1` | `bool8_t` | `can_select_vehicles` | Non-zero on levels 1..4 (0 on levels 0, 5, 6, 7, 8). Maps to PlayerZapController+0xBA0. |
| `dsf_ZapLevelSettings` | `0x49` | `0x1` | `bool8_t` | `flag_49` | Non-zero on levels 1..4 (0 on levels 0, 5, 6, 7, 8). Maps to PlayerZapController+0xBA1. |
| `dsf_ZapLevelSettings` | `0x4A` | `0x1` | `bool8_t` | `can_zoom_out` | Allows zooming out from this level (1 on levels 1..4; 0 on levels 0, 5, 6, 7, 8). Tested in 0x007BAAE0 and 0x007BAED0. Maps to PlayerZapController+0xBA2. |
| `dsf_ZapLevelSettings` | `0x4B` | `0x1` | `bool8_t` | `can_zoom_in` | Allows zooming in from this level (1 on levels 2..5; 0 on levels 0, 1, 6, 7, 8). Tested in 0x007BAC40 and 0x007BAED0. Maps to PlayerZapController+0xBA3. |
| `dsf_ZapLevelSettings` | `0x4C` | `0x1` | `bool8_t` | `flag_4c` | Level flag +0x4C (1 only on level 1; 0 on all others). Maps to PlayerZapController+0xBA4. |
| `dsf_ZapLevelSettings` | `0x4D` | `0x1` | `bool8_t` | `flag_4d` | Level flag +0x4D (1 only on level 1; 0 on all others). Maps to PlayerZapController+0xBA5. |
| `dsf_ZapLevelSettings` | `0x4E` | `0x1` | `bool8_t` | `can_adjust_zoom_4e` | Level flag +0x4E (default 1 on all levels; tested in 0x007B6A9C before reading analog zoom input). Maps to PlayerZapController+0xBA6. |
| `dsf_ZapLevelSettings` | `0x4F` | `0x1` | `bool8_t` | `is_topdown_or_special_4f` | Level flag +0x4F (1 on levels 5, 6, 7, 8; 0 on levels 0..4). Maps to PlayerZapController+0xBA7. |
| `dsf_ZapLevelSettings` | `0x50` | `0x1` | `bool8_t` | `flag_50` | Level flag +0x50 (1 on levels 1 and 2; 0 on all others). Maps to PlayerZapController+0xBA8. |
| `dsf_ZapSettings` | `0x0` | `0x2F4` | `dsf_ZapLevelSettings[9]` | `levels` | Array of 9 per-level settings entries (stride 0x54, total 0x2F4 bytes: +0x000..+0x2F3). Embedded at PlayerZapController+0xB58..+0xE4B. |
| `dsf_ZapSettings` | `0x2F4` | `0x4` | `float` | `param_2f4` | Scalar float tuning parameter initialized to 15.0f in ZapSettings_Initialize (0x007BD820). |
| `dsf_ZapSettings` | `0x2F8` | `0x4` | `float` | `param_2f8` | Scalar float tuning parameter initialized to 30.0f in ZapSettings_Initialize (0x007BD820). |
| `dsf_ZapSettings` | `0x304` | `0x4` | `float` | `param_304` | Scalar float tuning parameter initialized to 2.0f in ZapSettings_Initialize (0x007BD820). |
| `dsf_ZapSettings` | `0x308` | `0x4` | `float` | `param_308` | Scalar float tuning parameter initialized to 10.0f in ZapSettings_Initialize (0x007BD820). |
| `dsf_ZapSettings` | `0x30C` | `0x4` | `float` | `param_30c` | Scalar float tuning parameter initialized to 0.05f in ZapSettings_Initialize (0x007BD820). |
| `dsf_ZapSettings` | `0x310` | `0x4` | `float` | `param_310` | Scalar float tuning parameter initialized to 1.7f in ZapSettings_Initialize (0x007BD820). |
| `dsf_ZapSettings` | `0x314` | `0x4` | `float` | `param_314` | Scalar float tuning parameter initialized to 0.1f in ZapSettings_Initialize (0x007BD820). |
| `dsf_ZapSettings` | `0x318` | `0x4` | `float` | `param_318` | Scalar float tuning parameter initialized to 20.0f in ZapSettings_Initialize (0x007BD820). |
| `dsf_ZapSettings` | `0x31C` | `0x1` | `bool8_t` | `flag_31c` | Flag initialized to 0 in ZapSettings_Initialize (0x007BD820). |
| `dsf_ZapSettings` | `0x360` | `0x4` | `float` | `leave_level0_param` | Initialized to 0.15f (0x3E19999A) in 0x007BC3B0 (and 1.0f in ctor 0x007CD320). Maps to PlayerZapController+0xEB8 (leave_level0_param_eb8). |
| `dsf_ZapSettings` | `0x364` | `0x4` | `float` | `param_364` | Initialized to 0.5f (0x3F000000) in 0x007BC3B0 and ctor 0x007CD320. Maps to PlayerZapController+0xEBC. |
| `dsf_ZapSettings` | `0x368` | `0x4` | `float` | `angle_rate_clamp` | Initialized to 2.0e9f (0x4EEE6B28) in 0x007BC3B0 and ctor 0x007CD320. Maps to PlayerZapController+0xEC0. |
| `dsf_ZapSettings` | `0x36C` | `0x4` | `dsf_PlayerZapController *` | `owner_player_zap` | Owner back-pointer set by ZapSettings_Initialize (0x007BD820) and dereferenced by all 7 ZapSettings_GetInterpolated* methods (0x007BC0A0..0x007BC340). Maps to PlayerZapController+0xEC4 (previously _pad_EC4). |
| `dsf_ZapSettings` | `0x370` | `0x4` | `float` | `boost_vel_scale` | Initialized to 0.3f in 0x007BD820. Maps to PlayerZapController+0xEC8. |
| `dsf_ZapSettings` | `0x374` | `0x4` | `float` | `boost_vel_factor` | Initialized to 0.7f in 0x007BD820. Maps to PlayerZapController+0xECC. |
| `dsf_ZapSettings` | `0x378` | `0x4` | `float` | `boost_dot_min` | Initialized to 0.643f in 0x007BD820. Maps to PlayerZapController+0xED0. |
| `dsf_ZapSettings` | `0x37C` | `0x4` | `float` | `boost_dot_gain` | Initialized to 4.48f in 0x007BD820. Maps to PlayerZapController+0xED4. |
| `dsf_ZapTimeController` | `0x14` | `0x4` | `float` | `slow_motion_multiplier` | Slow-motion simulation speed multiplier during Shift (init 1.0f in ctor 0x007BD900). |
| `dsf_ZapTimeController` | `0x18` | `0x4` | `float` | `desired_sim_speed` | Target simulation speed computed each frame in ZapTimeController_Update (init 1.0f). |
| `dsf_ZapTimeController` | `0x1C` | `0x4` | `float` | `applied_sim_speed` | Last simulation speed passed to Sim_SetSpeed (init 1.0f). |
| `dsf_ZapTimeController` | `0x20` | `0x4` | `float` | `param_20` | Float initialized to 2.0f (0x40000000) in ZapTimeController_Ctor (0x007BD900). |
| `dsf_ZapTimeController` | `0x24` | `0x4` | `int32_t` | `saved_level_24` | ZapLevel initialized to ZapLevel_Zero (0) in ZapTimeController_Ctor (0x007BD900). |
| `dsf_ZapTimeController` | `0x28` | `0x1` | `bool8_t` | `time_control_disabled` | When non-zero, ZapTimeController_Update and ApplySpeed do not alter simulation speed (init 0; written by 0x007BD9C0). |
| `dsf_ZapTimeController` | `0x29` | `0x1` | `bool8_t` | `force_apply_speed` | One-shot dirty flag set by 0x007BD9C0 when re-enabling time control to force a Sim_SetSpeed call. |
| `dsf_ZapTimeController` | `0x2A` | `0x1` | `bool8_t` | `force_slow_mo_at_level0` | When non-zero, maintains slow_motion_multiplier even while at ZapLevel_Zero. |
| `dsf_ZapSpawnController` | `0x14` | `0x1` | `bool8_t` | `flag_14` | Boolean flag initialized to 0 in ZapSpawnController_Ctor (0x007BE3C0). |
| `dsf_ZapSpawnController` | `0x15` | `0x1` | `bool8_t` | `spawn_in_progress` | Non-zero while a Zap-Spawn operation is active (init 0 in 0x007BE3C0; tested in 0x007BDEA0). |
| `dsf_ZapSpawnController` | `0x18` | `0x4` | `float` | `spawn_param_18` | Float initialized to 0.25f (0x00DD6A18) in ZapSpawnController_Ctor (0x007BE3C0). |
| `dsf_ZapSpawnController` | `0x1C` | `0x4` | `float` | `spawn_timer_1c` | Float initialized to 0.0f in ZapSpawnController_Ctor (0x007BE3C0). |
| `dsf_ZapSpawnController` | `0x28` | `0x4` | `ptr32_t` | `spawn_ptr_28` | Pointer initialized to NULL in ZapSpawnController_Ctor (0x007BE3C0). |
| `dsf_PlayerZapController` | `0x364` | `0x38` | `dsf_PlayerZapTransitionMgr` | `transition_mgr` | Embedded dsf_PlayerZapTransitionMgr constructed by 0x007C18C0 and destroyed by 0x007C2110 (+0x364..+0x39B; state at +0x378). |
| `dsf_PlayerZapController` | `0x39C` | `0x30` | `dsf_PlayerZapState` | `zap_state` | Embedded dsf_PlayerZapState constructed by 0x007BAA20 and destroyed by 0x007BAAB0 (+0x39C..+0x3CB: current_level=+0x3B0, requested_level=+0x3B4, camera_level_float=+0x3BC, committed_level=+0x3C0, transition_progress=+0x3C4). |
| `dsf_PlayerZapController` | `0x3CC` | `0x88` | `dsf_ZapCameraMovementCtrl` | `camera_movement_ctrl` | Embedded camera/movement sub-object constructed by 0x007C0080 and destroyed by 0x007C0160 (+0x3CC..+0x453; contains +0x420 approach_velocity and +0x430/+0x434 floats). |
| `dsf_PlayerZapController` | `0x430` | `0x4` | `float` | `camera_height_param_430` | Audit A1-15 RESOLVED: confirmed float (SubObj_3CC+0x64). Written via x87 FPU 'fld dword ptr [ecx+0x68]; fstp dword ptr [ecx+0x64]' in 0x007C0010 from +0x434. |
| `dsf_PlayerZapController` | `0x434` | `0x4` | `float` | `camera_height_param_434` | Audit A1-15 RESOLVED: confirmed float (SubObj_3CC+0x68). Written via SSE 'movss xmm0, [esp+4]; movss [ecx+0x68], xmm0' in 0x007C0010 from vec4f.y at owner+0x68 (SubObj_004+0x64). |
| `dsf_PlayerZapController` | `0x454` | `0xF0` | `dsf_ZapVisualController` | `visual_controller` | Embedded ZapVisualController constructed by 0x007B8BC0 and destroyed by 0x007B8EF0 (+0x454..+0x543; contains +0x51C and +0x520). |
| `dsf_PlayerZapController` | `0x544` | `0x28` | `dsf_ZapCallbackMgr` | `callback_mgr` | Embedded ZapCallbackMgr constructed by 0x007AD2E0 and destroyed by 0x007AD310 (+0x544..+0x56B; methods 0x007AD320/3A0/3F0/450/510). |
| `dsf_PlayerZapController` | `0x5FC` | `0x4E4` | `dsf_ZapVehicleListMgr` | `vehicle_lists` | Audit A1-14 RESOLVED: exact embedding offset is +0x5FC (NOT +0x5F4), size 0x4E4 (+0x5FC..+0xADF), touching +0xAE0. Proved by PlayerZapController_Ctor (0x007CD0FC lea ecx,[esi+0x5fc]), Dtor (0x007CCD08), and all 10 thunks 0x007CBE60..0x007CBF90 (add ecx, 0x5fc). Contains all_vehicles_locked_by_default at +0x4E0 (= PlayerZapController+0xADC). |
| `dsf_PlayerZapController` | `0xAE0` | `0x2C` | `dsf_ZapTimeController` | `time_controller` | Embedded dsf_ZapTimeController (+0xAE0..+0xB0B, size 0x2C; corrects prior hud_element_ae0_vtbl label in ZapController.h). Constructed by 0x007BD900, destroyed by 0x007BD960. |
| `dsf_PlayerZapController` | `0xB0C` | `0x2C` | `dsf_ZapSpawnController` | `spawn_controller` | Embedded dsf_ZapSpawnController (+0xB0C..+0xB37, size 0x2C; corrects prior online_controller_b_vtbl label in ZapController.h). Constructed by 0x007BE3C0, destroyed by 0x007BE780. |
| `dsf_PlayerZapController` | `0xB58` | `0x380` | `dsf_ZapSettings` | `settings` | Embedded dsf_ZapSettings (+0xB58..+0xED7, size 0x380; corrects prior levels[9] base offset +0xB74). Contains levels[9] (+0xB58..+0xE4B), leave_level0_param (+0xEB8), angle_rate_clamp (+0xEC0), owner_player_zap (+0xEC4), and boost params (+0xEC8..+0xED4). |

---

## Verified Globals & Vtables

| VA | RVA | Section | Type | Name | Notes |
|---|---|---|---|---|---|
| `0x014373F8` | `0x10373F8` | `.bss` | `const int32_t` | `ZapLevel_Zero` | ZapLevel enum constant 0 (in-car / driving level). |
| `0x00F2DD70` | `0xB2DD70` | `.data` | `const int32_t` | `g_ZapLevel_One` | ZapLevel enum constant 1 (lowest Shift level; verified u32=1 in Driver.exe .data). |
| `0x00F2DD74` | `0xB2DD74` | `.data` | `const int32_t` | `g_ZapLevel_Two` | ZapLevel enum constant 2 (verified u32=2 in Driver.exe .data). |
| `0x00F2DD78` | `0xB2DD78` | `.data` | `const int32_t` | `g_ZapLevel_Three` | ZapLevel enum constant 3 (verified u32=3 in Driver.exe .data). |
| `0x00F2DD7C` | `0xB2DD7C` | `.data` | `const int32_t` | `g_ZapLevel_Four` | ZapLevel enum constant 4 (verified u32=4 in Driver.exe .data). |
| `0x00F2DD80` | `0xB2DD80` | `.data` | `const int32_t` | `g_ZapLevel_Five` | ZapLevel enum constant 5 (highest normal Shift / top-down level; upper bound of [0..5] range checks; verified u32=5 in Driver.exe .data). |
| `0x00F2DD84` | `0xB2DD84` | `.data` | `const int32_t` | `g_ZapLevel_Six` | ZapLevel enum constant 6 (special level cloned from level 2; verified u32=6 in Driver.exe .data). |
| `0x00F2DD88` | `0xB2DD88` | `.data` | `const int32_t` | `g_ZapLevel_Seven` | ZapLevel enum constant 7 (special level cloned from level 3; default ctor initial level; verified u32=7 in Driver.exe .data). |
| `0x00F2DD8C` | `0xB2DD8C` | `.data` | `const int32_t` | `g_ZapLevel_Eight` | ZapLevel enum constant 8 (special level cloned from level 0; verified u32=8 in Driver.exe .data). |
| `0x00F2E5B0` | `0xB2E5B0` | `.data` | `const float` | `g_ZapLevelSettleEpsilon` | Float tolerance 0.1f (0x3DCCCCCD) used in PlayerZapState_UpdateTransitionMetrics (0x007BB3D0) fast-settle check. |
| `0x00F2E5B4` | `0xB2E5B4` | `.data` | `const float` | `g_ZapLevel0FastSettleMax` | Float threshold 1.1f (0x3F8CCCCD) used in PlayerZapState_UpdateTransitionMetrics (0x007BB3D0) to fast-settle level 0. |
| `0x00F2E7B4` | `0xB2E7B4` | `.data` | `const float` | `g_ZapSpawnRoadSnapRadius` | Float road-snap search radius 2.5f (0x40200000) passed to road query 0x007DD9C0 by ZapSpawnController_IsTargetNearValidRoad (0x007BDBB0). |
| `0x00E2E038` | `0xA2E038` | `.rdata` | `void *[4]` | `vftable_PlayerZapState` | dsf_PlayerZapState vtable: [0]=0x007BAAC0 (Init), [1]=0x007BB850 (ScalarDtor), [2]=0x007B5340 (SetEnabled), [3]=0x007BB810 (Update). |
| `0x00E2E088` | `0xA2E088` | `.rdata` | `void *[4]` | `vftable_ZapVehicleListMgr` | dsf_ZapVehicleListMgr primary vtable: [0]=0x007BB9C0 (Init), [1]=0x007BC070 (ScalarDtor), [2]=0x007B5340 (SetEnabled), [3]=0x007BBF60 (->0x007BBD80 Update). |
| `0x00E2E098` | `0xA2E098` | `.rdata` | `void *[2]` | `vftable_ZapVehicleListMgr_IVehicleDeletionListener` | dsf_ZapVehicleListMgr secondary IVehicleDeletionListener vtable at +0x14: [0]=0x007BC090 (sub ecx,0x14 -> ScalarDtor), [1]=0x007BBB40 (OnVehicleDeleted). |
| `0x00E2E194` | `0xA2E194` | `.rdata` | `void *[4]` | `vftable_ZapTimeController` | dsf_ZapTimeController vtable: [0]=0x007BD9B0 (Init), [1]=0x007BDB70 (ScalarDtor), [2]=0x007B5340 (SetEnabled), [3]=0x007BDA60 (Update). |
| `0x00E2E204` | `0xA2E204` | `.rdata` | `void *[6]` | `vftable_ZapSpawnController` | dsf_ZapSpawnController vtable: [0]=0x009275C0, [1]=0x007BF850, [2]=0x007B5340, [3]=0x007BEE90 (Update), [4]=0x007BDBA0, [5]=0x007BDBB0 (IsTargetNearValidRoad). |


---

# Campaign C — Band 3B Report: Zap / Shift Core Part 2 (`0x007BE1A0–0x007C3630`)

**Target:** `Driver.exe` PC 1.04 (ImageBase `0x00400000`)  
**Scope:** 100% exhaustive static closure of all **53 functions** in `work/band3/zap_part2.c` (`work/band3/b3b_vas.txt`).  
**Machine-Readable Findings:** `work/band3/b3b_findings.json`  
**Reference Sources:** [ZapController.h](../types/include/ZapController.h), [functions.jsonl](../symbols/functions.jsonl), `work/band3/zap_part1.c`, `work/band3/zap_part3.c`, and direct Capstone x86 / `.rdata` / `.data` verification on `Driver.exe`.

---

## 1. Key Architectural Discoveries

1. **Complete `0xEE4`-Byte `dsf_PlayerZapController` Embedded Component Map (Proven via `0x007CD010` / `0x007CCCD0`):**
   Every embedded sub-object in `dsf_PlayerZapController` derives from a common **`0x14`-byte `dsf_IZapComponent` base** (`{vftable +0x00, owner_player_zap +0x04, enabled +0x08, tick_countdown +0x0C, tick_interval +0x10}`, base dtor `0x007B6E40`, `SetEnabled` `0x007B5340`):
   - `+0x004..+0x0C3` (`0x0C0`B): road/camera state (`0x007B7CC0`; holds `camera_handoff_flag +0x5A`, `road_sample_y +0x68`, `current_road_segment +0x84`, `current_road_handle +0x88`)
   - `+0x0C4..+0x107` (`0x044`B): `zap_input_controller` (`0x007BA440`)
   - `+0x108..+0x337` (`0x230`B): `online_controller_a` (`0x007CD420`; holds `zap_mode_state +0x18C`, **`eligibility_block_state +0x1AC`** resolving Wave 2a's open ECX question for `0x007B18F0`, `pan_speed_multiplier +0x1BC`)
   - **`+0x338..+0x363` (`0x02C`B): `dsf_ZapTargetSelector`** (inline ctor in `0x007CD038`, dtor `0x007C2830`, vtable `0x00E2E3D0`, `IVehicleListener` `0x00E2E8FC` at `+0x14`)
   - **`+0x364..+0x39B` (`0x038`B): `dsf_PlayerZapTransitionMgr`** (ctor `0x007C18C0`, dtor `0x007C2110`, vtable `0x00E2E380`; subsumes `attached_vehicle_380` at `+0x1C` and `camera_mode_enum` / `requested_camera_mode` at `+0x24`)
   - `+0x39C..+0x3CB` (`0x030`B): `dsf_PlayerZapState` (`0x007BAA20` / `0x007BAAB0`; `+0x14..+0x24` = `+0x3B0..+0x3C0`)
   - **`+0x3CC..+0x453` (`0x088`B): `dsf_ZapCameraTargetController`** (ctor `0x007C0080`, dtor `0x007C0160`, vtable `0x00E2E2FC`, `IVehicleListener` `0x00E2E2F4` at `+0x14`; subsumes `target_pos +0x40C`, `ground_height_offset +0x41C`, `approach_velocity +0x420`, **`ground_height_current/target +0x430/+0x434`** refuting the selection-timer hypothesis, and `selection_enabled_451 +0x451`)
   - `+0x454..+0x543` (`0x0F0`B): `dsf_ZapVisualController` (`0x007B8BC0` / `0x007B8EF0`)
   - `+0x544..+0x56B` (`0x028`B): Lua transition callback dispatcher (`0x007AD2E0` / `0x007AD310` — `zap.transitionStartedCallback` `0x007AD450`, `transitionAbortedCallback` `0x007AD4B0`, `transitionCompletedCallback` `0x007AD510`)
   - `+0x56C..+0x5FB`: height/reticle (`+0x56C`), HUD (`+0x5A8`), reticle widget (`+0x5D8`)
   - **`+0x5FC..+0xADF` (`0x4E4`B): `dsf_ZapVehicleListMgr`** (`0x007BBC90` / `0x007BB910` — refines prior `+0x5F4` hypothesis; fits flush against `+0xAE0`)
   - **`+0xAE0..+0xB0B` (`0x02C`B): `dsf_ZapTimeController`** (`0x007BD900` / `0x007BD960` — refines generic `hud_element_ae0_vtbl`)
   - **`+0xB0C..+0xB37` (`0x02C`B): `dsf_ZapSpawnValidator`** (`0x007BE3C0` / `0x007BE780`, vtable `0x00E2E204` — refines generic `online_controller_b_vtbl`; manages multiplayer Zap-spawn markers `0x109`/`0x10A` and `zapSpawnFailed` checks)
   - `+0xB38..+0xB57` (`0x020`B): auxiliary `IZapComponent` (`0x007B6E50` / `0x007B6E80`, contains `pan_damping_override_flag +0xB4C`)
   - `+0xB58..+0xED7`: Zap level & targeting settings block (`0x007CD320`, containing `levels[9]` at `+0xB74`, `selector_range_table +0xE4C`, `max_road_snap_dist +0xE70`, `leave_level0_param_eb8 +0xEB8`, boost curves `+0xEC0..+0xED4`)
   - `+0xED8`: `local_id`, `+0xEDC`: `zap_camera`, `+0xEE0`: `flag_ee0`.

2. **Six-Class `dsf_IZapTransitionTask` Hierarchy in Shared `ObjectPool(0x2A)`:**
   `PlayerZapTransition_CreateSimpleEnterLevel0Task` (`0x007C1DD0`) revealed a **6th** `IZapTransitionTask` ClassFactory ID (`0xBD`) alongside `0xBE..0xC2`. Static `.CRT$XCU` initializers prove all 6 share **`ObjectPool 0x2A`** (refcounted by `DAT_01437DBC`, capacity 2 for P1/P2 in `0x007C18C0`/`0x007C2110`; `ClassFactory_ClassOf == 0x5B` is the 91-pool non-pooled heap sentinel):
   - `0xBD` (`0x98`B, factory `0x007CB960`, vtable `0x00E2E884`): Base `EnterLevel0` task (instantiated by unreferenced `0x007C1DD0`).
   - `0xBE` (`0x0C`B, factory `0x007C6610`): `Standard` aerial level-to-level task (`0x007C1F00`).
   - `0xBF` (`0x18`B, factory `0x007C58A0`): `LeaveLevel0` task (`0x007C1F40`).
   - `0xC0` (`0x10`B, factory `0x007C69D0`, vtable `0x00E2E73C`): `EnterLevel5` city-map task (`0x007C1FE0`).
   - `0xC1` (`0x14`B, factory `0x007C5C70`, vtable `0x00E2E630`): `LeaveLevel5` city-map task (`0x007C1FA0`).
   - `0xC2` (`0xDC`B, factory `0x007CA530`, vtable `0x00E2E810`): Full `EnterLevel0` / Shift-in & point-tracking task (`0x007C2020`, `0x007C1E70`), extending `0xBD` with spooling/streaming wait and rapid-zap logic.

3. **Spooling & Streaming Triggers During Shift:**
   - **Direct inside Band 3B (`0x007BE1A0–0x007C3630`):** `0` direct calls to `spoolsystem` (`Engine+0x210`) or `VehicleLodSpooler`.
   - **Transitive triggers orchestrated by Band 3B's `PlayerZapTransitionMgr`:**
     1. `0x007C2020` (`CreateEnterLevel0Task`) & `0x007C1E70` (`zapTransitionToPointTracking`) → `0x007C8870`: checks `spoolsystem_IsLocationResident` (`0x0059F3A0`), shifts streaming focus with `spoolsystem_SetNonSimSpoolCentre(local_id, 1)` (`0x0059F360`) and `spoolsystem_SetSpoolCentreAttachment(target_gv, local_id)` (`0x0059F2E0`), and polls residency (`0x007C84E0` → `0x0059F450`).
     2. `0x007C2140` (`PlayerZapTransition_Dispatch`) → `0x007AD3A0` → `ZapTransition_OnArriveLevel0` (`0x007C4B70`): calls `VehicleLodSpooler_RequestVehicle(model_id, 0, local_id)` (`0x005A8690`) and restores ground spool radius (`0x0059F2A0(DAT_00F2ED14, local_id)`).
     3. `0x007C18A0` (`setZapTransitionTargetPoint`) → `active_task->vt[+0x1C]` & `0x007C24C0` (`Update`) → `active_task->vt[+0x20]` (`0x007C6D20`) / `vt[+0x14]` (`0x007C7940`): updates `SetSpoolCentreAttachment` / `VehicleLodSpooler_RequestVehicle` dynamically and clears `SetNonSimSpoolCentre(local_id, 0)` on completion or abort.

4. **Target Selection Mechanics & Compiler-Split Function Discovery:**
   - **2-Second CityLock Predictive Exit Gate (`0x007C2D90`):** Rejects not only vehicles already outside CityLock (`dist <= 0`), but also any moving vehicle heading toward the nearest CityLock polygon edge (`0x007D15A0` backed by `LineSegmentQuery` `0x007C12E0`/`0x007C1580`) with time-to-boundary `(dist / dot) / speed <= 2.0s`.
   - **Viewport & Underpass Cutoff (`0x007C2FB0`):** Rejects vehicles above `zap_camera.y + 1.0m`, below `target_pos.y - ground_height_offset - 3.0m`, or outside projected `[0,1]x[0,1]` screen bounds (`Engine+0x3B8`).
   - **`0x007C3530` + `0x007C3550` Compiler-Aligned Hot/Cold Split:** Disassembly confirms `0x007C3550` is the 16-byte-aligned non-null-camera continuation block of `0x007C3530` (`ZapTargetSelector_PickVehicleByCameraRay`), sharing its `0x30`-byte stack frame, `EDI=this`, and `ret 8` epilogue.
   - **`ZapTargetSelector_IsVehicleZappable` (`0x007C3390`) Complete 10-Predicate Closure:** Confirmed Predicate #4 tests `owner+0x108` (`owner+0x1AC == 0` via `0x007B18F0`) and Predicate #10 queries **`Engine->orphanage_manager` (`+0x148`, slot `0x52`)** `vt+0x0C(gv) == 0`.

---

## 2. Exhaustive Table of All 53 Band 3B Functions

| # | VA | RVA | Size | Name | Signature | Summary |
|---:|---|---|---:|---|---|---|
| 1 | `0x007BE1A0` | `0x3BE1A0` | 540 | `ZapSpawnMarker_BuildOrientedTransform` | `dsf_mat44f * __cdecl ZapSpawnMarker_BuildOrientedTransform(dsf_mat44f *out_mat, const dsf_vec4f *pos, float dir_x, float dir_y, float dir_z, float dir_w, const dsf_vec4f *scale)` | Constructs a 4x4 world transform for a Zap spawn world marker: normalizes direction (0x0040B760), builds orthonormal right/up basis (0x007BDF80), applies non-uniform diagonal scale (0x005C27A0 + 0x0040A5D0), and writes translation pos into row 3. Called by ZapSpawnValidator_ShowOrientedMarker (0x007BED10). |
| 2 | `0x007BE3C0` | `0x3BE3C0` | 946 | `ZapSpawnValidator_Ctor` | `dsf_ZapSpawnValidator * __thiscall ZapSpawnValidator_Ctor(dsf_ZapSpawnValidator *this)` | Constructor for embedded dsf_ZapSpawnValidator at PlayerZapController+0xB0C (size 0x2C, called by PlayerZapController_Ctor 0x007CD010). Installs vftable 0x00E2E204, initializes IZapComponent base (owner=0, enabled=0, tick_countdown=1, tick_interval=1), sets clear_delay_sec (+0x18)=0.25f (0x3E800000), resolves marker assets 0x109 and 0x10A via 0x0048FF50, and creates two world markers (0x008172E0, scale (3,10,3)) stored in valid_marker_handle (+0x20) and invalid_marker_handle (+0x24). |
| 3 | `0x007BE780` | `0x3BE780` | 70 | `ZapSpawnValidator_Dtor` | `void __thiscall ZapSpawnValidator_Dtor(dsf_ZapSpawnValidator *this)` | Non-deleting destructor for embedded dsf_ZapSpawnValidator at PlayerZapController+0xB0C (called by PlayerZapController_Dtor 0x007CCCD0). Reinstalls vftable 0x00E2E204, destroys both world markers valid_marker_handle (+0x20) and invalid_marker_handle (+0x24) via 0x008149C0(handle, 0), and invokes base IZapComponent_Dtor (0x007B6E40). |
| 4 | `0x007BE7D0` | `0x3BE7D0` | 156 | `ZapSpawnValidator_UpdateMarkerVisual` | `void __thiscall ZapSpawnValidator_UpdateMarkerVisual(dsf_ZapSpawnValidator *this, bool32_t visible, uint32_t marker_handle, dsf_vec4f pos, dsf_vec4f colour)` | Updates a Zap spawn world marker on Engine+0x764: sets visibility (0x00815050), RGBA tint (0x00814F20), world position (0x00814BB0), and resets auxiliary state (0x00816740(handle, 0)). Called by ZapSpawnValidator_ShowOrientedMarker (0x007BED10) and ZapSpawnValidator_Update (0x007BEE90). |
| 5 | `0x007BE870` | `0x3BE870` | 1173 | `ZapSpawnValidator_CanSpawnAtTarget` | `bool32_t __thiscall ZapSpawnValidator_CanSpawnAtTarget(dsf_ZapSpawnValidator *this, bool8_t emit_lua_fail)` | Multiplayer Zap-spawn clearance validator called by ZapSpawnValidator_Update (0x007BEE90 @ 0x007BF09B/0x007BF310). Checks ZapShieldZoneMgr_IsPointZappable (0x007B1090) and virtual vt+0x14() (0x007BDBB0 road-distance check). Iterates active SNVs (snv_manager+0x5030) within dist^2 < 1000.0 predicting relative closest-approach distance (0x007BDC90 < 9.0 -> reason 1), then queries nearby vehicles within 3.0m (0x008C6D10 -> reason 0). Emits CallLuaFunction("zapSpawnFailed", "b", reason) when emit_lua_fail != 0. Requires clear_delay_sec (+0x18 = 0.25s) unobstructed time on network_quazal_pulse_manager+0x0C since last_blocked_time (+0x1C) before returning 1. |
| 6 | `0x007BED10` | `0x3BED10` | 370 | `ZapSpawnValidator_ShowOrientedMarker` | `void __thiscall ZapSpawnValidator_ShowOrientedMarker(dsf_ZapSpawnValidator *this, dsf_vec4f pos, uint32_t marker_handle, dsf_vec4f colour)` | Projects active camera negated forward vector (Camera_GetMatrix+0x20, Y=0) into a unit-scale oriented marker transform via ZapSpawnMarker_BuildOrientedTransform (0x007BE1A0) and enables/updates marker_handle via ZapSpawnValidator_UpdateMarkerVisual (0x007BE7D0(1, ...)). Called by ZapSpawnValidator_Update (0x007BEE90 @ 0x007BF1B1). |
| 7 | `0x007BF850` | `0x3BF850` | 91 | `ZapSpawnValidator_ScalarDeletingDtor` | `void __thiscall ZapSpawnValidator_ScalarDeletingDtor(dsf_ZapSpawnValidator *this, uint8_t flags)` | Vftable 0x00E2E204 slot [1] (+0x04) scalar deleting destructor for dsf_ZapSpawnValidator: destroys world markers +0x20/+0x24 via 0x008149C0, runs base IZapComponent_Dtor (0x007B6E40), and frees memory via GameAllocator_Free (0x00C2875A) if (flags & 1) != 0. |
| 8 | `0x007BF8B0` | `0x3BF8B0` | 30 | `zapcontroller_ZapCameraGetTargetPos` | `void __thiscall zapcontroller_ZapCameraGetTargetPos(const dsf_ZapCameraTargetController *this, dsf_vec4f *out_pos)` | Copies this->target_pos (+0x40..+0x4F, i.e. PlayerZapController+0x40C..+0x41B) into *out_pos. Unwrapped native target of zapcontroller.ZapCameraGetTargetPos; called by 14 callers across targeting, camera handoff, and transition tasks. |
| 9 | `0x007BF8D0` | `0x3BF8D0` | 38 | `zapcontroller_setZapActionTeleport` | `void __thiscall zapcontroller_setZapActionTeleport(dsf_ZapCameraTargetController *this, const dsf_vec4f *pos)` | Teleports Zap camera target position by writing *pos into this->target_pos (+0x40..+0x4F) and zeroing this->ground_height_offset (+0x50, i.e. PlayerZapController+0x41C). Unwrapped native target of zapcontroller.setZapActionTeleport. |
| 10 | `0x007BF900` | `0x3BF900` | 1272 | `ZapCameraTargetController_StepFreePan` | `dsf_vec4f * __thiscall ZapCameraTargetController_StepFreePan(dsf_ZapCameraTargetController *this, dsf_vec4f *out_pos)` | Mode 0 target step (dispatched by ZapCameraTargetController_Update 0x007C0E00 @ 0x007C0E6A). Maps stick X/Y (0x007BA2C0/0x007BA2B0) onto camera right and horizontal -forward axes, scales by interpolated level pan speed (0x007BC110 * owner+0x1BC) and owner->levels[req].pan_damping (+0xB9C + req*0x54). Integrates velocity (+0x54..+0x63 = PlayerZapController.approach_velocity +0x420) at 120 Hz (1/120 s); below 1e-6 input^2, decays by 0.95f (0x00F2E838) and zeroes below vel^2 <= 0.13f (0x00F2E834); scales by 1.0f (0x00F2E830) if owner+0xB4C != 0; outputs target_pos + velocity*(1/120). |
| 11 | `0x007BFE00` | `0x3BFE00` | 141 | `ZapCameraTargetController_StepTrackVehicle` | `dsf_vec4f * __thiscall ZapCameraTargetController_StepTrackVehicle(dsf_ZapCameraTargetController *this, dsf_vec4f *out_pos)` | Mode 1 target step (dispatched by ZapCameraTargetController_Update 0x007C0E00 @ 0x007C0E78). Follows tracked_vehicle (+0x7C) via virtual GetPosition (vt+0x04) while active (0x008CD230) and either no manual pan input (0x007BA370 == 0) or break_track_on_input (+0x87) == 0; otherwise falls back to Mode 0 (this->mode +0x74 = 0) and keeps target_pos (+0x40). |
| 12 | `0x007BFE90` | `0x3BFE90` | 380 | `ZapCameraTargetController_StepLerpToPoint` | `void __thiscall ZapCameraTargetController_StepLerpToPoint(dsf_ZapCameraTargetController *this, dsf_vec4f *out_pos)` | Mode 3 target step (dispatched by ZapCameraTargetController_Update 0x007C0E00 @ 0x007C0EAC). Advances lerp_elapsed (+0x3C) by 1/120 s against lerp_duration (+0x38) and linearly interpolates lerp_start (+0x28..+0x37) toward lerp_target (+0x18..+0x27) with t clamped to [0,1]. On arrival, clears mode (+0x74) = 0, invokes Lua global "targetReachedPointCallback" (via 0x00F2E83C -> 0x00E2E2D8) if lua_type == 6 (LUA_TFUNCTION), and outputs target_pos (+0x40). |
| 13 | `0x007C0010` | `0x3C0010` | 57 | `ZapCameraTargetController_SyncGroundHeight` | `void __thiscall ZapCameraTargetController_SyncGroundHeight(dsf_ZapCameraTargetController *this)` | Copies the road/ground sample Y float from owner+0x68 (Y component of vec4 at owner+0x64..+0x73) into both this->ground_height_target (+0x68, PlayerZapController+0x434) and this->ground_height_current (+0x64, PlayerZapController+0x430). Refines prior hypothesis that +0x430/+0x434 were selection timers. Called on transition completion (0x007C24C0) and target-point/level0 setup (0x007C6A90, 0x007C7D30, 0x007CAFF0, 0x007CCAE0). |
| 14 | `0x007C0080` | `0x3C0080` | 209 | `ZapCameraTargetController_Ctor` | `dsf_ZapCameraTargetController * __thiscall ZapCameraTargetController_Ctor(dsf_ZapCameraTargetController *this)` | Constructor for embedded dsf_ZapCameraTargetController at PlayerZapController+0x3CC (size 0x88, called by PlayerZapController_Ctor 0x007CD010). Installs primary vftable 0x00E2E2FC and secondary IVehicleListener vftable 0x00E2E2F4 at +0x14, initializes target_pos (+0x40) = (0,0,0,1), zeroes ground_height_offset (+0x50), velocity (+0x54..+0x63), mode (+0x74), field_78, tracked_vehicle (+0x7C), secondary_tracked_vehicle (+0x80), and sets flags +0x84=1, selection_enabled (+0x85)=1, allow_wall_slide (+0x86)=0, break_track_on_input (+0x87)=1. |
| 15 | `0x007C0160` | `0x3C0160` | 18 | `ZapCameraTargetController_Dtor` | `void __thiscall ZapCameraTargetController_Dtor(dsf_ZapCameraTargetController *this)` | Non-deleting destructor for embedded dsf_ZapCameraTargetController at PlayerZapController+0x3CC (called by PlayerZapController_Dtor 0x007CCCD0). Restores primary vftable 0x00E2E2FC, clears IVehicleListener vftable (+0x14) to purecall table 0x00EA5C30, and calls base IZapComponent_Dtor (0x007B6E40). |
| 16 | `0x007C0180` | `0x3C0180` | 791 | `ZapCameraTargetController_ClampVelocityAndDetectBlock` | `int32_t __thiscall ZapCameraTargetController_ClampVelocityAndDetectBlock(dsf_ZapCameraTargetController *this, dsf_vec4f prev_pos, dsf_vec4f proposed_pos, dsf_vec4f clamped_pos)` | Post-step velocity reconciler called by ZapCameraTargetController_Update (0x007C0E00 @ 0x007C0F3D) after clamping proposed_pos against world/city bounds (0x007C0500). If proposed_pos != clamped_pos (0x0049CA20 == 0), sets velocity (+0x54) = (clamped_pos - prev_pos) * 120.0f; clamps speed magnitude to 0x007BC110(); zeroes velocity if \|proposed_pos - clamped_pos\|^2 exceeds 0.15 (scaled by (levels[active].height_scale / levels[1].height_scale)^2 above level 1) or > 0.01 when allow_wall_slide (+0x86) == 0. |
| 17 | `0x007C09F0` | `0x3C09F0` | 1026 | `ZapCameraTargetController_IsTargetOverClearRoad` | `bool __thiscall ZapCameraTargetController_IsTargetOverClearRoad(dsf_ZapCameraTargetController *this)` | Road proximity and vertical-clearance validator called by 0x007BAED0 before descending Zap levels. For requested_level <= 3 (DAT_00F2DD78), rejects if current road segment (owner+0x84) equals either restricted segment handle at Engine->slot_0x144+0x82A/+0x82C (indexed into DAT_016DA800, stride 0x34), or if XZ distance to nearest road projection (0x007DD9C0, radius 3.0f DAT_00F2E848) exceeds owner+0xE70. Evaluates road surface point (0x00906F40/0x0090A260/0x0090B4E0/0x00908360) and casts a 20.0m upward Havok ray (0x007B5350, flags 0x10, 0x40000000), returning true iff unobstructed. |
| 18 | `0x007C12E0` | `0x3C12E0` | 662 | `LineSegmentQuery_ComputeClosestPoint` | `void __cdecl LineSegmentQuery_ComputeClosestPoint(dsf_LineSegmentQuery *query)` | Evaluates closest point on 3D line segment [seg_start (+0x00), seg_end (+0x10)] to query_point (+0x20): computes seg_delta = B - A (+0x30), projects and clamps parameter t = dot(D, P - A) / dot(D, D) via 0x00419A00 into clamped_t (+0x40), stores closest_point = A + D * t (+0x60), offset_to_point = P - closest_point (+0x50), and dist_sq (+0x70). Called by CityLockManager polygon boundary query (0x007D1000). |
| 19 | `0x007C1580` | `0x3C1580` | 380 | `LineSegmentQuery_Init` | `void __thiscall LineSegmentQuery_Init(dsf_LineSegmentQuery *this)` | Initializes a 0x74-byte dsf_LineSegmentQuery structure (called by CityLockManager 0x007D1000): sets seg_start (+0x00), seg_end (+0x10), query_point (+0x20), and closest_point (+0x60) to (0,0,0,1), zeroes seg_delta (+0x30), offset_to_point (+0x50), and dist_sq (+0x70), and initializes clamped_t (+0x40..+0x4F) to FLT_MAX (0x7F7FFFFF). |
| 20 | `0x007C1710` | `0x3C1710` | 43 | `ZapCameraTargetController_ScalarDeletingDtor` | `void __thiscall ZapCameraTargetController_ScalarDeletingDtor(dsf_ZapCameraTargetController *this, uint8_t flags)` | Vftable 0x00E2E2FC slot [1] (+0x04) scalar deleting destructor for dsf_ZapCameraTargetController (also targeted by IVehicleListener adjustor thunk 0x007C1700: sub ecx, 0x14; jmp 0x007C1710). Runs base IZapComponent_Dtor (0x007B6E40) and calls GameAllocator_Free (0x00C2875A) if (flags & 1) != 0. |
| 21 | `0x007C1780` | `0x3C1780` | 12 | `PlayerZapTransitionMgr_GetResolvedCameraMode` | `dsf_ZapCameraMode __thiscall PlayerZapTransitionMgr_GetResolvedCameraMode(const dsf_PlayerZapTransitionMgr *this)` | Returns this->requested_camera_mode (+0x24 = PlayerZapController+0x388), falling back to this->saved_camera_type (+0x20 = PlayerZapController+0x384) when requested_camera_mode == 10 (DSF_ZAP_CAM_DEFAULT). Called by EnterLevel0 task tick (0x007C6D20), 0x007CA6B0, and 0x007CAD40. |
| 22 | `0x007C1790` | `0x3C1790` | 238 | `Zap_EmitCallbackOnZapToVehicle` | `void __thiscall Zap_EmitCallbackOnZapToVehicle(dsf_PlayerZapTransitionMgr *this, dsf_GameVehicle *gv, bool8_t show_preview)` | Constructs Lua table {GameVehicle = gv, ShowPreview = (show_preview != 0), localID = owner->local_id (+0xED8)} using Lua_PushGameVehicle (0x006504E0) and invokes global _G.CallbackOnZapToVehicle via 0x005E4760. Called by ZapTransition_OnArriveLevel0 (0x007C4B70). |
| 23 | `0x007C18A0` | `0x3C18A0` | 30 | `zapcontroller_setZapTransitionTargetPoint` | `void __thiscall zapcontroller_setZapTransitionTargetPoint(dsf_PlayerZapTransitionMgr *this, const dsf_vec4f *target_point, uint32_t param2)` | Unwrapped native target of zapcontroller.setZapTransitionTargetPoint (Lua wrapper 0x0065E830). If this->active_task (+0x18) != NULL, dispatches active_task->vt[+0x1C](target_point, param2) (for Task 0xC2: 0x007C6A90, which updates target tracking and spool focus). |
| 24 | `0x007C18C0` | `0x3C18C0` | 80 | `PlayerZapTransitionMgr_Ctor` | `dsf_PlayerZapTransitionMgr * __thiscall PlayerZapTransitionMgr_Ctor(dsf_PlayerZapTransitionMgr *this)` | Constructor for embedded dsf_PlayerZapTransitionMgr at PlayerZapController+0x364 (size 0x38, called by PlayerZapController_Ctor 0x007CD010). Installs vftable 0x00E2E380, initializes IZapComponent base, zeroes state (+0x14), active_task (+0x18), and attached_vehicle (+0x1C), sets saved_camera_type (+0x20) = 10 and requested_camera_mode (+0x24) = 10, and creates shared ObjectPool 0x2A (capacity 2, max elem 0xDC for all 6 IZapTransitionTask classes) when refcount DAT_01437DBC == 0. |
| 25 | `0x007C1970` | `0x3C1970` | 84 | `PlayerZapTransitionMgr_DestroyActiveTask` | `void __thiscall PlayerZapTransitionMgr_DestroyActiveTask(dsf_PlayerZapTransitionMgr *this)` | Destroys this->active_task (+0x18) without altering state (+0x14): queries pool ID via ClassFactory_ClassOf (0x00869E30); if pool_id != 0x5B (91, the sentinel for non-pooled heap allocations), calls vt[0](0) + ClassFactory_FreeObject(pool_id, task), else calls scalar deleting destructor vt[0](1), then clears active_task = NULL. |
| 26 | `0x007C19D0` | `0x3C19D0` | 928 | `Zap_CameraHandoff` | `void __thiscall Zap_CameraHandoff(dsf_PlayerZapTransitionMgr *this)` | Transfers control from the active gameplay camera to a newly allocated dsf_ZapCamera (ClassFactory 0x9F). Clears any active type-8 camera (0x005BD8F0/0x005BD430), captures active viewport camera behaviour_type into saved_camera_type (+0x20, default 10) and yaw heading into theta (0x007CCB50), creates ZapCamera via CameraSystem_CreateZapCamera (0x005AA880), sets near_z=0.02f (0x3CA3D70A), populates ZapCamera target_pos (+0x49C), height (+0x4C4, also owner->current_height_590 with max_height_594=FLT_MAX), distance (+0x4BC = \|delta\| + 0.01f DAT_00F2E8C8), local_id (+0x4E0), dirty (+0x4E4)=1, sets owner->camera_handoff_flag (+0x5A)=1, and binds via PlayerZapController_SetZapCamera (0x007CCC90). Assembly confirms Ghidra's unaff_EBX is the new ZapCamera* in ESI. |
| 27 | `0x007C1D70` | `0x3C1D70` | 91 | `PlayerZapTransitionMgr_ResetForNewTask` | `void __thiscall PlayerZapTransitionMgr_ResetForNewTask(dsf_PlayerZapTransitionMgr *this)` | Marks this->state (+0x14) = 1 (DSF_ZAP_TRANS_ACTIVE) and tears down any prior active_task (+0x18) using ClassFactory_ClassOf (0x00869E30; pooled != 0x5B -> vt[0](0) + ClassFactory_FreeObject, else vt[0](1)) before setting active_task = NULL. Called by all 7 transition task factories and AbortActiveTask (0x007C20D0). |
| 28 | `0x007C1DD0` | `0x3C1DD0` | 155 | `PlayerZapTransition_CreateSimpleEnterLevel0Task` | `void __thiscall PlayerZapTransition_CreateSimpleEnterLevel0Task(dsf_PlayerZapTransitionMgr *this, dsf_GameVehicle *target_gv)` | Unreferenced factory creating the 6th IZapTransitionTask subclass: ClassFactory ID 0xBD (size 0x98, pool 0x2A, factory 0x007CB960, vtable 0x00E2E884 — the base EnterLevel0 task class from which 0xC2 inherits). Resets state via 0x007C1D70, allocates 0xBD, initializes via vt+0x24(owner, target_gv, 0, 0, 0, 0, &zero_vec, FLT_MAX) (0x007CAFF0), and stores into active_task (+0x18). |
| 29 | `0x007C1E70` | `0x3C1E70` | 144 | `zapcontroller_zapTransitionToPointTracking` | `void __thiscall zapcontroller_zapTransitionToPointTracking(dsf_PlayerZapTransitionMgr *this, const dsf_vec4f *point, float duration, float param3)` | Unwrapped native target of zapcontroller.zapTransitionToPointTracking (Lua wrapper 0x0065F330). Resets state via 0x007C1D70, allocates ClassFactory 0xC2 (EnterLevel0, size 0xDC, pool 0x2A), initializes via concrete 0x007C8870(owner, NULL, 0, 0, active_level <= 1, duration, 0, /*point_tracking=*/1, point, param3) (which triggers spoolsystem residency/centre checks), stores active_task (+0x18), and emits zap.transitionStartedCallback (0x007AD450). |
| 30 | `0x007C1F00` | `0x3C1F00` | 62 | `PlayerZapTransition_CreateStandardTask` | `void __thiscall PlayerZapTransition_CreateStandardTask(dsf_PlayerZapTransitionMgr *this)` | Tears down prior task (0x007C1D70), allocates ClassFactory ID 0xBE (Standard aerial level-to-level transition task, size 0x0C, pool 0x2A, factory 0x007C6610), initializes via vt+0x0C(owner), and stores into active_task (+0x18). |
| 31 | `0x007C1F40` | `0x3C1F40` | 91 | `PlayerZapTransition_CreateLeaveLevel0Task` | `void __thiscall PlayerZapTransition_CreateLeaveLevel0Task(dsf_PlayerZapTransitionMgr *this, uint32_t leave_param)` | Tears down prior task (0x007C1D70), invokes Zap_CameraHandoff (0x007C19D0) if owner->zap_camera (+0xEDC) == NULL, allocates ClassFactory ID 0xBF (LeaveLevel0 transition task, size 0x18, pool 0x2A, factory 0x007C58A0), initializes via vt+0x24(owner, leave_param), and stores into active_task (+0x18). |
| 32 | `0x007C1FA0` | `0x3C1FA0` | 62 | `PlayerZapTransition_CreateLeaveLevel5Task` | `void __thiscall PlayerZapTransition_CreateLeaveLevel5Task(dsf_PlayerZapTransitionMgr *this)` | Tears down prior task (0x007C1D70), allocates ClassFactory ID 0xC1 (LeaveLevel5 city-map transition task, size 0x14, pool 0x2A, factory 0x007C5C70, vtable 0x00E2E630), initializes via vt+0x0C(owner), and stores into active_task (+0x18). |
| 33 | `0x007C1FE0` | `0x3C1FE0` | 62 | `PlayerZapTransition_CreateEnterLevel5Task` | `void __thiscall PlayerZapTransition_CreateEnterLevel5Task(dsf_PlayerZapTransitionMgr *this)` | Tears down prior task (0x007C1D70), allocates ClassFactory ID 0xC0 (EnterLevel5 city-map transition task, size 0x10, pool 0x2A, factory 0x007C69D0, vtable 0x00E2E73C), initializes via vt+0x0C(owner), and stores into active_task (+0x18). |
| 34 | `0x007C2020` | `0x3C2020` | 170 | `PlayerZapTransition_CreateEnterLevel0Task` | `void __thiscall PlayerZapTransition_CreateEnterLevel0Task(dsf_PlayerZapTransitionMgr *this, dsf_GameVehicle *target_gv, bool8_t flag2, bool8_t flag3, float duration, bool8_t flag5, bool8_t long_dist, float max_time)` | Tears down prior task (0x007C1D70), allocates ClassFactory ID 0xC2 (EnterLevel0 / Shift-into-vehicle task, size 0xDC, pool 0x2A, factory 0x007CA530, vtable 0x00E2E810), initializes via concrete 0x007C8870(owner, target_gv, flag3, flag2, long_dist, duration, flag5, 0, &zero_vec, max_time) (invoking spoolsystem_IsLocationResident / SetNonSimSpoolCentre / SetSpoolCentreAttachment), and stores into active_task (+0x18). |
| 35 | `0x007C20D0` | `0x3C20D0` | 49 | `PlayerZapTransitionMgr_AbortActiveTask` | `void __thiscall PlayerZapTransitionMgr_AbortActiveTask(dsf_PlayerZapTransitionMgr *this)` | Forcibly aborts an in-flight transition (called by 0x007BAD80, 0x007BAE30, 0x007BB270). If active_task (+0x18) != NULL, emits zap.transitionCompletedCallback (0x007AD510 on owner+0x544), invokes active_task->vt[+0x14]() (OnAbort), tears down task via 0x007C1D70, and resets state (+0x14) = 0. |
| 36 | `0x007C2110` | `0x3C2110` | 41 | `PlayerZapTransitionMgr_Dtor` | `void __thiscall PlayerZapTransitionMgr_Dtor(dsf_PlayerZapTransitionMgr *this)` | Non-deleting destructor for embedded dsf_PlayerZapTransitionMgr at PlayerZapController+0x364 (called by PlayerZapController_Dtor 0x007CCCD0). Reinstalls vftable 0x00E2E380, destroys active_task (0x007C1970), decrements DAT_01437DBC destroying ObjectPool 0x2A when it reaches 0, and calls base IZapComponent_Dtor (0x007B6E40). |
| 37 | `0x007C2140` | `0x3C2140` | 320 | `PlayerZapTransition_Dispatch` | `void __thiscall PlayerZapTransition_Dispatch(dsf_PlayerZapTransitionMgr *this, const int32_t *from_level, const int32_t *to_level)` | Emits zap.transitionStartedCallback (0x007AD450), updates transition state (0x007BB3D0), and dispatches the concrete IZapTransitionTask in exact branch order: (1) *to==0 -> reads & clears ZapTargetSelector target, spawns 0xC2 (0x007C2020) and triggers OnArriveLevel0 via 0x007AD3A0 (VehicleLodSpooler_RequestVehicle + spool radius); (2) *from==0 -> spawns 0xBF (0x007C1F40) with owner+0xEB8 or levels[6/7].+0x14 (via 0x007CC2F0); (3) *to==5 -> spawns 0xC0 (0x007C1FE0); (4) *from==5 -> spawns 0xC1 (0x007C1FA0); (5) else spawns 0xBE (0x007C1F00). |
| 38 | `0x007C24C0` | `0x3C24C0` | 802 | `PlayerZapTransition_Update` | `void __thiscall PlayerZapTransition_Update(dsf_PlayerZapTransitionMgr *this)` | Vftable 0x00E2E380 slot [3] (+0x0C) per-tick transition state machine. Reads current/requested Zap levels: when state==0 (idle), enables reticle (+0x598, +0x5D8) and either updates ZapCamera height/FOV from levels[lvl] or dispatches PlayerZapTransition_Dispatch (0x007C2140) on mismatch. When state==1 (active), disables target selection (+0x451=0) and reticle, copies ground_height_target (+0x434) to ground_height_current (+0x430), tracks viewport camera FOV, ticks active_task->vt[+0x20](), and on IsComplete (vt+0x04) or IsAborted (vt+0x08) invokes OnComplete (vt+0x10) or OnAbort (vt+0x14), frees active_task (0x0040F2A0), re-enables selection if active_level != 1, syncs ground height (0x007C0010), and emits transitionCompletedCallback (0x007AD510) or transitionAbortedCallback (0x007AD4B0). Updates zap_camera+0x4E5/+0x4E6 = (camera_level_float <= 1.6f DAT_00F2E8CC). |
| 39 | `0x007C27F0` | `0x3C27F0` | 62 | `PlayerZapTransitionMgr_ScalarDeletingDtor` | `void __thiscall PlayerZapTransitionMgr_ScalarDeletingDtor(dsf_PlayerZapTransitionMgr *this, uint8_t flags)` | Vftable 0x00E2E380 slot [1] (+0x04) scalar deleting destructor for dsf_PlayerZapTransitionMgr: destroys active_task (0x007C1970), decrements pool 0x2A refcount DAT_01437DBC, calls base IZapComponent_Dtor (0x007B6E40), and frees memory via GameAllocator_Free (0x00C2875A) if (flags & 1) != 0. |
| 40 | `0x007C2830` | `0x3C2830` | 18 | `ZapTargetSelector_Dtor` | `void __thiscall ZapTargetSelector_Dtor(dsf_ZapTargetSelector *this)` | Non-deleting destructor for embedded dsf_ZapTargetSelector at PlayerZapController+0x338 (called by PlayerZapController_Dtor 0x007CCCD0). Reinstalls vftable 0x00E2E3D0, resets IVehicleListener vftable (+0x14) to purecall 0x00EA5C30, and calls base IZapComponent_Dtor (0x007B6E40). |
| 41 | `0x007C2850` | `0x3C2850` | 132 | `ZapTargetSelector_SetTarget` | `void __thiscall ZapTargetSelector_SetTarget(dsf_ZapTargetSelector *this, dsf_GameVehicle *gv, bool8_t is_override)` | Assigns ray_target_vehicle (+0x18) when is_override==0 or override_vehicle (+0x1C) when is_override!=0, unregistering destruction listener (+0x14) from any previous vehicle (0x008D3880), registering it on the new vehicle (0x008D3840), and setting target_dirty (+0x2A) = 1. |
| 42 | `0x007C28E0` | `0x3C28E0` | 24 | `ZapTargetSelector_GetTarget` | `void __thiscall ZapTargetSelector_GetTarget(const dsf_ZapTargetSelector *this, dsf_GameVehicle **out_gv)` | Returns the active Shift target vehicle by writing override_vehicle (+0x1C) if non-null, else ray_target_vehicle (+0x18), into *out_gv. |
| 43 | `0x007C2900` | `0x3C2900` | 547 | `ZapTargetSelector_IntersectVehicleOBB` | `void __thiscall ZapTargetSelector_IntersectVehicleOBB(const dsf_ZapTargetSelector *this, dsf_ZapRayHitResult *out_hit, dsf_GameVehicle *gv, const dsf_vec4f *ray_start, const dsf_vec4f *ray_end)` | Tests segment [ray_start, ray_end] against gv's oriented bounding box (called by 0x007C3550). Inverts GameVehicle_GetWorldMatrix (0x008D5100 + 0x005CFDA0), transforms ray endpoints into vehicle-local space (0x00408F70), queries half-extents (0.5 * 0x008CE9F0(0..2)), and calls Havok/OBB segment intersector 0x00BD2030 with 1.15f (0x3F933333) box scale inflation, writing {t_min, t_max, hit_bool} to out_hit. |
| 44 | `0x007C2B30` | `0x3C2B30` | 187 | `ZapTargetSelector_IsCurrentTargetInRange` | `bool32_t __thiscall ZapTargetSelector_IsCurrentTargetInRange(const dsf_ZapTargetSelector *this)` | Retention range check called by ZapTargetSelector_RefreshTarget (0x007C3670). If ray_target_vehicle (+0x18) is non-null and active (0x008CD230), copies the 7-float selector radius table at owner+0xE4C (picking index [1] at level 1 else [3]) and returns 1 iff squared XZ distance between vehicle world position and ZapCameraGetTargetPos < radius^2. |
| 45 | `0x007C2BF0` | `0x3C2BF0` | 79 | `ZapTargetSelector_ClearTargets` | `void __thiscall ZapTargetSelector_ClearTargets(dsf_ZapTargetSelector *this)` | Clears target_dirty (+0x2A)=0, unregisters IVehicleListener (+0x14) from ray_target_vehicle (+0x18) and candidate_vehicle (+0x20) via 0x008D3880, zeroes both pointers, and resets candidate_dwell_time (+0x24)=0.0f. Does not clear override_vehicle (+0x1C). Called on disable (0x007C2C80), arrival (0x007C4B70), exit (0x007C4230), and target loss (0x007C3670). |
| 46 | `0x007C2CB0` | `0x3C2CB0` | 209 | `ZapTargetSelector_CommitCandidateTarget` | `void __thiscall ZapTargetSelector_CommitCandidateTarget(dsf_ZapTargetSelector *this, dsf_GameVehicle *candidate)` | Tracks candidate target dwell time and promotes candidate to ray_target_vehicle (+0x18) (called by 0x007C3670). Manages IVehicleListener (+0x14) on candidate_vehicle (+0x20); clears all targets via 0x007C2BF0 if NULL. Accumulates candidate_dwell_time (+0x24) += tick_interval (+0x10) * (1/120 s). Immediately commits when ray_target_vehicle == NULL (setting target_dirty +0x2A = 1); when replacing an existing target, gates swap on flag_29 (+0x29) == flag_28 (+0x28). |
| 47 | `0x007C2D90` | `0x3C2D90` | 539 | `ZapTargetSelector_IsVehicleWithinCityLockSafety` | `bool32_t __thiscall ZapTargetSelector_IsVehicleWithinCityLockSafety(const dsf_ZapTargetSelector *this, dsf_GameVehicle *gv)` | CityLock boundary & 2-second predictive exit filter (called by 0x007C3190 and 0x007C3550). Queries CityLockManager (Engine+0x68C -> 0x007D15A0) for signed boundary distance (+0xAA8) and closest boundary point (+0xA98): rejects if dist <= 0.0f (outside locked area) or if vehicle is moving toward the boundary (dot(forward_xz, to_boundary_xz) > 0) with time-to-exit (dist / dot) / speed <= 2.0 seconds. |
| 48 | `0x007C2FB0` | `0x3C2FB0` | 475 | `ZapTargetSelector_IsVehicleOnScreenAndInHeightBounds` | `bool32_t __thiscall ZapTargetSelector_IsVehicleOnScreenAndInHeightBounds(const dsf_ZapTargetSelector *this, dsf_GameVehicle *gv)` | Viewport frustum & vertical elevation filter (called by 0x007C3190 and 0x007C3550). Rejects vehicles above zap_camera.y + 1.0f, below (target_pos.y - ground_height_offset) - 3.0f (owner+0x410 - owner+0x41C - 3.0f, excluding tunnels/underpasses), or whose projected screen coordinates via Engine+0x3B8 (slot 0xEE)->+0x20[local_id]->vt+0x14()->vt+0x58(pos) lie outside [0.0, 1.0] x [0.0, 1.0]. |
| 49 | `0x007C3190` | `0x3C3190` | 499 | `ZapTargetSelector_FindNearestVehicleInList` | `bool32_t __thiscall ZapTargetSelector_FindNearestVehicleInList(const dsf_ZapTargetSelector *this, const void *candidate_list, dsf_GameVehicle **out_gv)` | Iterates an intrusive candidate vehicle list (sentinel at +0x84, head at +0x88), filtering each entry via IsVehicleWithinCityLockSafety (0x007C2D90) and IsVehicleOnScreenAndInHeightBounds (0x007C2FB0). Projects vehicle positions to XZ plane (0x004085D0), selects minimum squared distance to horizontal ZapCameraGetTargetPos, and redirects articulated trailers (GameVehicle_IsArtic 0x008CF410) to their tractor via 0x008CD4E0. Always returns 1. |
| 50 | `0x007C3390` | `0x3C3390` | 339 | `ZapTargetSelector_IsVehicleZappable` | `bool __thiscall ZapTargetSelector_IsVehicleZappable(const dsf_ZapTargetSelector *this, dsf_GameVehicle *gv)` | Core 10-predicate native zappability gate: (1) gv != NULL; (2) owner->zap_mode_state (+0x18C) in {0, 6}; (3) Engine+0x660 (0x004936D0(local_id, gv)) == 0; (4) owner+0x108 ZapTargetEligibility_IsUnblocked (0x007B18F0: owner+0x1AC == 0) != 0 [resolves open ECX question from Wave 2a]; (5) not in locked list (0x007CBF00); (6) passes default-lock/unlocked whitelist (0x007CBF80/0x007CBF60); (7) GameVehicle_IsZappableType (0x008CF0D0); (8) ZapShieldZoneMgr_IsPointZappable (Engine+0x698, 0x007B1090); (9) GameVehicle_GetDamage < 1.0f (0x008CE810); (10) Orphanage (Engine+0x148 slot 0x52)->vt+0x0C(gv) == 0 AND GameVehicle_IsDrivableActive (0x008CD510). |
| 51 | `0x007C3530` | `0x3C3530` | 32 | `ZapTargetSelector_PickVehicleByCameraRay` | `void __thiscall ZapTargetSelector_PickVehicleByCameraRay(const dsf_ZapTargetSelector *this, dsf_GameVehicle **out_gv, const void *candidate_list)` | Ray-pick entry prologue called by ZapTargetSelector_RefreshTarget (0x007C3670). Allocates 0x30-byte stack frame, saves EDI=this, checks owner->zap_camera (+0xEDC) != NULL; if NULL, writes *out_gv = NULL and returns (ret 8), else branches directly to its 16-byte-aligned continuation body at 0x007C3550. |
| 52 | `0x007C3550` | `0x3C3550` | 221 | `ZapTargetSelector_PickVehicleByCameraRay_LoopBody` | `void ZapTargetSelector_PickVehicleByCameraRay_LoopBody(/* mid-function continuation of 0x007C3530 */)` | Compiler-aligned mid-function continuation body of ZapTargetSelector_PickVehicleByCameraRay (0x007C3530) — NOT an independent ABI entry point (inherits EDI=this, EAX=owner_player_zap, and 0x30-byte stack frame from 0x007C3530; epilogue restores stack and executes ret 8). Iterates candidate_list (+0x84/+0x88), filters by IsVehicleOnScreenAndInHeightBounds (0x007C2FB0) and IsVehicleWithinCityLockSafety (0x007C2D90), casts ray [ZapCameraGetTargetPos -> zap_camera_pos] via IntersectVehicleOBB (0x007C2900), picks hit with largest t_max, resolves articulated trailers (0x008CF410 -> 0x008CD4E0), and writes winner to *out_gv. |
| 53 | `0x007C3630` | `0x3C3630` | 59 | `ZapTargetSelector_PickNearestVehicle` | `dsf_GameVehicle ** __thiscall ZapTargetSelector_PickNearestVehicle(const dsf_ZapTargetSelector *this, dsf_GameVehicle **out_gv, const void *candidate_list)` | Thin wrapper called by ZapTargetSelector_RefreshTarget (0x007C3670): fetches ZapCameraGetTargetPos into a discarded stack vector, zeroes *out_gv, delegates to ZapTargetSelector_FindNearestVehicleInList (0x007C3190), and returns out_gv. |

---

## 3. Newly Verified & Refined Zap Structs and Fields

| Struct | Offset | Size | Name | Type | Anchor VA | Notes |
|---|---|---:|---|---|---|---|
| `dsf_IZapComponent` | `+0x00` | 4 | `vftable` | `ptr32_t` | `0x007B6E40` | Base IZapComponent vftable (base dtor 0x007B6E40 installs 0x00E2DDD0; slot +0x00=Init, +0x04=ScalarDeletingDtor, +0x08=SetEnabled(bool), +0x0C=Update). |
| `dsf_IZapComponent` | `+0x04` | 4 | `owner_player_zap` | `dsf_PlayerZapController *` | `0x007C18C0` | Back-pointer to owning dsf_PlayerZapController instance; zeroed in ctor and bound in Init (vt+0x00). |
| `dsf_IZapComponent` | `+0x08` | 1 | `enabled` | `bool8_t` | `0x007B5340` | Component enable state mutated by IZapComponent::SetEnabled (0x007B5340 / 0x007C2C80). |
| `dsf_IZapComponent` | `+0x0C` | 4 | `tick_countdown` | `uint32_t` | `0x007B5340` | Remaining 120 Hz ticks before next update; reloaded from tick_interval (+0x10) on SetEnabled. |
| `dsf_IZapComponent` | `+0x10` | 4 | `tick_interval` | `uint32_t` | `0x007C2CB0` | Update period in 120 Hz ticks (default 1); multiplied by 1/120 s in ZapTargetSelector_CommitCandidateTarget (0x007C2CB0). |
| `dsf_ZapSpawnValidator` | `+0x00` | 4 | `vftable` | `ptr32_t` | `0x007BE3C0` | Primary vftable 0x00E2E204 ([0]=0x009275C0, [1]=0x007BF850, [2]=0x007B5340, [3]=0x007BEE90 Update, [4]=0x007BDBA0, [5]=0x007BDBB0 RoadSnapCheck). |
| `dsf_ZapSpawnValidator` | `+0x14` | 1 | `spawn_active_flag` | `bool8_t` | `0x007BE3C0` | Zeroed in ZapSpawnValidator_Ctor (0x007BE3C0) and cleared on disable in ZapSpawnValidator_Update (0x007BEE90). |
| `dsf_ZapSpawnValidator` | `+0x15` | 1 | `marker_visible_flag` | `bool8_t` | `0x007BE3C0` | Zeroed in ZapSpawnValidator_Ctor (0x007BE3C0). |
| `dsf_ZapSpawnValidator` | `+0x18` | 4 | `clear_delay_sec` | `float` | `0x007BE3C0` | Hysteresis clearance duration initialized to 0.25f (0x3E800000) in 0x007BE3C0 and compared against pulse_time - last_blocked_time in 0x007BE870. |
| `dsf_ZapSpawnValidator` | `+0x1C` | 4 | `last_blocked_time` | `float` | `0x007BE870` | Quazal pulse timestamp (Engine->network_quazal_pulse_manager+0x0C) of most recent spawn obstruction in 0x007BE870. |
| `dsf_ZapSpawnValidator` | `+0x20` | 4 | `valid_marker_handle` | `uint32_t` | `0x007BE3C0` | World marker handle created from resource 0x109 via 0x008172E0 in 0x007BE3C0; released via 0x008149C0 in 0x007BE780. |
| `dsf_ZapSpawnValidator` | `+0x24` | 4 | `invalid_marker_handle` | `uint32_t` | `0x007BE3C0` | World marker handle created from resource 0x10A via 0x008172E0 in 0x007BE3C0; released via 0x008149C0 in 0x007BE780. |
| `dsf_ZapSpawnValidator` | `+0x28` | 4 | `marker_state` | `uint32_t` | `0x007BE3C0` | Current spawn marker state; zeroed in 0x007BE3C0 and 0x007BEE90. |
| `dsf_ZapCameraTargetController` | `+0x00` | 4 | `vftable` | `ptr32_t` | `0x007C0080` | Primary vftable 0x00E2E2FC ([0]=0x007C04A0 Init, [1]=0x007C1710 ScalarDeletingDtor, [2]=0x007B5340 SetEnabled, [3]=0x007C0E00 Update). |
| `dsf_ZapCameraTargetController` | `+0x14` | 4 | `vehicle_listener_vtbl` | `ptr32_t` | `0x007C0080` | Secondary IVehicleListener vftable 0x00E2E2F4 ([0]=0x007C1700 dtor thunk, [1]=0x007C0050 OnVehicleDeleted clearing +0x7C/+0x80). |
| `dsf_ZapCameraTargetController` | `+0x18` | 16 | `lerp_target_pos` | `dsf_vec4f` | `0x007BFE90` | Destination world position for Mode 3 timed linear interpolation in ZapCameraTargetController_StepLerpToPoint (0x007BFE90). |
| `dsf_ZapCameraTargetController` | `+0x28` | 16 | `lerp_start_pos` | `dsf_vec4f` | `0x007BFE90` | Starting world position for Mode 3 timed linear interpolation in 0x007BFE90. |
| `dsf_ZapCameraTargetController` | `+0x38` | 4 | `lerp_duration` | `float` | `0x007BFE90` | Total duration in seconds for Mode 3 point-lerp in 0x007BFE90. |
| `dsf_ZapCameraTargetController` | `+0x3C` | 4 | `lerp_elapsed` | `float` | `0x007BFE90` | Elapsed time in seconds (incremented by 1/120 s per tick) for Mode 3 point-lerp in 0x007BFE90. |
| `dsf_ZapCameraTargetController` | `+0x40` | 16 | `target_pos` | `dsf_vec4f` | `0x007BF8B0` | Current Zap camera ground/world target position (= PlayerZapController+0x40C); read by 0x007BF8B0 and set by 0x007BF8D0. |
| `dsf_ZapCameraTargetController` | `+0x50` | 4 | `ground_height_offset` | `float` | `0x007BF8D0` | Height offset above road/ground (= PlayerZapController+0x41C); zeroed by zapcontroller_setZapActionTeleport (0x007BF8D0) and subtracted in 0x007C2FB0/0x007C3670. |
| `dsf_ZapCameraTargetController` | `+0x54` | 16 | `velocity` | `dsf_vec4f` | `0x007BF900` | Zap camera pan velocity vector (= PlayerZapController.approach_velocity +0x420); integrated in 0x007BF900 and clamped in 0x007C0180. |
| `dsf_ZapCameraTargetController` | `+0x64` | 4 | `ground_height_current` | `float` | `0x007C0010` | Smoothed ground Y height (= PlayerZapController+0x430, refining selection_param_430); synced from owner+0x68 in 0x007C0010 and snapped to +0x68 in 0x007C24C0. |
| `dsf_ZapCameraTargetController` | `+0x68` | 4 | `ground_height_target` | `float` | `0x007C0010` | Target ground Y height (= PlayerZapController+0x434, refining selection_param_434); synced from owner+0x68 in 0x007C0010. |
| `dsf_ZapCameraTargetController` | `+0x74` | 4 | `mode` | `int32_t` | `0x007C0080` | Target movement mode (jump table 0x007C12CC in 0x007C0E00): 0=FreePan (0x007BF900), 1=TrackVehicle (0x007BFE00), 2=HoldZeroVel, 3=LerpToPoint (0x007BFE90). |
| `dsf_ZapCameraTargetController` | `+0x7C` | 4 | `tracked_vehicle` | `dsf_GameVehicle *` | `0x007BFE00` | Tracked vehicle followed in Mode 1 (0x007BFE00); nulled by IVehicleListener::OnVehicleDeleted (0x007C0050: ecx+0x68 where ecx=this+0x14). |
| `dsf_ZapCameraTargetController` | `+0x80` | 4 | `secondary_tracked_vehicle` | `dsf_GameVehicle *` | `0x007C0080` | Secondary tracked vehicle slot zeroed in 0x007C0080 and nulled by IVehicleListener::OnVehicleDeleted (0x007C0050: ecx+0x6C where ecx=this+0x14). |
| `dsf_ZapCameraTargetController` | `+0x84` | 1 | `flag_84` | `bool8_t` | `0x007C0080` | Initialized to 1 in ZapCameraTargetController_Ctor (0x007C0080). |
| `dsf_ZapCameraTargetController` | `+0x85` | 1 | `selection_enabled` | `bool8_t` | `0x007C0080` | Target selection/movement enable flag (= PlayerZapController.selection_enabled_451 at +0x451); initialized to 1 in 0x007C0080 and toggled in 0x007C24C0. |
| `dsf_ZapCameraTargetController` | `+0x86` | 1 | `allow_wall_slide` | `bool8_t` | `0x007C0180` | Initialized to 0 in 0x007C0080; when 0, 0x007C0180 zeroes velocity on any clamp divergence > 0.01. |
| `dsf_ZapCameraTargetController` | `+0x87` | 1 | `break_track_on_input` | `bool8_t` | `0x007BFE00` | Initialized to 1 in 0x007C0080; when non-zero, stick input (0x007BA370) breaks Mode 1 vehicle tracking in 0x007BFE00. |
| `dsf_PlayerZapTransitionMgr` | `+0x00` | 4 | `vftable` | `ptr32_t` | `0x007C18C0` | Primary vftable 0x00E2E380 ([0]=0x007C1910 Init, [1]=0x007C27F0 ScalarDeletingDtor, [2]=0x007B5340 SetEnabled, [3]=0x007C24C0 Update). |
| `dsf_PlayerZapTransitionMgr` | `+0x04` | 4 | `owner_player_zap` | `dsf_PlayerZapController *` | `0x007C18C0` | Owning dsf_PlayerZapController*; bound in 0x007C1910. |
| `dsf_PlayerZapTransitionMgr` | `+0x14` | 4 | `state` | `dsf_ZapTransitionState` | `0x007C24C0` | Transition state: 0=DSF_ZAP_TRANS_IDLE, 1=DSF_ZAP_TRANS_ACTIVE. |
| `dsf_PlayerZapTransitionMgr` | `+0x18` | 4 | `active_task` | `dsf_IZapTransitionTask *` | `0x007C24C0` | Currently executing IZapTransitionTask* (ClassFactory 0xBD..0xC2 from ObjectPool 0x2A). |
| `dsf_PlayerZapTransitionMgr` | `+0x1C` | 4 | `attached_vehicle_1c` | `dsf_GameVehicle *` | `0x007C18C0` | Zeroed in PlayerZapTransitionMgr_Ctor (0x007C18C0); corresponds directly to PlayerZapController.attached_vehicle_380 (+0x364 + 0x1C = +0x380). |
| `dsf_PlayerZapTransitionMgr` | `+0x20` | 4 | `saved_camera_type` | `dsf_ZapCameraMode` | `0x007C19D0` | Gameplay camera behaviour_type captured before Zap_CameraHandoff (0x007C19D0), default 10; fallback in 0x007C1780. |
| `dsf_PlayerZapTransitionMgr` | `+0x24` | 4 | `requested_camera_mode` | `dsf_ZapCameraMode` | `0x007C1780` | Explicit camera mode override (= PlayerZapController.camera_mode_enum at +0x364 + 0x24 = +0x388), initialized to 10 (DSF_ZAP_CAM_DEFAULT) in 0x007C18C0 and resolved in 0x007C1780. |
| `dsf_PlayerZapTransitionMgr` | `+0x28` | 4 | `current_fov` | `float` | `0x007C24C0` | Current smoothed Zap camera FOV (initialized from levels[req].fov_deg in 0x007C1910). |
| `dsf_PlayerZapTransitionMgr` | `+0x2C` | 4 | `target_fov` | `float` | `0x007C24C0` | Target Zap camera FOV. |
| `dsf_PlayerZapTransitionMgr` | `+0x30` | 4 | `fov_lerp_up` | `float` | `0x007C24C0` | FOV interpolation rate when zooming out/increasing FOV (initialized to 0.07f from 0x00DDA9CC in 0x007C1910). |
| `dsf_PlayerZapTransitionMgr` | `+0x34` | 4 | `fov_lerp_down` | `float` | `0x007C24C0` | FOV interpolation rate when zooming in/decreasing FOV (initialized to 0.07f from 0x00DDA9CC in 0x007C1910). |
| `dsf_ZapTargetSelector` | `+0x00` | 4 | `vftable` | `ptr32_t` | `0x007C2830` | Primary vftable 0x00E2E3D0 ([0]=0x007C3A70 Init, [1]=0x007C3B00 ScalarDeletingDtor, [2]=0x007C2C80 SetEnabled, [3]=0x007C3A50 Update). |
| `dsf_ZapTargetSelector` | `+0x04` | 4 | `owner_player_zap` | `dsf_PlayerZapController *` | `0x007C3390` | Owning dsf_PlayerZapController*. |
| `dsf_ZapTargetSelector` | `+0x14` | 4 | `destruction_listener` | `ptr32_t` | `0x007C2850` | Embedded IVehicleListener vftable 0x00E2E8FC (installed in PlayerZapController_Ctor @ 0x007CD06E); registered on +0x18/+0x1C/+0x20. |
| `dsf_ZapTargetSelector` | `+0x18` | 4 | `ray_target_vehicle` | `dsf_GameVehicle *` | `0x007C2850` | Primary ray/proximity-selected GameVehicle*; cleared by 0x007C2BF0 and promoted from candidate_vehicle in 0x007C2CB0. |
| `dsf_ZapTargetSelector` | `+0x1C` | 4 | `override_vehicle` | `dsf_GameVehicle *` | `0x007C28E0` | Script/forced override target vehicle; returned with priority over ray_target_vehicle by ZapTargetSelector_GetTarget (0x007C28E0). |
| `dsf_ZapTargetSelector` | `+0x20` | 4 | `candidate_vehicle` | `dsf_GameVehicle *` | `0x007C2CB0` | Pending candidate GameVehicle* being evaluated for dwell/promotion in 0x007C2CB0; unregistered and nulled in 0x007C2BF0. |
| `dsf_ZapTargetSelector` | `+0x24` | 4 | `candidate_dwell_time` | `float` | `0x007C2CB0` | Accumulated dwell time in seconds on candidate_vehicle (+0x20), incremented by tick_interval*(1/120) in 0x007C2CB0 and zeroed in 0x007C2BF0. |
| `dsf_ZapTargetSelector` | `+0x28` | 1 | `flag_28` | `bool8_t` | `0x007C2CB0` | Target swap gate flag (= PlayerZapController+0x360, cleared in ZapSpawnValidator_Update @ 0x007BEEDE); compared against flag_29 in 0x007C2CB0. |
| `dsf_ZapTargetSelector` | `+0x29` | 1 | `flag_29` | `bool8_t` | `0x007C2CB0` | Paired target swap gate flag (= PlayerZapController+0x361); target replacement proceeds in 0x007C2CB0 only when flag_29 == flag_28. |
| `dsf_ZapTargetSelector` | `+0x2A` | 1 | `target_dirty` | `bool8_t` | `0x007C2850` | Set to 1 on target assignment (0x007C2850) or initial commit (0x007C2CB0); cleared by ZapTargetSelector_ClearTargets (0x007C2BF0). |
| `dsf_IZapTransitionTask` | `+0x00` | 4 | `vftable` | `ptr32_t` | `0x007C24C0` | Task vftable: [0]=+0x00 ScalarDeletingDtor, [1]=+0x04 IsComplete, [2]=+0x08 IsAborted, [3]=+0x0C Init(owner), [4]=+0x10 OnComplete, [5]=+0x14 OnAbort, [6]=+0x18 SetVehicle/Notify, [7]=+0x1C SetTargetPoint, [8]=+0x20 Tick, [9]=+0x24 InitExtended. |
| `dsf_IZapTransitionTask` | `+0x04` | 4 | `owner_player_zap` | `dsf_PlayerZapController *` | `0x007C1DD0` | Owning dsf_PlayerZapController* stored in 0x007CAFF0 (Task 0xBD/0xC2) and read in Tick/OnComplete. |
| `dsf_IZapTransitionTask` | `+0x08` | 4 | `vehicle_listener_vtbl` | `ptr32_t` | `0x007C1DD0` | Secondary IVehicleListener vftable on EnterLevel0 tasks 0xBD (0x00E2E8B0) and 0xC2 (0x00E2E7D4). |
| `dsf_IZapTransitionTask` | `+0x0C` | 4 | `target_vehicle` | `dsf_GameVehicle *` | `0x007C1DD0` | Target GameVehicle* on EnterLevel0 tasks 0xBD/0xC2 (checked in 0x007CA7E0 and passed to spoolsystem_SetSpoolCentreAttachment in 0x007C6D20/0x007C8870). |
| `dsf_IZapTransitionTask` | `+0x10` | 4 | `prev_tracked_vehicle` | `dsf_GameVehicle *` | `0x007C1DD0` | Previously tracked vehicle copied from owner+0x44C (target_controller.secondary_tracked_vehicle) in 0x007CAFF0. |
| `dsf_IZapTransitionTask` | `+0x1C` | 4 | `duration_sec` | `float` | `0x007C1DD0` | Total transition duration in seconds compared against elapsed_sec (+0x94) in Task 0xBD Tick (0x007CA7E0). |
| `dsf_IZapTransitionTask` | `+0x94` | 4 | `elapsed_sec` | `float` | `0x007C1DD0` | Elapsed transition time in seconds on Task 0xBD (zeroed in 0x007CAFF0, stepped by 1/120 s in 0x007CA7E0). |
| `dsf_PlayerZapController` | `+0x04` | 192 | `road_and_camera_state` | `uint8_t[0xC0]` | `0x007C09F0` | Embedded sub-object constructed by 0x007B7CC0 (+0x004..+0x0C3); holds camera_handoff_flag (+0x5A), road_param (+0x5C/+0x60), road_sample_pos (+0x64..+0x73, Y at +0x68), road_segment (+0x84), road_flag (+0x88). |
| `dsf_PlayerZapController` | `+0x68` | 4 | `road_sample_y` | `float` | `0x007C0010` | Y coordinate of vec4 road/ground sample at +0x64..+0x73; copied to target_controller.ground_height_target/current (+0x434/+0x430) in 0x007C0010. |
| `dsf_PlayerZapController` | `+0x84` | 4 | `current_road_segment` | `void *` | `0x007C09F0` | Pointer to active road network segment (stride 0x34 in DAT_016DA800) checked against restricted segments in 0x007C09F0. |
| `dsf_PlayerZapController` | `+0x88` | 2 | `current_road_handle` | `uint16_t` | `0x007C09F0` | Road handle passed to nearest-road query 0x007DD9C0 in 0x007C09F0 and 0x007BDBB0. |
| `dsf_PlayerZapController` | `+0x1AC` | 4 | `eligibility_block_state` | `int32_t` | `0x007C3390` | Resolves Wave 2a open question: ZapTargetSelector_IsVehicleZappable (0x007C3390 @ 0x007C33EA) passes (owner + 0x108) to ZapTargetEligibility_IsUnblocked (0x007B18F0), testing *(int32_t*)(owner + 0x108 + 0xA4) == 0. |
| `dsf_PlayerZapController` | `+0x1BC` | 4 | `pan_speed_multiplier` | `float` | `0x007BF900` | Scalar multiplier applied to interpolated level pan speed (0x007BC110) in ZapCameraTargetController_StepFreePan (0x007BF900). |
| `dsf_PlayerZapController` | `+0x364` | 56 | `transition_mgr` | `dsf_PlayerZapTransitionMgr` | `0x007C18C0` | Embedded dsf_PlayerZapTransitionMgr (+0x364..+0x39B, ctor 0x007C18C0, dtor 0x007C2110); subsumes attached_vehicle_380 (+0x380=+0x1C) and camera_mode_enum (+0x388=+0x24). |
| `dsf_PlayerZapController` | `+0x39C` | 48 | `zap_state` | `dsf_PlayerZapState` | `0x007C19D0` | Embedded dsf_PlayerZapState (+0x39C..+0x3CB, ctor 0x007BAA20, dtor 0x007BAAB0); +0x14=current (+0x3B0), +0x18=requested (+0x3B4), +0x1C=active (+0x3B8), +0x20=camera_level_float (+0x3BC), +0x24=committed (+0x3C0). |
| `dsf_PlayerZapController` | `+0x3CC` | 136 | `camera_target_controller` | `dsf_ZapCameraTargetController` | `0x007C0080` | Embedded dsf_ZapCameraTargetController (+0x3CC..+0x453, ctor 0x007C0080, dtor 0x007C0160); subsumes target_pos (+0x40C), ground_height_offset (+0x41C), approach_velocity (+0x420), ground_height_current/target (+0x430/+0x434), and selection_enabled_451 (+0x451). |
| `dsf_PlayerZapController` | `+0x40C` | 16 | `zap_target_pos` | `dsf_vec4f` | `0x007C2FB0` | Alias of camera_target_controller.target_pos (+0x3CC+0x40); read directly in 0x007C2FB0 and 0x007C3670. |
| `dsf_PlayerZapController` | `+0x41C` | 4 | `zap_ground_height_offset` | `float` | `0x007C2FB0` | Alias of camera_target_controller.ground_height_offset (+0x3CC+0x50); subtracted from target_pos.y in 0x007C2FB0 (-3.0f tunnel cutoff) and 0x007C3670. |
| `dsf_PlayerZapController` | `+0x454` | 240 | `visual_controller` | `dsf_ZapVisualController` | `0x007C19D0` | Embedded dsf_ZapVisualController (+0x454..+0x543, ctor 0x007B8BC0, dtor 0x007B8EF0); notified of new ZapCamera via 0x007CCC90 -> 0x007B9F30. |
| `dsf_PlayerZapController` | `+0x544` | 40 | `callback_dispatcher` | `dsf_IZapComponent` | `0x007C20D0` | Embedded Lua transition callback dispatcher (+0x544..+0x56B, ctor 0x007AD2E0, dtor 0x007AD310); hosts 0x007AD450/0x007AD4B0/0x007AD510. |
| `dsf_PlayerZapController` | `+0x5FC` | 1252 | `vehicle_lists_verified` | `dsf_ZapVehicleListMgr` | `0x007C3390` | Exact ctor/dtor offset of embedded dsf_ZapVehicleListMgr proven by 0x007CD0FC (lea ecx, [esi+0x5FC]; call 0x007BBC90) and 0x007CCD08 (call 0x007BB910): spans +0x5FC..+0xADF (0x4E4B, exact fit before ZapTimeController at +0xAE0; refines prior +0x5F4 hypothesis). |
| `dsf_PlayerZapController` | `+0xAE0` | 44 | `time_controller` | `dsf_ZapTimeController` | `0x007C1DD0` | Exact ctor/dtor offset of embedded dsf_ZapTimeController (+0xAE0..+0xB0B, 0x2CB, ctor 0x007BD900, dtor 0x007BD960; refines generic hud_element_ae0_vtbl). |
| `dsf_PlayerZapController` | `+0xB0C` | 44 | `spawn_validator` | `dsf_ZapSpawnValidator` | `0x007BE3C0` | Exact embedded dsf_ZapSpawnValidator (+0xB0C..+0xB37, 0x2CB, ctor 0x007BE3C0, dtor 0x007BE780; refines generic online_controller_b_vtbl). |
| `dsf_PlayerZapController` | `+0xB4C` | 4 | `pan_damping_override_flag` | `int32_t` | `0x007BF900` | When non-zero, ZapCameraTargetController_StepFreePan (0x007BF900) scales velocity (+0x54..+0x63) by DAT_00F2E830 (1.0f). |
| `dsf_PlayerZapController` | `+0xE4C` | 28 | `selector_range_table` | `float[7]` | `0x007C2B30` | 7-float targeting range config copied in 0x007C2B30 and 0x007C3670: [1] is retention radius at level 1, [3] is retention radius at higher levels. |
| `dsf_PlayerZapController` | `+0xE70` | 4 | `max_road_snap_dist` | `float` | `0x007C09F0` | Maximum allowed XZ distance from nearest road projection for levels <= 3 in ZapCameraTargetController_IsTargetOverClearRoad (0x007C09F0). |
| `dsf_PlayerZapController` | `+0xEE0` | 1 | `flag_ee0` | `bool8_t` | `0x007C19D0` | Trailing boolean zeroed at end of PlayerZapController_Ctor (0x007CD13F: mov byte ptr [esi+0xEE0], bl). |
| `dsf_ZapLevelSettings` | `+0x10` | 4 | `pan_block_height_scale` | `float` | `0x007C0180` | Read at owner + 0xB84 + level*0x54 (= levels[level]+0x10) in 0x007C0180 to scale the 0.15 clamp-block divergence threshold quadratically above level 1. |
| `dsf_ZapLevelSettings` | `+0x28` | 4 | `pan_damping` | `float` | `0x007BF900` | Read at owner + 0xB9C + requested_level*0x54 (= levels[req]+0x28) in 0x007BF900 as acceleration/damping rate for free-pan velocity integration. |
| `dsf_ZapLevelSettings` | `+0x2D` | 1 | `can_target_vehicles` | `bool8_t` | `0x007C2B30` | Read at owner + 0xBA1 + current_level*0x54 (= levels[cur]+0x2D) in 0x007C3670; clears targets when != 1. |
| `dsf_ZapCamera` | `+0x4C4` | 4 | `height` | `float` | `0x007C19D0` | Initial vertical offset (camera.y - target.y) written by Zap_CameraHandoff (0x007C19D0 @ 0x007C1CDC). |
| `dsf_ZapCamera` | `+0x4E0` | 4 | `local_id` | `int32_t` | `0x007C19D0` | Owning local player viewport index written by Zap_CameraHandoff (0x007C19D0 @ 0x007C1D39). |
| `dsf_ZapCamera` | `+0x4E5` | 1 | `low_level_flag_a` | `bool8_t` | `0x007C24C0` | Set to (owner->camera_level_float <= 1.6f) every tick in PlayerZapTransition_Update (0x007C24C0). |
| `dsf_ZapCamera` | `+0x4E6` | 1 | `low_level_flag_b` | `bool8_t` | `0x007C24C0` | Set to (owner->camera_level_float <= 1.6f) alongside +0x4E5 in PlayerZapTransition_Update (0x007C24C0). |
| `dsf_LineSegmentQuery` | `+0x00` | 16 | `seg_start` | `dsf_vec4f` | `0x007C12E0` | Segment endpoint A (initialized to (0,0,0,1) in 0x007C1580). |
| `dsf_LineSegmentQuery` | `+0x10` | 16 | `seg_end` | `dsf_vec4f` | `0x007C12E0` | Segment endpoint B (initialized to (0,0,0,1) in 0x007C1580). |
| `dsf_LineSegmentQuery` | `+0x20` | 16 | `query_point` | `dsf_vec4f` | `0x007C12E0` | Query point P (initialized to (0,0,0,1) in 0x007C1580). |
| `dsf_LineSegmentQuery` | `+0x30` | 16 | `seg_delta` | `dsf_vec4f` | `0x007C12E0` | Computed segment vector D = B - A in 0x007C12E0. |
| `dsf_LineSegmentQuery` | `+0x40` | 16 | `clamped_t` | `dsf_vec4f` | `0x007C12E0` | Clamped projection parameter t in [0,1] replicated across 4 lanes via 0x00419A00 (initialized to FLT_MAX in 0x007C1580). |
| `dsf_LineSegmentQuery` | `+0x50` | 16 | `offset_to_point` | `dsf_vec4f` | `0x007C12E0` | Vector from closest point to query point (P - closest_point) in 0x007C12E0. |
| `dsf_LineSegmentQuery` | `+0x60` | 16 | `closest_point` | `dsf_vec4f` | `0x007C12E0` | Closest point A + D * clamped_t on segment in 0x007C12E0. |
| `dsf_LineSegmentQuery` | `+0x70` | 4 | `dist_sq` | `float` | `0x007C12E0` | Squared distance \|P - closest_point\|^2 computed in 0x007C12E0. |
| `dsf_CityLockManager` | `+0xA98` | 16 | `closest_boundary_point` | `dsf_vec4f` | `0x007C2D90` | Closest world point on the active CityLock boundary polygon returned by 0x007D15A0 to ZapTargetSelector_IsVehicleWithinCityLockSafety (0x007C2D90). |

---

## 4. Verified Globals & Vftables

| VA | RVA | Name | Type | Notes |
|---|---|---|---|---|
| `0x00E2E204` | `0xA2E204` | `g_ZapSpawnValidatorVftable` | `void *[6]` | Primary vftable for dsf_ZapSpawnValidator: [0]=0x009275C0, [1]=0x007BF850 (ScalarDeletingDtor), [2]=0x007B5340 (SetEnabled), [3]=0x007BEE90 (Update), [4]=0x007BDBA0, [5]=0x007BDBB0 (RoadSnapCheck). |
| `0x00E2E2F4` | `0xA2E2F4` | `g_ZapCameraTargetController_VehicleListenerVftable` | `void *[2]` | Secondary IVehicleListener vftable at dsf_ZapCameraTargetController+0x14: [0]=0x007C1700 (sub ecx,0x14; jmp 0x007C1710), [1]=0x007C0050 (OnVehicleDeleted). |
| `0x00E2E2FC` | `0xA2E2FC` | `g_ZapCameraTargetControllerVftable` | `void *[4]` | Primary vftable for dsf_ZapCameraTargetController: [0]=0x007C04A0 (Init), [1]=0x007C1710 (ScalarDeletingDtor), [2]=0x007B5340 (SetEnabled), [3]=0x007C0E00 (Update). |
| `0x00E2E380` | `0xA2E380` | `g_PlayerZapTransitionMgrVftable` | `void *[4]` | Primary vftable for dsf_PlayerZapTransitionMgr: [0]=0x007C1910 (Init), [1]=0x007C27F0 (ScalarDeletingDtor), [2]=0x007B5340 (SetEnabled), [3]=0x007C24C0 (PlayerZapTransition_Update). |
| `0x00E2E3D0` | `0xA2E3D0` | `g_ZapTargetSelectorVftable` | `void *[4]` | Primary vftable for dsf_ZapTargetSelector: [0]=0x007C3A70 (Init), [1]=0x007C3B00 (ScalarDeletingDtor), [2]=0x007C2C80 (SetEnabled), [3]=0x007C3A50 (Update). |
| `0x00E2E884` | `0xA2E884` | `g_ZapTransitionTask0xBDVftable` | `void *[12]` | Primary vftable for ClassFactory 0xBD (base EnterLevel0 task, size 0x98, instantiated by 0x007C1DD0): [0]=0x007CB940, [1]=0x007CA580, [2]=0x007CA5A0, [3]=0x007CA640, [4]=0x007CAC00, [8]=0x007CA7E0, [9]=0x007CAFF0. |
| `0x00F2DD70` | `0xB2DD70` | `g_ZapLevel_One` | `int32_t` | Constant Zap level 1 (initial value = 1); used across 0x007C0180, 0x007C1E70, 0x007C24C0, 0x007C2B30. |
| `0x00F2DD78` | `0xB2DD78` | `g_ZapLevel_Three` | `int32_t` | Constant Zap level 3 (initial value = 3); upper bound for road-snap checks in 0x007C09F0. |
| `0x00F2DD80` | `0xB2DD80` | `g_ZapLevel_Five` | `int32_t` | Constant Zap level 5 (initial value = 5); triggers EnterLevel5 (0xC0) / LeaveLevel5 (0xC1) tasks in 0x007C2140. |
| `0x00F2DD84` | `0xB2DD84` | `g_ZapLevel_Six` | `int32_t` | Constant Zap level 6 (initial value = 6); selects levels[6].+0x14 leave-level-0 parameter in 0x007C2140. |
| `0x00F2DD88` | `0xB2DD88` | `g_ZapLevel_Seven` | `int32_t` | Constant Zap level 7 (initial value = 7); selects levels[7].+0x14 leave-level-0 parameter in 0x007C2140. |
| `0x00F2E830` | `0xB2E830` | `g_ZapPanOverrideScale` | `float` | Pan velocity multiplier (initial value 1.0f = 0x3F800000) applied in 0x007BF900 when owner+0xB4C != 0. |
| `0x00F2E834` | `0xB2E834` | `g_ZapPanStopVelSq` | `float` | Squared velocity stop threshold (initial value 0.13f = 0x3E051EB8) in ZapCameraTargetController_StepFreePan (0x007BF900). |
| `0x00F2E838` | `0xB2E838` | `g_ZapPanIdleDamping` | `float` | Per-tick idle velocity damping factor (initial value 0.95f = 0x3F733333) in ZapCameraTargetController_StepFreePan (0x007BF900). |
| `0x00F2E83C` | `0xB2E83C` | `g_ZapTargetReachedPointCallbackName` | `const char *` | Pointer to "targetReachedPointCallback" (0x00E2E2D8) invoked on Lua _G upon Mode 3 lerp completion in 0x007BFE90. |
| `0x00F2E848` | `0xB2E848` | `g_ZapRoadQueryRadius` | `float` | Road search radius (initial value 3.0f = 0x40400000) passed to 0x007DD9C0 in ZapCameraTargetController_IsTargetOverClearRoad (0x007C09F0). |
| `0x00F2E8C8` | `0xB2E8C8` | `g_ZapCameraHandoffDistPad` | `float` | Minimum camera distance padding (initial value 0.01f = 0x3C23D70A) added to ZapCamera+0x4BC in Zap_CameraHandoff (0x007C19D0). |
| `0x00F2E8CC` | `0xB2E8CC` | `g_ZapCameraLowLevelThreshold` | `float` | Camera level float threshold (initial value 1.6f = 0x3FCCCCCD) governing ZapCamera+0x4E5/+0x4E6 in PlayerZapTransition_Update (0x007C24C0). |
| `0x01437DBC` | `0x1037DBC` | `g_ZapTransitionPool0x2ARefCount` | `int32_t` | Reference count for shared ObjectPool 0x2A (capacity 2, max elem 0xDC for all 6 IZapTransitionTask classes), incremented in 0x007C18C0 and decremented in 0x007C2110/0x007C27F0. |


---

# Campaign C — Band 3C Report: Zap Target Selection, Event Commands & Concrete `IZapTransitionTask` Subclasses (`0xBE..0xC2`)

**Build:** `Driver.exe` PC 1.04 (`pc-1.04`, image base `0x00400000`)  
**Source Slice:** `work/band3/zap_part3.c` (`0x007C3670–0x007CA1F0`)  
**Machine-Readable Findings:** `work/band3/b3c_findings.json`  
**Baseline References:** [ZapController.h](../types/include/ZapController.h), [functions.jsonl](../symbols/functions.jsonl)

**Closure Summary:** **53 / 53 functions** (`100%` exhaustive), **102 statically proven struct fields**, **16 globals**, **2 structural corrections** to `ZapController.h`.

---

## 1. Key Discoveries & Structural Corrections

### 1.1 Major Layout Correction: `dsf_PlayerZapController.levels[9]` Begins at `+0xB58` (Not `+0xB74`)
- **Prior Header (`ZapController.h`)**: Placed `dsf_ZapLevelSettings levels[9]` at `+0xB74..+0xE67` with `fov_deg` at `+0x00`.
- **Static Ground Truth**: `0x007C5580` (`ZapTransitionTask_LeaveLevel0_Tick`), `0x007BAC40`, `0x007BAED0`, and `0x007C0180` explicitly index `entry_base = level * 0x54 + 0xB58 + playerZap`:
  - `entry + 0x1C` (`+0xB74`): `float fov_deg`
  - `entry + 0x20` (`+0xB78`): `bool8_t is_locked`
  - `entry + 0x24` (`+0xB7C`): `float min_height`
  - `entry + 0x28` (`+0xB80`): `float target_camera_param_4bc` *(replaces misnamed `target_height` — always routed to `ZapCamera+0x4BC` and `0x005B9340`, while `+0xB7C` drives `PlayerZapController->current_height_590`)*
  - `entry + 0x30` (`+0xB88`): `float spool_radius`
  - `entry + 0x48` (`+0xBA0`): `bool8_t can_select_vehicles`
  - `entry + 0x49` (`+0xBA1`): `bool8_t can_highlight_vehicles` *(newly proven gate in `0x007C3670`)*
  - `entry + 0x4A` (`+0xBA2`): `bool8_t can_zoom_out`
  - `entry + 0x4B` (`+0xBA3`): `bool8_t can_zoom_in`
- **Exact Byte-Aligned Proof**: `0xB58 + 9 * 0x54 = 0xB58 + 0x2F4 = 0xE4C` — landing **exact to the byte** on the 7-dword (`0x1C`-byte) `dsf_ZapTargetSelectionParams` struct at **`+0xE4C..+0xE67`** copied in `0x007C3670` and `0x007C2B30` (`query_radius_level1`, `keep_radius_level1`, `query_radius_default`, `keep_radius_default`).

### 1.2 All 5 Concrete `IZapTransitionTask` Subclasses (`0xBE..0xC2`) Closed
All transition task ticks run at **120 Hz fixed substep** (`dt = 0.008333334f` = `1/120` s):

| ClassFactory ID | Concrete Class | Vtable | Key Functions in Band 3C | Curve / Timer Math |
|---|---|---|---|---|
| `0xBE` | `dsf_ZapTransitionTask_Standard` | *(aerial L1–L4)* | `0x007C5D20`, `0x007C5E00`, `0x007C5EA0`, `0x007C5F30` | Proportional gain `DAT_00f2eea0 * |delta|` clamped to `[0, playerZap+0xEC0]`; FOV lerped across `[L1, L4]`; orbit angle wrapped mod `2*PI` with Lua `"ZAPangleAditionalMultiplier"` (`_DAT_00f2eea4`) |
| `0xBF` | `dsf_ZapTransitionTask_LeaveLevel0` | *(L0 → aerial)* | `0x007C5410`, `0x007C5580` | `elapsed` (`+0x08`) -> `duration` (`+0x0C`, default `playerZap+0xEB8`); `ZapCamera+0x4BC` uses **8th-power ease-in `t^8`** when `+0x13 != 0` else linear `1/120` s; height enforces terrain clearance `ground_y - target_y + _DAT_00f2eda8`; fast-forwards in a `while` loop while camera intersects `departing_vehicle (+0x44C)` (`0x007CD150`) |
| `0xC0` | `dsf_ZapTransitionTask_EnterLevel5` | `0x00E2E73C` (base `0x00E2E694`) | `0x007C6640`, `0x007C67D0`, `0x007C6990` | Duration **`2.0 s`** (`0x40000000`), **quadratic ease-out** `f = clamp(1 - (1 - elapsed * 0.5)^2, 0, 1)` from Level 4 (`DAT_00f2dd7c`) to Level 5 (`DAT_00f2dd80`); forces `playerZap+0x440 = 2` (backup `+0x444`) |
| `0xC1` | `dsf_ZapTransitionTask_LeaveLevel5` | `0x00E2E630` (base `0x00E2E694`) | `0x007C58F0`, `0x007C5A80`, `0x007C5C30` | Duration **`2.5 s`** (`0x40200000`), **quadratic ease-in** `f = clamp((elapsed * 0.4)^2, 0, 1)` from Level 5 (`DAT_00f2dd80`) to Level 4 (`DAT_00f2dd7c`); forces `playerZap+0x440 = 2` (backup `+0x444`) |
| `0xC2` | `dsf_ZapTransitionTask_EnterLevel0` | `0x00E2E810` (+`0x08`=`0x00E2E7D4`, +`0x98`=`0x00E2E7CC`) | `0x007C6A90`, `0x007C6BB0`, `0x007C6D20`, `0x007C7590`, `0x007C7940`, `0x007C7D30`, `0x007C84E0`, `0x007C8770`, `0x007C8870`, `0x007CA1F0` | Async Engine+`0x138` spline pathfinding (`path_query_handle +0xA4`, `spline_path_obj +0xA8`, `ClassFactory(0x6A)` vehicle tracker `+0xAC`); easing via `0x005CCCB0`; `3.3 s` (`0x40533333`) direct long-distance duration; two-phase handoff (`+0x9F -> +0xA1`, Phase 2 = `playerZap+0xEBC`, ×1.25 above Level 3); `[0.45 s, DAT_00f2f0cc]` non-sim spool & FastZap fade window; `0.1256637 rad` (`7.2°`) look-at roll (`0x007C7590`) |

### 1.3 Four Concrete `IZapEvent` Command Dispatchers (`0x007C40D0–0x007C51E0`)
All four share base destructor `IZapEvent_Dtor` (`0x007C41E0`, vtable `0x00E2E420`):
1. **`dsf_ZapEvent_OnLeaveLevel`** (`0x00E2E428`, caller `0x007AD3F0`): Enables Zap flare (`0x007B8FA0(1)`) and embedded `IEnableable` HUD/reticle/target-selector (`+0x5A8`, `+0x5D8`, `+0x338`) when leaving Level 0.
2. **`dsf_ZapEvent_OnExitZap`** (`0x00E2E4B0`, caller `ZapController_OnExitZapCB` `0x007AD360`): Syncs SNV ownership, resets Zap state (`0x007BB270`), restores dynamic chase camera (`0x005AA520`), refreshes HUD & clears target selector.
3. **`dsf_ZapEvent_OnLevelChanged`** (`0x00E2E4F8`, caller `0x007AD320`): `ZapTransition_OnLevelChanged` (`0x007C4480`) — spool radius switching (`+0xB88` vs `_DAT_00f2ec84`), HDR `{10.0, 10.5, 11.0, 1.0}` `GameVehicle_ZapFlash`, Lua callback, `Engine+0x200+0x1661D`.
4. **`dsf_ZapEvent_OnArriveLevel0`** (`0x00E2E540`, caller `0x007AD3A0`): `ZapTransition_OnArriveLevel0` (`0x007C4B70`) + `ZapEvent_EmitCallbackOnZapLevelReached` (`0x007C4B10`) — LOD spool, `"IsMultiplayerBus"`, SNV sync, `CallbackOnZapToVehicle`, approach-velocity boost (clamped `71.52308` m/s), spool restore (`_DAT_00f2ed14`).

### 1.4 Spooling & Non-Resident FastZap Triggers
- **Raymarch Residency Check (`0x007C84E0`)**: Reads streaming cell size `S = *(float *)(*(Engine+0x200 + 0x16604) + 8)`. Returns `0` (resident) if `dist² <= S²`; returns `1` (non-resident) if `dist² >= 5 * S²`; otherwise steps in `S`-sized increments calling `0x0059F450(&xz)` until the first non-resident cell.
- **Spool Triggers**:
  - `0x007C4480`: On `to_level > 0`, sets spool radius to `levels[to].spool_radius (+0xB88)`, sets `Engine+0x200+0x1661D = 1`, and detaches spool centre (`spoolsystem_SetSpoolCentreAttachment(0, local_id)`).
  - `0x007C4B70`: On Level-0 arrival, calls `VehicleLodSpooler_RequestVehicle`, restores driving spool radius `_DAT_00f2ed14`, and clears `Engine+0x200+0x1661D = 0`.
  - `0x007C8870` & `0x007C6D20`: On non-resident long-distance EnterLevel0, activates `spoolsystem_SetNonSimSpoolCentre(local_id, 1)` and attaches spool centre to `target_vehicle`, fades via `Engine+0x3B8` (`+0x23A0 = 2`, saving `+0x23BC` in `+0xD9`) during `[0.45 s, DAT_00f2f0cc]`, then releases screen fade and triggers `"FastZap"` mood (`0x00658D60`, `0x0049F970(..., 0.45f)`) + corona (`0x007B94A0`). Destructor `0x007CA1F0` and abort `0x007C7940` guarantee `spoolsystem_SetNonSimSpoolCentre(local_id, 0)` cleanup.

---

## 2. Exhaustive 53-Function Closure Table (`0x007C3670–0x007CA1F0`)

| # | VA | RVA | Size | Canonical Name | Class | Summary |
|---:|---|---|---:|---|---|---|
| 1 | `0x007C3670` | `0x3C3670` | 992 | `ZapTargetSelector_SelectBestVehicle` | `dsf_ZapTargetSelector` | Per-frame spatial vehicle selection cascade (query 10 nearest, keep-radius retention, ray-score -> zappable -> projected fallback, swap resolution) |
| 2 | `0x007C3A50` | `0x3C3A50` | 30 | `ZapTargetSelector_Update` | `dsf_ZapTargetSelector` | Per-tick update gate: calls `0x007C3670` when `selection_suppressed (+0x28) == 0`, mirrors `+0x28 -> +0x29` |
| 3 | `0x007C3AA0` | `0x3C3AA0` | 36 | `FixedVehicleList10_PopBack` | `dsf_FixedVehicleList10` | Pops tail node (`+0x84`) of 10-slot fixed intrusive list back to freelist |
| 4 | `0x007C3AD0` | `0x3C3AD0` | 45 | `FixedVehicleList_Contains` | `dsf_FixedVehicleList10` | Linear search over `[begin, end)` checking `node->game_vehicle == *target` |
| 5 | `0x007C3B00` | `0x3C3B00` | 43 | `ZapTargetSelector_ScalarDeletingDtor` | `dsf_ZapTargetSelector` | MSVC scalar deleting dtor (`0x00E2E3D0`, resets `+0x14` `IVehicleListener`, calls `0x007B6E40`) |
| 6 | `0x007C3B30` | `0x3C3B30` | 81 | `FixedVehicleList10_PushBackPtr` | `dsf_FixedVehicleList10` | Appends `GameVehicle*` node from bump/freelist pool before sentinel `+0x84` |
| 7 | `0x007C3B90` | `0x3C3B90` | 81 | `FixedFloatList10_PushBack` | `dsf_FixedFloatList10` | `FixedList<float, 10>::PushBack` instantiation paired with `0x007C3B30` |
| 8 | `0x007C3BF0` | `0x3C3BF0` | 424 | `ZapTargetSelector_InsertNearestCandidate` | `dsf_ZapTargetSelector` | Sorted top-10 insertion into parallel `(dist_sq, GameVehicle*)` fixed lists with tail eviction |
| 9 | `0x007C3DA0` | `0x3C3DA0` | 812 | `ZapTargetSelector_QueryNearbyVehicles` | `dsf_ZapTargetSelector` | Spatial grid query (`0x008CC440`, 700-cell stack pool) returning up to 10 closest vehicles incl. towed child vehicles (`+0x574`) |
| 10 | `0x007C40D0` | `0x3C40D0` | 34 | `ZapEvent_OnLeaveLevel_Ctor` | `dsf_ZapEvent_OnLeaveLevel` | Constructs `0x00E2E428` event (`+0x04 ctx`, `+0x08 owner`, `+0x0C level`) |
| 11 | `0x007C4100` | `0x3C4100` | 11 | `ZapEvent_OnLeaveLevel_Dtor` | `dsf_ZapEvent_OnLeaveLevel` | Non-deleting dtor for `0x00E2E428` -> `0x007C41E0` |
| 12 | `0x007C4110` | `0x3C4110` | 159 | `ZapEvent_OnLeaveLevel_Execute` | `dsf_ZapEvent_OnLeaveLevel` | On leaving Level 0: queries `player_position`, sets `+0x51C=1`, calls `FPPShowZapFlare(1)`, enables `+0x5A8/+0x5D8/+0x338` |
| 13 | `0x007C41B0` | `0x3C41B0` | 36 | `ZapEvent_OnLeaveLevel_ScalarDeletingDtor` | `dsf_ZapEvent_OnLeaveLevel` | Scalar deleting dtor for `0x00E2E428` |
| 14 | `0x007C41E0` | `0x3C41E0` | 7 | `IZapEvent_Dtor` | `dsf_IZapEvent` | Shared base dtor resetting vtable to `0x00E2E420` |
| 15 | `0x007C41F0` | `0x3C41F0` | 39 | `ZapEvent_OnExitZap_Ctor` | `dsf_ZapEvent_OnExitZap` | Constructs `0x00E2E4B0` event (`+0x04 ctx`, `+0x08 owner`, `+0x0C gv`, `+0x10 skip_flag`) |
| 16 | `0x007C4220` | `0x3C4220` | 11 | `ZapEvent_OnExitZap_Dtor` | `dsf_ZapEvent_OnExitZap` | Non-deleting dtor for `0x00E2E4B0` -> `0x007C41E0` |
| 17 | `0x007C4230` | `0x3C4230` | 480 | `ZapEvent_OnExitZap_Execute` | `dsf_ZapEvent_OnExitZap` | Finalizes native Zap exit (SNV sync, reset state `0x007BB270`, restore chase camera `0x005AA520`, update HUD, clear target) |
| 18 | `0x007C4410` | `0x3C4410` | 36 | `ZapEvent_OnExitZap_ScalarDeletingDtor` | `dsf_ZapEvent_OnExitZap` | Scalar deleting dtor for `0x00E2E4B0` |
| 19 | `0x007C4440` | `0x3C4440` | 43 | `ZapEvent_OnLevelChanged_Ctor` | `dsf_ZapEvent_OnLevelChanged` | Constructs `0x00E2E4F8` event (`+0x04 lua_cb`, `+0x08 owner`, `+0x0C from`, `+0x10 to`) |
| 20 | `0x007C4470` | `0x3C4470` | 11 | `ZapEvent_OnLevelChanged_Dtor` | `dsf_ZapEvent_OnLevelChanged` | Non-deleting dtor for `0x00E2E4F8` -> `0x007C41E0` |
| 21 | `0x007C4480` | `0x3C4480` | 1536 | `ZapTransition_OnLevelChanged` | `dsf_ZapEvent_OnLevelChanged` | Canonical level-change handler (camera handoff, timers, ambience, HDR `ZapFlash`, Lua cb, spool radius `+0xB88` / `_DAT_00f2ec84`, commit level) |
| 22 | `0x007C4A80` | `0x3C4A80` | 36 | `ZapEvent_OnLevelChanged_ScalarDeletingDtor` | `dsf_ZapEvent_OnLevelChanged` | Scalar deleting dtor for `0x00E2E4F8` |
| 23 | `0x007C4AB0` | `0x3C4AB0` | 69 | `ZapEvent_OnArriveLevel0_Ctor` | `dsf_ZapEvent_OnArriveLevel0` | Constructs `0x00E2E540` event (`+0x08 owner`, `+0x0C gv`, `+0x10 level`, `+0x14..+0x16 flags`, `+0x18 local_id`) |
| 24 | `0x007C4B00` | `0x3C4B00` | 11 | `ZapEvent_OnArriveLevel0_Dtor` | `dsf_ZapEvent_OnArriveLevel0` | Non-deleting dtor for `0x00E2E540` -> `0x007C41E0` |
| 25 | `0x007C4B10` | `0x3C4B10` | 95 | `ZapEvent_EmitCallbackOnZapLevelReached` | `dsf_ZapEvent_OnArriveLevel0` | Invokes Lua `CallbackOnZapLevelReached(*level_ptr, local_id)` |
| 26 | `0x007C4B70` | `0x3C4B70` | 1627 | `ZapTransition_OnArriveLevel0` | `dsf_ZapEvent_OnArriveLevel0` | Canonical Level-0 arrival handler (LOD spool, `"IsMultiplayerBus"`, SNV sync, `CallbackOnZapToVehicle`, velocity boost, HUD disable, spool restore) |
| 27 | `0x007C51E0` | `0x3C51E0` | 36 | `ZapEvent_OnArriveLevel0_ScalarDeletingDtor` | `dsf_ZapEvent_OnArriveLevel0` | Scalar deleting dtor for `0x00E2E540` |
| 28 | `0x007C5410` | `0x3C5410` | 217 | `ZapTransitionTask_LeaveLevel0_StepCameraPitch` | `dsf_ZapTransitionTask_LeaveLevel0` | Steps `ZapCamera+0x4BC` (+ dirty `+0x4E4`) using `t^8` ease-in (`+0x13 != 0`) or linear 120 Hz step |
| 29 | `0x007C5580` | `0x3C5580` | 788 | `ZapTransitionTask_LeaveLevel0_Tick` | `dsf_ZapTransitionTask_LeaveLevel0` | LeaveLevel0 (`0xBF`) `Tick()`: 120 Hz height + terrain clearance, `0x007C5410`, FOV lerp, inside-vehicle fast-forward loop (`+0x44C`) |
| 30 | `0x007C58F0` | `0x3C58F0` | 30 | `ZapTransitionTask_LeaveLevel5_Ctor` | `dsf_ZapTransitionTask_LeaveLevel5` | LeaveLevel5 (`0xC1`) ctor (`0x00E2E630`, base `0x007C5CF0`) |
| 31 | `0x007C5A80` | `0x3C5A80` | 425 | `ZapTransitionTask_LeaveLevel5_Tick` | `dsf_ZapTransitionTask_LeaveLevel5` | LeaveLevel5 (`0xC1`) `Tick()`: 2.5 s quadratic ease-in `(t/2.5)^2` lerping height, `+0x4BC`, FOV from L5 -> L4 |
| 32 | `0x007C5C30` | `0x3C5C30` | 52 | `ZapTransitionTask_LeaveLevel5_ScalarDeletingDtor` | `dsf_ZapTransitionTask_LeaveLevel5` | LeaveLevel5 (`0xC1`) scalar deleting dtor restoring `playerZap+0x440 = +0x444` |
| 33 | `0x007C5CF0` | `0x3C5CF0` | 20 | `IZapTransitionTask_Ctor` | `dsf_IZapTransitionTask` | Base `IZapTransitionTask` ctor (`0x00E2E694`, zeros `+0x04/+0x08/+0x09`) |
| 34 | `0x007C5D10` | `0x3C5D10` | 7 | `IZapTransitionTask_Dtor` | `dsf_IZapTransitionTask` | Base `IZapTransitionTask` dtor resetting vtable to `0x00EA5C30` |
| 35 | `0x007C5D20` | `0x3C5D20` | 133 | `ZapTransitionTask_Standard_UpdateFov` | `dsf_ZapTransitionTask_Standard` | Standard (`0xBE`) FOV lerp from `camera_level_float (+0x3BC)` clamped to `[L1, L4]` |
| 36 | `0x007C5E00` | `0x3C5E00` | 151 | `ZapTransitionTask_Standard_StepHeight` | `dsf_ZapTransitionTask_Standard` | Standard (`0xBE`) proportional rate-clamped (`DAT_00f2eea0`, `+0xEC0`) height stepper on `+0x590` |
| 37 | `0x007C5EA0` | `0x3C5EA0` | 139 | `ZapTransitionTask_Standard_StepCameraPitch` | `dsf_ZapTransitionTask_Standard` | Standard (`0xBE`) proportional rate-clamped stepper on `ZapCamera+0x4BC` (+ dirty `+0x4E4`) |
| 38 | `0x007C5F30` | `0x3C5F30` | 526 | `ZapTransitionTask_Standard_StepOrbitAngle` | `dsf_ZapTransitionTask_Standard` | Standard (`0xBE`) shortest-arc orbit yaw stepper (`+0x4C0`, `0x005B9340`, Lua `"ZAPangleAditionalMultiplier"`) |
| 39 | `0x007C6550` | `0x3C6550` | 179 | `ZapCamera_ComputeOrbitOffsetPoint` | `dsf_ZapCamera` | Cylindrical 3D orbit point helper `center + (r*trig(a+PI/2), dy, r*trig(a), 0)` |
| 40 | `0x007C6640` | `0x3C6640` | 26 | `ZapTransitionTask_EnterLevel5_Ctor` | `dsf_ZapTransitionTask_EnterLevel5` | EnterLevel5 (`0xC0`) ctor (`0x00E2E73C`, base `0x007C5CF0`) |
| 41 | `0x007C67D0` | `0x3C67D0` | 442 | `ZapTransitionTask_EnterLevel5_Tick` | `dsf_ZapTransitionTask_EnterLevel5` | EnterLevel5 (`0xC0`) `Tick()`: 2.0 s quadratic ease-out `1 - (1 - t/2)^2` lerping height, `+0x4BC`, FOV from L4 -> L5 |
| 42 | `0x007C6990` | `0x3C6990` | 52 | `ZapTransitionTask_EnterLevel5_ScalarDeletingDtor` | `dsf_ZapTransitionTask_EnterLevel5` | EnterLevel5 (`0xC0`) scalar deleting dtor restoring `playerZap+0x440 = +0x444` |
| 43 | `0x007C6A10` | `0x3C6A10` | 101 | `ZapActionController_StartPointTracking` | `dsf_ZapActionController` | Initializes point-tracking mode (`+0x74=3`, target `+0x18`, start `+0x28`, duration `+0x38`, elapsed `+0x3C=0`) |
| 44 | `0x007C6A90` | `0x3C6A90` | 281 | `ZapTransitionTask_EnterLevel0_RetargetPoint` | `dsf_ZapTransitionTask_EnterLevel0` | Retargets active point-tracking EnterLevel0 (`+0x7C != 0 && +0x0C == 0`) to a new world `vec4` |
| 45 | `0x007C6BB0` | `0x3C6BB0` | 275 | `ZapTransitionTask_EnterLevel0_Ctor` | `dsf_ZapTransitionTask_EnterLevel0` | EnterLevel0 (`0xC2`) ctor: installs vtables `0x00E2E810`/`0x00E2E7D4`/`0x00E2E7CC`, `path_query_handle=-1`, `use_spline_path=1`, `param_d0=1.0` |
| 46 | `0x007C6D20` | `0x3C6D20` | 2156 | `ZapTransitionTask_EnterLevel0_Tick` | `dsf_ZapTransitionTask_EnterLevel0` | EnterLevel0 (`0xC2`) `Tick()`: vehicle-vanish abort, FOV, source-car occlusion hide, async path stall, two-phase handoff, `[0.45 s, DAT_00f2f0cc]` FastZap spool/fade, spline vs direct eval |
| 47 | `0x007C7590` | `0x3C7590` | 937 | `ZapTransitionTask_EnterLevel0_BuildLookAtMatrix` | `dsf_ZapTransitionTask_EnterLevel0` | Builds 4×4 look-at matrix (`0x00BA7D00`) with degenerate fallback and optional `7.2°` (`0x3E00ADFD`) FastZap roll |
| 48 | `0x007C7940` | `0x3C7940` | 361 | `ZapTransitionTask_EnterLevel0_OnAbort` | `dsf_ZapTransitionTask_EnterLevel0` | Idempotent EnterLevel0 abort handler: clears non-sim spool, recovers camera/Level 1 if `zap_camera==NULL`, restores HUD & Zap input |
| 49 | `0x007C7D30` | `0x3C7D30` | 467 | `ZapTransitionTask_EnterLevel0_RetargetVehicle` | `dsf_ZapTransitionTask_EnterLevel0` | Retargets active point-tracking EnterLevel0 onto a `GameVehicle*` (rebuilds `0x6A` tracker, swaps listener, spool, LOD, camera track) |
| 50 | `0x007C84E0` | `0x3C84E0` | 647 | `ZapTransition_RequiresNonResidentSpool` | `dsf_ZapTransitionTask_EnterLevel0` | Streaming-cell raymarch (`S` from `Engine+0x200+0x16604+8`, `<=S²` local, `>=5S²` far, else `0x0059F450`) |
| 51 | `0x007C8770` | `0x3C8770` | 243 | `ZapTransitionTask_EnterLevel0_ReleasePathResources` | `dsf_ZapTransitionTask_EnterLevel0` | Cancels `Engine+0x138` path handle `+0xA4` (`0x004160B0`), frees `spline_path_obj (+0xA8)` and `vehicle_tracker_6a (+0xAC)` |
| 52 | `0x007C8870` | `0x3C8870` | 2043 | `ZapTransitionTask_EnterLevel0_Init` | `dsf_ZapTransitionTask_EnterLevel0` | 10-arg concrete EnterLevel0 (`0xC2`) initializer: corona, spline async path submission (`0x6A` tracker + `AIDrivingParams_Init`), or direct `3.3 s` non-sim spool setup |
| 53 | `0x007CA1F0` | `0x3CA1F0` | 548 | `ZapTransitionTask_EnterLevel0_Dtor` | `dsf_ZapTransitionTask_EnterLevel0` | EnterLevel0 (`0xC2`) dtor: unhides car, restores fade/HUD/input/corona/camera mode `10`/spool/`FastZap` mood, releases path resources, chains to `0x007CAE40` |

---

## 3. Newly Verified Struct Layouts

### 3.1 `dsf_ZapTransitionTask_EnterLevel0` (ClassFactory `0xC2`, Vtable `0x00E2E810`)
| Offset | Size | Type | Field | Evidence |
|---:|---:|---|---|---|
| `+0x00` | 4 | `ptr32_t` | `vftable` (`0x00E2E810`) | `0x007C6BB0`, `0x007CA1F0`, `vt+0x28` in `0x007C6D20` |
| `+0x04` | 4 | `dsf_PlayerZapController *` | `owner_player_zap` | `0x007C6D20`, `0x007C7940`, `0x007C8870`, `0x007CA1F0` |
| `+0x08` | 4 | `ptr32_t` | `vehicle_listener_vtbl` (`0x00E2E7D4`) | `0x007C6BB0`, `0x007C7D30`, `0x007CA1F0` |
| `+0x0C` | 4 | `dsf_GameVehicle *` | `target_vehicle` | `0x007C6A90`, `0x007C6D20`, `0x007C7D30`, `0x007C8870` |
| `+0x10` | 4 | `dsf_GameVehicle *` | `source_vehicle` | `0x007C6D20`, `0x007C8870`, `0x007CA1F0` |
| `+0x14` | 4 | `dsf_Camera *` | `saved_camera_ptr` | `0x007C7940` |
| `+0x1A` | 1 | `bool8_t` | `is_complete` | `0x007C6D20` |
| `+0x1C` | 4 | `float` | `total_duration` | `0x007C6D20`, `0x007C8870` (`3.3f` / `playerZap+0xEBC`) |
| `+0x20` | 4 | `float` | `phase1_duration` | `0x007C6D20`, `0x007C8870` |
| `+0x24` | 4 | `float` | `curve_input_offset` | `0x007C6D20` |
| `+0x28` | 4 | `float` | `curve_eval_offset` | `0x007C6D20` |
| `+0x2C` | 4 | `float` | `curve_input_scale` | `0x007C6D20` |
| `+0x30` | 4 | `float` | `curve_eval_scale` | `0x007C6D20` |
| `+0x34` | 4 | `uint32_t` | `transition_camera_handle` | `0x007C6D20`, `0x007C7590`, `0x007C8870` |
| `+0x38` | 64 | `dsf_mat44f` | `handoff_camera_matrix` | `0x007C6D20` |
| `+0x78` | 4 | `float` | `handoff_camera_fov` | `0x007C6D20` |
| `+0x7C` | 1 | `bool8_t` | `is_point_tracking` | `0x007C6A90`, `0x007C6D20`, `0x007C7940`, `0x007C7D30`, `0x007C8870` |
| `+0x90` | 1 | `bool8_t` | `restore_player_flag_450` | `0x007C6D20`, `0x007C7940`, `0x007CA1F0` |
| `+0x94` | 4 | `float` | `elapsed_time` | `0x007C6D20` |
| `+0x98` | 4 | `ptr32_t` | `path_callback_vtbl` (`0x00E2E7CC`) | `0x007C6BB0`, `0x007C8870`, `0x007CA1F0` |
| `+0x9C` | 1 | `bool8_t` | `is_long_distance` | `0x007C6BB0`, `0x007C6D20`, `0x007C7940`, `0x007C8870` |
| `+0x9D` | 1 | `bool8_t` | `use_eased_curve` | `0x007C6BB0`, `0x007C6D20` |
| `+0x9E` | 1 | `bool8_t` | `use_fastzap_non_resident_fx` | `0x007C6BB0`, `0x007C6D20`, `0x007C7590`, `0x007C8870` |
| `+0x9F` | 1 | `bool8_t` | `is_two_phase_long_zap` | `0x007C6BB0`, `0x007C6D20`, `0x007C7940`, `0x007C8870` |
| `+0xA0` | 1 | `bool8_t` | `use_spline_path` | `0x007C6BB0`, `0x007C6D20`, `0x007C8870` |
| `+0xA1` | 1 | `bool8_t` | `phase2_active` | `0x007C6BB0`, `0x007C6D20` |
| `+0xA4` | 4 | `int32_t` | `path_query_handle` (`-1` idle) | `0x007C6BB0`, `0x007C6D20`, `0x007C8770`, `0x007C8870` |
| `+0xA8` | 4 | `void *` | `spline_path_obj` | `0x007C6BB0`, `0x007C6D20`, `0x007C8770` |
| `+0xAC` | 4 | `void *` | `vehicle_tracker_6a` (`ClassFactory 0x6A`) | `0x007C6BB0`, `0x007C6D20`, `0x007C7D30`, `0x007C8770`, `0x007C8870` |
| `+0xD0` | 4 | `float` | `param_d0` (`1.0f`) | `0x007C6BB0` |
| `+0xD5` | 1 | `bool8_t` | `is_zap_return` | `0x007C6BB0`, `0x007C6D20`, `0x007C7940`, `0x007C8870`, `0x007CA1F0` |
| `+0xD6` | 1 | `bool8_t` | `source_vehicle_hidden` | `0x007C6BB0`, `0x007C6D20`, `0x007CA1F0` |
| `+0xD7` | 1 | `bool8_t` | `zap_input_disabled` | `0x007C6BB0`, `0x007C7940`, `0x007C8870`, `0x007CA1F0` |
| `+0xD8` | 1 | `bool8_t` | `screen_fade_active` | `0x007C6BB0`, `0x007C6D20`, `0x007CA1F0` |
| `+0xD9` | 1 | `bool8_t` | `saved_hud_vis_flag` | `0x007C6BB0`, `0x007C6D20`, `0x007CA1F0` |
| `+0xDA` | 1 | `bool8_t` | `abort_handled` | `0x007C6BB0`, `0x007C7940` |
| `+0xDB` | 1 | `bool8_t` | `is_aborted` | `0x007C6BB0`, `0x007C6D20`, `0x007C7940` |

### 3.2 `dsf_ZapTransitionTask_LeaveLevel0` (`0xBF`), `EnterLevel5` (`0xC0`), `LeaveLevel5` (`0xC1`)
- **`dsf_IZapTransitionTask` (base `0x00E2E694`, `0x007C5CF0`/`0x007C5D10`)**: `+0x00 vftable`, `+0x04 owner_player_zap`, `+0x08 is_complete`, `+0x09 is_aborted`.
  - **`EnterLevel5` (`0xC0`, `0x00E2E73C`)**: adds `+0x0C float elapsed_time` (`0 -> 2.0 s`).
  - **`LeaveLevel5` (`0xC1`, `0x00E2E630`)**: adds `+0x0C float elapsed_time` (`0 -> 2.5 s`), `+0x10 bool8_t state_flag_10`.
- **`dsf_ZapTransitionTask_LeaveLevel0` (`0xBF`, `0x007C5410`/`0x007C5580`)**: `+0x04 owner_player_zap`, `+0x08 float elapsed_time`, `+0x0C float duration`, `+0x10 bool8_t is_complete`, `+0x11 bool8_t is_aborted`, `+0x12 bool8_t start_pitch_captured`, `+0x13 bool8_t use_ease_in_t8`, `+0x14 float start_camera_param_4bc`.

### 3.3 Newly Proven `dsf_PlayerZapController` Fields (Stride `0xEE4`)
| Offset | Size | Type | Field | Evidence |
|---:|---:|---|---|---|
| `+0x3C9` | 1 | `bool8_t` | `enter_level0_spline_active` | `0x007C8870` (`=1`), `0x007CA1F0` (`=0`) |
| `+0x40C` | 16 | `dsf_vec4f` | `target_query_anchor_pos` | `0x007C3670`, `0x007C2FB0` |
| `+0x41C` | 4 | `float` | `target_query_y_offset` | `0x007C3670`, `0x007C2FB0` |
| `+0x440` | 4 | `int32_t` | `camera_transition_mode` | `0x007C5A80`, `0x007C5C30`, `0x007C67D0`, `0x007C6990`, `0x007C7940` |
| `+0x444` | 4 | `int32_t` | `saved_camera_transition_mode` | `0x007C5A80`, `0x007C5C30`, `0x007C67D0`, `0x007C6990` |
| `+0x44C` | 4 | `dsf_GameVehicle *` | `departing_vehicle` | `0x007C5580` |
| `+0x450` | 1 | `bool8_t` | `restore_flag_450` | `0x007C6D20`, `0x007C7940`, `0x007CA1F0` |
| `+0x521` | 1 | `bool8_t` | `return_or_long_zap_hud_active` | `0x007C6D20`, `0x007C7940` |
| `+0x522` | 1 | `bool8_t` | `long_distance_zap_hud_flag` | `0x007C6D20`, `0x007C7940` |
| `+0x56C` | 4 | `ptr32_t` | `leave_level0_substepper_vtbl` | `0x007C5580` (`vt+0x0C()`) |
| `+0x574` | 1 | `bool8_t` | `leave_level0_substepper_enabled` | `0x007C5580` |
| `+0x578` | 4 | `uint32_t` | `leave_level0_substep_counter` | `0x007C5580` |
| `+0x57C` | 4 | `uint32_t` | `leave_level0_substep_interval` | `0x007C5580` |
| `+0xB58` | 756 | `dsf_ZapLevelSettings[9]` | `levels` *(corrected from `+0xB74`)* | `0x007C5580`, `0x007BAC40`, `0x007BAED0` |
| `+0xE4C` | 28 | `dsf_ZapTargetSelectionParams` | `target_selection_params` | `0x007C3670`, `0x007C2B30` |
| `+0xEBC` | 4 | `float` | `enter_level0_phase2_duration` | `0x007C6D20` |
| `+0xEE0` | 1 | `bool8_t` | `enter_level0_active` | `0x007C8870` (`=1`), `0x007CA1F0` (`=0`) |

### 3.4 `dsf_ZapTargetSelector` (+`0x338`), `dsf_ZapActionController`, `dsf_FixedVehicleList10`, & `IZapEvent`
- **`dsf_ZapTargetSelector` (`0x00E2E3D0`)**: newly proven `+0x28 selection_suppressed` (`PlayerZapController+0x360`, written by `0x007BAED0`), `+0x29 prev_selection_suppressed` (`0x007C3A50`).
- **`dsf_ZapActionController` (`0x007C6A10`/`0x007BFE90`)**: `+0x18 point_track_target (vec4)`, `+0x28 point_track_start (vec4)`, `+0x38 point_track_duration (float)`, `+0x3C point_track_elapsed (float)`, `+0x74 action_mode (int32_t = 3)`.
- **`dsf_FixedVehicleList10`**: `+0x00 next_free_or_bump`, `+0x04 free_list_count`, `+0x08 count`, `+0x0C..+0x83 pool[10]` (120 B), `+0x84 sentinel_prev`, `+0x88 sentinel_next`.
- **`dsf_ZapEvent_OnArriveLevel0` (`0x00E2E540`)**: `+0x04 callback_ctx`, `+0x08 owner_player_zap`, `+0x0C target_vehicle`, `+0x10 arrived_level`, `+0x14 is_zap_return`, `+0x15 skip_velocity_boost`, `+0x16 force_callback`, `+0x18 local_id`.
- **`dsf_ZapEvent_OnLevelChanged` (`0x00E2E4F8`)**: `+0x04 lua_callback_ctx`, `+0x08 owner_player_zap`, `+0x0C from_level`, `+0x10 to_level`.

---

## 4. Globals Verified in Band 3C (16 Globals)

| VA | RVA | Name | Type | Role |
|---|---|---|---|---|
| `0x00F2DD70` | `0xB2DD70` | `g_ZapLevel_1` | `const int32_t` | Level 1 (low aerial, L1 selection radius, abort fallback) |
| `0x00F2DD78` | `0xB2DD78` | `g_ZapLevel_3` | `const int32_t` | Level 3 threshold for 1.25× EnterLevel0 Phase-2 duration |
| `0x00F2DD7C` | `0xB2DD7C` | `g_ZapLevel_4` | `const int32_t` | Level 4 (upper FOV clamp, Enter/LeaveLevel5 endpoint) |
| `0x00F2DD80` | `0xB2DD80` | `g_ZapLevel_5` | `const int32_t` | Level 5 (Shift map, Enter/LeaveLevel5 endpoint) |
| `0x00F2DD84` | `0xB2DD84` | `g_ZapLevel_6` | `const int32_t` | Level 6 (gates `playerZap+0x51C`, skips ambience) |
| `0x00F2DD88` | `0xB2DD88` | `g_ZapLevel_7` | `const int32_t` | Level 7 valid-range constant |
| `0x00F2DD8C` | `0xB2DD8C` | `g_ZapLevel_8` | `const int32_t` | Level 8 valid-range constant |
| `0x00F2EC84` | `0xB2EC84` | `g_ZapDefaultDrivingSpoolRadius_LevelChange` | `float` | Driving spool radius restored in `0x007C4480` |
| `0x00F2ED14` | `0xB2ED14` | `g_ZapDefaultDrivingSpoolRadius_ArriveLevel0` | `float` | Driving spool radius restored in `0x007C4B70` |
| `0x00F2ED24` | `0xB2ED24` | `g_LuaZapCallbackNamespace` | `const char *` | Lua lookup table/namespace in `0x007C4B10` |
| `0x00F2ED28` | `0xB2ED28` | `g_LuaCallbackOnZapLevelReachedName` | `const char *` | `"CallbackOnZapLevelReached"` string ptr in `0x007C4B10` |
| `0x00F2EDA8` | `0xB2EDA8` | `g_ZapLeaveLevel0GroundClearance` | `float` | Terrain clearance offset in `0x007C5580` |
| `0x00F2EEA0` | `0xB2EEA0` | `g_ZapStandardTransitionGain` | `float` | Proportional gain in Standard (`0xBE`) camera steppers |
| `0x00F2EEA4` | `0xB2EEA4` | `g_ZapAngleAdditionalMultiplier` | `float` | Lua `"ZAPangleAditionalMultiplier"` override in `0x007C5F30` |
| `0x00F2F0CC` | `0xB2F0CC` | `g_ZapFastZapFadeEndTime` | `float` | End-time threshold of FastZap non-sim spool/fade window in `0x007C6D20` |
| `0x01437F00` | `0x1037F00` | `g_ZapLeaveLevel0PlayerPosParam` | `uint32_t` | Argument to `player_position` in `0x007C4110` |

