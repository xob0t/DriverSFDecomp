# Phase 3 (P0) — Entity & Object Model Deep Dive

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`)  
**Typed Header:** [GameVehicle.h](../types/include/GameVehicle.h)  
**Primary Evidence:** Bounded Ghidra decompilation slice (`work/slices/p0_entity.c`, 24 functions) cross-linked with `bindings/lua.jsonl`.

---

## 1. Architectural Overview: Native Object vs. Lua Userdata vs. Network Wrapper

Driver: San Francisco separates every active vehicle into **four layered representations**:

1. **Native `dsf_GameVehicle` (`size >= 0x5F4`, `/GR-` non-RTTI)**: Owns cached world transform (`+0x44`), cached velocity (`+0x84`), simulation/physics mode (`+0x544` / `+0x554`), physics/carrier actor handles (`+0x53C` / `+0x540` / `+0x54C` / `+0x550`), render/lights/visual components (`+0x558..0x570`), trailer link (`+0x574`), `model_id` (`+0x5AC`), `VehicleSpec*` (`+0x5B4`, resolved from `Engine+0x778` vtable `+0x14`), and its Lua registry slot ID (`+0x5B0`).
2. **Lua `GameVehicle` Userdata (`dsf_LuaGameVehicleBox`, 4 bytes, metatable `"gameVehicleResourcesMetatable"`)**:
   - Stored in a global Lua registry table indexed by `DAT_00F0DC40` (`g_GameVehicleLuaTableRef`).
   - Pushing a native `GameVehicle*` to Lua (`0x006504E0`) looks up `registry[DAT_00F0DC40][gv->lua_registry_id]` (`gv+0x5B0`), guaranteeing **identity equality (`gv1 == gv2`) in Lua** across repeated native calls.
   - Unwrapping (`0x0064FA80` type check + `0x0064FB00` unwrap) calls `luaL_checkudata(L, idx, "gameVehicleResourcesMetatable")` and reads `*(GameVehicle**)udata`.
   - Property reads/writes go through `__index` (`0x0064FC70`) and `__newindex` (`0x0064FCD0`), which push `true` (get) or `false` (set) and dispatch into the Reflections property router `0x0063EC30`.
3. **Lua `vehicleAgent` Table (`vehicleManager.vehiclesByGameVehicle[gameVehicle]`)**: Pure Lua wrapper holding mission `taskObject`, `SNVID`, `controlled`, `freedriveMarkers`, and collision callbacks.
4. **Network Sync Object (`SNV` / `SNO`)**: Looked up from a `GameVehicle*` via `SNVMgr::FindByGameVehicle` (`0x007A5560`), which linearly walks an intrusive doubly-linked list rooted at `SNVMgr + 0x5030` (`next = node + 0x04`, payload `node + 0x08`) comparing `SNV::GetGameVehicle()` (`0x007A4290`).

---

## 2. 120 Hz Transform & Velocity Caching

Both `GameVehicle::GetWorldMatrix` (`0x008D5100`, 114 callers) and `GameVehicle::GetVelocity` (`0x008D4470`, 72 callers) avoid redundant Havok/carrier queries within the same 120 Hz tick:

```c
float sim_time = (float)(*(int32_t*)(*(ptr32_t*)(g_Engine + 0x7C) + 8)) * (1.0f / 120.0f);
if (sim_time == this->last_matrix_time) { // +0x57C
    return &this->cached_world_matrix;    // +0x44 (dsf_mat44f)
}
this->last_matrix_time = sim_time;
return RefreshWorldMatrix(this);          // 0x008D2290
```

`GetVelocity` (`0x008D4470`) uses `+0x580` (`last_velocity_time`) and dispatches on `sim_mode` (`+0x544`) and `body_type` (`+0x554`):
- `sim_mode ∈ {1, 2}`: `body_type == 1` → `0x0040B630`, `body_type == 2` → `0x008E4BD0` + `0x008F3A40(Engine+0x584+0xC)`.
- `sim_mode == 3` (full dynamic): `body_type == 1` → `0x008DC760(rigid_body_full +0x54C)`, else `0x008DB930`.
- Otherwise zeros `cached_velocity` (`+0x84..0x90`).

---

## 3. Simulation Mode & Model Swap Lifecycle

- **`GameVehicle::SetSimulationMode(int mode)` (`0x008D7F70`)**: Dynamically promotes/demotes a vehicle between `DSF_VSIM_CARRIER (2)` (lightweight traffic spline carrier `+0x540`) and `DSF_VSIM_FULL_DYNAMIC (3)` (full Havok vehicle actor `+0x53C` allocated via `0x008DAE10`, initialized via `0x008DE1F0` with `model_id` `+0x5AC`, syncing wheel bits `+0x5D4`, player visibility `+0x5DD`, and physics tuning `+0xD0/+0xD4/+0xD8`). If dynamic actor allocation fails, it tears down `render_component` (`+0x558`) and recursively falls back to the previous mode.
- **`GameVehicle::SwapModel(uint32_t modelId, ...)` (`0x008D88E0`)**:
  1. Temporarily demotes from `sim_mode == 3` to `1` (`0x008D85C0(1)`), clears lights (`+0x530`, `0x008E7BC0`), releases old `model_id` via `TrafficSpooler_release_hook` (`0x005A78D0`), requests new `model_id` via `TrafficSpooler_request_hook` (`0x005A7860`).
  2. Queries **`Engine + 0x778` vtable `+0x14`** (`VehicleSpecManager::GetSpecByModelId`) — **statically confirming `Engine + 0x778` is `VehicleSpecManager*`**! Stores `VehicleSpec*` at `+0x5B4`, copies dimensions/bounds (`+0x4BC..0x4D0`) and paint RGB (`+0x4B0..0x4B8` from `VehicleSpec + 0x20 + colour_index * 0x30`).
  3. Rebuilds occupant slots (`+0x5CE[3]`), restores `sim_mode == 3`, and notifies `ShiftSecondaryFrameOwner` (`Engine + 0x794 + 0x89B0` vtable `+0x3C`/`+0x44`).
- **`GameVehicle::Deactivate()` (`0x008D4B50`)**: Releases occupant slots (`+0x5CE[3]`), unregisters from world (`+0x5EF`), detaches carrier/trailer (`+0x578`), frees dynamic/carrier actors (`+0x53C`/`+0x540`), frees rigid bodies (`+0x54C`/`+0x550`), releases all visual components (`+0x558..0x570`), resets `sim_mode = 0`, `body_type = 0`, `vehicle_role = 0`, `state_flags = 0x10`, `is_active = 0`, and releases `model_id` (`+0x5AC`) back to `TrafficSpooler`.

---

## 4. Object-Lifetime & Ownership Diagram

```mermaid
flowchart TD
    Spawn["TrafficSpooler / Mission Spawn\n(model_id -> VehicleSpecManager @ Engine+0x778)"] --> GV["dsf_GameVehicle allocated\nis_active(+0x5E7)=1, lua_registry_id(+0x5B0)"]
    GV --> Reg["Lua Registry[DAT_00F0DC40][id]\n= dsf_LuaGameVehicleBox{gv}"]
    GV --> Sim2["DSF_VSIM_CARRIER (2)\ncarrier_actor(+0x540), body_type=2"]
    Sim2 <-->|"SetSimulationMode (0x008D7F70)"| Sim3["DSF_VSIM_FULL_DYNAMIC (3)\ndynamic_actor(+0x53C), body_type=1"]
    Sim3 -->|"player.setAttachment (0x007A7BF0)"| PlayerOwn["PlayerVehicleMgr+0x678[localID] = gv\nattachment_is_camera(+0x688) = 0"]
    PlayerOwn -->|"player.registerController (0x007A87F0)"| Ctrl["PlayerControlMgr+0x520[localID]\n= ClassFactory(0x0B) DrivingController"]
    Ctrl -->|"Zap-Out: RemoveController (0x007A8200)"| Detached["Inputs zeroed (0x008CEC20)\nClassFactory_FreeObject"]
    Sim3 -.->|"Online / Sync: 0x00784750"| SNV["SNV node in SNVMgr+0x5030 list\n(lookup via 0x007A5560)"]
    Detached -->|"Deactivate (0x008D4B50)"| Dead["Components freed, is_active=0\nTrafficSpooler_release_hook(model_id)"]
