# Phase 3 (P1) — Shift / Zap End-to-End Deep Dive

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`)  
**Typed Header:** [ZapController.h](../types/include/ZapController.h) (paired with [GameVehicle.h](../types/include/GameVehicle.h))  
**Primary Evidence:**
- Lua Scripts (`Olanovski/DSF-Decompiled`): `zapmodes.lua`, `localplayer.lua`, `zapcore.lua`
- Bounded Ghidra Decompiles: `work/slices/p1_zap.c` (32 functions), `work/slices/p1_zap_inner.c` (12 functions), `work/slices/p1_zap_leaves.c` (6 leaf predicates)

---

## 1. End-to-End Architecture & State Machine

Shift ("Zap") is orchestrated collaboratively between **Lua gameplay policy** (`zapmodes.lua` / `localplayer.lua` / `zapcore.lua`) and **native `dsf_PlayerZapController`** instances stored in a contiguous array at **`Engine + 0x678`** with stride **`0xEE4`** bytes per local player (`localID ∈ {0, 1}`).

```mermaid
stateDiagram-v2
    [*] --> Level0_Driving: In vehicle (current=0, requested=0)\nPlayerControlMgr active
    Level0_Driving --> Transition_Up: SetZapLevel(>=1)\nzapFromIntoVehicle(localID, lvl>=1) -> 0x007CCA40
    Transition_Up --> InZap_Selecting: PlayerZapTransition_Update (0x007C24C0)\ntransitionCompletedCallback -> level >= 1\nSimSpeed = 0.2 (SP)
    InZap_Selecting --> InZap_Selecting: Zoom level 1..5\nPlayerZapTransition_Dispatch (0x007C2140)
    InZap_Selecting --> Rejected_Shift: AttemptZapIntoVehicle fails\nLua lock OR native IsVehicleZappable==false\nPlay "ZAP_ZapIn_Unavailable" + LockedIcon
    Rejected_Shift --> InZap_Selecting
    InZap_Selecting --> Transition_Down: AttemptZapIntoVehicle succeeds\nplayer:SetZapLevel(0, {gameVehicle})\nzapFromIntoVehicle(localID, 0, gv) -> 0x007C2280
    InZap_Selecting --> Transition_Return: Zap_Return -> doZapReturn -> zapToAgent\nCheckDistanceForZapIntoVehicle (bZapReturnMode=true)
    Transition_Down --> Level0_Arrive: ZapTransition_OnArriveLevel0 (0x007C4B70)\nSNV sync (0x00784750) + CallbackOnZapToVehicle (0x007C1790)
    Transition_Return --> Level0_Arrive: Distance > 300m (dist^2 > 90000) -> FastZap / RapidZap
    Level0_Arrive --> Level0_Driving: Lua CallbackOnZapToVehicle -> takeOwnership\nplayer.setAttachment (0x007A7BF0) -> registerController (0x007A87F0)\nzapcontroller.exitZapCB (0x007AD360)
