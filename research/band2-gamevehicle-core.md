# Campaign C Band 2 — Exhaustive Closure: GameVehicle Gameplay Core (113 / 113 = 100%)

Combines verified 100% static closures of `0x008D0D00–0x008D88E0` (strictly gameplay, entity lifecycle, caching, 4-seat occupants, towing, and replay event recording — leaving car-model mesh/material/`VO3D` internals untouched).

---

# Campaign C — Band 2A Report: `GameVehicle` Gameplay Core (`0x008D4470–0x008D88E0`)

**Target:** `Driver.exe` PC 1.04 (ImageBase `0x00400000`)  
**Scope:** 100% exhaustive static closure of all **50 functions** in `work/band2/b2a_vas.txt` (`0x008D4470–0x008D88E0`).  
**Sources:**
- `work/band2/gv_core.c` (35 decompiled functions: `0x008D4470–0x008D6A90`)
- `work/wave3/p5_physics.c` (`0x008D6CC0`)
- `work/slices/p0_entity.c` & `work/wave1/typed_verify.c` (`0x008D7640`, `0x008D7F70`, `0x008D88E0`)
- Direct Capstone x86 disassembly from `Driver.exe` for the 11 tail functions omitted from `gv_core.c` (`0x008D6BB0`, `0x008D6E90`, `0x008D7020`, `0x008D70E0`, `0x008D7330`, `0x008D7500`, `0x008D7530`, `0x008D75C0`, `0x008D7720`, `0x008D7EC0`, `0x008D85C0`), cross-referenced against `.rdata` `GameVehicleResource` Lua binding descriptors, `work/band2/gv_adj1.c`, `work/band2/gv_adj2.c`, and `work/slices/p4_replay_persist.c`.

---

## 1. Key Discoveries & Audit Resolutions

1. **Audit A1-16 RESOLVED (`dsf_GameVehicle+0x094` = `cached_angular_velocity`):**  
   `GameVehicle_GetAngularVelocity` (`0x008D4740`) and `GameVehicle_SetAngularVelocity` (`0x008D4960`) are directly called by `LuaWrap_GameVehicleResource_angularVelocityLocal` (`0x00653D20`), `GameVehicle_SetSimulationMode` (`0x008D7F70`), and kinematic predictors (`0x008D5B20`, `0x008D62B0`). In `sim_mode == 3`, `0x008D4740` delegates to `0x008DB330` → `PhysicsVehicle 0x00871BB0` → `VehicleDynamics 0x008ABC50` and caches the 16-byte result in `GameVehicle+0x094..+0x0A3` with 120 Hz timestamp `last_angular_vel_time` (`+0x584`).
2. **`dsf_GameVehicle` Virtual Table (`0x00E3A74C`) & Constructor (`0x008D4A80`):**  
   `0x008D4A80` installs vtable `0x00E3A74C`: `[0]=0x00791990`, `[1]=0x008D6C50` (`GetPosition`), `[2]=0x008D6B40`, `[3]=0x008D6BB0` (`GameVehicle_GetInterpolatedWorldMatrix`). It initializes the 16-dword + 2-byte tuning defaults table at `+0x0B0..+0x0ED` (including `max_allowed_damage` at `+0x0C0`, enabled by `dirty_flags` `+0x0EC` bit 2).
3. **Lua `GameVehicleResource` Bindings Resolved for Core Methods:**  
   Direct `.rdata` descriptor scan (`0x00DFDA00–0x00DFE600`) proved exact mappings: `applyDamage` (`0x006516D0` → `0x008D70E0`), `resetDamage` (`0x006518E0` → `0x008D7020`), `downgradeOccupants` (`0x00651BA0` → `0x008D54D0`), `selfRight` (`0x00651CC0` → `0x008D7720`), `setTrail` (`0x00651D30` → `0x008D5A90`), `forceOpenPanels` (`0x006529E0` → `0x008D5580`), `setVehicleIsGhost` (`0x00653070` → `0x008D6990`), `explode` (`0x00655D70` → `0x008D7EC0`), `zapFlash` (`0x00656520` → `0x008D75C0`), and `getHeadingSpeedDamage` (`0x00650720` → `0x008D52D0`).
4. **Major `dsf_GameVehicle` / `dsf_PhysicsVehicle` Field Refinements:**
   - `+0x50C..+0x51B` (`uint16_t pending_damage_entries[8]`) + `+0x51C` (`uint32_t pending_damage_count`, cap 8) + `+0x5F2` (`has_pending_visual_damage`): offline damage queue when `sim_mode != 3`.
   - `+0x520` (`float dirt_value`, mirrored to `PhysicsVehicle+0x11D0`, previously generic `actor_state_520`) & `+0x5E4` (`bool8_t is_burnt_out`, mirrored to `PhysicsVehicle+0x11BC`).
   - `+0x5C4..+0x5CB` (`int16_t saved_occupant_slots[4]`), `+0x5CC..+0x5D3` (`int16_t occupant_slots[4]` — merges prior `cached_short_5cc` + `occupant_slots[3]`), `+0x5D4` (`uint16_t occupant_slot_flags` — previously misnamed `wheel_part_mask`), `+0x5E5` (`bool8_t occupants_upgraded`), and `DynamicVehicleActor+0x2A0` (`void *occupant_actors[4]`).
   - `+0x5D8` (`uint8_t hide_reason_mask`): 5-bit visibility suppression mask mutated by `0x008D66D0..0x008D6850`; any non-zero bit clears `is_visible` (`+0x5ED`) and zeroes light brightness.
   - `+0x5E8` (`bool8_t is_ghost`, previously `priority_sync_suppressed`): toggles Havok collision filter tier `7` vs `physics_priority` (`+0x5C0`).
   - `+0x560` (`trail_component`), `+0x564` (`pulse_effect_component`), `+0x568` (`zap_flash_slots[2]`), `+0x578` (`spatial_road_proxy`, refining `carrier_owner`).
   - `TowingLink+0x58` (`trailer_kinematics_iface`, vt `+0x3C` yields trailer angular velocity), `VehicleManager+0x6DC0` / `+0x71A8` (48-entry active sim_mode 3 / 2 registries), `VehicleManager+0x89B0` (`vehicle_event_observer` / replay recorder interface).

---

## 2. Exhaustive Table of All 50 Band 2A Functions

