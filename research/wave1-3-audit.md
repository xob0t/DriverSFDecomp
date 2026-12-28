# Campaign A — Fresh-Context Adversarial Audit of Waves 1–3 (`Driver.exe` PC 1.04)

**Scope:** Four independent, read-only fresh-context reviewers audited every typed C11 header (`types/include/*.h`), every standalone C11 reconstruction (`src/*.c`, `src/dsf_reconstructions.h`), `tests/test_headers.c`, and all canonical `symbols/*.jsonl` tables directly against the raw Ghidra decompile dumps in `work/slices/`, `work/wave2/`, and `work/wave3/`.

| Auditor | Domain Audited | Bugs Fixed | Mismatches Fixed | Downgrades Applied | Verified Groups |
|---|---|---:|---:|---:|---:|
| **A1** | `ZapController.h`, `GameVehicle.h`, `src/dsf_zap.c` | 5 | 7 | 4 | 6 |
| **A2** | `ReplayAndProfile.h`, `LuaReflection.h`, `src/dsf_{replay,profile,lua_reflection}.c` | 10 | 4 | 1 | 4 |
| **A3** | `FelonyAndSim.h`, `PhysicsAndInput.h`, `tests/test_headers.c` | 3 | 3 | 6 | 8 |
| **A4** | `UiAudioNetwork.h`, `Engine.h`, `symbols/*.jsonl` integrity | 4 | 7 | 1 | 4 |
| **Total** | **All Wave 1–3 Headers, Reconstructions & JSONLs** | **22** | **21** | **12** | **22** |

---

## 1. High-Impact Bugs Caught & Fixed

### 1.1 Integration RVA Double-Subtraction (`A4-001`, `A4-002`)
- **Root cause:** `norm_rva()` in `tools/integrate_wave2.py` and `tools/integrate_wave3.py` checked `if is_va or v >= IMAGE_BASE: v -= IMAGE_BASE`. Any Wave 2/3 function or global whose true `RVA >= 0x400000` (`VA >= 0x00800000`) had `0x400000` subtracted **twice**, shifting **85 functions** and **9 globals** down by `-0x400000` (creating 23 duplicate function records and placing `0x00800170` at `RVA 0x000170` inside the PE header).
- **Fix:** Rewrote `norm_rva(rva_val, va_val)` in both integrators, restored clean Wave 1 symbol baselines (`a71873e`), re-ran clean Wave 2/3 integration (`tools/fix_audit_campaign_a.py`), strengthened `tests/validate_db.py` (rejecting any function `RVA < 0x1000`, `va != image_base + rva`, `dsf_X`/`X` struct splits, or duplicate `Engine` names), and rebuilt the working Ghidra DB (`work/ghidra`) directly from the untouched `dsf-re-baseline` backup before re-importing clean symbols and types.

### 1.2 Reflections 16-Byte Lua Entry Layout (`A2-001`, `A2-002`, `A2-003`)
- **Ground truth (`0x0063EB80`):** Offset `+0x08` of `dsf_ReflectedLuaEntry` is **not** a `setter` function pointer; it is a NULL-terminated `const char * const *upvalue_keys` array in `.rdata` pushed via `lua_pushstring` before `lua_pushcclosure(L, func, nup)` (0 of 1,551 reflected entries in `Driver.exe` point into `.text` at `+0x08`). Furthermore, `0x0063EB80` terminates table iteration on **`func == 0` (`+0x04`)**, not `name == 0`.
- **Fix:** Updated `types/include/LuaReflection.h`, `src/dsf_reconstructions.h`, and `src/dsf_lua_reflection.c` (`DSF_LUA_ENTRY_PLAIN_METHOD` vs `DSF_LUA_ENTRY_CLOSURE_WITH_UPVALUES`, `func == 0` termination), plus regression tests in `tests/test_reconstructions.c`.

### 1.3 `ZapTimeController::Update` & Transition Task Branch Order (`A1-01`–`A1-04`)
- **Ground truth (`0x007BDA60`, `0x007C2140`):**
  - When `time_control_disabled != 0`, `0x007BDA60` returns early **without** mutating `desired_sim_speed (+0x18)`.
  - Normal speed changes apply whenever `desired_sim_speed != applied_sim_speed || force_apply_speed != 0`, and `force_apply_speed (+0x29)` is cleared at `(0, 0)` pre-apply and unconditionally post-apply.
  - `PlayerZapTransition_Dispatch` (`0x007C2140`) checks single-operand branches in order `to==0 -> 0xC2`, `from==0 -> 0xBF`, `to==5 -> 0xC0`, `from==5 -> 0xC1`, `else -> 0xBE`.
- **Fix:** Fixed `src/dsf_zap.c` and added regression tests for all 4 cases.

### 1.4 `dsf_DynamicVehicleActor` Wrapper vs. `dsf_PhysicsVehicle` (`A1-05`, `A3-002`, `A1-11`, `A3-003`)
- **Ground truth (`0x008DE1F0`, `0x00886370`, `0x00870190`, `0x008CE830`):** `GameVehicle+0x53C` points to the intermediate wrapper `dsf_DynamicVehicleActor` (`+0x08 = dsf_PhysicsVehicle*`, `+0x0C = owner_gv`, `+0x2BC = controller_link`), while `+0xA30` (`death_collision_point`), `+0xAEC` (`dynamic_flags`), `+0x11D0` (`actor_state`), and `+0x1324` (`player_glow_enabled[2]`) live on **`dsf_PhysicsVehicle`**. Also `player_glow_enabled` / `player_vis_flags` have length **`[2]`** (matching `player_glow_colors[2]` for 2 local players), not `[8]`.
- **Fix:** Corrected `GameVehicle.h`, `PhysicsAndInput.h`, `symbols/fields.jsonl`, and `ghidra/scripts/ImportTypes.java`.