```

---

## 5. Confirmed Native Anchor Table

| VA | RVA | Canonical Name | Evidence / Role |
|---|---|---|---|
| `0x0064FA80` | `0x24FA80` | `Lua_IsGameVehicleUserdata` | Checks userdata metatable `"gameVehicleResourcesMetatable"` |
| `0x0064FB00` | `0x24FB00` | `Lua_UnwrapGameVehicle` | `luaL_checkudata` -> writes `GameVehicle*` |
| `0x006504E0` | `0x2504E0` | `Lua_PushGameVehicle` | Pushes `registry[DAT_00F0DC40][gv->lua_registry_id]` |
| `0x008D5100` | `0x4D5100` | `GameVehicle_GetWorldMatrix` | 120 Hz cached `dsf_mat44f*` (`+0x44`, timestamp `+0x57C`) |
| `0x008D4470` | `0x4D4470` | `GameVehicle_GetVelocity` | 120 Hz cached `dsf_vec4f*` (`+0x84`, timestamp `+0x580`) |
| `0x008D7640` | `0x4D7640` | `GameVehicle_SetWorldMatrix` | Updates transform + coupled trailer (`+0x574`) |
| `0x008D7F70` | `0x4D7F70` | `GameVehicle_SetSimulationMode` | Switches carrier (2) <-> full dynamic (3) actors |
| `0x008D88E0` | `0x4D88E0` | `GameVehicle_SwapModel` | Swaps `model_id`, queries `Engine+0x778` (`VehicleSpecManager`) |
| `0x008D4B50` | `0x4D4B50` | `GameVehicle_Deactivate` | Tears down actors, visuals, occupants, releases spool token |
| `0x007A5560` | `0x3A5560` | `SNVMgr_FindByGameVehicle` | Intrusive list walk at `SNVMgr+0x5030` |
| `0x007A7650` | `0x3A7650` | `PlayerVehicleMgr_GetPlayerVehicle` | Reads `this+0x678[localID]` when `this+0x688[localID]==0` |
| `0x007A7BF0` | `0x3A7BF0` | `PlayerVehicleMgr_AttachVehicle` | Binds `GameVehicle*` to `localID` |
| `0x007A87F0` | `0x3A87F0` | `PlayerControlMgr_RegisterController` | Allocates `ClassFactory(0x0B)` driving controller & binds input |
| `0x007A8200` | `0x3A8200` | `PlayerControlMgr_RemoveController` | Frees controller & zeros physics vehicle inputs |
---

<!-- WAVE2_ADDENDUM -->
# Wave 2a Addendum — P0 Entity, `GameVehicle`, `DynamicVehicleActor` & Service Factory Deep Analysis

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`)  
**Primary Slice:** `work/wave2/p0_deep.c` (25 decompiled functions)  
**Machine-Readable Findings:** `work/wave2/p0_findings.json`  
**Baseline References:** [GameVehicle.h](../types/include/GameVehicle.h), [p0-entity-and-object-model.md](p0-entity-and-object-model.md)