```

---

## 2. Strict Separation: Lua Mission/Ability Locks vs. Native `IsVehicleZappable` Predicates

A critical design boundary in Driver: San Francisco is that **Lua enforces mission/progression/ability locks**, while **C++ enforces physical, spatial, lock-list, and damage validity**. Both must pass in `zapmodes.lua:AttemptZapIntoVehicle` before `player:SetZapLevel(0, ...)` is called.

### 2.1 Lua-Side Gates (`ScriptsLuaScripts/gamelogic/zap/system/zapmodes.lua`)
1. **Input & Transition Gate**: `zapcontroller.ZapInPressed(localID)` (`0x0065B370` → `0x0065B020`: checks `0x007BA2F0()`, non-null ray target `0x007CBD00()`, and `PlayerZapController.levels[requestedLevel].can_select_vehicles` at `+0xBA0 + level * 0x54`) AND `(not player.zapTransition or (getTargetZapLevel() ~= 0 and getZapLevel() ~= 0))`.
2. **Override Hook**: `ZapInOverrideFunction ~= nil` short-circuits directly to mission override.
3. **Offline Mission Actor Lock (`locked`)**: Looks up `targetAgent = vehicleManager.vehiclesByGameVehicle[targetGameVehicle]`, checks `targetTaskObject.coreData.actor.lockedToPlayer`, and if unlocked checks `progressionSystem.findMissionInProgression(challenge.name)` (locking un-unlocked mission vehicles unless same mission or Chapter 0 `"The debrief"` exception).
4. **Player Ability Lock**: `not player.blockedAbilities.zap` (`zapBlockedFromCode or zapBlockedFromScript` in `localplayer.lua:blockAbility`).

### 2.2 Native C++ `IsVehicleZappable` Predicates (`0x0065FDC0` → `0x007ADBD0` → `0x007CBE00` → `0x007C3390`)
Every single predicate verified directly from `FUN_007c3390` (`work/slices/p1_zap_leaves.c`):

| # | Native Check in `0x007C3390` | Offset / Callee | Rejects When |
|---:|---|---|---|
| 1 | Non-null vehicle pointer | `param_1 != NULL` | No raycast target |
| 2 | Zap mode state | `*(playerZap + 0x18C) ∈ {0, 6}` | Controller in disallowed sub-mode |
| 3 | Per-player exclusion | `FUN_004936D0(localID, gv) == 0` | Vehicle excluded for `localID` |
| 4 | Target selector validity | `FUN_007B18F0() != 0` | Target selector inactive/invalid |
| 5 | Explicit locked list | `FUN_007BBC30(gv) == 0` (`+0x400` intrusive list) | Vehicle added via `AddLockedVehicle` |
| 6 | Default-lock + whitelist | `*(+0xADC) == 0` OR `FUN_007BBC60(gv) != 0` (`+0x4D4` list) | `SetAllVehiclesLockedByDefault(true)` and not in `AddUnlockedVehicle` list |
| 7 | Vehicle drivable/zappable class | `FUN_008CF0D0(gv) != 0` | Non-drivable vehicle/trailer/prop |
| 8 | Zap Shield Zone check | `Engine[0x1A6]` (`Engine+0x698`) `0x007B1090(gv->vtable[1](pos)) != 0` | Vehicle world position inside a `ZAPSHIELDZONE` |
| 9 | Damage threshold | `FUN_008CE810(gv) < 1.0f` | Vehicle is wrecked (`damage >= 1.0`) |
| 10 | Carrier/world & active check | `Engine[0x52]->vt+0x0C() == 0` AND `FUN_008CD510(gv) != 0` | World-blocked or inactive/despawning vehicle |

---

## 3. Three Complete End-to-End Static Traces

### Trace A — Successful Shift Into Target Vehicle
1. **Target Acquisition (`zapmodes.lua:120`)**: Calls `zapcontroller.GetTargetedGameVehicle(localID)` → `0x0065EDD0` → `0x007ADA80` → `0x007CBD00` → `0x007C28E0`, which returns `selector->override_vehicle (+0x1C)` if non-null else `selector->ray_target_vehicle (+0x18)`, pushed to Lua as a canonical `dsf_LuaGameVehicleBox` via `Lua_PushGameVehicle` (`0x006504E0`, key `gv->lua_registry_id` at `+0x5B0`).
2. **Validation (`zapmodes.lua:142`)**: Lua mission/ability locks pass (`not locked` and `not player.blockedAbilities.zap`), and `zapcontroller.IsVehicleZappable(targetGameVehicle, localID)` (`0x0065FDC0` → `0x007C3390`) passes all 10 native predicates.
3. **Transition Initiation (`localplayer.lua:513`)**: Calls `player:SetZapLevel(0, {gameVehicle = targetGameVehicle}, false, {playerInstigated = true})`.
   - Sets `bZappingIntoNewCar = true`, adds `FastZap` mood if camera level > 2.
   - Calls `zap.OnSetZapLevelStarted` → `zapcontroller.zapFromIntoVehicle` (`0x0065F470`).
   - `0x0065F470` parses all 11 arguments, maps `cameraMode` string (`Normal=1, Bumper=3, DriverEye=4, Bonnet=9, default=10`) into **`PlayerZapController[localID].camera_mode_enum (+0x388)`**, and calls **`0x007C2280` (`ZapTransitionMgr_ZapFromIntoVehicle`)**.
   - `0x007C2280` measures `dist²` from Zap camera (`0x007CC270`) to `gv->GetPosition()`; if `dist² > 90000.0f` (300 m) or level > `DAT_00F2DD7C`, enables long-distance transition (`cVar3 = 1`). Creates the transition task (`0x007C2020`) and emits `transitionStartedCallback` (`0x007AD450`).
4. **Per-Tick Transition & Arrival (`0x007C24C0` → `0x007C4B70`)**:
   - `PlayerZapTransition_Update` (`0x007C24C0`) ticks `active_task` (`+0x18`, vtable `+0x20`), interpolates FOV (`Camera_SetFov` `0x005AB600`), and upon completion calls `onComplete` (`vt+0x10`) and `transitionCompletedCallback` (`0x007AD510`).
   - Arrival at Level 0 executes **`0x007C4B70` (`ZapTransition_OnArriveLevel0`)**:
     1. Requests vehicle LOD/audio spool (`0x005A8690(gv->model_id, 0, localID)`).
     2. Checks multiplayer bus (`CallLuaFunction("IsMultiplayerBus", ...)`), synchronizes SNV ownership (`0x00784750` — which creates an SNV or emits `PlayerZappedOut` if ejecting a remote player).
     3. Invokes **`0x007C1790` (`Zap_EmitCallbackOnZapToVehicle`)**, constructing `{GameVehicle = gv, ShowPreview = bool, localID = localID}` and calling `_G.CallbackOnZapToVehicle`.
     4. Computes optional Shift-in velocity boost from `PlayerZapController.approach_velocity (+0x420)` aligned with vehicle forward direction (clamped to `71.52308` m/s via `0x008D69D0`).
     5. Disables Zap reticle/HUD widgets (`+0x5A8`, `+0x5D8`, `+0x338`), restores spool radius (`0x0059F2A0`), clears `Engine+0x200+0x1661D = 0`.
5. **Ownership & Control Transfer (`zapcore.lua:206` → `localplayer.lua:698`)**:
   - `_G.CallbackOnZapToVehicle` promotes civilian/orphan vehicles via `vehicleManager.takeOwnership`, calls `zap.OnSetZapLevelFinished` → `plr:notifySetZapLevelEvent(0, vehicle)`.
   - `OnPlayerSetZapLevelFinished` sets `inZap = false`, calls `self:setCurrentVehicle(vehicle)` → **`player.setAttachment(localID, gv)`** (`0x0062B530` → **`0x007A7BF0`** writing `PlayerVehicleMgr+0x678[localID] = gv`, `attachment_is_camera+0x688[localID] = 0`).
   - Calls `controllerInterface:registerPlayerControl()` → **`player.registerController(localID)`** (`0x0062BB40` → **`0x007A87F0`** allocating `ClassFactory(0x0B)` driving controller into `PlayerControlMgr+0x520[localID]`, binding to `gv` via `0x007AA170`, enabling input via `0x008D1D00(1)`).
   - Finally calls **`zapcontroller.exitZapCB(true, localID, vehicle)`** (`0x0065F180` → `0x007ADFE0` → `0x007CC1D0` → `0x007AD360`) to finalize native Zap exit.

### Trace B — Rejected Shift (Lua Lock vs. Native Rejection)
1. `zapmodes.lua:AttemptZapIntoVehicle` detects `shouldZapIn == true` and non-null `targetGameVehicle`.
2. **Branch B1 (Lua Lock)**: `targetAgent:getTaskObject().coreData.actor.lockedToPlayer == true`, OR target belongs to a locked/unstarted mission, OR `player.blockedAbilities.zap == true`. `AttemptZapIntoVehicle` skips `SetZapLevel(0, ...)`, plays `OneShotSound.Play("ZAP_ZapIn_Unavailable")`, and calls `zapcontroller.ShowZapInLockedIcon(localID, true)` (`0x0065D9B0` → `0x007ADB40` → `0x007CBE20`).
3. **Branch B2 (Native Rejection)**: Lua locks pass, but `zapcontroller.IsVehicleZappable(targetGameVehicle, localID)` (`0x007C3390`) returns `false` on any of predicates #1–#10 (e.g., vehicle is in `+0x400` locked list, inside a `ZAPSHIELDZONE` at `Engine+0x698`, `damage >= 1.0`, or non-drivable). Lua again plays `"ZAP_ZapIn_Unavailable"` and displays the locked icon (`0x007CBE20`). No native transition task is created (`PlayerZapTransitionMgr.state` remains `0`).

### Trace C — Return-to-Vehicle (`Zap_Return` / `doZapReturn`)
1. **Tracking Previous Vehicle (`localplayer.lua:396`)**: Whenever the player Shifts out (`SetZapLevel(>=1)`), `buildZapReturn` records `self.previousVehicle` (freedrive last car, felony getaway car, or nearest live mission teammate) if `damage < 1` and `not lockedVehicleOrLockedRegion(gv)` (`zapcontroller.IsLockedVehicle` OR `CityLockManager.InsideLockedArea`).
2. **Initiation (`localplayer.lua:443` → `463` → `569`)**: Pressing `Zap_Return` calls `localPlayer:doZapReturn()` → `zapToAgent(previousVehicle)` (sets `self.zapReturning = true`, plays `Sound.DoZapBack(true)`) → `CheckDistanceForZapIntoVehicle(..., bZapBackMode=true)`.
3. **Spool Residency & Long-Distance Decision (`localplayer.lua:576`)**:
   - Queries `spoolsystem.IsLocationResident(posVector)`! If `false`, sets **`bLongDistanceZapReturnVal = true`** and calls `VehicleLodSpooler.RequestVehicle(model_id, localID)` + applies `RapidZap` / `TopZap3` mood.
   - If still driving (`not self.inZap`), first pushes up to Zap Level 1 (`self:SetZapLevel(1)` → `0x007CCA40` → `0x007C4480`, which revokes driving input via `PlayerControlMgr::RemoveController` `0x007A8200` and sets slow-mo `0.2`).
   - Calls `ZapIntoVehicle` → `zapcontroller.zapFromIntoVehicle(localID, 0, gameVehicle, false, /*bZapReturnMode=*/true, false, bLongDistanceZapReturn, false, ...)`.
4. **Native Completion (`0x007C2280` → `0x007C4B70` → `zapcore.lua:20`)**:
   - `0x007C2280` evaluates `bZapReturnMode` (`param_3`) and `dist² > 90000.0f`; `0x007C4B70` arrives at `previousVehicle` and emits `CallbackOnZapToVehicle`.
   - `zapcore.lua:transitionOver` (triggered on `transitionCompletedCallback` `0x007AD510`) re-registers player control (`registerPlayerControl` → `0x007A87F0`), grants 1 second of return-zap invulnerability (`addTemporaryInvulnerability(1)`), restores HUD/speedo/damage bar, and clears `plr.zapReturning = false`.

---

## 4. Annotated Native Function Index (P1)

| VA | RVA | Canonical Name | Status | Summary |
|---|---|---|---|---|
| `0x0065B020` | `0x25B020` | `ZapController_IsZapInPressed` | `confirmed-static` | Checks input + target + `levels[req].can_select_vehicles (+0xBA0)` |
| `0x007C28E0` | `0x3C28E0` | `ZapTargetSelector_GetTarget` | `confirmed-static` | Returns `override_vehicle (+0x1C)` or `ray_target_vehicle (+0x18)` |
| `0x007C3390` | `0x3C3390` | `ZapTargetSelector_IsVehicleZappable` | `confirmed-static` | Core 10-predicate native zappability gate |
| `0x007BBC30` | `0x3BBC30` | `ZapController_IsLockedVehicle` | `confirmed-static` | Intrusive list scan at `+0x400` |
| `0x007BBC60` | `0x3BBC60` | `ZapController_IsUnlockedVehicle` | `confirmed-static` | Intrusive list scan at `+0x4D4` |
| `0x007CBF90` | `0x3CBF90` | `ZapController_SetAllLockedByDefault` | `confirmed-static` | Writes `all_vehicles_locked_by_default (+0xADC)` |
| `0x007BAA80` | `0x3BAA80` | `PlayerZapState_GetCurrentLevel` | `confirmed-static` | Reads `PlayerZapState+0x14` |
| `0x007BAA90` | `0x3BAA90` | `PlayerZapState_GetRequestedLevel` | `confirmed-static` | Reads `PlayerZapState+0x18` |
| `0x007C2280` | `0x3C2280` | `ZapTransitionMgr_ZapFromIntoVehicle` | `confirmed-static` | Distance² (`90000.0`) & level check, spawns transition task |
| `0x007C24C0` | `0x3C24C0` | `PlayerZapTransition_Update` | `confirmed-static` | IDLE/ACTIVE state machine, FOV lerp, task vtable tick |
| `0x007C2140` | `0x3C2140` | `PlayerZapTransition_Dispatch` | `confirmed-static` | Selects level-0 / level-5 / standard transition task |
| `0x007CCA40` | `0x3CCA40` | `ZapController_EnterZapLevel` | `confirmed-static` | Updates requested level, triggers camera handoff `0x007C19D0` |
| `0x007C4480` | `0x3C4480` | `ZapTransition_OnLevelChanged` | `confirmed-static` | Spool radius update (`+0xB88`), `onChangeZapLevel` Lua callback |
| `0x007C4B70` | `0x3C4B70` | `ZapTransition_OnArriveLevel0` | `confirmed-static` | LOD spool, SNV sync (`0x00784750`), `CallbackOnZapToVehicle`, boost |
| `0x007C1790` | `0x3C1790` | `Zap_EmitCallbackOnZapToVehicle` | `confirmed-static` | Calls Lua `_G.CallbackOnZapToVehicle({GameVehicle, ShowPreview, localID})` |
| `0x007C19D0` | `0x3C19D0` | `Zap_CameraHandoff` | `confirmed-static` | Transfers gameplay camera transform into `ZapCamera` |
| `0x00784750` | `0x384750` | `SNV_TransferOwnershipOnZap` | `confirmed-static` | Claims/creates SNV on Shift-in or emits `PlayerZappedOut` |
| `0x007AD360` | `0x3AD360` | `ZapController_OnExitZapCB` | `confirmed-static` | Finalizes native Zap exit after Lua `exitZapCB` |
---

<!-- WAVE2_ADDENDUM -->
# Wave 2a Addendum — P1 Shift / Zap Deep Analysis

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`)  
**Source Slice:** `work/wave2/p1_deep.c` (25 functions)  
**Machine-Readable Findings:** `work/wave2/p1_findings.json`  
**Baseline References:** [ZapController.h](../types/include/ZapController.h), [p1-shift-zap-deep-dive.md](p1-shift-zap-deep-dive.md)