### 1.5 Profile Table Scanning, Missing-Stat Return & Default Init (`A2-006`–`A2-010`)
- **Ground truth (`0x00507CF0..0x00508510`, `0x005096C0`, `0x0050ACE0`, `0x00507500`):**
  - All 7 `Profile_Test*Flag` lookups scan all `cap` slots without breaking on `id == -1`, and `FindOrInsert` (`0x00507CF0`, `0x0050ACE0`) scans the full table for an existing ID first while recording the first `-1` slot to avoid duplicating across holes.
  - `Profile_GetChallengeTimeStat` (`0x005096C0`) scans all 500 entries and returns **`0.0f`** (not `-1.0f`) when absent.
  - `ProfileDefaults_Init` writes non-zero defaults (`s1_audio_volumes[0..3] = 0x46`, `s2_misc[0] = 0x46`, Section 4 header `u32[5]=-1, u32[6]=1, u32[9]=-1` / tail `u32[2]=-1`, Section 7 `+0x128..+0x12B = 1`).
- **Fix:** Fixed `src/dsf_profile.c` and added hole-scanning / default-return regression tests.

### 1.6 Replay Opcode Min Payloads, `dsf_ScheduledTask` List Pointers & UI Overlaps (`A2-004/005`, `A3-001`, `A4-008/009`)
- **Fixes applied:**
  - `src/dsf_replay.c`: `kVehicleOpcodes[0x05]` and `[0x1C]` `min_payload` fixed from `0x18u` to **`0x1Cu`** (16-byte Vec4 read via `0x004A0E50` at `ebx+0x1C`); PC 1.04 block header reader matches `0x0073F2D0`/`0x0073F600` LE behavior; opcode `0x0D` renamed `VehicleFloatState_0D`; `ReplayAndProfile.h` enum aligned with all 28 active opcodes and `clip_start_time`/`clip_end_time` typed `float`.
  - `FelonyAndSim.h`: Swapped `dsf_ScheduledTask` `list_next` (`+0x04`) and `list_prev` (`+0x08`) per `0x0085D820`/`0x0085D4B0`.
  - `UiAudioNetwork.h` & `symbols/fields.jsonl`: Moved `marker_handle_a/b` (`+0x19FA0/+0x19FA4`) onto `dsf_MinimapViewport`, shifted `dsf_SingleplayerHUD::minimap_slots` to `+0x0FC`, fixed `dsf_AudioManager::pause_menu_listener_subobj` (`uint8_t[8]`), `dsf_MinimapManager::local_player_count` (`int32_t`), `dsf_PlayerGamePlay::local_player_ids[2]` (`uint8_t[2]`), and `dsf_MinimapHighlightEntry::flag` (`bool8_t`).
  - `ZapController.h`, `GameVehicle.h`, `PhysicsAndInput.h`, `Engine.h`: Fixed embedded `IEnableable` vftable slots (`+0x0C4/+0x108/+0x5A8/+0x5D8/+0xAE0/+0xB0C`), `levels[9]` + `leave_level0_param_eb8`, `vehicle_role_override` (`+0x5BC`), `dsf_VehicleControlInput` explicit `0x18` size, `InputMgr+0x654/+0x656` (`uint16_t`), and duplicate `Engine` slot names (`+0x728`, `+0x73C`, `+0x770`, `+0x7B0`, `+0x278`).

---

## 2. Downgrades & Remaining Uncertainties (`hypothesis`)

The following items lack direct proof in the currently decompiled slices and have been downgraded to `hypothesis` or annotated conservatively until targeted Campaign C slices decompile their remaining callees:
1. **`dsf_zap_is_long_distance` (`0x007C2280`):** Strict `> 90000.0f` is confirmed; 3D vs 2D XZ metric depends on `0x00417900` / `0x00408B10` (planned in Campaign C Band 3).
2. **`dsf_PlayerZapController+0x5F4` (`vehicle_lists`) & `+0x430/+0x434`:** `dsf_ZapVehicleListMgr` internal `0x4E4`-byte pool layout is confirmed; `+0x5F4` placement and `float` vs `uint32_t` types for `+0x430/+0x434` remain `hypothesis` until thunk disassembly in Band 3.
3. **`dsf_InputMgr+0x348/+0x4B4` (`diSlot0`/`xiSlot0`):** Only `+0x3F0` (stride `0x16C`), `+0x560` (stride `0x174`), and `+0x628` (`xi_poll_status[6]`) are directly proven in `0x00852F10`.
4. **`dsf_SimClock120Hz+0x04`, `dsf_GameVehicle+0x094`, `dsf_PhysicsVehicle+0x1390`, `dsf_BinkPlayer+0x504/+0x508`:** Offsets verified; exact semantics/types marked `hypothesis` until their respective accessors (`0x008D4740`, `0x0084FEF0`/`0x0084FF20`, etc.) are decompiled.
5. **`dsf_FelonyScaledTimer` tail (`0x14` vs `0x18`B) & `dsf_AkRumbleControllerDirectInput` total size:** Prefixes confirmed; full object extents unverified.