---

## 1. `dsf_GameVehicle` Field Additions & Semantic Upgrades

Wave 2a statically proves **6 brand-new fields** inside existing padding gaps of `dsf_GameVehicle` and **2 semantic upgrades** of previously unnamed fields:

| Offset | Size | Field Name | C Type | Status | Anchor VA(s) | Exact Decompile Evidence |
|---|---:|---|---|---|---|---|
| `+0x4C4` | 4 | `length` | `float` | Semantic upgrade (was `spec_bounds_4bc[2]`) | `0x008D0DA0` | `return (float10)*(float *)(in_ECX + 0x4c4);` (copied from `VehicleSpec+0x48E4` in `0x008D88E0`) |
| `+0x508` | 4 | `cached_damage` | `float` | Semantic upgrade (was `physics_metric_508`) | `0x008CE810` | `if (*(int *)(in_ECX + 0x544) == 3) return FUN_008db300(); return *(float *)(in_ECX + 0x508);` |
| `+0x588` | 4 | `cached_speed` | `float` | **NEW** (was in `_pad_584`) | `0x008D5030` | `*(float *)&in_ECX->field_0x588 = (float)fVar3;` (Euclidean 4-norm of velocity in m/s) |
| `+0x58C` | 4 | `last_speed_time` | `float` | **NEW** (was in `_pad_584`) | `0x008D5030` | `if (fVar1 == *(float *)&in_ECX->field_0x58c) return *(float *)&in_ECX->field_0x588;` |
| `+0x590` | 4 | `cached_ground_distance` | `float` | **NEW** (was in `_pad_584`) | `0x008D2110` | `if (local_2c[0] < local_60) { *(float *)(in_ECX + 0x590) = local_2c[0]; }` |
| `+0x594` | 4 | `last_ground_check_time` | `float` | **NEW** (was in `_pad_584`) | `0x008D2110` | `if (0.05 <= fVar1 - *(float *)(in_ECX + 0x594)) { *(float *)(in_ECX + 0x594) = fVar1;` |
| `+0x5C0` | 4 | `physics_priority` | `uint32_t` | **NEW** (was in `_pad_5C0`) | `0x008CFA30`, `0x007A7710`, `0x007A7880` | `*(undefined4 *)(in_ECX + 0x5c0) = param_1;` (`1` = player car, `4` = high priority) |
| `+0x5E8` | 1 | `priority_sync_suppressed` | `bool8_t` | **NEW** (was `_pad_5E8`) | `0x008CFA30` | `if ((*(int *)(in_ECX + 0x544) == 3) && (*(char *)(in_ECX + 0x5e8) == '\0')) FUN_008db1a0(param_1);` |

