# Phase 3 (P3) — Native AI & Mission Execution Deep Dive

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`)  
**Typed Header:** [FelonyAndSim.h](../types/include/FelonyAndSim.h)  
**Primary Evidence:** Bounded Ghidra decompilation slice (`work/slices/p3_ai_mission.c`, 22 functions) + `bindings/lua.jsonl` (`Chase`, `Getaway`, `FelonyVehicleSpawnManager`, `PatrollingVehicleManager`, `CheckpointTracker`).  
*(Already-documented Lua traffic/`AIEX` spawn tables in `driversf-forza` are linked rather than duplicated.)*

---

## 1. Native AI Architecture (Beyond `AIEX` Spawn Tables)

Driver: San Francisco splits AI & mission execution across three native layers coordinated via Lua callbacks:

1. **Low-Level Navigation & Pathfinder (`0x00416AD0`, `0x00416E20`, `0x00417280`)**:
   - **Pathfinder state machine (`0x00416E20`)**: reads `*(int32_t*)(this + 0x04)`:
     - `0`: `STATE_FAILED`
     - `1`: `STATE_INITIALISED`
     - `2`: `BUILDING_OBSTACLES`
     - `3`: `BUILDING_MID_LEVEL_AND_POTENTIAL_FIELD`
     - `4`: `STATE_SEARCHING`
     - `5`: `STATE_PATH_COMPLETED`
   - **Shared AI Driving Parameters Struct (`0x00416AD0`, size `>= 0xD4`, 66 constructor args)**: used by both Chase (`0x006834F0`) and Getaway (`0x006855E0`) as well as mission tasks (`0x00423520`, `0x00453CD0`, `0x00804E30`). Diagnostic formatter `0x00417280` confirms boolean flag offsets:
     - `+0x25`: `IgnoreCivilian`
     - `+0x27`: `IgnorePlayer`
     - `+0x29`: `AvoidedByTraffic`
     - `+0x38`: `SmallTeleport`
2. **Native ActiveLife Behaviour Tree Nodes (`0x00464190`..`0x0046BAD0`)**:
   - Node descriptors carry fixed-buffer string names + length at `+0x84` (`"Chase"` @ `0x00464190`, `"Condition"` @ `0x0046BAD0`, `"FollowRoute"`, `"Getaway"`, `"Selector"`, `"HintedSelector"`, `"ParallelExecution"`).
   - **`ActiveLifeBehaviour_OnComplete` (`0x00469000`)**: extracts `GameVehicle*` at `*(this->agent->owner + 0xF98)` and invokes Lua `vehicleManager.activeLifeBehaviourCompleteCallback(gameVehicle)`.
   - Level bootstrap (`0x0048A5A0`) loads the `"ACTIVELIFEAI"` fchunk alongside `"CHARACTERS"`, `"VISUALS"`, `"PARTICLES"`, `"AUDIO"`, and mode-specific `"GUI_*.fchunk"` archives.
3. **Native Felony Pursuit (`FelonyChase` & `FelonyGetaway`) State Machines**:
   - Triggered directly from traffic incidents in `0x007F1240`: if the offending vehicle equals `this->evader` (`+0x1B8`), invokes Lua `felony_getaway.StartGetawayFromTrafficEvent(evader)`; otherwise invokes `felony_chase.StartChaseFromTrafficEvent(evader, chaser)` and registers the chase natively via `0x008015D0`.
   - **Ticked every 120 Hz step** from `Simulation_Tick120Hz` (`0x00538270` → `0x008012F0` Chase, `0x00805FF0` Getaway, `0x008069D0` / `0x00807640` Patrolling/Suspicious, `0x0080AE10` CheckpointTracker).

---

## 2. Native Felony Chase & Getaway State Machines

```mermaid
stateDiagram-v2
    [*] --> ActivePursuit: StartChase/StartGetaway (0x007F1240 / Lua)
    ActivePursuit --> AddChaser: Spawn timer expires (0x007FDED0)\nfelony_chase.chaserAdded + sirens
    AddChaser --> ActivePursuit
    ActivePursuit --> LeavingArea: dist2 > maxRadius OR zapLevel >= DAT_00F2DD7C\n(0x007FF590 / 0x00803D40)
    LeavingArea --> ActivePursuit: Return inside radius -> leavingAreaStopped
    LeavingArea --> AbortedLeftArea: Area timer hits 0 -> leftChaseArea / leftGetawayArea
    ActivePursuit --> Escaping: No chasers in sight (*piVar4 == 0)\nfelony_*.escapingStarted
    Escaping --> ActivePursuit: Chaser re-acquires -> escapingStopped
    Escaping --> Escaped: Escape bar completes -> felony_*.escaped\nProfileStats+0x2630++
    ActivePursuit --> Busted: Getaway speed < threshold & chaser close\nfelony_getaway.bustedStarted
    ActivePursuit --> Wrecked: GameVehicle damage >= 1.0\nfelony_*.wrecked (ProfileStats+0x2634/+0x2640++)
    ActivePursuit --> AllChasersWrecked: Chase: 0x007FE1E0 true\nfelony_chase.allChasersWrecked
    Escaped --> [*]
    Wrecked --> [*]
    AbortedLeftArea --> [*]
    AllChasersWrecked --> [*]