| # | VA | RVA | Size | Name | Signature | Summary |
|---:|---|---|---:|---|---|---|
| 1 | `0x008D4470` | `0x4D4470` | 520 | `GameVehicle_GetVelocity` | `const dsf_vec4f * __thiscall GameVehicle_GetVelocity(dsf_GameVehicle *this)` | 120 Hz-cached linear velocity getter (`+0x084`, ts `+0x580`); dispatches by `sim_mode` & `body_type`. |
| 2 | `0x008D4680` | `0x4D4680` | 87 | `GameVehicle_GetVelocityWithMaxAge` | `const dsf_vec4f * __thiscall GameVehicle_GetVelocityWithMaxAge(dsf_GameVehicle *this, float max_age_sec)` | Returns `&cached_velocity` if `-FLT_EPSILON <= dt <= max_age_sec`, else refreshes via `0x008D4470`. |
| 3 | `0x008D46E0` | `0x4D46E0` | 91 | `GameVehicle_GetVelocityAtTime` | `dsf_vec4f * __thiscall GameVehicle_GetVelocityAtTime(dsf_GameVehicle *this, dsf_vec4f *out_vel, float query_time)` | Queries carrier spline velocity (`0x008F39A0`) when `body_type == 2`, else copies `GameVehicle_GetVelocity`. |
| 4 | `0x008D4740` | `0x4D4740` | 530 | `GameVehicle_GetAngularVelocity` | `dsf_vec4f * __thiscall GameVehicle_GetAngularVelocity(dsf_GameVehicle *this, dsf_vec4f *out_ang_vel)` | **Resolves A1-16.** 120 Hz-cached angular velocity (`+0x094`, ts `+0x584`); dispatches by `sim_mode` & `body_type`. |
| 5 | `0x008D4960` | `0x4D4960` | 138 | `GameVehicle_SetAngularVelocity` | `void __thiscall GameVehicle_SetAngularVelocity(dsf_GameVehicle *this, const dsf_vec4f *ang_vel)` | Sets angular velocity on `DynamicVehicleActor` (`0x008DC270`) when `sim_mode == 3` and updates `+0x094`/`+0x584`. |
| 6 | `0x008D49F0` | `0x4D49F0` | 142 | `GameVehicle_SetVelocitySingle` | `void __thiscall GameVehicle_SetVelocitySingle(dsf_GameVehicle *this, float vx, float vy, float vz, float vw)` | Single-vehicle velocity setter; forwards to `0x008DC1B0` if `sim_mode == 3`, updates `+0x084`/`+0x580`. |
| 7 | `0x008D4A80` | `0x4D4A80` | 191 | `GameVehicle_Ctor` | `dsf_GameVehicle * __thiscall GameVehicle_Ctor(dsf_GameVehicle *this)` | Installs vftable `0x00E3A74C`, initializes `+0x0B0..+0x0ED` tuning defaults and sentinel fields. |
| 8 | `0x008D4B50` | `0x4D4B50` | 1095 | `GameVehicle_Deactivate` | `void __thiscall GameVehicle_Deactivate(dsf_GameVehicle *this)` | Full vehicle teardown: occupants, callbacks, audio/siren, spatial proxy, actors, visual components, TrafficSpooler release. |
| 9 | `0x008D4FA0` | `0x4D4FA0` | 135 | `GameVehicle_SetVehicleRole` | `void __thiscall GameVehicle_SetVehicleRole(dsf_GameVehicle *this, int32_t new_role)` | Switches `vehicle_role` (`+0x5B8`), detaches old role, frees `+0x578`, sets `+0x5EC=1` for role 2, resets `+0x5BC=0x10`. |
| 10 | `0x008D5030` | `0x4D5030` | 157 | `GameVehicle_GetSpeed` | `float __thiscall GameVehicle_GetSpeed(dsf_GameVehicle *this)` | Pulse-time-cached 4D velocity norm (`cached_speed` `+0x588`, ts `last_speed_time` `+0x58C`). |
| 11 | `0x008D50D0` | `0x4D50D0` | 39 | `GameVehicle_GetSpeedAtTime` | `float __thiscall GameVehicle_GetSpeedAtTime(dsf_GameVehicle *this, float query_time)` | Evaluates carrier spline speed (`0x008E4C10`) if `body_type == 2`, else calls `GameVehicle_GetSpeed`. |
| 12 | `0x008D5100` | `0x4D5100` | 72 | `GameVehicle_GetWorldMatrix` | `const dsf_mat44f * __thiscall GameVehicle_GetWorldMatrix(dsf_GameVehicle *this)` | 120 Hz-cached world transform (`+0x044`, ts `+0x57C`), refreshing via `0x008D2290` on miss. |
| 13 | `0x008D5150` | `0x4D5150` | 95 | `GameVehicle_GetWorldMatrixWithMaxAge` | `const dsf_mat44f * __thiscall GameVehicle_GetWorldMatrixWithMaxAge(dsf_GameVehicle *this, float max_age_sec)` | Returns `&cached_world_matrix` if `-FLT_EPSILON <= dt <= max_age_sec`, else refreshes via `0x008D2290`. |
| 14 | `0x008D51B0` | `0x4D51B0` | 278 | `GameVehicle_GetAttachedPosition` | `void __thiscall GameVehicle_GetAttachedPosition(dsf_GameVehicle *this, dsf_mat44f *out_matrix)` | Copies cached world matrix; if `towing_link != NULL`, shifts `row3` along `-row2` by `0.5*(combined_length - tractor_length)`. |
| 15 | `0x008D52D0` | `0x4D52D0` | 84 | `GameVehicle_GetHeading` | `float __thiscall GameVehicle_GetHeading(dsf_GameVehicle *this)` | Yaw heading (rad): `atan2(row2.x, row2.z)` for modes 1..2, `0x008DC180` for mode 3, else `0.0f`. |
| 16 | `0x008D5330` | `0x4D5330` | 255 | `GameVehicle_GetChassisWorldMatrix` | `dsf_mat44f * __thiscall GameVehicle_GetChassisWorldMatrix(dsf_GameVehicle *this, dsf_mat44f *out_matrix)` | Physics/chassis-origin matrix: world matrix shifted by `row1 * VehicleSpec->chassis_y_offset (+0x48F0)` (modes 1..2) or `0x008DB600` (mode 3). |
| 17 | `0x008D5430` | `0x4D5430` | 153 | `GameVehicle_ResetDamageLocal` | `void __thiscall GameVehicle_ResetDamageLocal(dsf_GameVehicle *this)` | Resets `cached_damage`, `dirt_value`, `is_burnt_out`, `pending_damage_count`, `has_pending_visual_damage`, lights, and render damage. |
| 18 | `0x008D54D0` | `0x4D54D0` | 166 | `GameVehicle_DowngradeOccupants` | `bool32_t __thiscall GameVehicle_DowngradeOccupants(dsf_GameVehicle *this, bool8_t force)` | Lua `downgradeOccupants`; restores saved slot 0 backup unless `force`, else calls `0x008DB040` and notifies vt `+0x5C`. |
| 19 | `0x008D5580` | `0x4D5580` | 152 | `GameVehicle_ForceOpenPanels` | `void __thiscall GameVehicle_ForceOpenPanels(dsf_GameVehicle *this, uint32_t open_state, uint32_t panel_id, uint32_t param3, uint32_t param4, uint32_t param5)` | Lua `forceOpenPanels`; dispatches to `PhysicsVehicle` (`0x00880420`) in mode 3 or `render_component` (`0x008D2C00`), notifies vt `+0x20`. |
| 20 | `0x008D56A0` | `0x4D56A0` | 692 | `GameVehicle_SubmitRender` | `void __thiscall GameVehicle_SubmitRender(dsf_GameVehicle *this, void *render_ctx, float lod_distance, uint32_t p3, uint32_t p4, uint32_t *pass_id_ptr, uint32_t p6, const dsf_vec4f *origin_offset, uint32_t p8, uint32_t p9)` | Submits vehicle to renderer `0x008A8DA0` with resolved glow RGBA, normalized speed, `{dirt, burntOut}` shader params, and LOD tracking (`+0x4F8/+0x4FC`). |
| 21 | `0x008D5960` | `0x4D5960` | 253 | `GameVehicle_UpdateSpatialProxy` | `void __thiscall GameVehicle_UpdateSpatialProxy(dsf_GameVehicle *this, float sim_time)` | Updates `spatial_road_proxy` (`+0x578`) via `0x008ED550` with cached world matrix, velocity, and bounds. |
| 22 | `0x008D5A60` | `0x4D5A60` | 48 | `GameVehicle_DetachTrailerIfDamageExceeds` | `void __thiscall GameVehicle_DetachTrailerIfDamageExceeds(dsf_GameVehicle *this, float damage_threshold)` | If `sim_mode == 3` and `GetDamage() >= damage_threshold`, detaches trailer via `0x008D4290(1)`. |
| 23 | `0x008D5A90` | `0x4D5A90` | 133 | `GameVehicle_SetTrail` | `void __thiscall GameVehicle_SetTrail(dsf_GameVehicle *this, uint32_t trail_id, uint32_t param2, uint32_t param3, uint32_t param4, uint32_t param5)` | Lua `setTrail`; walks coupled `towing_link` to rear trailer, lazily creates `trail_component` (`+0x560`), configures via `0x008E8950`/`0x008E8BE0`. |
| 24 | `0x008D5B20` | `0x4D5B20` | 1922 | `GameVehicleResource_getSnappedPredictedPosition` | `void __thiscall GameVehicleResource_getSnappedPredictedPosition(dsf_GameVehicle *this, dsf_vec4f *out_pos, float *inout_time_sec)` | Steps kinematic prediction in `0.05s` increments with swept obstacle collision (`0x00419210`) and road height snap (`0x009054F0`). |
| 25 | `0x008D62B0` | `0x4D62B0` | 1043 | `GameVehicle_PredictTransformAndVelocity` | `dsf_mat44f * __thiscall GameVehicle_PredictTransformAndVelocity(dsf_GameVehicle *this, dsf_mat44f *out_matrix, float dt_sec, dsf_vec4f *out_velocity, bool8_t ignore_braking)` | Integrates position, velocity, and quaternion orientation over `dt_sec` using velocity, acceleration (`0x008D2570`), and angular velocity (`0x008D4740`). |
| 26 | `0x008D66D0` | `0x4D66D0` | 91 | `GameVehicle_SetHideFlagBit0` | `void __thiscall GameVehicle_SetHideFlagBit0(dsf_GameVehicle *this, bool8_t hidden)` | Mutates `hide_reason_mask` (`+0x5D8`) bit 0 (`0x01`, spawn hide); notifies vt `+0x38` on change. |
| 27 | `0x008D6730` | `0x4D6730` | 91 | `GameVehicle_SetHideFlagBit3` | `void __thiscall GameVehicle_SetHideFlagBit3(dsf_GameVehicle *this, bool8_t hidden)` | Mutates `hide_reason_mask` (`+0x5D8`) bit 3 (`0x08`); notifies vt `+0x38` on change. |
| 28 | `0x008D6790` | `0x4D6790` | 91 | `GameVehicle_SetHideFlagBit1` | `void __thiscall GameVehicle_SetHideFlagBit1(dsf_GameVehicle *this, bool8_t hidden)` | Mutates `hide_reason_mask` (`+0x5D8`) bit 1 (`0x02`, cutscene/Zap/replay hide); notifies vt `+0x38` on change. |
| 29 | `0x008D67F0` | `0x4D67F0` | 91 | `GameVehicle_SetHideFlagBit2` | `void __thiscall GameVehicle_SetHideFlagBit2(dsf_GameVehicle *this, bool8_t hidden)` | Mutates `hide_reason_mask` (`+0x5D8`) bit 2 (`0x04`, swap/ghost hide); notifies vt `+0x38` on change. |
| 30 | `0x008D6850` | `0x4D6850` | 91 | `GameVehicle_SetHideFlagBit4` | `void __thiscall GameVehicle_SetHideFlagBit4(dsf_GameVehicle *this, bool8_t hidden)` | Mutates `hide_reason_mask` (`+0x5D8`) bit 4 (`0x10`, unused in PC 1.04); notifies vt `+0x38` on change. |
| 31 | `0x008D68B0` | `0x4D68B0` | 223 | `GameVehicle_ZapFlashSingle` | `void __thiscall GameVehicle_ZapFlashSingle(dsf_GameVehicle *this, int32_t player_index, const dsf_vec4f *flash_color, uint16_t param3, uint16_t param4, uint16_t param5, uint32_t param6)` | Allocates/configures `zap_flash_slots[player_index]` (`+0x568`) via `0x008E5880`/`0x008E9530`, notifies vt `+0x28`. |
| 32 | `0x008D6990` | `0x4D6990` | 62 | `GameVehicle_SetIsGhost` | `void __thiscall GameVehicle_SetIsGhost(dsf_GameVehicle *this, bool8_t is_ghost)` | Lua `setVehicleIsGhost`; calls `0x008D4160` (`+0x5E8` + Havok tier 7) on `this` and coupled tractor/trailer. |
| 33 | `0x008D69D0` | `0x4D69D0` | 149 | `GameVehicle_SetVelocity` | `void __thiscall GameVehicle_SetVelocity(dsf_GameVehicle *this, float vx, float vy, float vz, float vw)` | Towing-aware linear velocity setter; calls `0x008D49F0` and propagates to partner when `sim_mode != 3`. |
| 34 | `0x008D6A70` | `0x4D6A70` | 18 | `GameVehicle_GetDisplayedSpeed` | `float __thiscall GameVehicle_GetDisplayedSpeed(dsf_GameVehicle *this)` | Passes `GameVehicle_GetSpeed()` to `GameVehicleResource_displayedTopSpeed` (`0x008994F0`). |
| 35 | `0x008D6A90` | `0x4D6A90` | 167 | `GameVehicle_EnsureSpatialProxy` | `bool32_t __thiscall GameVehicle_EnsureSpatialProxy(dsf_GameVehicle *this)` | Lazily allocates `spatial_road_proxy` (`+0x578`, pool `0x10E`), registers in `VehicleMgr+0x8678`, runs initial `0x008D5960`. |
| 36 | `0x008D6BB0` | `0x4D6BB0` | 145 | `GameVehicle_GetInterpolatedWorldMatrix` | `dsf_mat44f * __thiscall GameVehicle_GetInterpolatedWorldMatrix(dsf_GameVehicle *this, dsf_mat44f *out_matrix, float interp_alpha)` | Vftable `0x00E3A74C` slot 3: delegates to `0x008DB870(out, alpha)` if `dynamic_actor_handle != NULL`, else copies cached world matrix. |
| 37 | `0x008D6CC0` | `0x4D6CC0` | 457 | `GameVehicle_ApplyWorldMatrix` | `void __thiscall GameVehicle_ApplyWorldMatrix(dsf_GameVehicle *this, const dsf_mat44f *world_matrix)` | Single-vehicle teleport: pushes matrix (`0x008DBC40`), zeroes vel/angVel/speed, stamps 4 cache timers, updates proxy/trail/observer/cutscene ctrl. |
| 38 | `0x008D6E90` | `0x4D6E90` | 394 | `GameVehicle_ApplyKinematicState` | `void __thiscall GameVehicle_ApplyKinematicState(dsf_GameVehicle *this, const dsf_mat44f *world_matrix, const dsf_vec4f *linear_vel, const dsf_vec4f *angular_vel)` | Applies full `(mat, vel, angVel)` snapshot to `0x008DBF60` (mode 3) and caches + spatial/trail/VehicleMgr index (`0x008D9C60`). |
| 39 | `0x008D7020` | `0x4D7020` | 179 | `GameVehicle_ResetDamage` | `void __thiscall GameVehicle_ResetDamage(dsf_GameVehicle *this)` | Lua `resetDamage`; resets damage on `this` and coupled partner via `PhysicsVehicle_ResetDamage` (`0x00885160`) or `0x008D5430`, notifies vt `+0x1C`. |
| 40 | `0x008D70E0` | `0x4D70E0` | 589 | `GameVehicle_ApplyDamage` | `void __thiscall GameVehicle_ApplyDamage(dsf_GameVehicle *this, float amount, const dsf_vec4f *local_dir, bool8_t force_damage, bool8_t visual_scratch_flag)` | Lua `applyDamage`; gates by `+0x5EC`/`0x008DC930`, forwards to `0x00886120` (mode 3) or queues 16-bit zone entries in `+0x50C..+0x51B`, notifies vt `+0x18`, detaches trailer at damage >= 1.0. |
| 41 | `0x008D7330` | `0x4D7330` | 457 | `GameVehicle_ExplodeSingle` | `uint32_t __thiscall GameVehicle_ExplodeSingle(dsf_GameVehicle *this, uint32_t param1, float param2, float param3, bool8_t flag_5e3_override, bool8_t suppress_world_notify)` | Applies `VehicleSpec->burnt_out_colour_index` (`+0x30D`), detaches trailer, executes `0x008DE5F0` (mode 3) or 1.0f damage + burnt-out, notifies `Engine+0x320` (`0x00514610`). |
| 42 | `0x008D7500` | `0x4D7500` | 41 | `GameVehicle_PredictTransform` | `dsf_mat44f * __thiscall GameVehicle_PredictTransform(dsf_GameVehicle *this, dsf_mat44f *out_matrix, float dt_sec, bool8_t ignore_braking)` | Wrapper around `0x008D62B0` discarding output predicted velocity. |
| 43 | `0x008D7530` | `0x4D7530` | 137 | `GameVehicle_PredictTransformAndSpeed` | `dsf_mat44f * __thiscall GameVehicle_PredictTransformAndSpeed(dsf_GameVehicle *this, dsf_mat44f *out_matrix, float dt_sec, float *out_speed, bool8_t ignore_braking)` | Wrapper around `0x008D62B0` writing 4D norm of predicted velocity to `*out_speed`. |
| 44 | `0x008D75C0` | `0x4D75C0` | 115 | `GameVehicle_ZapFlash` | `void __thiscall GameVehicle_ZapFlash(dsf_GameVehicle *this, int32_t player_index, const dsf_vec4f *flash_color, uint16_t param3, uint16_t param4, uint16_t param5, uint32_t param6)` | Lua `zapFlash`; propagates `GameVehicle_ZapFlashSingle` (`0x008D68B0`) to coupled partner if `is_coupled != 0`, then `this`. |
| 45 | `0x008D7640` | `0x4D7640` | 211 | `GameVehicle_SetWorldMatrix` | `void __thiscall GameVehicle_SetWorldMatrix(dsf_GameVehicle *this, const dsf_mat44f *m)` | Towing-aware teleport wrapper around `0x008D6CC0` + VehicleMgr spatial index update (`0x008D9C60`). |
| 46 | `0x008D7720` | `0x4D7720` | 1940 | `GameVehicle_SelfRight` | `void __thiscall GameVehicle_SelfRight(dsf_GameVehicle *this)` | Lua `selfRight`; builds upright basis, casts 10 m downward Havok ray (`0x00BCC990`, special-casing car transporter `0x121`), aligns to ground normal, teleports via `0x008D7640`, increments SNV sync counter (`0x004EC2E0`). |
| 47 | `0x008D7EC0` | `0x4D7EC0` | 170 | `GameVehicle_Explode` | `uint32_t __thiscall GameVehicle_Explode(dsf_GameVehicle *this, int32_t target_mode, uint32_t param2, float param3, float param4, bool8_t flag_5e3_override, bool8_t suppress_world_notify)` | Lua `explode`; dispatches `0x008D7330` to trailer only (`mode==2`), trailer + tractor (`mode==3`), or `this` only. |
| 48 | `0x008D7F70` | `0x4D7F70` | 1609 | `GameVehicle_SetSimulationMode` | `bool8_t __thiscall GameVehicle_SetSimulationMode(dsf_GameVehicle *this, int32_t mode)` | Core sim-mode transition state machine (`0..3`), actor alloc/teardown, tuning/glow/occupant/panel sync, and matrix refresh. |
| 49 | `0x008D85C0` | `0x4D85C0` | 785 | `GameVehicle_TransitionSimulationMode` | `bool8_t __thiscall GameVehicle_TransitionSimulationMode(dsf_GameVehicle *this, int32_t target_mode)` | Wraps `0x008D7F70` with `VehicleManager` mode-3/2 registry bookkeeping (`+0x6DC0`/`+0x71A8`, cap 48) and coupled trailer transition/Havok hitch constraint (`0x0087BC00`/`0x0087E0C0`). |
| 50 | `0x008D88E0` | `0x4D88E0` | 1611 | `GameVehicle_SwapModel` | `void __thiscall GameVehicle_SwapModel(dsf_GameVehicle *this, uint32_t new_model_id, int32_t param2)` | Runtime model/spec hot-swap: drops sim_mode 3→1, swaps TrafficSpooler/VehicleSpec/paint/occupants/defaults, restores sim_mode 3 + player flags, notifies observer/gamer_tag_manager. |