### Key Caching Invariants Confirmed
- **World Matrix (`+0x44`, row 3 position at `+0x74..+0x80`)** and **Ground Distance (`+0x590`)** use **`SimClock120Hz`** (`*(int32_t*)(Engine->sim_clock_120hz + 0x08) * 0.008333334f`, i.e., `1/120` s). Ground raycasts are additionally throttled to **20 Hz** (`0.05f` s) and capped at **50.0 m**, firing only when grounded wheel count is `0` (`0x008DB450()` in `sim_mode == 3`, else `VehicleSpec+0x48F4`).
- **Scalar Speed (`+0x588`)** caches against **`NetworkQuazalPulseMgr + 0x0C`** (`float pulse_time_sec` at `Engine+0x584 -> +0x0C`), NOT `SimClock120Hz`.

---

## 2. `DynamicVehicleActor` (`GameVehicle + 0x53C`) Sub-Object Layout

When `GameVehicle::sim_mode == 3` (`DSF_VSIM_FULL_DYNAMIC`), `GameVehicle + 0x53C` holds a handle to the active physics vehicle actor (`DynamicVehicleActor`), resolved to a raw pointer via `FUN_008db290` / `FUN_008daff0`:

| Offset | Size | Field Name | C Type | Anchor VA(s) | Evidence / Semantics |
|---|---:|---|---|---|---|
| `+0xA30` | 16 | `death_collision_point` | `dsf_vec4f` | `0x008CE830` (**NEW**) | Copied as 4 dwords (`+0xA30..+0xA3C`) by `GameVehicleResource_getDeathCollisionPoint`; local-space fatal impact coordinates. |
| `+0xAEC` | 4 | `dynamic_flags` | `uint32_t` | `0x008D7F70` (P0) | Copied from `GameVehicle + 0x548` (`dynamic_flags_548`) when entering `sim_mode == 3`. |
| `+0x11D0` | 4 | `actor_state` | `uint32_t` | `0x008D7F70` (P0) | Snapshotted back into `GameVehicle + 0x520` (`actor_state_520`) when exiting `sim_mode == 3`. |
| `+0x1324` | 8 | `player_vis_flags[8]` | `bool8_t[8]` | `0x008D7F70` (P0) | Per-local-player flags synced from `GameVehicle + 0x5DD[8]` when entering `sim_mode == 3`. |

**Confirmed `DynamicVehicleActor` handle/method helpers:**
- `0x008DB290` / `0x008DAFF0` — resolve `DynamicVehicleActor*` from `GameVehicle + 0x53C` handle.
- `0x008DB1A0` — `DynamicVehicleActor_SetPhysicsPriority(uint32_t priority)` (called by `0x008CFA30`).
- `0x008DB300` — `DynamicVehicleActor_GetDamage()` -> `float` `[0.0 .. 1.0+]` (called by `0x008CE810` & `0x008D7F70`).
- `0x008DB450` — `DynamicVehicleActor_GetGroundedWheelCount()` -> `int32_t` (`0` = airborne; called by `0x008D2110` & `0x008D7F70`).
- `0x008DB760` — `DynamicVehicleActor_GetWorldMatrix(dsf_mat44f *out)` (called by `0x008D2290`).

---

## 3. Related Struct Additions (`TowingLink`, `VehicleSpec`, `PlayerVehicleMgr`, `VehicleSwapMgr`, `Engine`)