---

## 1. `ZapShieldZone` Spatial Geometry, Struct Layout & C11 Reconstruction

The Shift exclusion dome (`ZAPSHIELDZONE`) is managed by the singleton **`dsf_ZapShieldZoneMgr`** at **`Engine + 0x698`** (Engine slot `0x1A6`). Unlike a multi-zone container, it embeds a **single active `dsf_ZapShieldZone`** directly at offset `+0x00`.

### 1.1 Exact Statically Proven Layout (`0x007B1570`, `0x007B16B0`, `0x007B1090`)

| Offset | Size | C Type | Field Name | Proven By |
|---:|---:|---|---|---|
| `+0x00` | `0x10` | `dsf_vec4f` | `center` (`x, y, z, w`) | `0x007B1570` (`in_ECX[0..3]`), `0x007B1090` (`*in_ECX`, `[1]`, `[2]`), marker pos `0x00814BB0` |
| `+0x10` | `0x10` | `dsf_vec4f` | `colour` (`r, g, b, a`) | `0x007B1570` (`in_ECX[4..7]`), marker colour `0x00814F20`, CityLock tint `0x007CEB10` |
| `+0x20` | `0x04` | `float` | `radius` | `0x007B1570` (`in_ECX[8]`), `0x007B16B0` (`+0x20`), `0x007B1090` (`in_ECX[8]`) |
| `+0x24` | `0x01` | `bool8_t` | `block_zap_enabled` | `0x007B1570` (`*(u8*)(in_ECX+9)`), `0x007B1090` (`*(char*)(in_ECX+9) != 0`) |
| `+0x25` | `0x01` | `bool8_t` | `is_created` | `0x007B1570` (`*(u8*)(in_ECX+0x25) = 1`) |
| `+0x26` | `0x02` | `uint8_t[2]` | `_pad_26` | Alignment padding before `+0x28` |
| `+0x28` | `0x04` | `uint32_t` | `world_marker_handle` | `0x007B1570` (`in_ECX[10]`), `0x007B16B0` (`+0x28`) passed to `world_marker_manager` (`Engine+0x764`) |

