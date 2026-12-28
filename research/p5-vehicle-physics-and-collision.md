# Wave 3 (P5) — Core Vehicle Physics, Suspension/Wheels & Collision Solver Analysis

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`, image base `0x00400000`)  
**Primary Slice:** `work/wave3/p5_physics.c` (25 functions, `0x00870190..0x008DE1F0`, `0x006269B0`, `0x0062C950..0x00635180`, `0x007880F0..0x0078BD00`)  
**Machine-Readable Findings:** `work/wave3/p5_findings.json`  
**Baseline Cross-References:** [GameVehicle.h](../types/include/GameVehicle.h), [Engine.h](../types/include/Engine.h), `work/wave2/p0_addendum.md`

---

## 1. Three-Layer Native Vehicle Physics Architecture

Static analysis of the 25 P5 functions clarifies the exact three-tier C++ object hierarchy beneath `dsf_GameVehicle` when promoted to `DSF_VSIM_FULL_DYNAMIC` (`sim_mode == 3`):

```mermaid
flowchart LR
    GV["dsf_GameVehicle\n(+0x53C dynamic_actor_handle\n+0x54C rigid_body_full\n+0x5B4 VehicleSpec*)"]
    DVA["dsf_DynamicVehicleActor\n(+0x08 physics_vehicle\n+0x0C owner_game_vehicle\n+0x20 com_offset, +0x30 spawn_height\n+0x2B0 listener, +0x2BC ai_ctrl)"]
    PV["dsf_PhysicsVehicle\n(+0xA30 death_pt, +0xA50 owner_gv\n+0xAA4 spec, +0xC04 deform_panels\n+0x1150 vehicle_dynamics\n+0x1198 collision_tier, +0x12BC motion_mode)"]
    VD["dsf_VehicleDynamics\n(+0x90..+0x9C tuning params\n+0x1270 spec, +0x132C hkpRigidBody\nwheels via 0x008AC6E0/0x008BBD90)"]

    GV -->|"+0x53C"| DVA
    DVA -->|"+0x08 (from Engine+0x78C)"| PV
    PV -->|"+0x1150"| VD
    PV -.->|"+0xA50"| GV
    DVA -.->|"+0x0C"| GV