```

### Key Recovered Offsets & Mechanics
- **`FelonyChase` (`0x007FDED0`, `0x007FF070`, `0x007FF590`)**:
  - `+0x000`: `GameVehicle* target_vehicle`
  - `+0x294`: inline `ChaserEntry` array (stride **`0x24`** bytes = 9 DWORDs; count at `+0x3FC`)
  - `+0x220`: `is_mission_or_custom` (`in_ECX[0x88]` — when `0`, increments freedrive Profile stats at `*(Engine+0x36C)+0x2630` escapes / `+0x2634` wrecks)
  - `+0x494..0x4A1`: leaving-chase-area countdown timer (triggers when player distance² > `+0x21C` OR `PlayerZapState_GetRequestedLevel() >= DAT_00F2DD7C`)
  - `+0x4A4..0x4B1`: escape countdown timer (`escapingStarted` / `escapingStopped` / `escaped`)
- **`FelonyGetaway` (`0x00803D40`, `0x00804530`)**:
  - `+0x000`: `GameVehicle* evader_vehicle`
  - `+0x1DC`: inline `GetawayChaserEntry` array (stride **`0x38`** bytes = `0xE` DWORDs; count at `+0x40C`), each pushed into AI steering via `0x00804E30` → `0x00410A80`
  - Checks if `*(Engine+0x678)+0x380 == evader` or `+0x1264 == evader` (player 0 or player 1 Shift-attached vehicle — confirming `PlayerZapController` stride `0x1264 - 0x380 = 0xEE4`!)
  - `+0x47C..0x499`: escape & busted countdown meters; `+0x4BC..0x4C9`: leaving-getaway-area meter
- **`FelonyVehicleSpawnManager::AddModelType` (`0x008026F0`)**:
  - Appends weighted spawn entry (stride **`0x528`** bytes) at `this + 0x48 + count * 0x528`, count at `+0x1A10`, cumulative probability weight float at `+0x1A14`.

---

## 3. Confirmed Native Anchor Table

| VA | RVA | Canonical Name | Role |
|---|---|---|---|
| `0x00416E20` | `0x016E20` | `AIPathfinder_GetStateName` | 6-state pathfinder enum (`0..5`) |
| `0x00416AD0` | `0x016AD0` | `AIDrivingParams_Init` | 66-arg shared Chase/Getaway/Mission driving config |
| `0x00417280` | `0x017280` | `AIDrivingParams_FormatDebug` | Names flags `+0x25/+0x27/+0x29/+0x38` |
| `0x00469000` | `0x069000` | `ActiveLifeBehaviour_OnComplete` | Fires `vehicleManager.activeLifeBehaviourCompleteCallback` |
| `0x0048A5A0` | `0x08A5A0` | `LevelChunkLoader_MountCoreArchives` | Loads `GUI_*`, `Sfxparticles`, `CHARACTERS`, `VISUALS`, `ACTIVELIFEAI`, `AUDIO` |
| `0x007F1240` | `0x3F1240` | `TrafficFelony_TriggerFromEvent` | Fires `StartGetawayFromTrafficEvent` / `StartChaseFromTrafficEvent` |
| `0x007FDED0` | `0x3FDED0` | `FelonyChase_AddChaser` | Appends `0x24`-byte chaser, enables sirens, fires `felony_chase.chaserAdded` |
| `0x007FF070` | `0x3FF070` | `FelonyChase_Update` | Core chase tick (wrecked, spawn waves, escape timer, Profile stats) |
| `0x007FF590` | `0x3FF590` | `FelonyChase_UpdateArea` | Distance + Zap-level chase-area boundary monitor |
| `0x008026F0` | `0x4026F0` | `FelonyVehicleSpawnMgr_AddModelType` | Appends `0x528`-byte weighted spawn pool entry |
| `0x00803D40` | `0x403D40` | `FelonyGetaway_UpdateArea` | Distance + Zap-level getaway-area boundary monitor |
| `0x00804530` | `0x404530` | `FelonyGetaway_Update` | Core getaway tick (chaser dispatch, busted/escape meters, Profile stats) |
---

<!-- WAVE2_ADDENDUM -->
# Phase 3 (P3) Wave 2b Addendum — Native AI Driving, Felony Chase/Getaway, RaceManager & CheckpointTracker

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`)  
**Primary Slice:** `work/wave2/p3_deep.c` (22 functions)  
**Cross-References:** `work/slices/p3_ai_mission.c`, [FelonyAndSim.h](../types/include/FelonyAndSim.h), [GameVehicle.h](../types/include/GameVehicle.h), `work/DSF-Decompiled/ScriptsLuaScripts/gamelogic/felony/data/felonychasedata.lua`, `work/DSF-Decompiled/ScriptsLuaScripts/gamelogic/felony/data/felonygetawaydata.lua`, `work/DSF-Decompiled/ScriptsLuaScripts/gamelogic/checkpointtracker/checkpointtracker.lua`  
**Machine-Readable Findings:** `work/wave2/p3_findings.json`