### 1.2 Critical Geometric Distinction: 3D Sphere Test vs. Cylindrical Visual Scale

- **Gameplay Spatial Exclusion (`0x007B1090` `ZapShieldZoneMgr_IsPointZappable`)**:
  - Called by `ZapTargetSelector_IsVehicleZappable` (`0x007C3390`) and Zap spawn validation (`0x007BE870`, `"zapSpawnFailed"`).
  - Performs a **full 3D Euclidean sphere test** (`dx² + dz² + dy²`):
    $$\text{is\_zappable}(p) = (\neg\text{block\_zap\_enabled}) \;\lor\; \left(\sqrt{(p_x - c_x)^2 + (p_y - c_y)^2 + (p_z - c_z)^2} \ge R\right)$$
  - Returns **`true`** when the point is **outside or on the boundary** ($d \ge R$, allowed to Shift) and **`false`** when **strictly inside** ($d < R$, blocked).
  - Even though `0x007C3390` passes a 4-float `dsf_vec4f` by value, `w` is ignored.
- **Visual World Marker (`0x007B1570` & `0x007B16B0`)**:
  - Scales the world marker (`Engine+0x764`, handle `+0x28`) via `0x00814E80` with **`vec4(R, 1.0f, R, 1.0f)`** (`0x3F800000 = 1.0f`).
  - Thus the visual dome/ring expands **cylindrically in the XZ plane** with fixed Y height scale `1.0f`, while the native gameplay rejection check remains a **3D sphere** of radius $R$!
  - `ZAPSHIELDZONE_create` also pushes `colour (r,g,b,a)` to **`CityLockManager`** (`Engine+0x68C`) via `0x007CEB10` so city-lock wall visuals match the shield tint.