---

## 3. Newly Verified & Refined Struct Fields

### `dsf_GameVehicle`
| Offset | Size | Name | Type | Evidence / Notes |
|---|---:|---|---|---|
| `+0x014` | 16 | `override_glow_color` | `dsf_vec4f` | Highest-priority custom glow RGBA in `GameVehicle_SubmitRender` (`0x008D56A0`). |
| `+0x094` | 16 | `cached_angular_velocity` | `dsf_vec4f` | **Audit A1-16 resolved** by `0x008D4740` / `0x008D4960` / `0x008D6E90` / `0x008D85C0`. |
| `+0x0C0` | 4 | `max_allowed_damage` | `float` | `tuning_defaults[4]`; active when `+0x0EC` bit 2 set (`0x008CFEF0`, `0x008D5430`, `0x008D70E0`). |
| `+0x0EC` | 2 | `tuning_and_dirty_flags` | `uint16_t` | Bit 0: model-swapped (`0x008D88E0`); Bit 2: `max_allowed_damage` override active. |
| `+0x0F0` | 64 | `render_world_matrix` | `dsf_mat44f` | Render-space transform translated by origin delta in `0x008D56A0`. |
| `+0x160` | — | `render_pose_block` | `uint8_t[...]` | Render pose/wheel/panel state passed to `0x008A8DA0` in `0x008D56A0`. |
| `+0x4F8` | 4 | `last_render_lod_distance` | `float` | Recorded LOD distance for primary render passes in `0x008D56A0`. |
| `+0x4FC` | 4 | `last_render_result` | `uint32_t` | Return value of `0x008A8DA0` recorded alongside `+0x4F8`. |
| `+0x50C` | 16 | `pending_damage_entries` | `uint16_t[8]` | Offline damage queue (`low = uint8(dmg*255.001f)`, `high = 4-bit zone mask`) in `0x008D70E0`. |
| `+0x51C` | 4 | `pending_damage_count` | `uint32_t` | Queue length (0..8); refines `damage_state_51c`. |
| `+0x520` | 4 | `dirt_value` | `float` | Float dirtiness `[0..1]` (`setDirtValue` `0x00653320`); refines `actor_state_520`. |
| `+0x560` | 4 | `trail_component` | `void *` | Light-trail effect (`setTrail` `0x008D5A90`); refines `visual_sub_560`. |
| `+0x564` | 4 | `pulse_effect_component` | `void *` | Triangle-wave pulse effect (`0x008E93E0` in `0x008D56A0`); refines `visual_sub_564`. |
| `+0x568` | 8 | `zap_flash_slots` | `void *[2]` | 2-player ZapFlash effect slots (`0x008D68B0`); refines `visual_sub_pair[2]`. |
| `+0x578` | 4 | `spatial_road_proxy` | `void *` | AI/road spatial tracker proxy (pool `0x10E`, `0x008D6A90`/`0x008D5960`); refines `carrier_owner`. |
| `+0x5C4` | 8 | `saved_occupant_slots` | `int16_t[4]` | Backup occupant IDs (`-1` sentinel) checked in `0x008D54D0` / `0x008D3650`. |
| `+0x5CC` | 8 | `occupant_slots` | `int16_t[4]` | Driver (0) + passengers (1..3); refines `cached_short_5cc` + `occupant_slots[3]`. |
| `+0x5D4` | 2 | `occupant_slot_flags` | `uint16_t` | Bits 0..3 active, 4..7 has-backup, 8..11 draw flag (`0x008DB070`); refines `wheel_part_mask`. |
| `+0x5D8` | 1 | `hide_reason_mask` | `uint8_t` | 5-bit visibility suppression mask (`0x008D66D0..0x008D6850`); non-zero hides vehicle. |
| `+0x5E2` | 1 | `disable_all_damage` | `bool8_t` | Written by Lua `setDisableAllDamage` (`0x006532C0`). |
| `+0x5E3` | 1 | `damage_visual_override_flag` | `bool8_t` | Temp flag scoped around `0x00886120` (`0x008D70E0`) and `0x008DE5F0` (`0x008D7330`). |
| `+0x5E4` | 1 | `is_burnt_out` | `bool8_t` | Burnt-out flag (`setBurntOut` `0x00653260` → `0x008D27C0`, shader param in `0x008D56A0`). |
| `+0x5E5` | 1 | `occupants_upgraded` | `bool8_t` | High-detail occupant state (`0x008D28B0` / `0x008D54D0`). |
| `+0x5E8` | 1 | `is_ghost` | `bool8_t` | Ghost-collision flag (`setVehicleIsGhost` `0x008D6990` → tier 7); refines `priority_sync_suppressed`. |
| `+0x5EC` | 1 | `damage_grace_guard` | `bool8_t` | Set on role 2 in `0x008D4FA0`; gates non-forced damage in `0x008D70E0`. |
| `+0x5ED` | 1 | `is_visible` | `bool8_t` | Cleared when `hide_reason_mask != 0` (`0x008D0546`). |
| `+0x5F2` | 1 | `has_pending_visual_damage` | `bool8_t` | Latched by non-mode-3 `0x008D70E0`; refines `flag_5f2`. |

### `dsf_TowingLink`, `dsf_DynamicVehicleActor`, `dsf_PhysicsVehicle`, `dsf_VehicleSpec`, `dsf_VehicleManager`
| Struct | Offset | Size | Name | Type | Notes |
|---|---|---:|---|---|---|
| `dsf_TowingLink` | `+0x58` | 4 | `trailer_kinematics_iface` | `void *` | Virtual `+0x3C` computes trailer angular velocity in `0x008D85C0`. |
| `dsf_DynamicVehicleActor` | `+0x05C` | 4 | `active_sim_age` | `float` | Compared against `1e-5f` in `0x008DC930` (called by `0x008D70E0`). |
| `dsf_DynamicVehicleActor` | `+0x2A0` | 16 | `occupant_actors` | `void *[4]` | 4 occupant pointers iterated by `0x008DB010`/`0x008DB040`/`0x008DB070`. |
| `dsf_PhysicsVehicle` | `+0x11BC` | 1 | `is_burnt_out` | `bool8_t` | Mirrored from `GameVehicle+0x5E4`; cleared in `0x00885160`. |
| `dsf_PhysicsVehicle` | `+0x11D0` | 4 | `dirt_value` | `float` | Refines `actor_state`; cleared to `0.0f` in `0x00885160`, synced with `GameVehicle+0x520`. |
| `dsf_PhysicsVehicle` | `+0x1228` | 4 | `coupled_partner_physics` | `dsf_PhysicsVehicle *` | Coupled tractor/trailer physics pointer (`0x00885160`, `0x0087BC00`). |
| `dsf_PhysicsVehicle` | `+0x122C` | 1 | `has_coupled_trailer` | `bool8_t` | Tractor hitch flag (`0x00885160`, `0x0087BC00`). |
| `dsf_PhysicsVehicle` | `+0x122D` | 1 | `is_coupled_trailer` | `bool8_t` | Trailer hitch flag (`0x0087BC00`). |
| `dsf_PhysicsVehicle` | `+0x12B0` | 4 | `controlling_local_player_id` | `int32_t` | Saved/restored across `GameVehicle_SwapModel` (`0x008D88E0`), drives `is_player_controlled` (`+0x12AB`). |
| `dsf_VehicleSpec` | `+0x030D` | 1 | `burnt_out_colour_index` | `int8_t` | Applied on explosion (`0x008D7330`) if `>= 0`. |
| `dsf_VehicleSpec` | `+0x030E` | 1 | `fixed_colour_flag` | `bool8_t` | Disables random palette pick in `0x008D88E0` when non-zero. |
| `dsf_VehicleSpec` | `+0x3900` | 4 | `speed_norm_divisor` | `float` | Normalizes speed in `0x008D56A0`. |
| `dsf_VehicleSpec` | `+0x48F0` | 4 | `chassis_y_offset` | `float` | Up-axis chassis offset in `0x008D5330`, `0x008DB870`, `0x008DBF60`. |
| `dsf_VehicleManager` | `+0x6DC0` | 12 | `active_dynamic_vehicles_map` | `dsf_VehicleSimRegistry` | Mode-3 active vehicle registry (cap `0x30` at `+0x6DC8`) in `0x008D85C0`. |
| `dsf_VehicleManager` | `+0x71A8` | 12 | `active_carrier_vehicles_map` | `dsf_VehicleSimRegistry` | Mode-2 active vehicle registry (cap `0x30` at `+0x71B0`) in `0x008D85C0`. |
| `dsf_VehicleManager` | `+0x89B0` | 4 | `vehicle_event_observer` | `void *` | Replay/event recorder interface (`vt+0x18..+0x68`) notified across Band 2A. |