---

## 1. Verified 22-Function Symbol Table

| VA | RVA | Size | Proposed Canonical Name | Role |
|---|---|---|---|---|
| `0x00410A80` | `0x010A80` | 729 | `AIVehicleController_ApplyDrivingParams` | Copies `0xD4`-byte `AIDrivingParams` into `+0xCA8`, clamps 4 speed fields to `[0, maxSpeed]`, injects initial spawn velocity along `GameVehicle` forward vector, toggles traffic avoidance (`+0x29`), vehicle registry (`+0x2A`), and tow-truck auto-detach (`+0xD0` -> flag bit 21) |
| `0x00412770` | `0x012770` | 385 | `AIVehicleNavState_Reset` | Resets steering/nav state (`+0x94..+0x119`): identity vec4s at `+0x98`/`+0xA8`, max-distance sentinel `0x497423FE` (`~999999.9f`) at `+0x104`, flags `0x4008` at `+0x114`, state `5` at `+0x118` |
| `0x004131A0` | `0x0131A0` | 70 | `AIVehicleAgent_SetRoutePreset` | When `*(this+0xB78)->driving_mode (+0xE88) == 8`, switches route-generation difficulty preset via `0x004126A0` (using `+0xF58` fallback when arg `== 8`) |
| `0x00413580` | `0x013580` | 99 | `AIVehicleAgent_ClearBehaviour` | Destroys `*(this+0xB7C)` via `thunk_FUN_0044f6f0`; frees via `GameAllocator_Free` if `ClassFactory_ClassOf == 0x5B`, else `ClassFactory_FreeObject`; nulls `+0xB7C` and calls `0x0040FDC0(0,0)` |
| `0x00416F40` | `0x016F40` | 526 | `AIPathfinder_FormatDebugCsv` | Formats diagnostic CSV row into `FixedString<0x204>` (`len` at `+0x204`): IDs (`+0x0C` optional), state name (`+0x04`), float metric (`+0x20`), `0x008F1830`, and `AIDrivingParams_FormatDebug` |
| `0x00463990` | `0x063990` | 34 | `ActiveLifeBT_FormatNodeName` | Variadic `__vsnprintf` wrapper writing up to `0x100` bytes into static buffer `DAT_00FEAEA8` for BT node descriptors |
| `0x0046F8F0` | `0x06F8F0` | 11 | `AIVehicleAgent_SetGroupTakedownParams` | 11-byte thunk to `0x004724B0` applying 44-byte (`0x2C`) `groupTakedownParams` struct |
| `0x007FD7F0` | `0x3FD7F0` | 31 | `FelonyTimer_IsFull` | Returns `1` iff `timer->remaining / timer->duration == 1.0f` |
| `0x007FE1E0` | `0x3FE1E0` | 222 | `FelonyChase_PruneWreckedChasers` | Checks damage `>= 1.0f` across `chasers[10]` (`+0x294`, stride `0x24`, count `+0x3FC`), sets `is_wrecked (+0x0A)=1`, compacts non-AI entries (`is_ai_chaser +0x09 == 0`), returns `true` iff all chasers wrecked |
| `0x007FE5D0` | `0x3FE5D0` | 220 | `FelonyChase_FlushOrphanQueue` | Drains 10-slot FIFO `orphan_queue[10]` (`+0x400`, count `+0x428`) into `Engine->orphanage_manager` vtable `+0x04` with resolved SNV |
| `0x007FE6B0` | `0x3FE6B0` | 67 | `FelonyChase_SpawnChaser` | Requests vehicle via `0x008020D0(&gv, target_vehicle, this+0x20)` and registers it via `FelonyChase_AddChaser(gv, 0)` |
| `0x007FE7C0` | `0x3FE7C0` | 139 | `FelonyChase_OnCatchupWindowEnd` | Re-enables & resets `PlayerAnalysis(2 = "Chase")`, rebuilds getaway `AIDrivingParams` (`0x007FFBF0`), applies (`0x00410A80`), and restores `normal_route_preset (+0x238)` (`0x004131A0`) if no scripted route (`+0x1F8 == 0`) |
| `0x007FFB10` | `0x3FFB10` | 59 | `FelonyTimer_Tick` | If `!is_paused (+0x0C)`, decrements `remaining (+0x04)` by `step_rate (+0x08)`, clamps `>= 0.0f`, sets `has_expired (+0x0D)=1` at `0.0f` |
| `0x007FFBF0` | `0x3FFBF0` | 125 | `FelonyChase_BuildGetawayDrivingParams` | Copies `0x35` DWORDs from `+0x20`; in normal mode (`catchup_window_ticks==0 && getaway_helper_ticks!=0`) sets `rubberBandPlayerFollowDistance = (+0x234) * (+0x1FC)`; otherwise clears `+0x2E` and applies 6 `fullPlayerAnalysisRB*` overrides (`+0x244..+0x258`) |
| `0x00800170` | `0x400170` | 17 | `FelonyChase_ActivateChaserAI` | Sets `chaser->ai_active (+0x0C) = 1` and invokes `0x007FFDF0` |
| `0x008015D0` | `0x4015D0` | 51 | `Chase_AddChaser` | Looks up active chase for evader via `0x00801760` against `ChaseManager+0x24` sentinel; if found calls `0x007FE150(chaser)` |
| `0x008029C0` | `0x4029C0` | 64 | `FelonyGetaway_ActivatePendingChasers` | Iterates `chasers[10]` (`+0x1DC`, stride `0x38`, count `+0x40C`); invokes `0x00805210(chaser)` when `ai_controller (+0x04) == NULL && pending_ai_activation (+0x1D) != 0` |
| `0x00803670` | `0x403670` | 255 | `FelonyGetaway_SpawnChaser` | Recruits nearest patroller within `patroller_radius (+0x138) - 20.0f` (`0x008070E0` + `RemovePatrollingVehicle`), else spawns via `0x00801B60(..., is_escaping)`; sets owner=`0x0C`, priority=`6`, adds via `0x008032F0` |
| `0x00804320` | `0x404320` | 520 | `FelonyGetaway_UpdateChaserDistances` | Computes squared distance per non-wrecked chaser; counts `in_radius (+0x14C)`, `in_busted_radius (+0x1D8)`, `on_hud (+0x154)`; triggers `felony_getaway.triggerFelErngAudio` on inward crossing of `+0x1C0`; ticks `revert_to_patrolling_ticks (+0x18)` against `+0x13C`/`+0x134`; removes wrecked/expired via `0x008034B0`/`0x00803590` |
| `0x00804E30` | `0x404E30` | 687 | `FelonyGetaway_BuildChaserDrivingParams` | Copies `chaser->ai_controller+0xCA8` (or fallback `this+0x04`), queries `t = PlayerAnalysis_GetScore(1)`, computes cubic weight `w = t^3`, and lerps 6 rubber-band floats toward `this+0x11C..+0x130` plus `+0xB0/+0xB8` toward `50.0f` |
| `0x007DF830` | `0x3DF830` | 73 | `RaceManager_FindRaceById` | Walks circular list rooted at `RaceManager+0xFC` (head at `+0x100`), matching `*(int32_t*)(race + 0x296C) == *race_id` |
| `0x0080AFC0` | `0x40AFC0` | 116 | `CheckpointTracker_AddCheckpoint` | Inserts `0x2C`-byte checkpoint into 23-bucket hash map (`+0x46C`, `id % 0x17`, max `0x14` = 20 entries at `+0x008`); traps via `swi(3)` on duplicate key or capacity overflow |