### `dsf_TowingLink` (referenced by `GameVehicle + 0x574`)
- `+0x00` `ptr32_t tractor` (`dsf_GameVehicle*`) — verified by `isTowing` (`0x008CF3D0`), `parentVehicle` (`0x008CEEF0`), `childVehicle` (`0x008CEEC0`), `setIsPlayerCar` (`0x008CFA30`), `attachedPosition` (`0x008D51B0`).
- `+0x04` `ptr32_t trailer` (`dsf_GameVehicle*`) — verified by `isBeingTowed` (`0x008CF3F0`), `RefreshWorldMatrix` (`0x008D2290`), `setIsPlayerCar` (`0x008CFA30`).
- **`+0x64` `float combined_length` (NEW)** — proven in `GameVehicleResource_attachedPosition` (`0x008D51B0`): `piVar1[0x19] * 0.5 - tractor->vehicle_spec->length * 0.5` shifts the world position backwards along forward axis `row[2]` to the combined articulated center.
- `+0x75` `bool8_t is_coupled` — verified by `isArtic` (`0x008CF410`).

### `VehicleSpec` (referenced by `GameVehicle + 0x5B4`, queried via `Engine + 0x778` vtable `+0x14`)
- **`+0x48E4` `float length` (Semantic upgrade)** — read directly in `0x008D51B0` and copied to `GameVehicle + 0x4C4` (`length`) in `0x008D88E0`.
- **`+0x48F4` `uint32_t wheel_count` (NEW)** — returned by `GameVehicleResource_wheelCount` (`0x008CE580`) and read as non-dynamic grounded wheel count in `distanceFromTheGround` (`0x008D2110`).

### `dsf_PlayerVehicleMgr` (`Engine + 0x684`)
- `+0x678` `ptr32_t attached_vehicle[2]` — per-`localID` (`0`, `1`) active `dsf_GameVehicle*`.
- **`+0x680` `ptr32_t attached_camera[2]` (NEW)** — fills `_pad_680[0x08]`; written by `PlayerVehicleMgr_AttachCamera` (`0x007A7B70`).
- `+0x688` `uint32_t attachment_is_camera[2]` — `0` = vehicle attached, `1` = camera attached.
- **`+0x690` `uint32_t saved_physics_priority[2]` (NEW)** — saved in `OnAttachVehicle` (`0x007A7710`) via `0x008CD250()`, restored in `OnDetachVehicle` (`0x007A7880`) unless Lua `shouldVehicleHaveHighPhysicsPriority(gv)` returns `true` (which assigns `4`).
- **`+0x69A` `bool8_t attach_special_flag[2]` (NEW)** — triggers `0x008CE330` + `0x00876530(10)` on attach (`0x007A7710`).
- **`+0x69C` `bool8_t enable_tanner[2]` (NEW)** — records whether a driver character (`"Tanner"` in SP or MP character via `0x00846CB0`) was attached (`0x007A7710` / `0x007A7880`; part of an embedded sub-object starting at `+0x698` per `in_ECX != -0x698`).

### `Engine + 0x14C` -> `dsf_VehicleSwapMgr` & Network/Session Sub-Fields
- **`Engine + 0x14C` (slot `0x53`, VA `0x00FE7380`) = `vehicle_swap_manager` (`dsf_VehicleSwapMgr*`)** — **NEW identification!** Previously unnamed `engine_slot_0x14C` (only 5 readers in `Driver.exe`, all car-swap functions). It is the true `ECX` (`this`) pointer for both `swapWithModel` (`0x008DA2F0`) and `IsSwappingVehicle` (`0x008D9F30`), correcting Wave 1's auto-inferred `dsf_GameVehicle*` signature.
  - `dsf_VehicleSwapMgr + 0x240`: intrusive circular doubly-linked list sentinel (`+0x244` = first node; `node + 0x04` = `next`, `node + 0x18` = `source_vehicle` `dsf_GameVehicle*`, `node + 0x1C` = `proxy_vehicle_or_key`).
- **`NetworkQuazalPulseMgr` (`Engine + 0x584`)**:
  - `+0x0C` (`float pulse_time_sec`) — float seconds clock used by `GameVehicle_GetSpeed` (`0x008D5030`) and `RefreshWorldMatrix` (`0x008D2290`).
  - `+0x18` (`int32_t pulse_time_ms`) — integer millisecond clock used by `carSwap` (`0x007A7CD0`) and `swapWithModel` (`0x008DA2F0`).