---

## 4. C11 Cache & Towing Helper Specifications

These pure-C11 helper specifications capture the exact deterministic contracts verified in Band 2A (ready for downstream integration into `src/` without modifying canonical files during Band 2A):

```c
#define DSF_SIM_TICK_120HZ_SEC   0.008333334f   /* 0x3C088889 (1/120 s) */
#define DSF_CACHE_NEG_EPSILON   -1.1920929e-7f  /* -FLT_EPSILON */
#define DSF_DAMAGE_ZONE_FRAC     0.175f         /* 0x3E333333 */
#define DSF_DAMAGE_PACK_SCALE    255.001f       /* 0x437F0042 */
#define DSF_DAMAGE_QUEUE_CAP     8u

/* 120 Hz cache freshness predicate shared by 0x008D4680 & 0x008D5150 */
static inline bool dsf_gv_cache_is_fresh(float sim_time_120hz, float cached_time, float max_age_sec) {
    float dt = sim_time_120hz - cached_time;
    return (dt >= DSF_CACHE_NEG_EPSILON) && (dt <= max_age_sec);
}

/* Exact 0x008D51B0 coupled tractor+trailer midpoint offset along forward axis (-row2) */
static inline void dsf_gv_apply_attached_offset(
    dsf_mat44f *mat, float combined_length, float tractor_length)
{
    float shift = combined_length * 0.5f - tractor_length * 0.5f;
    mat->row3.x -= shift * mat->row2.x;
    mat->row3.y -= shift * mat->row2.y;
    mat->row3.z -= shift * mat->row2.z;
    mat->row3.w -= shift * mat->row2.w;
}

/* Exact 0x008D70E0 non-sim-mode-3 packed 16-bit pending damage entry */
static inline uint16_t dsf_gv_pack_pending_damage(
    float amount, float local_x, float local_z, float vehicle_width, float vehicle_length)
{
    uint8_t mag = (uint8_t)(int32_t)(amount * DSF_DAMAGE_PACK_SCALE);
    uint8_t zone = 0u;
    if (local_z > vehicle_length * DSF_DAMAGE_ZONE_FRAC)       zone = 1u;
    else if (local_z < vehicle_length * -DSF_DAMAGE_ZONE_FRAC) zone = 2u;
    if (local_x > vehicle_width * DSF_DAMAGE_ZONE_FRAC)        zone |= 4u;
    else if (local_x < vehicle_width * -DSF_DAMAGE_ZONE_FRAC)  zone |= 8u;
    return (uint16_t)mag | ((uint16_t)zone << 8);
}

/* Exact 0x008D7020 / 0x008D75C0 towing partner resolution */
static inline dsf_GameVehicle *dsf_gv_get_towing_partner(
    const dsf_GameVehicle *self, const dsf_TowingLink *link, bool require_coupled)
{
    if (!link) return NULL;
    if (require_coupled && !link->is_coupled) return NULL;
    return (link->tractor == (ptr32_t)(uintptr_t)self)
        ? (dsf_GameVehicle *)(uintptr_t)link->trailer
        : (dsf_GameVehicle *)(uintptr_t)link->tractor;
}

/* Exact 0x008D66D0..0x008D6850 hide_reason_mask (+0x5D8) bit mutator */
static inline bool dsf_gv_set_hide_bit(uint8_t *hide_mask, uint8_t bit_mask, bool hidden) {
    uint8_t prev = *hide_mask;
    uint8_t next = hidden ? (uint8_t)(prev | bit_mask) : (uint8_t)(prev & (uint8_t)~bit_mask);
    if (next == prev) return false;
    *hide_mask = next;
    return true; /* caller notifies VehicleManager->vehicle_event_observer vt+0x38 */
}
```


---

# Campaign C — Band 2B Analysis Report (`GameVehicle` Adjacent Accessors & Helpers, Part 1)

- **Target Binary:** `Driver.exe` (PC 1.04, image base `0x00400000`)
- **Source Slice:** `work/band2/gv_adj1.c` (`0x008D0D20–0x008D2737`, first half of `0x008D0D00–0x008D446F`)
- **Findings JSON:** `work/band2/b2b_findings.json`
- **Closure:** **31 / 31 functions (100%)** analyzed and verified (`5` previously canonical in `symbols/functions.jsonl`, **`26` newly identified**)
- **Fields Extracted:** **43 fields** across `dsf_GameVehicle` (`31`: `17` new, `13` refined, `1` critical correction), `dsf_TowingLink` (`1` new), and `dsf_VehicleSpec` (`11`: `10` new, `1` refined)
- **Globals Referenced:** `2` (`g_Engine` `0x00FE7228`, `g_PhysicsWorldHandle` `0x00FEDD74`)

---

## Key Discoveries

1. **Primary `GameVehicle` Spawn Initializer (`0x008D1380`, 2415 B — `GameVehicle_Initialize`):**
   - Called by the vehicle factory `0x008C5450` (itself invoked by `0x008C5C80`, `0x008D9660`, `0x008D98E0`).
   - Resolves `VehicleSpec*` (`+0x5B4`) via `Engine->vehicleSpecManager` (`+0x778`), records float `spawn_time` (`+0x4F0`) from `SimClock120Hz+0x08 * (1/120.0f)` (paired with `GameVehicle_GetTimeSinceSpawn` `0x008D1ED0`), requests spooling via `TrafficSpooler_request_hook` (`0x005A7860`), copies bounding dimensions `width`/`height`/`length` (`+0x4BC/+0x4C0/+0x4C4` from `VehicleSpec+0x48DC/+0x48E0/+0x48E4`), initializes the 16-dword tuning/override block (`+0xB0..+0xEC`), selects paint colour (`+0x5DA`, RGB `+0x4B0..+0x4B8`), populates 4-seat occupants, spawns optional variant props (`+0x5D9` via `0x0058CC90`), and enables headlights (`+0x530 |= 4`, `Lights::setLights(4, 1)`).
2. **Correction to `dsf_GameVehicle+0x5D4` and Unified 4-Seat Occupant Layout (`+0x5C4..+0x5D5`):**
   - `GameVehicle.h` previously listed `+0x5D4` as `wheel_part_mask` and split `+0x5CC` (`cached_short_5cc`) from `+0x5CE..+0x5D3` (`occupant_slots[3]`).
   - Cross-referencing `0x008D1380` with `0x008D3700`/`0x008D37D0` in `work/band2/gv_adj2.c` proves `+0x5C4` is `int16_t override_occupant_ids[4]`, `+0x5CC` is `int16_t base_occupant_ids[4]` (seat `0` = driver, seats `1..3` = passengers), and **`+0x5D4` is `uint16_t occupant_seat_flags`** (bits `0..3`: override active; bits `4..7`: override assigned; bits `8..11`: seat occupant visible/enabled; initialized to `0x0F00`).
3. **Under-Trailer Stunt & Camera Callback (`0x008D1E30` — `GameVehicle_NotifyUnderTrailerState`):**
   - Invoked from `PhysicsVehicle` step (`0x00870EE0` <- `0x0087D540`). If `this == PlayerVehicleMgr_GetPlayerVehicle()`, unwraps `trailer->towing_link->tractor`, fires Lua `scoringPlayerUnderTrailer` / `scoringPlayerUnderTrailerExit` via `Engine->scoring_system_stunts` (`+0x2DC` -> `0x0078B5E0` -> `0x0078D3E0`), and updates `camera_node+0x1FC` on all active cameras via `Engine->camera` (`+0x34C` -> `0x005AC500`).
4. **Lua Property Mutators & Physics Impulses:**
   - **Damage setter (`0x008D11C0`):** Backs `GameVehicleResource.damage` (`0x00650F60`, paired with getter `0x008CE810`), clamping against `max_damage_cap` (`+0xC0`) when `override_flags` (`+0xEC`) bit 2 is set.
   - **Performance setter/resetter (`0x008D1220` / `0x008D1240`):** Backs `GameVehicleResource.performance` (`0x006510D0`), writing `+0xD0` and calling `GameVehicle_ApplyPerformanceMultiplier` (`0x008CFB40`).
   - **Softness setter/resetter (`0x008D2680` / `0x008D26E0`):** Backs `GameVehicleResource.softness` (`0x00651040`) and Replay opcode `0x10` (`VehicleSoftnessOverride`), toggling `override_flags` (`+0xEC`) bit 0, writing `softness_override` (`+0xB0`), and notifying `*(Engine+0x794 + 0x89B0)` vtbl `+0x3C`.
   - **Impulse quartet (`0x008D0E80`, `0x008D0F00`, `0x008D1020`, `0x008D1140`):** Coupled tractor+trailer aware Havok impulse dispatchers; `0x008D1020` (`ApplyAngularImpulse`) directly backs Lua **`SNV.setTumbling`** (`0x0061C6A0`), and `0x008D0E80` (`ApplyPointImpulse`) is called from `0x007B28D0` (`getImpulseDamage`).
5. **Linear Acceleration Getters (`0x008D2450` & `0x008D2570`):**
   - `0x008D2570` (`GameVehicle_GetLinearAcceleration`) returns world-space linear acceleration in **m/s²** — mathematically proven by dead-reckoning predictor `0x008D62B0` (`work/band2/gv_core.c#L1395-L1462`), which scales `GetVelocity()` by `1e-3` (m/ms) and `0x008D2570()` by `1e-6` (m/ms²). `0x008D2450` is its untransformed leaf-getter sibling (`0x008DB350` -> `0x008AD640`).
6. **Towed Render Matrix (`0x008D1260` -> `+0x0F0`), Cutscene Physics Unlock (`0x008D0D20` -> `+0x5EB`), and Traffic Avoidance (`Engine+0x7B4`):**
   - `0x008D1260` populates the 64-byte `render_world_matrix` at `GameVehicle+0x0F0..+0x12F` (cached by `last_render_matrix_time` `+0x500` and `has_valid_towed_render_matrix` `+0x5ED`) with an up-axis `VehicleSpec::spawn_height_offset` (`+0x48F0`) shift, consumed by render submit `0x008D56A0`.
   - `0x008D0D20` clears `is_cutscene_physics_locked` (`+0x5EB`) on tractor+trailer and restores Havok motion/collision via `0x008DBBA0` during `EngineCutsceneController_RestoreWorld` (`0x00825A70` -> `0x00824A70`).
   - `0x008D1F80`, `0x008D2040`, `0x008D2080`, and `0x008D20C0` form the 4-method `Engine+0x7B4` single-player traffic-avoidance registration interface (`Register`, `Unregister`, `IsRegistered`, `SetFlag_C4A`).