```

### Two Wave 1 Misnomer Corrections
1. **`0x008DB490` (`DynamicVehicleActor_GetWheelSurfaceTypes`, previously `GameVehicleResource_isOffRoad`):** Does **not** take `dsf_GameVehicle*` and does **not** return an off-road wheel count. It is a `dsf_DynamicVehicleActor` method that fills a caller-supplied `uint32_t[]` array with per-wheel surface material IDs from `PhysicsVehicle + 0x1150` (`dsf_VehicleDynamics`) and returns `1` on success (`0` if null). The off-road count is computed by caller `0x008CE590` / Lua wrapper `0x00652E50`.
2. **`0x0062C950` (`CollisionCallbackNode_GetLuaFunctionPointer`, previously `collision_system_UnRegisterCollisionCallback`):** Is a read-only helper resolving a node's `luaL_ref` handle (`payload + 0x0C`, i.e., `node + 0x14`) from `LUA_REGISTRYINDEX` (`-10000`) to its `lua_topointer` identity pointer. It is called by **both** `RegisterCollisionCallback` (`0x0062D4B0`) and `UnRegisterCollisionCallback` (`0x0062D5D0`), as well as `0x00654560`.

---

## 2. Rigid-Body / `DynamicVehicleActor` Initialization & Physics Parameter Application

### 2.1 `DynamicVehicleActor_Initialize` (`0x008DE1F0`, 1011 B)
Invoked exclusively by `GameVehicle::SetSimulationMode` (`0x008D7F70`) when promoting a vehicle to `DSF_VSIM_FULL_DYNAMIC` (`3`):
1. **Spec Extraction (`Engine->vehicleSpecManager` `+0x778` vtable `+0x14`):**
   - Stores `this->owner_game_vehicle (+0x0C)`.
   - Copies chassis center-of-mass offset `VehicleSpec+0x35F0..+0x35FC` into `this->com_offset (+0x20..+0x2F)`.
   - Copies vertical clearance `VehicleSpec+0x48F0` into `this->spawn_height_offset (+0x30)` and `VehicleSpec+0x48F4` into `this->wheel_count (+0x3C)`.
   - Queries two auxiliary spec metrics via `0x004155F0(..., 2, 0)->+8` (`+0x34`) and `0x004155F0(..., 3, 0)->+8` (`+0x38`).
2. **Spawn Transform Adjustment & Inner `PhysicsVehicle` Factory:**
   - Rotates local up `(0, 1, 0, 0)` by `spawn_rot` quaternion (`param_2`) via `0x0040B870`, then offsets `spawn_pos` (`param_1`) by `up * spawn_height_offset`.
   - Instantiates the inner `dsf_PhysicsVehicle*` (`this + 0x08`) via **`Engine->engine_slot_0x78C`** (multiple-inheritance `-4` pointer adjustment, vtable `+0x08`). Returns `0` immediately on allocation failure (causing `SetSimulationMode` to roll back to mode `1`).
3. **Sub-Component Binding & Initial Kinematics:**
   - Binds owner `GameVehicle` (`0x00876AA0`), lights component `gv+0x55C` (`0x00873960`), collision filter tier (`0x00876530`: tier `7` if `0x008CD580() != 0`, else saved priority from `0x008CD250()`), deformation state (`0x008CD310` -> `0x0087E040`), shader/damage params (`0x008CD490` -> `0x008700C0`), and replay hook (`0x0074B210`).
   - Projects initial linear velocity onto the chassis forward axis (`PhysicsVehicle->vtable+8` row 2 at `+0x20..+0x28`) and seeds wheel/drivetrain speed (`0x0086AF00`, `0x0086AF30`, `0x0086AF80`), inserts into the physics world (`0x008796B0`), and syncs initial transform (`0x00871BD0`) for uncoupled vehicles or tractors.
   - Registers embedded physics callback listener at `this + 0x2B0` (`+0x2B4 = this`, `+0x2B8 = 0x00871E40()`, `0x00871DE0(4)`, `0x00871E20(this+0x2B0)`).
   - Initializes 4 wheel/suspension visual slots (`0x008DDF50(i, owner_gv, spec)`, `i=0..3`) unless `0x0087EDB0() != 0` or `PhysicsVehicle+0x122E != 0`.
   - Looks up the vehicle's AI/cutscene controller from **`Engine + 0x138`** via `0x0040D590` and caches it at **`this->controller_link (+0x2BC = 700)`**. Clears `DAT_01454FE0 = 0` and returns `1`.

### 2.2 Motion Mode, Collision Filter Tiers, Animated Panels & Glow Sync
- **`PhysicsVehicle_SetMotionMode` (`0x00873030`):** Manages 4 motion states at `PhysicsVehicle + 0x12BC` (`0..3`). Exiting state `3` restores Havok body (`0x008ABB60`) motion type `1` (dynamic) via `0x00BD01C0`. Entering state `3` sets motion type `2` (kinematic/fixed) and zeroes velocity via `0x0040B290` + `0x00BD0150`. Mode `2` (`0x00871D20`) is applied during `SetSimulationMode` whenever `GameVehicle + 0x5E6 != 0`.
- **`PhysicsVehicle_SetCollisionFilterTier` (`0x00876530`):** Stores requested tier at `+0x119C`, overrides to tier `7` whenever `forced_tier7_refcount (+0x11A0) > 0`, commits `+0x1198`, and programs two Havok body filter/quality slots via **12-entry DWORD lookup tables** at `0x00F3CF88` (`0x008732E0 -> 0x00BD0620`) and `0x00F3CFB8` (`0x00873350 -> 0x00BD01A0`). Observed tiers: `1` (player car), `4` (high priority), `7` (forced override), `10` (special attach / `DAT_01454DEC`).
- **`PhysicsVehicle_SetAnimatedPanelState` (`0x00877260`):** Edge-triggered toggle (`+0xC54` requested vs `+0xC52` current) dispatching `Vehicle_DispatchPanelAnimation(kind=2, rev=0/1, queue=1, param, 1)` (`0x00876F20`) and accumulating active animation count at `+0xC58`.
- **Player & Zap-Attack Glow Sync (`0x00870190`, `0x008CE440`):** `0x008CE440` stores `GameVehicle+0x04..+0x13` (`zap_attack_glow_color`) and pushes it via `0x00872020(0, ...)` when `sim_mode==3 && GameVehicle+0x5DC != 0`. `0x00870190` copies split-screen per-player colors (`GameVehicle+0x24[0..1]`, contiguous right up to `cached_world_matrix` at `+0x44`) into `PhysicsVehicle+0x1304[0..1]` and sets `PhysicsVehicle+0x1324[i] = 1`.

### 2.3 Tuning Parameters, Performance Multiplier & Kinematic Setters
- **`GameVehicle_ApplyPerformanceMultiplier` (`0x008CFB40`) -> `VehicleDynamics_SetTuningParameter` (`0x008B14F0`):**
  - Backing `GameVehicleResource.performance`, `0x008CFB40` reads `GameVehicle->physics_scale_0 (+0xD0)` (default `1.0f`), adds `*(float*)(DynamicVehicleActor->controller_link(+0x2BC) + 0xE74)` if non-null, **clamps to `[0.5f, 2.0f]`**, and calls `0x008B14F0(2, clamped)`.
  - Inside `0x008B14F0` on `dsf_VehicleDynamics`:
    - `case 0`: `+0x90 = val` (from `GameVehicle+0xD8`, default `1.0f`)
    - `case 1`: `+0x94 = val`
    - `case 2`: `+0x98 = val`; constructs 3D vector `(spec+0x2CAC, spec+0x2CB0, spec+0x2CB4)` from `this->vehicle_spec (+0x1270)`, **scales Y by `sqrtf(val)`**, multiplies by `spec+0x2CD8` (`0x0040B340`), applies to `this->havok_rigid_body (+0x132C)` via `0x00BD14E0`, and rescales drivetrain curves at `spec+0x310` via `0x008C2420`.
    - `case 3`: `+0x9C = val` (from `GameVehicle+0xD4`, default `0.0f`).
- **`GameVehicle_SetVelocity` (`0x008D69D0`):** Backing `.speed`, `.velocity`, and `.velocityLocal`. Delegates to `0x008D49F0(vx, vy, vz, vw)`; when `towing_link (+0x574) != NULL` and `sim_mode (+0x544) != 3`, applies `0x008D49F0` a second time to keep kinematic/carrier trailers synchronized.
- **`GameVehicle_ApplyWorldMatrix` (`0x008D6CC0`):** Internal implementation of `GameVehicle_SetWorldMatrix` (`0x008D7640`). Teleports dynamic actor via `0x008DBC40` (when uncoupled or tractor in `sim_mode==3`), copies 64-byte matrix to `+0x44`, zeroes `cached_velocity (+0x84..+0x90)`, **`cached_angular_velocity (+0x94..+0xA0)` (NEW)**, and `cached_speed (+0x588)`, stamps all 4 timestamps (`+0x57C`, `+0x580`, **`+0x584` (NEW)**, `+0x58C`) to `SimClock120Hz`, updates audio/visuals (`0x008D5960` using `PulseMgr+0x0C`, `0x008E9300`), notifies `ShiftSecondaryFrameOwner` (`Engine+0x794 -> +0x89B0 vt+0x40`), and notifies `Engine+0x138` controller (`0x0040D590 + 0x0040F8C0`) when `(GameVehicle+0x5D6 & 1) != 0`.
- **Linear Velocity Trampolines (`0x008DB930`, `0x008DC760`):** Identical 22-byte virtual thunks (`*(int**)(this+0x08) -> vt+0x1C(out_vel)`) for `DynamicVehicleActor` (`sim_mode==3, body_type!=1`) and `FullRigidBodyActor` (`GameVehicle+0x54C, body_type==1`).

---

## 3. Wheel/Suspension, Off-Road Surface Queries & Wheel Smoke

- **`DynamicVehicleActor_GetWheelSurfaceTypes` (`0x008DB490`, 87 B):** Unwraps `VehicleDynamics = *(*(this+0x08) + 0x1150)`. If non-null, clamps `max_wheels` against `VehicleDynamics_GetWheelCount` (`0x008AC6E0`), iterates each wheel via `0x008AC6F0 -> 0x008BBD90(i)`, and writes `WheelContact_GetSurfaceMaterialId` (`0x008B7C00`) into `out_surface_ids[i]`. Caller `0x008CE590` / `LuaWrap_GameVehicleResource_isOffRoad` (`0x00652E50`) tallies off-road wheels for `scoreSystem.isPlayerOffRoad` (`scoresystemcore.lua:25`).
- **`DynamicVehicleActor_GetDamage` (`0x008DB300`, 8 B):** Unwraps `*(this+0x08)` and tail-jumps to `PhysicsVehicle_GetDamage` (`0x0087EDE0`), returning normalized `[0.0..1.0+]` damage in `ST0` (used by `GameVehicle_GetDamage` `0x008CE810` and `SetSimulationMode` teardown snapshot `+0x508`).
- **`LuaWrap_ParticleSystem_setWheelSmoke` (`0x006269B0`, 126 B):** Copies the 300-byte (`0x4B` dwords) wheel-smoke config from `*(Engine->particle_system_manager + 0xA0280)` (`Engine+0x2FC`), overrides optional float fields **`minWheelSpeed` (`+0x74`)** and **`minSuspensionCompression` (`+0x78`)** via `0x005E7FA0`, and commits back via `0x0051E740`.

---

## 4. Collision Impulse, Damage & Deformation Solver

### 4.1 `PhysicsVehicle_OnCollisionResponse` (`0x00886370`, 4611 B)
Dispatched both by the live Havok collision pump (`0x0089F540`) and replay playback (`ReplayVehicleEventClient_ApplyEvent` opcode `0x11` at `0x00755140`), taking `dsf_VehicleCollisionEvent*` (`param_1`, layout verified up to `+0x380`).

```mermaid
flowchart TD
    Entry["PhysicsVehicle_OnCollisionResponse (0x00886370)\nparam_1 = dsf_VehicleCollisionEvent*"] --> Active{"event+0x380 != 0?"}
    Active -->|No| Fast["Fast-path: FUN_008852a0(event)"]
    Active -->|Yes| Xform["World + Inverse Matrix (0x00871C30)\nValidate other_body (+0x314) UID (+0x378)"]
    Xform --> Zone["Local Contact - CoM (+0x35F0)\nClassify Zone (0x008816A0)\nZone==2 & dot>0.5 -> Boost (Engine+0x7B0+0x82F4)"]
    Zone --> Mult["7-Factor Damage Chain:\n• Impulse curve (0x0089E9B0 / PvP 0x0089EA10)\n• 24x24 Role Matrix (Engine+0x7B0+0x7990) * damageCauseScale\n• Softness (0x008809A0) * Type Table (+0x82C0) * Zone Extra\n• Material 0x96/0x65 suppression * SNV PvP 0.7/0.3 split"]
    Mult --> Apply["Apply Damage (0x00881A00, >0.001)\nFatal -> store death_collision_point (+0xA30)\nPlayer -> Engine+0x70 haptics (0x00850F20)"]
    Apply --> Scrape{"normal_impulse <\nEngine+0x7B0+0x82BC?"}
    Scrape -->|"Yes & v_tan^2 >= +0x82B8"| ScrapeFX["Scrape Sparks/Audio (0x00883D20)\nScuff Deform (0x008809F0 if >0.01)"]
    Scrape -->|"Yes & v_tan^2 < +0x82B8"| Minor["Minor Contact -> Skip Deform/FX"]
    Scrape -->|No| Full["Full Impact Path:\n• Zone==3 wheel-contact & static rollover (+0x1394)\n• Shake timer (+0x117C/+0x1180 = impulse*0.025 if >5.0)\n• Mesh Deform (0x00885E80, 100Hz gate)\n• Mass-normalized dv<=1000 FX & Particles\n• Panel Detach (0x0087FE00)"]
    Full --> CB["Callbacks if DAT_00F3CFEA != 0\n(0x004996D0, 0x008D9A90) & Hook DAT_0144BBA0"]
    Minor --> CB