- **`OnlineSessionBaseMgr` (`Engine + 0x630`)**: `+0x3C` (`int32_t is_online_session_active`) — `0` in single-player; checked in `0x007A7710` / `0x007A7880`.
- **`UniqueSessionIdMgr` (`Engine + 0x3B0`)**: `+0x00` (`bool8_t is_online_character_mode`) — `0` selects `"Tanner"` check, non-zero queries `0x00846CB0(local_id)`.

---

## 4. Exact Mechanics of Key Subsystems

### 4.1 `zapcontroller.carSwap` (`0x007A7CD0`) & `VehicleSwapMgr_SwapWithModel` (`0x008DA2F0`)

```mermaid
sequenceDiagram
    participant Lua as Lua zapcontroller.carSwap
    participant PVM as PlayerVehicleMgr (Engine+0x684)
    participant VSM as VehicleSwapMgr (Engine+0x14C)
    participant Spec as VehicleSpecMgr (Engine+0x778)
    participant Spool as VehicleLodSpooler (Engine+0x218)

    Lua->>PVM: PlayerVehicleMgr_CarSwap(gv, flag2, isFast, modelId) [0x007A7CD0]
    Note over PVM: If modelId == -1, query fallback via 0x0068CC30/0x007D67D0/0x0068CB80
    Note over PVM: Resolve localID = (gv==+0x678)?0 : (gv==+0x67C)?1 : -1
    Note over PVM: pulse_ms = *(int32*)(Engine+0x584 -> +0x18); token = 0x008662E0(...)
    PVM->>VSM: VehicleSwapMgr_SwapWithModel(gv, modelId, token, 1, pulse_ms, flag2, isFast, 1, localID) [0x008DA2F0]
    Note over VSM: Walk list @ +0x240; abort (return 0) if any node+0x18 == gv
    VSM->>Spec: vtable+0x14(modelId) -> VehicleSpec*
    Note over VSM: start=pulse_ms, mid=pulse_ms+150ms, end=pulse_ms+(isFast?400:1000)ms
    Note over VSM: Spawn proxy vehicle (0x008C5C80), compare old/new bounds (0x0088DF80(0x11))
    Note over VSM: Enqueue swap node (0x008DACA0), sync SNV (0x007A5560+0x008DA140), play "HUD_Online_CarSwap_Play"
    PVM->>Spool: VehicleLodSpooler_RequestVehicle(modelId, 0, localID) [0x005A8690]
```

**Exact Timing Formula in `0x008DA2F0`:**
- `start_time_ms = pulse_time_ms` (`local_98`)
- `midpoint_ms   = pulse_time_ms + 0x96` (**+150 ms**, `local_94`)
- `end_time_ms   = pulse_time_ms + 1000 + (-(uint)(is_fast_swap != 0) & 0xFFFFFDA8)` (`0xFFFFFDA8 == -600`), giving **1000 ms (1.0 s)** for normal swaps (`param_7 == 0`) and **400 ms (0.4 s)** for fast swaps (`param_7 != 0`).
- **Note on decompiler stack drift:** In `0x008DA2F0`, unprototyped `__thiscall` callees cause Ghidra's stack-parameter tracker to alias the post-enqueue notification guard as `(char)param_2 != '\0'`; semantically this gates SNV synchronization (`SNVMgr_FindByGameVehicle` `0x007A5560` + `0x008DA140`) and the audio cue `"HUD_Online_CarSwap_Play"` (`0x00E3A7B0` via `0x0072E1E0`).
- **Query counterpart (`VehicleSwapMgr_IsSwappingVehicle` @ `0x008D9F30`):** Walks the identical list at `Engine+0x14C -> +0x240`, matching `*(node + 0x1C) == param_1` and returning `*(node + 0x18)` (`source_vehicle`) via `*param_2`.