---

## Exhaustive Function Table (All 31 Functions)

| # | VA | RVA | Size | Canonical Name | CC | Status | Lua / System Link | Summary |
|---:|---|---|---:|---|---|---|---|---|
| 1 | `0x008D0D20` | `0x4D0D20` | 92 | `GameVehicle_ClearCutscenePhysicsLock` | `__thiscall` | `confirmed-static` | `EngineCutsceneController_RestoreWorld` (`0x00824A70`) | Clears `+0x5EB` on self (or tractor+trailer) and calls `0x008DBBA0` (`SetMotionMode` + `SetCollisionFilterTier`) if `+0x53C != NULL`; returns `1`. |
| 2 | `0x008D0D80` | `0x4D0D80` | 7 | `GameVehicle_GetWidth` (`GameVehicleResource_width`) | `__thiscall` | `confirmed-static` | `GameVehicleResource.width` (`0x00650CC0`) | Trivial getter returning `this->width` (`+0x4BC`, float meters, `ST0`). |
| 3 | `0x008D0D90` | `0x4D0D90` | 7 | `GameVehicle_GetHeight` | `__thiscall` | `confirmed-static` | — | Trivial getter returning `this->height` (`+0x4C0`, float meters, `ST0`). |
| 4 | `0x008D0DA0` | `0x4D0DA0` | 7 | `GameVehicle_GetLength` | `__thiscall` | `confirmed-static` | `GameVehicleResource.length` (`0x00650D10`) | Trivial getter returning `this->length` (`+0x4C4`, float meters, `ST0`). |
| 5 | `0x008D0DB0` | `0x4D0DB0` | 94 | `GameVehicle_GetDimensions` | `__thiscall` | `confirmed-static` | `ParticleSystemManager_PostUpdateSync` | Writes `{width (+0x4BC), height (+0x4C0), length (+0x4C4), 1.0f}` into `out_dims`. |
| 6 | `0x008D0E30` | `0x4D0E30` | 21 | `GameVehicle_GetCombinedLength` | `__thiscall` | `confirmed-static` | `TowingLink+0x64` | Returns `towing_link->combined_length` (`+0x64`) if coupled, else `this->length` (`+0x4C4`). |
| 7 | `0x008D0E50` | `0x4D0E50` | 36 | `GameVehicle_GetCoupledSpecMetric_2C70` | `__thiscall` | `confirmed-static` | `TowingLink+0x68` / `VehicleSpec+0x2C70` | Returns `*(float*)(towing_link + 0x68)` if coupled, else `*(float*)(vehicle_spec + 0x2C70)`. Sole caller `0x008DD6C0`. |
| 8 | `0x008D0E80` | `0x4D0E80` | 118 | `GameVehicle_ApplyPointImpulse` | `__thiscall` | `confirmed-static` | `getImpulseDamage` (`0x007B28D0`) | Dispatches `0x008DB2E0(impulse, point)` (-> `0x00880240` -> `0x00BD15C0`) to self (or tractor+trailer) when `sim_mode == 3`. |
| 9 | `0x008D0F00` | `0x4D0F00` | 283 | `GameVehicle_ApplyLinearImpulse` | `__thiscall` | `confirmed-static` | 0 direct callers | Dispatches `0x008DB2F0(linear, &zero)` (-> `0x00880200` -> `0x00BD1780`) to self (or tractor+trailer) when `sim_mode == 3`. |
| 10 | `0x008D1020` | `0x4D1020` | 283 | `GameVehicle_ApplyAngularImpulse` | `__thiscall` | `confirmed-static` | `SNV.setTumbling` (`0x0061C6A0`) | Dispatches `0x008DB2F0(&zero, angular)` (-> `0x00880200` -> `0x00BD1780`) to self (or tractor+trailer) when `sim_mode == 3`. |
| 11 | `0x008D1140` | `0x4D1140` | 118 | `GameVehicle_ApplyLinearAndAngularImpulse` | `__thiscall` | `confirmed-static` | `0x007E94E0`, `0x0082E110` | Dispatches `0x008DB2F0(linear, angular)` to self (or tractor+trailer) when `sim_mode == 3`. |
| 12 | `0x008D11C0` | `0x4D11C0` | 90 | `GameVehicle_SetDamage` | `__thiscall` | `confirmed-static` | `GameVehicleResource.damage` (`0x00650F60`) | Clamps damage to `((+0xEC & 4) ? +0xC0 : 1.0f)`, stores `+0x508`, forwards to `0x008DB310` if `sim_mode == 3`. |
| 13 | `0x008D1220` | `0x4D1220` | 22 | `GameVehicle_SetPerformance` | `__thiscall` | `confirmed-static` | `GameVehicleResource.performance` (`0x006510D0`) | Stores `param_1` at `+0xD0` and calls `GameVehicle_ApplyPerformanceMultiplier` (`0x008CFB40`). |
| 14 | `0x008D1240` | `0x4D1240` | 21 | `GameVehicle_ResetPerformance` | `__thiscall` | `confirmed-static` | `GameVehicleResource.performance` (`0x006510D0`) | Resets `+0xD0 = 1.0f` and calls `GameVehicle_ApplyPerformanceMultiplier` (`0x008CFB40`). |
| 15 | `0x008D1260` | `0x4D1260` | 283 | `GameVehicle_UpdateTowedRenderMatrix` | `__thiscall` | `confirmed-static` | `0x008C7430` / render `+0x0F0` | Caches towed 4×4 matrix at `+0x0F0..+0x12F` via `0x008D0510`/`0x008D0860` (keyed by `+0x500`, valid flag `+0x5ED`), offsetting translation along up-axis by `VehicleSpec+0x48F0`. |
| 16 | `0x008D1380` | `0x4D1380` | 2415 | `GameVehicle_Initialize` | `__thiscall` | `confirmed-static` | Factory `0x008C5450` | Full spawn initializer: `VehicleSpec*`, `spawn_time` (`+0x4F0`), `TrafficSpooler`, dimensions, tuning defaults (`+0xB0..+0xEC`), paint, initial matrix, 4-seat occupants (`+0x5C4..+0x5D5`), variant props (`+0x5D9`), headlights (`+0x530`). |
| 17 | `0x008D1D00` | `0x4D1D00` | 296 | `GameVehicle_SetControlMode` | `__thiscall` | `confirmed-static` | Canonical (Wave 3 P6), `Engine+0x79C` | Switches `+0x554` (`0`/`1`/`2`), creates/frees `+0x54C`/`+0x550` proxies on `Engine+0x79C`, invalidates kinematic cache timestamps (`FLT_MAX`). |
| 18 | `0x008D1E30` | `0x4D1E30` | 158 | `GameVehicle_NotifyUnderTrailerState` | `__thiscall` | `confirmed-static` | `scoringPlayerUnderTrailer*`, `Engine+0x2DC/+0x34C` | If player vehicle, unwraps trailer's tractor, fires stunt scoring Lua event (`0x0078B5E0`->`0x0078D3E0`), and updates `camera+0x1FC` (`0x005AC500`). |
| 19 | `0x008D1ED0` | `0x4D1ED0` | 42 | `GameVehicle_GetTimeSinceSpawn` | `__thiscall` | `confirmed-static` | `SimClock120Hz` (`Engine+0x7C`) | Returns `(SimClock120Hz+0x08)*(1/120.0f) - this->spawn_time (+0x4F0)` in `ST0`. |
| 20 | `0x008D1F00` | `0x4D1F00` | 119 | `GameVehicle_TriggerVisualOverlay_564` | `__thiscall` | `confirmed-static` | `Engine+0x7A4`, `Engine+0x794` | Lazily allocates `+0x564` via `0x008E5830`, registers with `0x008C6600`, triggers `0x008E93C0`. 0 direct static callers. |
| 21 | `0x008D1F80` | `0x4D1F80` | 88 | `GameVehicle_SetTrafficAvoidanceFlag_C4A` | `__thiscall` | `confirmed-static` | `Engine+0x7B4`, `PlayerVehicleMgr_OnAttachVehicle` | Looks up `this` in `Engine+0x7B4` via `0x008F9EF0` and writes `*(uint8_t*)(entry + 0xC4A) = flag`. |
| 22 | `0x008D1FE0` | `0x4D1FE0` | 94 | `GameVehicle_ReleaseRoadTracker` | `__thiscall` | `confirmed-static` | `Engine+0x794/+0x7A8`, `VehiclePossessor` | Unregisters (`0x008C80B0`) and frees (`0x008F1190`) `+0x578` (`road_tracker_proxy`), clearing `+0x578 = NULL`; returns `1`. |
| 23 | `0x008D2040` | `0x4D2040` | 59 | `GameVehicle_RegisterTrafficAvoidance` | `__thiscall` | `confirmed-static` | `Engine+0x7B4`, `OnAttachVehicle`/`ApplyDrivingParams` | Registers `this` with `Engine+0x7B4` traffic avoidance service via `0x008F9DD0`. |
| 24 | `0x008D2080` | `0x4D2080` | 59 | `GameVehicle_UnregisterTrafficAvoidance` | `__thiscall` | `confirmed-static` | `Engine+0x7B4`, `OnDetachVehicle`/`ApplyDrivingParams` | Unregisters `this` from `Engine+0x7B4` traffic avoidance service via `0x008F9E60`. |
| 25 | `0x008D20C0` | `0x4D20C0` | 77 | `GameVehicle_IsRegisteredTrafficAvoidance` | `__thiscall` | `confirmed-static` | `Engine+0x7B4` | Queries `Engine+0x7B4` via `0x008F9EF0` and returns `entry != NULL`. 0 direct static callers. |
| 26 | `0x008D2110` | `0x4D2110` | 376 | `GameVehicle_DistanceFromTheGround` | `__thiscall` | `confirmed-static` | `GameVehicleResource.distanceFromTheGround` (`0x00652D40`) | 20 Hz throttled (`+0x594`) 50 m downward Havok raycast (`g_PhysicsWorldHandle`) when airborne; caches result at `+0x590`. Canonical (Wave 2 P0). |
| 27 | `0x008D2290` | `0x4D2290` | 438 | `GameVehicle_RefreshWorldMatrix` | `__thiscall` | `confirmed-static` | Canonical (Wave 2 P0) | Refreshes 64B `cached_world_matrix` (`+0x44`) dispatching on `sim_mode`/`towing_link`/`body_type`. |
| 28 | `0x008D2450` | `0x4D2450` | 277 | `GameVehicle_GetRawLinearAcceleration` | `__thiscall` | `confirmed-static` | Self-recursive only | Uncached linear acceleration getter; `sim_mode == 3` reads leaf getter `0x008DB350` (-> `0x008AD640`). Sibling of `0x008D2570`. |
| 29 | `0x008D2570` | `0x4D2570` | 272 | `GameVehicle_GetLinearAcceleration` | `__thiscall` | `confirmed-static` | Dead-reckoning `0x008D62B0` | World-space linear acceleration in m/s² (`sim_mode == 3` calls `0x008DB370` -> `0x008AD670`; carrier spline `0x008F3B60`; towed trailer recurses onto tractor). |
| 30 | `0x008D2680` | `0x4D2680` | 86 | `GameVehicle_SetSoftness` | `__thiscall` | `confirmed-static` | `GameVehicleResource.softness` (`0x00651040`), Replay `0x10` | Sets `+0xEC |= 1`, writes `+0xB0 = softness`, notifies `*(Engine+0x794 + 0x89B0)` vtbl `+0x3C`. |
| 31 | `0x008D26E0` | `0x4D26E0` | 88 | `GameVehicle_ResetSoftness` | `__thiscall` | `confirmed-static` | `GameVehicleResource.softness` (`0x00651040`), Replay `0x10` | Clears `+0xEC &= ~1`, resets `+0xB0 = 1.0f`, notifies `*(Engine+0x794 + 0x89B0)` vtbl `+0x3C`. |