### 1.3 Standalone C11 Reconstruction (`ZapShieldZone`)

```c
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct dsf_vec4f { float x, y, z, w; } dsf_vec4f;

typedef struct dsf_ZapShieldZoneMgr {
    dsf_vec4f center;              /* +0x00 */
    dsf_vec4f colour;              /* +0x10 */
    float     radius;              /* +0x20 */
    uint8_t   block_zap_enabled;   /* +0x24 */
    uint8_t   is_created;          /* +0x25 */
    uint8_t   _pad_26[2];          /* +0x26 */
    uint32_t  world_marker_handle; /* +0x28 */
} dsf_ZapShieldZoneMgr;

/* Exact match to 0x007B1090 (returns true iff point is allowed to Zap) */
static inline bool dsf_zap_shield_is_point_zappable(
    const dsf_ZapShieldZoneMgr *zone, float x, float y, float z)
{
    if (!zone->block_zap_enabled) {
        return true;
    }
    float dx = x - zone->center.x;
    float dy = y - zone->center.y;
    float dz = z - zone->center.z;
    float dist = sqrtf(dx * dx + dz * dz + dy * dy);
    return zone->radius <= dist;
}

/* Exact match to marker scale vector constructed in 0x007B1570 / 0x007B16B0 */
static inline dsf_vec4f dsf_zap_shield_visual_scale(const dsf_ZapShieldZoneMgr *zone)
{
    dsf_vec4f s = { zone->radius, 1.0f, zone->radius, 1.0f };
    return s;
}
```

---

## 2. Structural Corrections & New `dsf_PlayerZapController` Component Map