---

## 2. Key Architectural Discoveries

### 2.1 `AIVehicleController` & Exact `dsf_AIDrivingParams` (`0xD4` Bytes)
- `dsf_AIDrivingParams` is exactly **`0xD4` bytes (`0x35` DWORDs)** — verified by copy loops in `0x00410A80`, `0x007FFBF0`, `0x00804E30`, and stack buffers `local_d4[212]` in `0x007FE7C0`, `0x007FF070`, and `0x00804530`.
- `AIVehicleController_ApplyDrivingParams` (`0x00410A80`) stores it inline at **`AIVehicleController + 0xCA8..+0xD7B`** and accesses **`GameVehicle*` at `+0xF98`**:
  - Clamps `+0x18` (`desired_speed`), `+0x50` (`spawn_speed`), `+0x54` (`rubber_band_velocity_0`), and `+0x58` (`rubber_band_velocity_1`) to `[0.0f, maxVehicleSpeed]` (`0x008CFAD0`).
  - On first non-zero `spawn_speed` while physics is active (`0x008CD570`), injects linear velocity `GameVehicle->cached_world_matrix.row[2] (+0x64..+0x70) * spawn_speed` into the dynamic actor (`0x008CE330` -> `0x00871B50`) and seeds controller speed via `0x00414330`.
  - In single-player (`Engine->online_session_base_manager + 0x3C == 0`), toggles traffic avoidance (`0x008D2040`/`0x008D2080`) using `+0x29` (`avoided_by_traffic`).
  - When `GameVehicleResource_isBeingTowed()` is true and `auto_detach_from_tow_truck_time` (`+0xD0`, default `-1.0f`) is `>= 0.0f`, arms bit 21 (`0x200000`) of `controller_flags (+0xE90)` via `0x00412640` and zeroes `tow_detach_timer (+0xE84)`.