---

## Newly Verified & Refined Struct Fields

### `dsf_GameVehicle` (31 fields: 17 new, 13 refined, 1 corrected)

| Offset | Size | Name | Type | Change | Proven By | Notes |
|---|---:|---|---|---|---|---|
| `+0x014` | 16 | `custom_tint_color` | `dsf_vec4f` | **NEW** | `0x008D1380`, `0x008D56A0` | Zeroed at init; primary RGB+A tint override checked in render submit `0x008D56A0`. |
| `+0x0B0` | 4 | `softness_override` | `float` | Refined | `0x008D1380`, `0x008D2680`, `0x008D26E0` | Was `tuning_defaults[0]`. Default `1.0f`; gated by `+0xEC` bit 0. |
| `+0x0C0` | 4 | `max_damage_cap` | `float` | Refined | `0x008D11C0`, `0x008D1380`, `0x008D5430` | Was `tuning_defaults[4]`. Upper damage clamp when `+0xEC` bit 2 is set. |
| `+0x0D0` | 4 | `performance_multiplier` | `float` | Refined | `0x008D1220`, `0x008D1240`, `0x008D1380` | Was `physics_scale_0`. Default `1.0f`; pushed via `0x008CFB40`. |
| `+0x0EC` | 2 | `override_flags` | `uint16_t` | Refined | `0x008D11C0`, `0x008D1380`, `0x008D2680`, `0x008D26E0` | Was `dirty_flags`. Bit 0 = softness override active; bit 2 = max damage cap active. |
| `+0x0F0` | 64 | `render_world_matrix` | `dsf_mat44f` | **NEW** | `0x008D1260`, `0x008D56A0` | 4×4 render matrix (`+0x0F0..+0x12F`), row 3 shifted along row 1 by `VehicleSpec+0x48F0`. |
| `+0x4BC` | 4 | `width` | `float` | Refined | `0x008D0D80`, `0x008D0DB0`, `0x008D1380` | Was `spec_bounds_xy[0]`. Width in meters (`VehicleSpec+0x48DC`). |
| `+0x4C0` | 4 | `height` | `float` | Refined | `0x008D0D90`, `0x008D0DB0`, `0x008D1380` | Was `spec_bounds_xy[1]`. Height in meters (`VehicleSpec+0x48E0`). |
| `+0x4F0` | 4 | `spawn_time` | `float` | Refined | `0x008D1380`, `0x008D1ED0`, `0x008D4B50` | Was `uint32_t runtime_state_4f0`. Float sim seconds recorded at init. |
| `+0x4F4` | 4 | `init_scale_4f4` | `float` | **NEW** | `0x008D1380` | Initialized to `1.0f` (`0x3F800000`). |
| `+0x4F8` | 4 | `last_render_dist_metric` | `float` | **NEW** | `0x008D1380`, `0x008D56A0` | Initialized to `0.0f`; updated in `0x008D56A0`. |
| `+0x4FC` | 4 | `last_render_lod_result` | `uint32_t` | **NEW** | `0x008D1380`, `0x008D56A0` | Initialized to `1`; updated with `0x008A8DA0` return value. |
| `+0x500` | 4 | `last_render_matrix_time` | `float` | Refined | `0x008D1260`, `0x008D1380`, `0x008D7F70` | Was `sim_timer_500`. Cache timestamp (reset to `-1.0f`) for `0x008D1260`. |
| `+0x528` | 4 | `role_param_528` | `float` | **NEW** | `0x008D1380`, `0x008D4FA0` | Initialized to `0.85f` (`0x3F59999A`); zeroed when `vehicle_role == 2`. |
| `+0x52C` | 4 | `init_sentinel_52c` | `int32_t` | **NEW** | `0x008D1380` | Initialized to `-1` (`0xFFFFFFFF`). |
| `+0x564` | 4 | `visual_flash_overlay` | `ptr32_t` | Refined | `0x008D1F00`, `0x008D56A0`, `0x008D4B50` | Was `visual_sub_564`. White-tint visual overlay from `Engine+0x7A4`. |
| `+0x578` | 4 | `road_tracker_proxy` | `ptr32_t` | Refined | `0x008D1FE0`, `0x008D6A90`, `0x008D5960`, `0x008D4B50` | Was `carrier_owner`. Spatial/road tracker proxy on `Engine+0x7A8`. |
| `+0x5C4` | 8 | `override_occupant_ids` | `int16_t[4]` | **NEW** | `0x008D1380`, `0x008D37D0`, `0x008D54D0` | 4 seat override character IDs (sentinel `-1`). |
| `+0x5CC` | 8 | `base_occupant_ids` | `int16_t[4]` | Refined | `0x008D1380`, `0x008D37D0` | Unified 4-seat base character IDs (driver `+0x5CC`, passengers `+0x5CE..+0x5D3`). |
| `+0x5D4` | 2 | `occupant_seat_flags` | `uint16_t` | **CORRECTED** | `0x008D1380`, `0x008D3700`, `0x008D37D0`, `0x008D7F70` | Was misnamed `wheel_part_mask`. 3×4-bit seat mask (0..3 active, 4..7 assigned, 8..11 visible; init `0x0F00`). |
| `+0x5DB` | 1 | `init_byte_5db` | `uint8_t` | **NEW** | `0x008D1380` | Initialized to `0xFF`. |
| `+0x5DF` | 1 | `flag_5df` | `bool8_t` | **NEW** | `0x008D1380` | Initialized to `1`. |
| `+0x5E2` | 1 | `flag_5e2` | `bool8_t` | **NEW** | `0x008D1380` | Cleared to `0` at init. |
| `+0x5E3` | 1 | `flag_5e3` | `bool8_t` | **NEW** | `0x008D1380` | Cleared to `0` at init. |
| `+0x5E4` | 1 | `render_state_flag_5e4` | `bool8_t` | **NEW** | `0x008D1380`, `0x008D56A0` | Cleared at init; cast to float in `0x008D56A0`. |
| `+0x5E5` | 1 | `driver_occupant_active_5e5` | `bool8_t` | **NEW** | `0x008D1380`, `0x008D54D0` | Cleared at init; checked on player detach (`0x008D54D0`). |
| `+0x5EB` | 1 | `is_cutscene_physics_locked` | `bool8_t` | Refined | `0x008D0D20`, `0x008D1380`, `0x008D7F70` | Was `flag_5eb`. Cleared by `0x008D0D20` on cutscene restore. |
| `+0x5EC` | 1 | `flag_5ec` | `bool8_t` | **NEW** | `0x008D1380`, `0x008D4FA0` | Cleared at init; set to `1` when `vehicle_role == 2`. |
| `+0x5ED` | 1 | `has_valid_towed_render_matrix` | `bool8_t` | **NEW** | `0x008D1260` | Caches `0x008D0510` validity result. |
| `+0x5EE` | 1 | `flag_5ee` | `bool8_t` | **NEW** | `0x008D1380` | Initialized to `1`. |
| `+0x5F0` | 1 | `flag_5f0` | `bool8_t` | **NEW** | `0x008D1380` | Cleared to `0` at init. |

### `dsf_TowingLink` (1 new field; `+0x00`, `+0x04`, `+0x64`, `+0x75` re-verified)

| Offset | Size | Name | Type | Change | Proven By | Notes |
|---|---:|---|---|---|---|---|
| `+0x068` | 4 | `coupled_spec_metric_2c70` | `float` | **NEW** | `0x008D0E50` | Coupled counterpart to `VehicleSpec+0x2C70` returned by `0x008D0E50`. |

### `dsf_VehicleSpec` (11 fields: 10 new, 1 refined)

| Offset | Size | Name | Type | Change | Proven By | Notes |
|---|---:|---|---|---|---|---|
| `+0x0020` | 48 | `paint_color_table` | `dsf_VehiclePaintEntry[]` | **NEW** | `0x008D1380` | Stride-`0x30` RGB paint palette (`+0x00/+0x04/+0x08`). |
| `+0x030C` | 1 | `total_colour_count` | `uint8_t` | **NEW** | `0x008D1380` | Upper bound check on requested colour index. |
| `+0x030E` | 1 | `random_colour_count` | `uint8_t` | **NEW** | `0x008D1380` | Random paint pool size when colour index is `0xFF` or out of range. |
| `+0x2C70` | 4 | `spec_metric_2c70` | `float` | **NEW** | `0x008D0E50` | Uncoupled vehicle float metric returned by `0x008D0E50`. |
| `+0x47F0` | 4 | `variant_prop_ranges` | `dsf_VariantPropRange[]` | **NEW** | `0x008D1380` | Stride-4 array per variant (`+0x00 count`, `+0x02 start_index`). |
| `+0x4840` | 1 | `random_variant_table` | `uint8_t[]` | **NEW** | `0x008D1380` | Random variant ID lookup table. |
| `+0x4870` | 4 | `variant_prop_table` | `ptr32_t` | **NEW** | `0x008D1380` | Stride-`0x30` attached-prop descriptor array. |
| `+0x48DC` | 4 | `width` | `float` | Refined | `0x008D1380`, `0x008D0D80` | Was `preview_scale_extent_a`. Width in meters. |
| `+0x48E0` | 4 | `height` | `float` | **NEW** | `0x008D1380`, `0x008D0D90` | Height in meters. |
| `+0x4935` | 1 | `has_variant_props` | `bool8_t` | **NEW** | `0x008D1380` | Enables variant attached-prop selection/spawning. |
| `+0x4936` | 1 | `random_variant_count` | `uint8_t` | **NEW** | `0x008D1380` | Entry count in `random_variant_table` (`+0x4840`). |


---

# Campaign C — Band 2C Report (`GameVehicle` Adjacent Helpers, `0x008D2740–0x008D446F`)

- **Build**: `Driver.exe` PC 1.04 (`image_base = 0x00400000`)
- **Source slice**: `work/band2/gv_adj2.c`
- **Findings JSON**: `work/band2/b2c_findings.json`
- **Coverage**: **32 / 32 functions** closed (`confirmed-static`), **25 fields** (`15 dsf_GameVehicle`, `3 dsf_TowingLink`, `2 dsf_PhysicsVehicle`, `1 dsf_LightsComponent`, `1 dsf_VehicleAlertFxComponent`, `1 dsf_VehicleManager`, `2 dsf_Engine`), **2 globals** (`g_EmergencyTypeToSirenVariant` @ `0x00E3A728`, `EngineSingleton` @ `0x00FE7228`).

---

## 1. Key Discoveries & Prior-Wave Corrections