### 4.2 Zappability & Damage Gates (`0x008CF0D0`, `0x008CD510`, `0x008CE810`)
Inside `ZapTargetSelector_IsVehicleZappable` (`0x007C3390`), candidate vehicles pass through three `GameVehicle` methods analyzed in Wave 2a:
1. **`GameVehicle_IsZappableType` (`0x008CF0D0`, 11 B):** Direct forwarding thunk to `FUN_0088d220()` checking whether the vehicle's `VehicleSpec` archetype permits Shift/Zap entry.
2. **`GameVehicle_GetDamage` (`0x008CE810`, 27 B):** Returns live dynamic damage via `FUN_008db300()` when `sim_mode == 3`, else cached `*(float*)(this + 0x508)`. `ZapTargetSelector_IsVehicleZappable` requires `damage < 1.0f` (wrecked vehicles with `damage >= 1.0f` are rejected).
3. **`GameVehicle_IsDrivableActive` (`0x008CD510`, 3 B):** Compiled down to `return 1;` (`mov al, 1; ret`) in PC 1.04 — a permanently-true stub evaluated only after the blacklist/whitelist, `IsZappableType`, `zap_shield_zone_manager` (`Engine_GetSlot(0x1A6)` = `Engine+0x698`), `damage < 1.0f`, and `orphanage_manager` (`Engine_GetSlot(0x52)` = `Engine+0x148`) checks all succeed.

### 4.3 `Engine_GetSlot` (`0x004D1910`) & `ClassFactory_CreateService` (`0x0086A4C0`)
- **`Engine_GetSlot(void **out, int32_t slot_index)` (`0x004D1910`, 33 B):** Lazily calls `Engine_GetSingleton()` (`0x0040A690`) if `EngineSingleton` (`0x00FE7228`) is null, then writes `(&EngineSingleton->filesystem_io_service)[slot_index]` (exact byte offset `slot_index * 4` in the 507-DWORD table at `0x00FE7234`) into `*out`.
- **`ClassFactory_CreateService(void **out, uint32_t class_id)` (`0x0086A4C0`, 43 B):** Lazily initializes the global factory singleton `g_ClassFactory` at **`0x01449848`** (`DAT_01449848`) via `FUN_0086a420()`, delegates object allocation/construction to `FUN_0086a2a0(out, g_ClassFactory, class_id)`, and returns `out`. Used across `WinMain`, `GameApp_Run`, and `Engine_BootstrapSubsystems` to construct engine services (e.g., `0x0B` driving controller, `0x49` main loop host, `0x07`/`0x0A`/`0x10` core services).

---

## 5. Complete Wave 2a Function Table (25 Functions)