- **Engine `FixedString<N>` Pattern:** Across BT naming (`0x00464190`, `0x00467AC0`, `0x0046BAD0`), `AIDrivingParams_FormatDebug` (`0x00417280`), and `AIPathfinder_FormatDebugCsv` (`0x00416F40`), debug strings consistently use `struct FixedString<N> { char data[N]; int32_t length; };` with `N = 0x84` (BT names), `N = 0x104` (driving params), and `N = 0x204` (pathfinder CSV).

### 2.2 Reusable `FelonyTimer` (`0x10`B) & `FelonyScaledTimer` (`0x14`B)
Both `FelonyChase` and `FelonyGetaway` embed identical countdown primitives:
- **`dsf_FelonyTimer` (`0x10` bytes):** `{ float duration; float remaining; float step_rate; bool8_t is_paused; bool8_t has_expired; uint8_t pad[2]; }`, operated on by `FelonyTimer_IsFull` (`0x007FD7F0`) and `FelonyTimer_Tick` (`0x007FFB10`).
- **`dsf_FelonyScaledTimer` (`0x14` bytes):** inserts `float rate_multiplier` at `+0x0C`, pushing `is_paused` / `has_expired` to `+0x10` / `+0x11` (used for chaser-deficit-scaled spawn/destroy timers).