1. **Replay Vehicle Event Recorder Vtable (`VehicleManager+0x89B0`)**: 13 functions in Band 2C dispatch state transitions through `*(int**)(Engine+0x794 + 0x89B0)` with vtable slots scaling linearly (`+4` per opcode) in lockstep with `ReplayVehicleEventClient_ApplyEvent` (`0x00755140`), proving **14 replay opcodes**:
   - `vt+0x24` / `0x0A` → `GameVehicle_SetVehicleIsGhost` (`0x008D4160`)
   - `vt+0x2C` / `0x0C` → `GameVehicle_SetBurntOut` (`0x008D27C0`)
   - `vt+0x30` / `0x0D` → `GameVehicle_SetDirtValue` (`0x008D2830`)
   - `vt+0x34` / `0x0E` → `GameVehicle_SetFlashColour` (`0x008D2CC0`) / `GameVehicle_ResetFlashColour` (`0x008D2D70`)
   - `vt+0x38` / `0x0F` → `GameVehicle_SetRenderVisibilityFlags` (`0x008D3C50`)
   - `vt+0x48` / `0x14` → `GameVehicle_SetSiren` (`0x008D2F50`)
   - `vt+0x4C` / `0x15` → `GameVehicle_ForceOpenPanels` (`0x008D2740`)
   - `vt+0x50` / `0x16` → `GameVehicle_SetOccupantModel` (`0x008D3540`)
   - `vt+0x54` / `0x17` → `GameVehicle_RestoreSavedOccupantModel` (`0x008D3650`)
   - `vt+0x58` / `0x18` → `GameVehicle_UpgradeOccupants` (`0x008D28B0`)
   - `vt+0x60` / `0x1A` → `GameVehicle_SpoolOccupants` (`0x008D2900`)
   - `vt+0x64` / `0x1B` → `GameVehicle_UnspoolOccupants` (`0x008D29C0`)
   - `vt+0x68` / `0x1C` → `GameVehicle_SetGunTarget` (`0x008D41E0`)
   - Plus gated trail opcodes `0x03` (`GameVehicle_ClearTrail` `0x008D39E0`) and `0x04` (`GameVehicle_ClearAllTrails` `0x008D3AB0`).
2. **Correction to Wave 2 P4 `ReplayVehicleOpcode 0x1C`**: `0x008D41E0` is **`GameVehicle_SetGunTarget`** (`GameVehicleResource.setGunTarget`, fire-truck hose / gun aim target vehicle + local offset via `PhysicsVehicle` `0x0086FFB0/0x0086FFC0/0x0086FF70`), **not** `DSF_RVO_TRAILER_COUPLING`.
3. **Complete 4-Seat Occupant Subsystem (`+0x5C4..+0x5D5`, `+0x5E5`, `Engine+0x2B0`)**:
   - Proved `+0x5C4` is `int16_t saved_occupant_models[4]` (backup slots for temporary overrides like Tanner entering seat 0 in `PlayerVehicleMgr_OnAttachVehicle`).
   - Unified `cached_short_5cc` + `occupant_slots[3]` into `int16_t occupant_models[4]` at `+0x5CC..+0x5D3`.
   - Corrected `+0x5D4` from `wheel_part_mask` to `uint16_t occupant_slot_flags` (bits `0..3` active/spool mask, bits `4..7` saved-backup present mask, bits `8..11` per-seat draw/visibility mask).
   - Identified `Engine+0x2B0` as `character_occupant_model_mgr` (`0x005596E0` returns character name strings like `"Tanner"`).
4. **Vehicle Dirt & Burnt-Out Fields (`+0x520` / `PhysicsVehicle+0x11D0` & `+0x5E4` / `PhysicsVehicle+0x11BC`)**: Upgraded placeholder `actor_state_520` / `PhysicsVehicle::actor_state` to `float dirt_value` (cleared in `0x008D5430`, submitted alongside `is_burnt_out` in `0x008D56A0`).
5. **Ghost Collision Flag (`+0x5E8`)**: Clarified `priority_sync_suppressed` as `bool8_t is_ghost_collision` (`GameVehicle_SetVehicleIsGhost` `0x008D4160`), which locks `PhysicsVehicle_SetCollisionFilterTier(7)` when set and restores `physics_priority (+0x5C0)` when cleared.
6. **Vehicle Trail & Alert Subcomponents (`+0x560`, `+0x568[2]`, `+0x570`, `Engine+0x308`)**: Resolved `visual_sub_560` → `trail_component` (`Engine+0x308` = `VehicleTrailManager`), `visual_sub_pair[2]` → `player_flash_components[2]`, and `visual_sub_570` → `alert_fx_component` (`+0x04` bitmask, bit `4` drives `VehicleSirenAudioService` variant `5`).

---

## 2. Exhaustive Function Table (32 / 32)

| # | VA | RVA | Size | Proposed Name | Callers | Replay / Lua Mapping | Summary |
|---:|---|---|---:|---|---:|---|---|
| 1 | `0x008D2740` | `0x4D2740` | 128 | `GameVehicle_ForceOpenPanels` | 1 | Opcode `0x15` (`vt+0x4C`); `forceOpenPanels` | Edge-triggered setter for `force_open_panels (+0x5E9)`; sets priority `3` and calls `PhysicsVehicle_SetAnimatedPanelState` (`0x00877260`) in `sim_mode == 3`. |
| 2 | `0x008D27C0` | `0x4D27C0` | 110 | `GameVehicle_SetBurntOut` | 3 | Opcode `0x0C` (`vt+0x2C`); `setBurntOut` | Edge-triggered setter for `is_burnt_out (+0x5E4)`; mirrors to `PhysicsVehicle+0x11BC` in `sim_mode == 3`. |
| 3 | `0x008D2830` | `0x4D2830` | 125 | `GameVehicle_SetDirtValue` | 4 | Opcode `0x0D` (`vt+0x30`); `setDirtValue` | Stores `float dirt_value (+0x520)` and mirrors to `PhysicsVehicle+0x11D0` in `sim_mode == 3`. |
| 4 | `0x008D28B0` | `0x4D28B0` | 74 | `GameVehicle_UpgradeOccupants` | 3 | Opcode `0x18` (`vt+0x58`); `upgradeOccupants` | Sets `occupants_upgraded (+0x5E5) = 1` and invokes `0x008DB010()` on `dynamic_actor_handle (+0x53C)` to swap in high-LOD occupants. |
| 5 | `0x008D2900` | `0x4D2900` | 184 | `GameVehicle_SpoolOccupants` | 3 | Opcode `0x1A` (`vt+0x60`); `spoolOccupants` | Loops seats `0..3` in `occupant_models (+0x5CC)` (masked by `+0x5D4` bits `0..3`) and requests character assets via `Engine->spoolsystem (+0x204)` (`0x0059DB40`). |
| 6 | `0x008D29C0` | `0x4D29C0` | 553 | `GameVehicle_UnspoolOccupants` | 3 | Opcode `0x1B` (`vt+0x64`); `unspoolOccupants` | Loops seats `0..3` across both `occupant_models (+0x5CC)` and `saved_occupant_models (+0x5C4)` and releases idle character assets via `Engine->spoolsystem` (`0x0059DB20`). |
| 7 | `0x008D2C00` | `0x4D2C00` | 191 | `GameVehicle_ApplyVisualPanelStateFallback` | 1 | Called by `0x008D5580` (Opcode `0x09`) | Non-dynamic (`sim_mode != 3`) visual panel/part state fallback: looks up `part_id` in `VehicleSpec+0x4550/+0x485C`, lazily allocates `render_component (+0x558)` from `Engine+0x7A4`, and calls `0x008E5F40`. |
| 8 | `0x008D2CC0` | `0x4D2CC0` | 172 | `GameVehicle_SetFlashColour` | 6 | Opcode `0x0E` (`vt+0x34`); `setFlashColour` | Stores per-player RGBA vector into `player_glow_colors[idx] (+0x24)`, sets `player_vis_flags[idx] (+0x5DD) = 1`, and forwards to `PhysicsVehicle_SetPlayerGlowColor` (`0x00870190`). |
| 9 | `0x008D2D70` | `0x4D2D70` | 184 | `GameVehicle_ResetFlashColour` | 7 | Opcode `0x0E` (`vt+0x34`); `resetFlashColour` | Clears `player_vis_flags[idx] (+0x5DD)` and `PhysicsVehicle+0x1324+idx` to `0` when active. |
| 10 | `0x008D2E30` | `0x4D2E30` | 141 | `GameVehicle_StepKinematicControlAndTransform` | 11 | — | Clears `initial_transform_pending_5df (+0x5DF)` when `0x008E4BD0` is non-zero, steps control proxy (`0x008E4BC0`), refreshes `cached_world_matrix (+0x44)` + `last_matrix_time (+0x57C)`, and propagates to `towing_link (+0x574)` via `0x008EA820`. |
| 11 | `0x008D2EC0` | `0x4D2EC0` | 141 | `GameVehicle_SyncLightsComponent` | 2 | — | Reconciles `lights_component (+0x55C)`: releases via `Engine+0x794` (`0x008C8340`) when `light_flags (+0x530) == 0 && siren_active (+0x5F0) == 0 && !force && !0x008A7800()`, else allocates via `0x008C81E0`. |
| 12 | `0x008D2F50` | `0x4D2F50` | 195 | `GameVehicle_SetSiren` | 11 | Opcode `0x14` (`vt+0x48`); `setSiren` | Validates emergency vehicle type (special-casing model `0xBC` + `colour_index == 1` as Police), updates `siren_active (+0x5F0)`, starts/stops audio via `VehicleSirenAudioService_SetSirenActive` (`g_EmergencyTypeToSirenVariant` `0x00E3A728`), and mirrors to `lights_component+0x2BF`. |
| 13 | `0x008D3020` | `0x4D3020` | 94 | `GameVehicle_EnsureRenderDamageComponent` | 3 | Called by Opcode `0x12`, `SetSimulationMode` | Lazily allocates `render_component (+0x558)` from `Engine+0x7A4` (`0x008E5A80`), initializes via `0x008E63E0(vehicle_spec, colour_index)`, returns `bool` non-null. |
| 14 | `0x008D3540` | `0x4D3540` | 271 | `GameVehicle_SetOccupantModel` | 4 | Opcode `0x16` (`vt+0x50`) | Assigns `character_model_id` to `occupant_models[seat] (+0x5CC)`, optionally backing up prior occupant into `saved_occupant_models[seat] (+0x5C4)` (bits `4..7` of `+0x5D4`), releasing old non-driver model on `Engine+0x2B0`, and refreshing `dynamic_actor_handle`. |
| 15 | `0x008D3650` | `0x4D3650` | 174 | `GameVehicle_RestoreSavedOccupantModel` | 3 | Opcode `0x17` (`vt+0x54`) | Restores `saved_occupant_models[seat] (+0x5C4)` into `occupant_models[seat] (+0x5CC)` when backup bit `seat+4` of `+0x5D4` is set, clears the bit, and refreshes `dynamic_actor_handle`. |
| 16 | `0x008D3700` | `0x4D3700` | 49 | `GameVehicle_RestoreAllSavedOccupants` | 1 | Called by `OnDetachVehicle` | Loops seats `0..3` and calls `GameVehicle_RestoreSavedOccupantModel(seat)` for every seat with backup bit `seat+4` set in `+0x5D4`. |
| 17 | `0x008D3740` | `0x4D3740` | 137 | `GameVehicle_SetAndShowOccupantModel` | 0 | Unreferenced (dead/indirect) | Writes `occupant_models[seat]`, sets bit `(param_2 + 8) & 0x1F` in `+0x5D4` (apparent shift-operand bug vs `seat+8`), retains on `Engine+0x2B0` (`0x008CD160`), and shows/refreshes seat on `dynamic_actor_handle`. |
| 18 | `0x008D37D0` | `0x4D37D0` | 107 | `GameVehicle_GetOriginalOccupantModelName` | 1 | — | Selects `saved_occupant_models[seat]` when both active (`seat`) and backup (`seat+4`) bits are set in `+0x5D4` (else `occupant_models[seat]`) and looks up character name string via `Engine+0x2B0` (`0x005596E0`). |
| 19 | `0x008D3840` | `0x4D3840` | 58 | `GameVehicle_RegisterDeletionListener` | 24 | — | Registers a destruction observer on `VehicleManager` (`Engine+0x794`, `0x008C85F0`) and latches `has_deletion_listeners (+0x5EF) = 1` on success. |
| 20 | `0x008D3880` | `0x4D3880` | 101 | `GameVehicle_UnregisterDeletionListener` | 24 | — | Unregisters a destruction observer (`0x008C50F0`) when `+0x5EF != 0` and clears `+0x5EF = 0` once `0x008C5140(this)` reports none left. |
| 21 | `0x008D3930` | `0x4D3930` | 101 | `GameVehicle_UnregisterDeletionListenerAlt` | 0 | Unreferenced (dead/indirect) | Parallel 101-byte sibling to `0x008D3880` invoking `0x008C50A0` (lookup `0x008C4920`) instead of `0x008C50F0` (lookup `0x008C4940`), then clearing `+0x5EF` when empty. |
| 22 | `0x008D39A0` | `0x4D39A0` | 56 | `GameVehicle_ClearAllDeletionListeners` | 0 | Inlined in `GameVehicle_Deactivate` | Purges all destruction observers via `VehicleManager` `0x008C5160(this)` when `+0x5EF != 0` and clears `+0x5EF = 0`. |
| 23 | `0x008D39E0` | `0x4D39E0` | 205 | `GameVehicle_ClearTrail` | 7 | Opcode `0x03`; `clearTrail` | Recurses to coupled articulated trailer (`+0x574`, `+0x75 != 0`), removes `trail_type` via `0x008E8F80`, and tears down/frees `trail_component (+0x560)` when `0x008E8930()` reports empty. |
| 24 | `0x008D3AB0` | `0x4D3AB0` | 179 | `GameVehicle_ClearAllTrails` | 5 | Opcode `0x04`; `clearAllTrails` | Recurses to coupled articulated trailer, clears all trails via `0x008E9060`, detaches from `PhysicsVehicle` (`0x008700C0(0)`), unregisters (`0x008C8180`), and frees `trail_component (+0x560)` (`0x008E5BB0`). |
| 25 | `0x008D3B70` | `0x4D3B70` | 36 | `GameVehicle_GetInterceptingTrailCount` | 1 | `interceptingTrailCount` (`0x00651F90`) | Thin 36-byte forwarder to `VehicleTrailManager` (`Engine+0x308`) `0x008A1C60(this)`. |
| 26 | `0x008D3BA0` | `0x4D3BA0` | 166 | `GameVehicle_EnsureTrailComponent` | 1 | Called by `0x008D5A90` (`setTrail`) | Lazily allocates `trail_component (+0x560)` from `Engine+0x7A4` (`0x008E57E0`), initializes (`0x008E8920`), binds to `PhysicsVehicle` (`0x008700C0`), and registers with `Engine+0x794` (`0x008C8110`). |
| 27 | `0x008D3C50` | `0x4D3C50` | 75 | `GameVehicle_SetRenderVisibilityFlags` | 1 | Opcode `0x0F` (`vt+0x38`) | Edge-triggered whole-byte setter for `render_visibility_flags (+0x5D8)` (paired with Band 2A single-bit toggles `0x008D66D0..0x008D6850`). |
| 28 | `0x008D3CA0` | `0x4D3CA0` | 279 | `GameVehicle_ClearPlayerFlashEffect` | 5 | — | Recurses to coupled trailer, unregisters & frees `player_flash_components[idx] (+0x568)`, zeroes `PhysicsVehicle` glow (`0x00872020`, `+0x1324`), and calls `GameVehicle_ResetFlashColour(idx)` (`0x008D2D70`). |
| 29 | `0x008D3DC0` | `0x4D3DC0` | 365 | `GameVehicle_SetAlertEffectFlag` | 3 | — | Sets/clears bitmask in `alert_fx_component (+0x570)->+0x04` (lazy alloc/free on `Engine+0x7A4`, reg on `Engine+0x794`); toggles `VehicleSirenAudioService_SetSirenActive(this, enable, 5)` when `flag_mask == 4`. |
| 30 | `0x008D4160` | `0x4D4160` | 124 | `GameVehicle_SetVehicleIsGhost` | 1 | Opcode `0x0A` (`vt+0x24`); `setVehicleIsGhost` | Edge-triggered setter for `is_ghost_collision (+0x5E8)`; forces `PhysicsVehicle_SetCollisionFilterTier(7)` when set and restores `physics_priority (+0x5C0)` when cleared. |
| 31 | `0x008D41E0` | `0x4D41E0` | 163 | `GameVehicle_SetGunTarget` | 1 | Opcode `0x1C` (`vt+0x68`); `setGunTarget` | Updates `PhysicsVehicle` gun/hose aim target vehicle and offset via `0x0086FFB0/0x0086FFC0/0x0086FF70` when `sim_mode == 3` and changed. Corrects Wave 2 P4 `DSF_RVO_TRAILER_COUPLING`. |
| 32 | `0x008D4290` | `0x4D4290` | 469 | `GameVehicle_DetachTrailer` | 11 | `detachVehicle` (`0x00653810`) | Detaches non-articulated (`towing_link+0x75 == 0`) trailer: snapshots trailer matrix to `+0x44`, clears `towing_link` on both vehicles, breaks physics hitch (`0x0087BC00`), fires Lua detach callbacks (`0x008EA6F0`), frees `towing_link`, and hands role `0x0F` trailers to `Orphanage` (`Engine+0x148`) or notifies AI controller (`Engine+0x138`). |