### 2.1 Embedded `dsf_ZapTargetSelector` at `PlayerZapController + 0x338`
- `0x007B9620` passes `(dsf_ZapTargetSelector *)(playerZap + 0x338)` directly to `ZapTargetSelector_GetTarget` (`0x007C28E0`), and `0x007C4B70` calls `vt+0x08(0)` via single-indirection `*(int*)(playerZap + 0x338)`.
- **Correction to Phase 3 `ZapController.h`**: `+0x338` is **not** `ptr32_t ui_overlay_338`; it is the **embedded `dsf_ZapTargetSelector`** sub-object (`+0x338..+0x37F`, fitting cleanly before `attached_vehicle_380` at `+0x380`).
- `0x007C2850` (`ZapTargetSelector_SetTarget`) proves two new fields on `dsf_ZapTargetSelector`:
  - **`+0x14`**: `dsf_IVehicleListener destruction_listener` — registered on new targets (`0x008D3840`) and unregistered from old targets (`0x008D3880`) so despawned vehicles never leave dangling pointers.
  - **`+0x2A`**: `bool8_t target_dirty` — set to `1` whenever either `ray_target_vehicle (+0x18)` or `override_vehicle (+0x1C)` changes.

### 2.2 Fixed-Pool Intrusive Vehicle Lists (`dsf_ZapVehicleListMgr`) — Resolving `+0x400`/`+0x4D4`
Analysis of `0x007BBB80`, `0x007BBBC0`, `0x007BBBF0`, `0x007BBAA0`, and `0x007BBF00` proves all three vehicle lists share an exact fixed-pool intrusive list template **`FixedList<dsf_GameVehicle*, N>`** of size **`12 * N + 0x14` bytes**:
- `+0x00`: `uint32_t count` (4B)
- `+0x04`: `dsf_ZapVehicleListNode pool[N]` (`12 * N` bytes; node = `{prev (+0x00), next (+0x04), game_vehicle (+0x08)}`)
- `+0x04 + 12*N`: `sentinel { prev, next }` (8B)
- `+0x0C + 12*N`: free-list / allocator metadata (8B)

| List | Base | Capacity `N` | Pool Range (`12*N`) | Sentinel / Head | End | Total Size |
|---|---:|---:|---|---|---:|---:|
| Challenge Pool A | `+0x020` | `32` (`0x20`) | `+0x024..+0x1A3` (`0x180`) | `+0x1A4` / `+0x1A8` | `+0x1B4` | `0x194` |
| Challenge Pool B | `+0x1B4` | `32` (`0x20`) | `+0x1B8..+0x337` (`0x180`) | `+0x338` / `+0x33C` | `+0x348` | `0x194` |
| Locked List | `+0x348` | `15` (`0x0F`) | `+0x34C..+0x3FF` (`0xB4`) | `+0x400` / `+0x404` | `+0x410` | `0x0C8` |
| Unlocked Whitelist | `+0x410` | `16` (`0x10`) | `+0x414..+0x4D3` (`0xC0`) | `+0x4D4` / `+0x4D8` | `+0x4E4` | `0x0D4` |

- **Why Challenge calls `0x0064E200` twice (`0x007BBB80`)**: `+0x020 + 2 * 0x194 = +0x348` exact to the byte — there are two parallel 32-entry pools before the locked list!
- **Critical Correction to Phase 3 `ZapController.h`**: Because `unlocked_pool[16]` spans `+0x414..+0x4D3`, this object **cannot** share base address with `dsf_PlayerZapController` (which stores `approach_velocity` at `+0x420` and `selection_timer_430` at `+0x430`). Instead, `dsf_ZapVehicleListMgr` (total size `>= 0x4E4`, also embedding `IVehicleListener` at `+0x14`) is an embedded sub-object reached via the 19-byte thunks `0x007CBE60`/`0x007CBEC0`/`0x007CBEE0`/`0x007CBF00`/`0x007CBF60` — strongly matching the `0x4E8`-byte unmapped gap at `dsf_PlayerZapController + 0x5F4..+0xADB` directly preceding `all_vehicles_locked_by_default (+0xADC)`.

### 2.3 Common `IEnableable` (`vt+0x08`) Component Pattern on `dsf_PlayerZapController`
Single-indirection vtable dispatches `(**(code**)(*(int*)(this + OFF) + 8))(enable)` prove that `dsf_PlayerZapController` embeds multiple `IEnableable` sub-objects directly inline:
- **`+0x0C4`**: `zap_input_controller` — toggled by `ZapController_EnableZapInput` (`0x007CC1B0`)
- **`+0x108`**: `online_controller_a` — toggled by `ZapController_EnableOnlineControllers` (`0x007CC730`)
- **`+0x338`**: `target_selector` (`dsf_ZapTargetSelector`) — disabled on Level-0 arrival (`0x007C4B70`)
- **`+0xB0C`**: `online_controller_b` — toggled by `ZapController_EnableOnlineControllers` (`0x007CC730`)

---

## 3. Transition Task Class Hierarchy & Timing/Curve Parameters (`0x007C1F00..0x007C2020`)