### 2.3 `FelonyChase` Catchup Window vs. Getaway Helper Mechanics
Cross-referencing `FelonyChase_Update` (`0x007FF070`), `FelonyChase_OnCatchupWindowEnd` (`0x007FE7C0`), and `FelonyChase_BuildGetawayDrivingParams` (`0x007FFBF0`) resolves the exact two-tier difficulty assist:
1. **Normal Pursuit (`catchup_window_ticks (+0x4D0) == 0 && getaway_helper_ticks (+0x4D4) != 0`):**
   - `0x007FFBF0` uses `base_getaway_driving_params (+0x20)` with `rubberBandPlayerFollowDistance = normalRBRadiusFollowDistanceMultiplier (+0x234) * radius (+0x1FC)`.
   - While `getaway_helper_ticks (+0x4D4)` counts down, if `PlayerAnalysis_GetScore(2 = "Chase") == 1.0f`, `0x007FE700` opens a catchup window (`+0x4D0 = catchupWindowTime * 120`).
2. **Catchup Window (`+0x4D0 > 0`) or Post-Helper Mode (`+0x4D4 == 0`):**
   - `0x007FFBF0` clears `out_params + 0x2E` and overrides the 6 rubber-band floats (`+0x54/+0x58/+0x68/+0x6C/+0x70/+0x74`) from `fullPlayerAnalysisRB*` at `FelonyChase + 0x244..+0x258`.
   - When `+0x4D0` hits `0`, `0x007FE7C0` re-enables/resets `PlayerAnalysis(2)` and restores `normal_route_preset (+0x238)`.
   - When `+0x4D4` hits `0`, `FelonyChase_Update` switches permanently to post-helper mode and applies `post_helper_route_preset (+0x240)`.
3. **Inline 10-Slot Arrays:** `chasers[10]` spans `+0x294..+0x3FB` (`10 * 0x24 = 0x168`B, count at `+0x3FC`), immediately followed by `orphan_queue[10]` at `+0x400..+0x427` (`10 * 4 = 0x28`B, count at `+0x428`).

### 2.4 `FelonyGetaway` Cubic `PlayerAnalysis` Scaling & Distance Evaluator
- `FelonyGetaway` stores `base_chaser_driving_params` (`0xD4`B) inline at **`+0x04..+0xD7`** and 10 chasers (`stride 0x38`) inline at **`+0x1DC..+0x40B`** (`10 * 0x38 = 0x230`B, count at `+0x40C`).
- `FelonyGetaway_BuildChaserDrivingParams` (`0x00804E30`) samples `t = PlayerAnalysis_GetScore(1 = "Getaway")`, computes cubic weight `w = t^3`, and interpolates 6 rubber-band floats from `base_chaser_driving_params` (`+0x58/+0x5C/+0x6C/+0x70/+0x74/+0x78`) toward `fullPlayerAnalysisRB*` (`+0x11C..+0x130`), plus `+0xB0/+0xB8` (`+0xB4/+0xBC`) toward `50.0f`.
- `FelonyGetaway_SpawnChaser` (`0x00803670`) first attempts to hijack an existing patrolling cop car within `patroller_radius (+0x138) - 20.0f` before spawning a fresh vehicle (`owner = 0x0C`, `priority = 6`).
- `FelonyGetaway_UpdateChaserDistances` (`0x00804320`) classifies chasers against `chase_radius_sq (+0x14C)`, `busted_radius_sq (+0x1D8)`, `hud_display_radius_sq (+0x154)`, triggers `felony_getaway.triggerFelErngAudio` on inward crossing of `fel_erng_radius_sq (+0x1C0)`, and reverts chasers to patrolling when outside `patroller_radius_sq (+0x13C)` for `chaser_revert_to_patrolling_ticks (+0x134)`.