---

## 3. Newly Verified & Refined Fields

### 3.1 `dsf_GameVehicle`

| Offset | Type | Name | Previous / Replaces | Evidence Functions |
|---|---|---|---|---|
| `+0x520` | `float` | `dirt_value` | `uint32_t actor_state_520` | `0x008D2830`, `0x008D5430`, `0x008D56A0`, Replay `0x0D` |
| `+0x560` | `ptr32_t` | `trail_component` | `visual_sub_560` | `0x008D39E0`, `0x008D3AB0`, `0x008D3BA0`, `0x008D5A90` |
| `+0x568` | `ptr32_t[2]` | `player_flash_components` | `visual_sub_pair[2]` | `0x008D3CA0`, `0x008D68B0` |
| `+0x570` | `ptr32_t` | `alert_fx_component` | `visual_sub_570` | `0x008D3DC0`, `0x008D4B50` |
| `+0x5C4` | `int16_t[4]` | `saved_occupant_models` | `_pad_5C4[8]` | `0x008D29C0`, `0x008D3540`, `0x008D3650`, `0x008D37D0`, `0x008D1380` |
| `+0x5CC` | `int16_t[4]` | `occupant_models` | `cached_short_5cc` + `occupant_slots[3]` | `0x008D2900`, `0x008D29C0`, `0x008D3540`, `0x008D3650`, `0x008D3740`, `0x008D37D0` |
| `+0x5D4` | `uint16_t` | `occupant_slot_flags` | `wheel_part_mask` | `0x008D2900`, `0x008D29C0`, `0x008D3540`, `0x008D3650`, `0x008D3700`, `0x008D3740`, `0x008D37D0`, `0x008D1380`, `0x008D7F70` |
| `+0x5D8` | `uint8_t` | `render_visibility_flags` | `_pad_5D8` | `0x008D3C50`, `0x008D66D0..0x008D6850` |
| `+0x5DF` | `bool8_t` | `initial_transform_pending_5df` | `_pad_5DF[0]` | `0x008D2E30`, `0x008D1380` |
| `+0x5E4` | `bool8_t` | `is_burnt_out` | `_pad_5DF[5]` | `0x008D27C0`, `0x008D5430`, `0x008D56A0` |
| `+0x5E5` | `bool8_t` | `occupants_upgraded` | `_pad_5DF[6]` | `0x008D28B0`, `0x008D54D0` |
| `+0x5E8` | `bool8_t` | `is_ghost_collision` | `priority_sync_suppressed` | `0x008D4160`, `0x008D6990`, `0x008CFA30` |
| `+0x5E9` | `bool8_t` | `force_open_panels` | `flag_5e9` | `0x008D2740`, `0x008D7F70` |
| `+0x5EF` | `bool8_t` | `has_deletion_listeners` | `is_registered_5ef` | `0x008D3840`, `0x008D3880`, `0x008D3930`, `0x008D39A0`, `0x008D4B50` |
| `+0x5F0` | `bool8_t` | `siren_active` | `_pad_5F0[0]` | `0x008D2EC0`, `0x008D2F50`, `0x008D1380` |

### 3.2 `dsf_TowingLink` & Companion Structs

| Struct | Offset | Type | Name | Notes |
|---|---|---|---|---|
| `dsf_TowingLink` | `+0x00` | `ptr32_t` | `tractor` | Lead `dsf_GameVehicle*` (`0x008D3CA0`, `0x008D4290`). |
| `dsf_TowingLink` | `+0x04` | `ptr32_t` | `trailer` | Towed `dsf_GameVehicle*` (`0x008D39E0`, `0x008D3AB0`, `0x008D4290`). |
| `dsf_TowingLink` | `+0x75` | `bool8_t` | `is_coupled` | Permanent articulated-coupling flag: propagates trails/flash clears when non-zero; blocks `GameVehicle_DetachTrailer` (`0x008D4290` returns `0`). |
| `dsf_PhysicsVehicle` | `+0x11BC` | `bool8_t` | `is_burnt_out` | Mirrored from `GameVehicle+0x5E4` by `0x008D27C0`. |
| `dsf_PhysicsVehicle` | `+0x11D0` | `float` | `dirt_value` | Replaces `uint32_t actor_state`; mirrored from `GameVehicle+0x520` by `0x008D2830`. |
| `dsf_LightsComponent` | `+0x2BF` | `bool8_t` | `siren_lights_active` | Written by `GameVehicle_SetSiren` (`0x008D2F50`). |
| `dsf_VehicleAlertFxComponent` | `+0x04` | `uint8_t` | `active_flag_mask` | Updated by `GameVehicle_SetAlertEffectFlag` (`0x008D3DC0`); component freed when `0`. |
| `dsf_VehicleManager` | `+0x89B0` | `ptr32_t` | `replay_vehicle_event_recorder` | Active replay vehicle event recorder interface on `Engine+0x794`. |
| `dsf_Engine` | `+0x2B0` | `ptr32_t` | `character_occupant_model_mgr` | Character/occupant model table & refcount manager (`0x008D3540`, `0x008D3740`, `0x008D37D0`). |
| `dsf_Engine` | `+0x308` | `ptr32_t` | `vehicle_trail_manager` | Replaces `engine_slot_0x308`; target of `GameVehicle_GetInterceptingTrailCount` (`0x008D3B70`). |

### 3.3 Globals

| VA | RVA | Type | Name | Notes |
|---|---|---|---|---|
| `0x00E3A728` | `0xA3A728` | `const uint32_t[4]` | `g_EmergencyTypeToSirenVariant` | Indexed by emergency type (`1..3`) in `GameVehicle_SetSiren` (`0x008D2F50`) to select the `VehicleSirenAudioService_SetSirenActive` variant. |
| `0x00FE7228` | `0xBE7228` | `dsf_Engine *` | `EngineSingleton` | Lazy-initialized cached process `Engine` pointer referenced across 30/32 Band 2C functions. |