All five transition task factories live on `dsf_PlayerZapTransitionMgr` (`owner_player_zap` at `+0x04`, `active_task` at `+0x18`), call cleanup helper `0x007C1D70()`, allocate a pooled concrete subclass via `ClassFactory_MakeObject` (`0x0086A360`), query `ClassFactory_GetClassInfo` (`0x0086A400`), initialize the task, and assign `this->active_task (+0x18)`.

```mermaid
classDiagram
    class IZapTransitionTask {
        +vt+0x04 IsComplete() bool
        +vt+0x08 IsAborted() bool
        +vt+0x0C Init(owner: PlayerZapController*)
        +vt+0x10 OnComplete()
        +vt+0x14 OnAbort()
        +vt+0x20 Tick()
    }
    class Task_0xBE_Standard {
        <<ClassFactory 0xBE>>
        Factory: 0x007C1F00
        Trigger: aerial level <-> aerial level
        Init: vt+0x0C(owner)
    }
    class Task_0xBF_LeaveLevel0 {
        <<ClassFactory 0xBF>>
        Factory: 0x007C1F40
        Trigger: level 0 -> aerial level
        Pre: Zap_CameraHandoff if zap_camera==NULL
        +vt+0x24 InitLeaveLevel0(owner, param)
    }
    class Task_0xC0_EnterLevel5 {
        <<ClassFactory 0xC0>>
        Factory: 0x007C1FE0
        Trigger: aerial -> level 5 map
        Init: vt+0x0C(owner)
    }
    class Task_0xC1_LeaveLevel5 {
        <<ClassFactory 0xC1>>
        Factory: 0x007C1FA0
        Trigger: level 5 map -> aerial
        Init: vt+0x0C(owner)
    }
    class Task_0xC2_EnterLevel0 {
        <<ClassFactory 0xC2>>
        Factory: 0x007C2020
        Trigger: Zap into target GameVehicle
        Init: non-virtual 0x007C8870(...)
    }
    IZapTransitionTask <|-- Task_0xBE_Standard
    IZapTransitionTask <|-- Task_0xBF_LeaveLevel0
    IZapTransitionTask <|-- Task_0xC0_EnterLevel5
    IZapTransitionTask <|-- Task_0xC1_LeaveLevel5
    IZapTransitionTask <|-- Task_0xC2_EnterLevel0
```

### 3.1 Timing, Curve & Override Parameters
- **Leave Level 0 (`0xBF`, `0x007C1F40`)**:
  - `PlayerZapTransition_Dispatch` (`0x007C2140`) reads the default parameter from **`PlayerZapController + 0xEB8`**, overriding it with `*(uint32_t*)(FUN_007CC2F0(level) + 0x14)` when targeting special levels `DAT_00F2DD84` or `DAT_00F2DD88`, then passes it to `task->vt[+0x24](owner, param)`.
  - If `owner->zap_camera (+0xEDC) == NULL`, invokes `Zap_CameraHandoff()` (`0x007C19D0`) before creating the task.
- **Enter Level 0 (`0xC2`, `0x007C2020` → `0x007C8870`)**:
  - Bypasses virtual `vt+0x0C`, instead calling concrete initializer **`0x007C8870`** with 10 arguments:
    `(owner_player_zap, target_gv, param_3, param_2, is_short_direct, param_4, is_long_dist, 0, &zero_vec4, duration_override)`.
  - `duration_override` (`param_7`) defaults to **`FLT_MAX` (`0x7F7FFFFF` = `3.4028235e+38f`)** in both `PlayerZapTransition_Dispatch` (`0x007C2140`) and `LuaWrap_zapFromIntoVehicle` (`0x0065F470`, optional Lua arg 9), signaling default distance/level curve timing.
  - `0x007C8870` also calls `ZapVisualController_SetOrOverrideCorona` (`0x007B94A0`) to drive the Shift-in corona VFX.
- **Slow-Motion Time Control (`dsf_ZapTimeController`: `0x007BD970` & `0x007BDA60`)**:
  - Controlled by `slow_motion_multiplier (+0x14)` (default `0.2f` in SP), `desired_sim_speed (+0x18)`, `applied_sim_speed (+0x1C)`, `time_control_disabled (+0x28)`, `force_apply_speed (+0x29)`, and `force_slow_mo_at_level0 (+0x2A)`.
  - **Key timing behavior**: When `current != 0 && requested == 0` (Shifting back into a car), `desired_sim_speed` immediately resets to **`1.0f` (`0x3F800000`)** rather than waiting for Level-0 arrival! Slow-mo applies only when `(curr != 0 && req != 0)` OR `(curr == 0 && (req != 0 || force_slow_mo_at_level0 != 0))`. Once settled at `(0, 0)` with `+0x2A == 0`, it calls `zapcontroller_setEnableZapTimeControl(1)` (`0x007BD9C0`).