### 2.5 `RaceManager` & `CheckpointTracker` Containers
- **`RaceManager` (`0x007DF830`):** Circular doubly-linked list sentinel at `+0xFC` (head at `+0x100`), payload `RaceInstance*` at `node+0x08`, with `race_id` at **`RaceInstance + 0x296C`**.
- **`CheckpointTracker` (`0x0080AFC0` + `0x0080AE10`):** Dual inline `FixedHashMap` containers:
  - **Checkpoints map (`+0x000..+0x4CF`, size `0x4D0`):** `checkpoint_count` at `+0x008` (max `0x14` = 20), inline pool of `20` `0x38`-byte `dsf_CheckpointHashNode` entries at `+0x00C..+0x46B` (`0x0C` header `{bucket_next, list_next, checkpoint_id}` + `0x2C`-byte checkpoint payload), `23` (`0x17`) prime hash buckets at `+0x46C..+0x4C7` (`id % 0x17`), and singly-linked iteration head `checkpoints_list_head` at **`+0x4C8`** (`0x46C + 23*4 = 0x4C8` exact). Duplicate IDs or count `>= 20` execute `int 3` (`swi(3)`).
  - **Trackers map (`+0x4D0..+0xE4F`):** `tracker_count` at **`+0x4D8`** (`+0x4D0 + 0x08`) and `trackers_list_head` at **`+0xE48`**. Each `dsf_CheckpointTrackerNode` holds `list_next (+0x04)`, `tracker_id (+0x08)`, `prev_position (+0x10, dsf_vec4f)`, `game_vehicle (+0x20)`, and `triggered_checkpoints_sentinel (+0x120)` to prevent duplicate `checkpointCallback` invocations.

---

## 3. Proposed C Struct Definitions (Verified Offsets for `FelonyAndSim.h`)