| VA | RVA | Size | Canonical Name | `this` / Class | Summary |
|---|---|---:|---|---|---|
| `0x004D1910` | `0x0D1910` | 33 | `Engine_GetSlot` | static (`__cdecl`) | Returns `Engine[slot_id]` (`*(Engine + slot_id*4)`) |
| `0x007A7710` | `0x3A7710` | 358 | `PlayerVehicleMgr_OnAttachVehicle` | `dsf_PlayerVehicleMgr` | Promotes vehicle to sim_mode 3, saves priority (`+0x690`), sets priority 1, attaches Tanner/MP driver (`+0x69C`) |
| `0x007A7880` | `0x3A7880` | 263 | `PlayerVehicleMgr_OnDetachVehicle` | `dsf_PlayerVehicleMgr` | Unbinds player, queries Lua `shouldVehicleHaveHighPhysicsPriority` (`4` vs saved `+0x690`), removes controller |
| `0x007A7B70` | `0x3A7B70` | 122 | `PlayerVehicleMgr_AttachCamera` | `dsf_PlayerVehicleMgr` | Detaches vehicle if attached, stores camera at `+0x680[localID]`, sets `+0x688[localID] = 1` |
| `0x007A7CD0` | `0x3A7CD0` | 303 | `PlayerVehicleMgr_CarSwap` | `dsf_PlayerVehicleMgr` | Orchestrates MP car swap: maps `localID`, builds token from `PulseMgr+0x18`, calls `0x008DA2F0` & LOD spooler |
| `0x0086A4C0` | `0x46A4C0` | 43 | `ClassFactory_CreateService` | static (`__cdecl`) | Lazy-inits `g_ClassFactory` (`0x01449848`) and creates service by `class_id` via `0x0086A2A0` |
| `0x008CD510` | `0x4CD510` | 3 | `GameVehicle_IsDrivableActive` | `dsf_GameVehicle` | Constant `return 1;` stub at end of `ZapTargetSelector_IsVehicleZappable` |
| `0x008CE580` | `0x4CE580` | 13 | `GameVehicle_GetWheelCount` | `dsf_GameVehicle` | Reads `this->vehicle_spec->wheel_count` (`+0x5B4 -> +0x48F4`) |
| `0x008CE810` | `0x4CE810` | 27 | `GameVehicle_GetDamage` | `dsf_GameVehicle` | Live damage (`0x008DB300`) in sim_mode 3, else `cached_damage` (`+0x508`) |
| `0x008CE830` | `0x4CE830` | 138 | `GameVehicle_GetDeathCollisionPoint` | `dsf_GameVehicle` | Copies `DynamicVehicleActor+0xA30` (`dsf_vec4f`) in sim_mode 3, else zeros |
| `0x008CEEC0` | `0x4CEEC0` | 39 | `GameVehicle_GetChildVehicle` | `dsf_GameVehicle` | Returns `towing_link->trailer` (`+0x04`) when `this == tractor` (`+0x00`) |
| `0x008CEEF0` | `0x4CEEF0` | 39 | `GameVehicle_GetParentVehicle` | `dsf_GameVehicle` | Returns `towing_link->tractor` (`+0x00`) when `this == trailer` (`+0x04`) |
| `0x008CF0D0` | `0x4CF0D0` | 11 | `GameVehicle_IsZappableType` | `dsf_GameVehicle` | 11-byte thunk delegating to `FUN_0088d220` archetype zappability check |
| `0x008CF3D0` | `0x4CF3D0` | 20 | `GameVehicle_IsTowing` | `dsf_GameVehicle` | `towing_link != NULL && towing_link->tractor == this` |
| `0x008CF3F0` | `0x4CF3F0` | 21 | `GameVehicle_IsBeingTowed` | `dsf_GameVehicle` | `towing_link != NULL && towing_link->trailer == this` |
| `0x008CF410` | `0x4CF410` | 22 | `GameVehicle_IsArtic` | `dsf_GameVehicle` | `towing_link != NULL && towing_link->is_coupled (+0x75) != 0` |
| `0x008CFA30` | `0x4CFA30` | 150 | `GameVehicle_SetPhysicsPriority` | `dsf_GameVehicle` | Sets `physics_priority` (`+0x5C0`) on vehicle (and coupled partner); forwards to `0x008DB1A0` unless `+0x5E8` set |
| `0x008D0DA0` | `0x4D0DA0` | 7 | `GameVehicle_GetLength` | `dsf_GameVehicle` | Returns `this->length` (`+0x4C4`, meters) |
| `0x008D2110` | `0x4D2110` | 376 | `GameVehicle_DistanceFromTheGround` | `dsf_GameVehicle` | 20 Hz throttled (`+0x594`) 50 m downward raycast when airborne, cached at `+0x590` |
| `0x008D2290` | `0x4D2290` | 438 | `GameVehicle_RefreshWorldMatrix` | `dsf_GameVehicle` | Dispatches on `sim_mode`/`towing_link`/`body_type` to refresh `cached_world_matrix` (`+0x44`) |
| `0x008D5030` | `0x4D5030` | 157 | `GameVehicle_GetSpeed` | `dsf_GameVehicle` | `PulseMgr+0x0C`-cached (`+0x58C`) scalar velocity norm stored at `+0x588` (m/s) |
| `0x008D51B0` | `0x4D51B0` | 278 | `GameVehicle_GetAttachedPosition` | `dsf_GameVehicle` | 120 Hz cached world matrix shifted along `-row[2]` to combined artic center (`TowingLink+0x64`) |
| `0x008D6A70` | `0x4D6A70` | 18 | `GameVehicle_GetDisplayedSpeed` | `dsf_GameVehicle` | Feeds `GameVehicle_GetSpeed` (`0x008D5030`) into HUD speed-curve scaler `0x008994F0` |
| `0x008D9F30` | `0x4D9F30` | 51 | `VehicleSwapMgr_IsSwappingVehicle` | `dsf_VehicleSwapMgr` (`Engine+0x14C`) | Searches circular list at `+0x240` for `node+0x1C == key` and outputs `node+0x18` |
| `0x008DA2F0` | `0x4DA2F0` | 898 | `VehicleSwapMgr_SwapWithModel` | `dsf_VehicleSwapMgr` (`Engine+0x14C`) | Enqueues timed vehicle swap (150ms mid, 400ms/1000ms end), spawns proxy, syncs SNV & plays HUD audio |