```

Key recovered mechanics in `0x00886370`:
- **Global Tuning Block (`Engine+0x7B0` = `dsf_VehicleCollisionConfig`):** Hosts the **24×24 vehicle-role damage matrix** (`+0x7990`, indexed by `(other_role + self_role * 24) * 4`, where `GameVehicle+0x5BC != 0x10` overrides `GameVehicle+0x5B8`), scrape thresholds (`+0x82B8` min tangential velocity², `+0x82BC` max normal impulse), per-`collision_type` multipliers (`+0x82C0`), rear-end alignment boost (`+0x82F4`), and scrape deformation factor (`+0x8308`).
- **Online SNV PvP Authority Split:** Queries `SNVMgr_FindByGameVehicle` (`0x007A5560`, `Engine+0x658`) for both vehicles. When both have `*(snv+0xC4) != 0` and opposite `is_local (+0x04)`, uses the PvP impulse curve (`0x0089EA10`), scales damage by **`0.7f`** on a remote victim (transmitting network damage via `0x007A5690`) or **`0.3f`** on a local victim.
- **Material Exemption Pair:** When `(event_flags & 1) == 0`, `body_type(self) == 0x96 (150)`, and `other == NULL || body_type(other) == 0x65 (101)`, zeros the material damage factor (`0.0f`).
- **Rollover Latch (`+0x1394`):** In zone `3`, if grounded wheels (`0x008AD9B0`) < `VehicleSpec->wheel_count (+0x48F4)`, `other_body` is static (`0x00BCFE50 == 0`), and `event+0x330 < *(fx_cfg+0x48)`, latches `rollover_flag (+0x1394) = 1` and resets `rollover_timer (+0x1390) = 0`.
- **Deformation & Detachable Synchronization (`0x0087D1F0` + `0x00871C30`):** `0x00871C30` extracts world and affine-inverse matrices (`0x008ABB80` + `0x004376E0`). `0x0087D1F0` reconciles `deform_panel_states (+0xC04, stride 0x3C, target_stage +0x2C)` against `detachable_part_descs (+0xAAC, stride 0x50, part_id +0x2A)` indexed via `+0xAD4` (`count +0xAE0`), uploading deformation to `render_damage_instance (+0x1300)` (`0x0089BA50`, `0x008831F0`) and spawning detached panels (`0x0089C330`) or advancing visual stages (`0x008E5F40`).

### 4.2 Lua `collision_system` (`0x0062C950`, `0x0062D4B0`, `0x0062D5D0`) & `physics.LineCheck` (`0x00635180`)
- **`dsf_CollisionCallbackMgr` (`Engine->collision_system` `+0x3CC`):** Fixed-capacity inline pool (`+0x10..+0x42F`, `0x420` bytes) managed by an intrusive free list (`+0x04`, `free_count +0x08`) and circular doubly-linked active list (`active_count +0x0C`, sentinel at `+0x430`, head at `+0x434`).
  - `RegisterCollisionCallback` (`0x0062D4B0`) returns **`0`** (OK), **`1`** (pool full: `free_list == &sentinel`), or **`2`** (duplicate `(GameVehicle*, lua_topointer(fn))` pair). Pins callback closures in `LUA_REGISTRYINDEX` (`-10000`) via `luaL_ref` (`0x005EF810`) and stores the ref at `node + 0x14`.
  - `UnRegisterCollisionCallback` (`0x0062D5D0`) locates the matching node via `CollisionCallbackNode_GetLuaFunctionPointer` (`0x0062C950`), calls `luaL_unref` (`0x005EF8F0`) if `ref != -1`, unlinks inline, and pushes back onto `free_list`.
- **`physics.LineCheck` (`0x00635180`):** Parses `{ Position, Heading, Length, IgnoreGameVehicles, IgnoreTrafficSystem }`. Unwraps each ignored `GameVehicle` through `0x008CE300 -> 0x00872F90` (Havok rigid body) into a stack-backed ignore array (`0x00635560`). Note: in PC 1.04 release, the `IgnoreTrafficSystem` loop pops/validates numbers via `luaV_tonumber` without appending to the ignore array. Submits a 1-ray batch to **`g_PhysicsWorldHandle` (`0x00FEDD74`)** with `collision_mask = 4` via `0x00BCC1D0` + `0x00BCC990` (same raycast backend as `GameVehicle_DistanceFromTheGround` `0x008D2110`, which uses `mask = 1`), and returns `{ Intercept, Normal, CollisionType = "dynamic" | "static" | "terrain" }` based on `hit->dynamic_body (+0x08)` and `hit->static_body (+0x0C)`.

---

## 5. Drift & Handbrake Scoring Integration

All three scoring dispatchers invoke Lua globals via `LUA_GLOBALSINDEX` (`0xFFFFD8EE = -10002`) and protected-call wrapper `0x005E4760`, cross-verified against `work/DSF-Decompiled/ScriptsLuaScripts/gamelogic/player/localplayer/scoring.lua`:

| VA | RVA | Canonical Name | Struct / Fields | Lua Global & Signature |
|---|---|---|---|---|
| `0x007880F0` | `0x3880F0` | `DriftScoring_NotifyDriftEnd` | `dsf_DriftScoring`: `+0x00` `float current_drift_distance`, `+0xA5` `bool8_t is_drifting` (cleared to `0`) | `_G.scoringDriftEnd(localID, Distance)` (`scoring.lua:85`) |
| `0x00788160` | `0x388160` | `DriftScoring_NotifyDriftProgress` | `dsf_DriftScoring`: `+0x00` `float current_drift_distance` | `_G.scoringDriftCallback(localID, Distance)` (`scoring.lua:80`) |
| `0x0078BD00` | `0x38BD00` | `HandbrakeTurnScoring_NotifyTurnComplete` | `dsf_HandbrakeTurnScoring`: `+0x04` `float angle_turned` | `_G.scoringHandbrakeTurn({ angleTurned = float })` (`scoring.lua:688`) |

---

## 6. Complete Verified Function Table (25 / 25 Functions)

| # | VA | RVA | Size | Canonical Name | Class / Scope | Status |
|---:|---|---|---:|---|---|---|
| 1 | `0x00870190` | `0x470190` | 62 | `PhysicsVehicle_SetPlayerGlowColor` | `dsf_PhysicsVehicle` | `confirmed-static` |
| 2 | `0x00871C30` | `0x471C30` | 56 | `PhysicsVehicle_GetWorldAndInverseMatrix` | `dsf_PhysicsVehicle` | `confirmed-static` |
| 3 | `0x00873030` | `0x473030` | 173 | `PhysicsVehicle_SetMotionMode` | `dsf_PhysicsVehicle` | `confirmed-static` |
| 4 | `0x00876530` | `0x476530` | 71 | `PhysicsVehicle_SetCollisionFilterTier` | `dsf_PhysicsVehicle` | `confirmed-static` |
| 5 | `0x00877260` | `0x477260` | 123 | `PhysicsVehicle_SetAnimatedPanelState` | `dsf_PhysicsVehicle` | `confirmed-static` |
| 6 | `0x0087D1F0` | `0x47D1F0` | 277 | `PhysicsVehicle_SyncDeformationAndDetachables` | `dsf_PhysicsVehicle` | `confirmed-static` |
| 7 | `0x00886370` | `0x486370` | 4611 | `PhysicsVehicle_OnCollisionResponse` | `dsf_PhysicsVehicle` | `confirmed-static` |
| 8 | `0x008B14F0` | `0x4B14F0` | 287 | `VehicleDynamics_SetTuningParameter` | `dsf_VehicleDynamics` | `confirmed-static` |
| 9 | `0x008CE440` | `0x4CE440` | 79 | `GameVehicle_SetZapAttackGlowColor` | `dsf_GameVehicle` | `confirmed-static` |
| 10 | `0x008CFB40` | `0x4CFB40` | 150 | `GameVehicle_ApplyPerformanceMultiplier` | `dsf_GameVehicle` | `confirmed-static` |
| 11 | `0x008D69D0` | `0x4D69D0` | 149 | `GameVehicle_SetVelocity` | `dsf_GameVehicle` | `confirmed-static` |
| 12 | `0x008D6CC0` | `0x4D6CC0` | 457 | `GameVehicle_ApplyWorldMatrix` | `dsf_GameVehicle` | `confirmed-static` |
| 13 | `0x008DB300` | `0x4DB300` | 8 | `DynamicVehicleActor_GetDamage` | `dsf_DynamicVehicleActor` | `confirmed-static` |
| 14 | `0x008DB490` | `0x4DB490` | 87 | `DynamicVehicleActor_GetWheelSurfaceTypes` | `dsf_DynamicVehicleActor` | `confirmed-static` |
| 15 | `0x008DB930` | `0x4DB930` | 22 | `DynamicVehicleActor_GetLinearVelocity` | `dsf_DynamicVehicleActor` | `confirmed-static` |
| 16 | `0x008DC760` | `0x4DC760` | 22 | `FullRigidBodyActor_GetLinearVelocity` | `dsf_FullRigidBodyActor` | `confirmed-static` |
| 17 | `0x008DE1F0` | `0x4DE1F0` | 1011 | `DynamicVehicleActor_Initialize` | `dsf_DynamicVehicleActor` | `confirmed-static` |
| 18 | `0x006269B0` | `0x2269B0` | 126 | `LuaWrap_ParticleSystem_setWheelSmoke` | Lua C wrapper | `confirmed-static` |
| 19 | `0x0062C950` | `0x22C950` | 70 | `CollisionCallbackNode_GetLuaFunctionPointer` | `dsf_CollisionCallbackPayload` | `confirmed-static` |
| 20 | `0x0062D4B0` | `0x22D4B0` | 282 | `LuaWrap_collision_system_RegisterCollisionCallback` | Lua C wrapper | `confirmed-static` |
| 21 | `0x0062D5D0` | `0x22D5D0` | 232 | `LuaWrap_collision_system_UnRegisterCollisionCallback` | Lua C wrapper | `confirmed-static` |
| 22 | `0x00635180` | `0x235180` | 988 | `LuaWrap_physics_LineCheck` | Lua C wrapper | `confirmed-static` |
| 23 | `0x007880F0` | `0x3880F0` | 102 | `DriftScoring_NotifyDriftEnd` | `dsf_DriftScoring` | `confirmed-static` |
| 24 | `0x00788160` | `0x388160` | 95 | `DriftScoring_NotifyDriftProgress` | `dsf_DriftScoring` | `confirmed-static` |
| 25 | `0x0078BD00` | `0x38BD00` | 125 | `HandbrakeTurnScoring_NotifyTurnComplete` | `dsf_HandbrakeTurnScoring` | `confirmed-static` |