```c
/* Exact 0xD4-byte AI driving configuration (0x00410A80, 0x00416AD0, 0x00417280, 0x007FFBF0, 0x00804E30) */
typedef struct dsf_AIDrivingParams_v2 {
    uint32_t header_00;                              /* +0x00 */
    float    param_04;                               /* +0x04 */
    float    param_08;                               /* +0x08 */
    float    param_0c;                               /* +0x0C */
    float    param_10;                               /* +0x10 */
    float    param_14;                               /* +0x14 */
    float    desired_speed;                          /* +0x18 clamped [0, maxSpeed] */
    float    param_1c;                               /* +0x1C zeroed when +0x24 != 0 */
    uint32_t param_20;                               /* +0x20 */
    bool8_t  clear_param_1c_flag;                    /* +0x24 */
    bool8_t  ignore_civilian;                        /* +0x25 "IgnoreCivilian" */
    bool8_t  flag_26;                                /* +0x26 */
    bool8_t  ignore_player;                          /* +0x27 "IgnorePlayer" */
    bool8_t  flag_28;                                /* +0x28 */
    bool8_t  avoided_by_traffic;                     /* +0x29 "AvoidedByTraffic" */
    bool8_t  register_vehicle_flag_2a;               /* +0x2A */
    uint8_t  _pad_2b[0x03];
    bool8_t  flag_2e;                                /* +0x2E cleared in Chase PA mode */
    uint8_t  _pad_2f[0x09];
    bool8_t  small_teleport;                         /* +0x38 "SmallTeleport" */
    uint8_t  _pad_39[0x17];
    float    spawn_speed;                            /* +0x50 initial forward velocity */
    float    rubber_band_velocity_0;                 /* +0x54 clamped [0, maxSpeed] */
    float    rubber_band_velocity_1;                 /* +0x58 clamped [0, maxSpeed] */
    float    rubber_band_group_strength;             /* +0x5C */
    float    rubber_band_group_follow_distance;      /* +0x60 */
    float    rubber_band_group_follow_range;         /* +0x64 */
    float    rubber_band_player_strength;            /* +0x68 */
    float    rubber_band_player_follow_distance;     /* +0x6C */
    float    rubber_band_player_follow_range;        /* +0x70 */
    float    rubber_band_catchup_performance_tweak;  /* +0x74 */
    uint8_t  _pad_78[0x38];
    float    pa_lerp_dist_b0;                        /* +0xB0 default 100.0f -> 50.0f */
    float    param_b4;                               /* +0xB4 default 20.0f */
    float    pa_lerp_dist_b8;                        /* +0xB8 default 200.0f -> 50.0f */
    uint8_t  _pad_bc[0x14];
    float    auto_detach_from_tow_truck_time;        /* +0xD0 default -1.0f (disabled) */
} dsf_AIDrivingParams_v2;
DSF_STATIC_ASSERT(sizeof(dsf_AIDrivingParams_v2) == 0xD4, "AIDrivingParams size must be 0xD4");

typedef struct dsf_FelonyTimer {
    float   duration;    /* +0x00 */
    float   remaining;   /* +0x04 */
    float   step_rate;   /* +0x08 */
    bool8_t is_paused;   /* +0x0C */
    bool8_t has_expired; /* +0x0D */
    uint8_t _pad_0e[2];
} dsf_FelonyTimer;
DSF_STATIC_ASSERT(sizeof(dsf_FelonyTimer) == 0x10, "FelonyTimer size");

typedef struct dsf_FelonyScaledTimer {
    float   duration;        /* +0x00 */
    float   remaining;       /* +0x04 */
    float   base_step;       /* +0x08 */
    float   rate_multiplier; /* +0x0C */
    bool8_t is_paused;       /* +0x10 */
    bool8_t has_expired;     /* +0x11 */
    uint8_t _pad_12[2];
} dsf_FelonyScaledTimer;
DSF_STATIC_ASSERT(sizeof(dsf_FelonyScaledTimer) == 0x14, "FelonyScaledTimer size");

typedef struct dsf_FelonyGetawayChaser {
    ptr32_t game_vehicle;              /* +0x00 dsf_GameVehicle* */
    ptr32_t ai_controller;             /* +0x04 dsf_AIVehicleController* */
    uint8_t _pad_08[0x08];
    float   prev_dist_sq;              /* +0x10 */
    uint8_t _pad_14[0x04];
    int32_t revert_to_patrolling_ticks;/* +0x18 */
    bool8_t is_in_chase_radius;        /* +0x1C */
    bool8_t pending_ai_activation;     /* +0x1D */
    uint8_t _pad_1e[0x1A];
} dsf_FelonyGetawayChaser;
DSF_STATIC_ASSERT(sizeof(dsf_FelonyGetawayChaser) == 0x38, "FelonyGetawayChaser size");

typedef struct dsf_CheckpointHashNode {
    ptr32_t  bucket_next;    /* +0x00 */
    ptr32_t  list_next;      /* +0x04 */
    uint32_t checkpoint_id;  /* +0x08 */
    uint32_t data[11];       /* +0x0C..+0x37 (0x2C bytes) */
} dsf_CheckpointHashNode;
DSF_STATIC_ASSERT(sizeof(dsf_CheckpointHashNode) == 0x38, "CheckpointHashNode size");

typedef struct dsf_CheckpointTracker {
    uint8_t                _pad_000[0x08];
    uint32_t               checkpoint_count;      /* +0x008 (max 20) */
    dsf_CheckpointHashNode checkpoint_pool[20];   /* +0x00C..+0x46B */
    ptr32_t                checkpoint_buckets[23];/* +0x46C..+0x4C7 (id % 0x17) */
    ptr32_t                checkpoints_list_head; /* +0x4C8 */
    uint8_t                _pad_4cc[0x0C];
    uint32_t               tracker_count;         /* +0x4D8 */
    uint8_t                _pad_4dc[0x96C];
    ptr32_t                trackers_list_head;    /* +0xE48 */
} dsf_CheckpointTracker;
DSF_STATIC_ASSERT(offsetof(dsf_CheckpointTracker, checkpoint_buckets) == 0x46C, "CheckpointTracker::checkpoint_buckets");
DSF_STATIC_ASSERT(offsetof(dsf_CheckpointTracker, checkpoints_list_head) == 0x4C8, "CheckpointTracker::checkpoints_list_head");
DSF_STATIC_ASSERT(offsetof(dsf_CheckpointTracker, tracker_count) == 0x4D8, "CheckpointTracker::tracker_count");
DSF_STATIC_ASSERT(offsetof(dsf_CheckpointTracker, trackers_list_head) == 0xE48, "CheckpointTracker::trackers_list_head");
```