- **Zap Corona Override (`dsf_ZapVisualController`: `0x007B94A0`)**:
  - Maintains independent base `(type +0xE4, param +0xDC)` and override `(type +0xE8, param +0xE0)` pairs gated by `corona_override_active (+0xEC)`. Non-override calls (`param_3 == 0`) update `+0xE4` but preserve the active override pair on `0x005E3380` until reset.

---

## 4. Multiplayer / Split-Screen & External Subsystem Integration

### 4.1 Multiplayer, Split-Screen HUD & Pause Menu (`0x007CC730`, `0x007CC1B0`, `0x007B9620`)
- **Online Sub-Controllers (`0x007CC730`)**: `zapcontroller.EnableOnlineControllers(enable, localID)` simultaneously enables/disables both embedded multiplayer controllers at `PlayerZapController + 0x108` and `+0xB0C` via `vt+0x08(enable)`.
- **Input Lockout (`0x007CC1B0`)**: `zapcontroller.EnableZapInput(enable, localID)` routes directly to `PlayerZapController + 0x0C4 -> vt+0x08(enable)`.
- **GamerTag Manager & Pause Guard (`0x007B9620`)**:
  - On entering aerial Zap (`requested_level != 0`): updates Zap ambience (`0x0054C920`) and enables aerial gamertags via `Engine->gamer_tag_manager (+0x718)->vt[+0x64](1)`.
  - On returning to driving (`requested_level == 0`): disables aerial gamertags (`vt+0x64(0)`), clears target highlight flags on the selected `GameVehicle` (`0x008CE3C0(0)`, `0x008CD240(0)`), sets gamertag level to `0` (`vt+0x1C(local_id, 0)`), and checks both global flag **`DAT_01239D68`** and **`MenuController_FindScreen("Pause_menu") + 0x10`** (`is_open`). Only when unpaused and unsuppressed does it restore driving HUD/gamertags via `vt+0x30(2, 1)`.

### 4.2 `ZapAIPresence` (`Engine + 0x680`, `0x007CDBA0`)
- Drives AI entity Shift transitions (e.g., Jericho's visual Shift presence in Story missions).
- `ZapAIPresence_StartTransition` (`0x007CDBA0`) dereferences `config = *(this + 0x04)` (`dsf_ZapAIPresenceConfig*`) and passes `(param_1, param_2, param_3, *(config+0x1A0), *(config+0x1A8), *(config+0x1A4))` to `0x007CD860`, which reads `PlayerZapState_GetRequestedLevel` (`0x007BAA90`) to coordinate AI presence VFX with the player's current Shift level.

### 4.3 `CityLockManager` (`Engine + 0x68C`, `0x007D2180`)
- Integrated with Shift in two ways:
  1. `ZAPSHIELDZONE_create` (`0x007B1570`) pushes shield RGBA colour into `CityLockManager` (`0x007CEB10`).
  2. `localplayer.lua:buildZapReturn` queries `CityLockManager.InsideLockedArea(pos)` (`0x007D2180`) to prevent Zap-Return into progression-locked districts.
- Exact native predicate in `0x007D2180`:
  ```c
  if (this->city_lock_enabled /* +0xA63 */ && this->boundary_active /* +0xA84 */) {
      FUN_007d1000(&pos);
      return this->boundary_distance_metric /* +0xAA8 */ > 0.0f;
  }
  return true; /* lock inactive -> point permitted */
  ```

### 4.4 `AbilityController` (`Engine + 0x688`, `0x007A8070` / `0x007A8090`)
- Shares `Engine + 0x688` (`playerController`) and uses a per-player split-screen array with exact stride **`0x26C` bytes** (620 B) indexed by `local_id`:
  - **`0x007A8070` (`GetNitroSettings`)**: `this + 0x058 + local_id * 0x26C` (block size **`0x58`** bytes before `ramSettings`; backs all 14 `AbilityController.nitroSettings.*` Lua wrappers: `nitroThrust`, `topSpeedIncrement`, `heatUpTime`, `attackTime`, `decayTime`, `releaseTime`, `coolDownTime`, `nitroTemperature`, `pressureMax`, `tractionTweak`, `cameraDistanceMax`, `cameraDistanceSustain`, `cameraFovMax`, `cameraShakeScale`).
  - **`0x007A8090` (`GetRamSettings`)**: `this + 0x0B0 + local_id * 0x26C` (`+0x58` after `nitroSettings`; backs all 14 `AbilityController.ramSettings.*` Lua wrappers plus native Ram gameplay caller `0x00428770`: `minimumCharge`, `maxRamChargeTime`, `targetDamageScale`, `extraSpeed`, `ramTime`, `damageScale`, `speedCoeficient`, `cameraShakeScale`, `cameraMaxZoomOutDistance`, `stabilityDamping`, `allowedHopDistance`, `parachuteTime`, `minSpeedToTrigger`, `chargeAcceleration`).
- Together with `ZapController` (`Engine+0x678`, stride `0xEE4`), `AbilityController` (`Engine+0x688`, stride `0x26C`) cleanly mirrors DSF's 2-player split-screen localID indexing across Shift, Nitro, and Ram abilities.
