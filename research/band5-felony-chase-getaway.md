# Campaign C Band 5 — Exhaustive Closure: Felony, Chase & Getaway Core (388 / 388 = 100%)

Combines verified 100% static closures of `0x007F1240–0x0080AE10` (`TrafficFelony`, `SelfRightVehicleList`, `DamageFakerVehicleList`, `PlayerAnalysis`, `Garages`, `RoadSpawnFinder`, `FelonyChase`, `FelonyGetaway`, `FelonyVehicleSpawnManager`, `PatrollingVehicleSpawner`, `ParkedVehicleRenderer`; resolves Audit A3-011 with `0x20`-byte `dsf_FelonyRandomScaledTimer`).

---

# Campaign C — Band 5A Exhaustive Analysis Report (`0x007F1240–0x007FA020`)

**Target:** `Driver.exe` PC 1.04 (`work/band5/felony_part1.c` + `work/band5/felony_part2.c`)  
**Closure:** **155 / 155 functions** (77 in Part 1 + 78 in Part 2), **121 struct fields**, **16 globals/vtables** — all `confirmed-static` with exact `RVA = VA - 0x00400000` verified.

## Architectural Summary & Key Discoveries

Band 5A spans 11 contiguous C++ classes/modules immediately preceding the core `FelonyChase`/`FelonyGetaway` implementation (Band 5B/5C):

1. **Three `Engine` singleton slots resolved (`confirmed-static`):**
   - `Engine+0x6DC` -> `dsf_TrafficEventsManager *` (`traffic_events_manager`, read by `0x007F1600`, `0x007F1DA0`, `0x007F2040`, `0x007F2140`).
   - `Engine+0x6F0` -> `dsf_Garages *` (`garages_manager`, slot `0x1BC`, 0x1C0 bytes; read by Lua `Garages.SetRewards`/`SetMoneyBags` and `GarageSelectScreen_PopulateJumpList`).
   - `Engine+0x6F8` -> `dsf_RoadSpawnSearchManager *` (`road_spawn_search_manager`, slot `0x1BE`, bound to `g_TrafficSettingsTable` in `0x007F9D90`, torn down via `0x007FA020`).
2. **`dsf_SelfRightVehicleList` (`Engine+0x690`, size `0x370`, vtable `0x00E2FFE8`):** 30 Hz accumulator-driven 3-state vehicle rollover FSM (`0=Upright -> 1=Flipped/Sliding -> 2=Flipped/Stopped -> Lua _G.vehicleSelfRight(gv) -> GameVehicle_SelfRight()`). Tracks up to 24 scripted vehicles via dual parallel fixed-pool intrusive lists plus 2 dedicated split-screen local player slots (`+0x350..+0x36F`). All 7 timing defaults (`+0x04..+0x1C`) match Lua `selfRightingSettings` 1-to-1.
3. **`dsf_DamageFakerVehicleList` (`Engine+0x694`, size `0x50C`, vtable `0x00E30044`):** 0.5 Hz offscreen fake-damage simulator for low-detail/traffic-mode (`sim_mode == 1`) chases. Maintains four 24-slot pool lists (victim/attacker vehicles + contact timers), applies `FUN_008cfb10() * damage_factor (+0x508, default 0.25f)` via `GameVehicle_ApplyDamage` when `dist^2 < len1^2 + len2^2 + 25.0`, and prunes wrecked vehicles (`damage >= 1.0f`).
4. **`dsf_PlayerAnalysis` (`Engine+0x6EC`, size `0x4D4`) & `dsf_PlayerAnalysisChannel` (size `0xF4`):** Complete adaptive difficulty / player skill telemetry engine feeding `FelonyChase` (channel 2), `FelonyGetaway` (channel 1), and `Race` (channel 0). Every byte of the `0xF4`-byte channel struct is recovered: 3 continuous metrics (`0=HighSpeedDriving`, `1=SafeDriving` [>5s clean @ >60 mph], `2=DrivingInAnAlley` [road flag bit 1 @ >60 mph]), 6 discrete metrics (Drift/Jump/Overtake/OvertakeOncoming/Trailer/`5=PlayerCollision`), dual-stage decay (`0.0003f` normal -> `0.0006f` after 5.0s idle), 3-role collision ignore list, and Zap pause hook (`0x007F54D0`).
5. **`dsf_Garages` (`Engine+0x6F0`, size `0x1C0`):** Full 10-garage economy & repair controller: passive Willpower income from owned garages (`state == 2`) + owned vehicle collection tiers (10% increments of `Selectable` count scanned from Lua `getVehicleStats`), Money Bags ability multipliers (ability ID 6, tiers 0..2), 45-minute (2700s) anti-AFK movement gating, and automatic garage hotspot vehicle repair (`garageRepairVehicle`).
6. **`dsf_RoadSpawnFinder` (`0x007F7040–0x007F9C90`):** Stack-allocated 5-lane (`stride 0x16C`, `lane_count` at `+0x71C`) road-clearance spawn solver shared by `FelonyVehicleSpawnManager` (`0x00801B60`/`0x008020D0`) and traffic event spawners. Projects nearby vehicles onto lane intervals, sorts endpoints using an inlined MSVC Dinkumware introsort (`0x007F9090..0x007F9C90`), merges free gaps (`> 5.0m`), claims forward/backward spawn transforms (`>= 1.5*len + 2.0 + 0.4*speed`), and traverses adjacent road/junction graph segments via `g_RoadNetworkSegmentTable` (`0x016DA834`, stride `0x34`).
7. **Supporting Race & Ambient Subsystems:** `dsf_TrafficFelony` (`0x007F1240–0x007F1710`), `dsf_TrafficEventSpawner` / `dsf_TrafficEventLocationSpawner` (15 Hz delivery-van/event proximity spawner, 350–450m Manhattan XZ ring), `dsf_RaceCheckpointList` (32 inline `0x5C`-byte entries), `dsf_CheckpointRecord` (lateral +/-35m raycast gate + segment-plane crossing test), and `dsf_AbandonedVehicles` (`Engine+0x6E8`, 50 vehicles + 70 runtime props, role `0x0B`).

## Recovered Struct Layouts & State Machines

### `dsf_SelfRightVehicleList` (`Engine+0x690`, size `0x370`)

```c
typedef struct dsf_SelfRightPlayerSlot { /* 0x10 bytes */
    dsf_GameVehicle *vehicle;    /* +0x00 */
    float            timestamp;  /* +0x04 (FLT_MAX when idle) */
    int32_t          state;      /* +0x08 (0=upright, 1=flipped_sliding, 2=flipped_stopped) */
    bool8_t          pad_flag;   /* +0x0C */
} dsf_SelfRightPlayerSlot;

typedef struct dsf_SelfRightVehicleList { /* 0x370 bytes, vtable 0x00E2FFE8 */
    ptr32_t vftable;             /* +0x00 */
    float   timeout_sliding;     /* +0x04 default 1.5f */
    float   timeout_stopped;     /* +0x08 default 1.0f */
    float   pre_flash_time;      /* +0x0C default 2.0f */
    float   pre_flash_period;    /* +0x10 default 0.2f */
    float   post_flash_time;     /* +0x14 default 2.0f */
    float   post_flash_period;   /* +0x18 default 0.1f */
    float   retry_delay;         /* +0x1C default 2.0f */
    bool8_t enabled;             /* +0x20 default 1 */
    float   tick_accum;          /* +0x24 fires Tick30Hz at >= 0.033333335f */
    /* +0x28..+0x15B: 24-slot fixed-pool list of dsf_GameVehicle* (sentinel +0x154) */
    /* +0x15C..+0x34F: 24-slot parallel pool list of 20B {prev, next, time, state, one_shot} (sentinel +0x348) */
    dsf_SelfRightPlayerSlot player_slots[2]; /* +0x350..+0x36F */
} dsf_SelfRightVehicleList;
```

### `dsf_PlayerAnalysis` (`Engine+0x6EC`, size `0x4D4`) & `dsf_PlayerAnalysisChannel` (size `0xF4`)

```c
typedef struct dsf_PlayerAnalysisChannel { /* 0xF4 bytes */
    uint8_t continuous_weights[0x48]; /* +0x00 KeyedMap16 cap 3: 0=HighSpeed, 1=SafeDriving, 2=Alley */
    uint8_t discrete_weights[0x78];   /* +0x48 KeyedMap16 cap 6: 0..4=Stunts/Overtakes, 5=Collision */
    float   decay_rate;               /* +0xC0 default 0.0003f */
    float   no_score_decay_rate;      /* +0xC4 default 0.0006f */
    float   score;                    /* +0xC8 clamped [0.0f, 1.0f] */
    float   time_since_score;         /* +0xCC seconds without scoring */
    bool8_t scored_this_tick;         /* +0xD0 */
    float   no_score_delay;           /* +0xD4 default 5.0f */
    bool8_t enabled;                  /* +0xD8 */
    float   above_soft_cap_decay;     /* +0xDC default 0.0003f */
    int32_t ignored_vehicle_roles[3]; /* +0xE0 */
    int32_t ignored_role_count;       /* +0xEC */
    float   positive_gain_scale;      /* +0xF0 default 1.0f */
} dsf_PlayerAnalysisChannel;

typedef struct dsf_PlayerAnalysis { /* 0x4D4 bytes */
    bool8_t debug_graphics_enabled;   /* +0x00 */
    bool8_t is_zapping_paused;        /* +0x01 */
    ptr32_t self_ptr;                 /* +0x04 */
    uint8_t safe_driving_tracker[0xB0]; /* +0x08 two 0x58B KeyedMap16s (timers + outputs) */
    float   high_speed_tracker;       /* +0xB8 */
    float   alley_driving_tracker;    /* +0xBC */
    /* +0xC0..+0x4D3: 4-slot fixed-pool map of 0x100B channel nodes (sentinel +0x4CC) */
} dsf_PlayerAnalysis;
```

### `dsf_Garages` (`Engine+0x6F0`, size `0x1C0`) & `dsf_RoadSpawnFinder` (`0x720+` bytes)

- **`dsf_Garages` (`0x1C0` bytes):** `entries[10]` (`+0x000`, stride `0x24`: `vec4 position`, `garage_id`, `ownership_state`, `stay_timer`, `repair_cooldown`, `price`), `garage_count` (`+0x168`), timing/reward rates (`+0x16C..+0x17C`), Money Bags multipliers (`+0x180..+0x188`), mode/flags/AFK/accumulators (`+0x18C..+0x1B4`), `total_selectable_vehicles` (`+0x1B8`) and reciprocal (`+0x1BC`).
- **`dsf_RoadSpawnFinder`:** `lanes[5]` (`+0x000`, stride `0x16C`: road/lane/junction pointers `+0x00..+0x0F`, `direction` `+0x10`, `src_direction` `+0x14`, `segment_kind` `+0x18`, `events[40]` `+0x1C..+0x15B`, `event_count` `+0x15C`, `range_min_s` `+0x160`, `range_max_s` `+0x164`, `total_length` `+0x168`), `lane_count` (`+0x71C`).

## Exhaustive 155-Function Index

### 1. TrafficFelony Ambient Chase/Getaway Event (`0x007F1240–0x007F1C50`, 9 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 1 | `0x007F1240` | `0x3F1240` | 426 | `TrafficFelony_TriggerFromEvent` | `__thiscall` | Promotes a TrafficFelony ambient traffic event into either a Lua getaway or chase |
| 2 | `0x007F1550` | `0x3F1550` | 42 | `TrafficFelony_Construct` | `__thiscall` | Constructor for dsf_TrafficFelony |
| 3 | `0x007F1580` | `0x3F1580` | 22 | `TrafficFelony_CheckAbort` | `__thiscall` | Lightweight abort check on TrafficFelony: calls FUN_007f1180(); if nonzero, invokes FUN_007ee790() to tear down/abort the traffic event. |
| 4 | `0x007F15A0` | `0x3F15A0` | 96 | `TrafficFelony_IsExcludedModelId` | `__cdecl` | Predicate passed to IntrusiveList12_FindIf (0x007F1BC0) and IntrusiveList12_RemoveCopyIf (0x007F1C00) from TrafficFelony_SelectRandomEvaderModel (0x007F1600) |
| 5 | `0x007F1600` | `0x3F1600` | 265 | `TrafficFelony_SelectRandomEvaderModel` | `__thiscall` | Selects a random eligible evader vehicle model ID for a TrafficFelony event |
| 6 | `0x007F1710` | `0x3F1710` | 425 | `TrafficFelony_ActivateEvaderAI` | `__thiscall` | Activates AI evasion behavior on this->evader_vehicle (+0x1B8) |
| 7 | `0x007F1BC0` | `0x3F1BC0` | 54 | `IntrusiveList12_FindIf` | `__cdecl` | STL-style std::find_if over 12-byte intrusive doubly-linked list nodes ({prev +0, next +4, int32 value +8}) |
| 8 | `0x007F1C00` | `0x3F1C00` | 73 | `IntrusiveList12_RemoveCopyIf` | `__cdecl` | STL-style std::remove_copy_if over 12-byte intrusive doubly-linked list nodes ({prev +0, next +4, int32 value +8}) |
| 9 | `0x007F1C50` | `0x3F1C50` | 109 | `TrafficEvent_CopyVehiclesToPoolList` | `__thiscall` | Copies up to 10 vehicle pointers from this intrusive list (sentinel +0x24, head +0x28) into destination fixed-pool intrusive list out_pool_list (freelist hea... |

### 2. TrafficEventSpawner & Fixed-Location Event Spawner (`0x007F1D20–0x007F2140`, 8 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 10 | `0x007F1D20` | `0x3F1D20` | 7 | `TrafficEventSpawner_ResetVtable` | `__thiscall` | Base destructor vtable reset stub setting *this = &PTR_LAB_00e2ff0c (TrafficEventSpawnerBase vtable) |
| 11 | `0x007F1DA0` | `0x3F1DA0` | 158 | `TrafficEventSpawner_SelectWeightedEventType` | `__thiscall` | Weighted random selection of a traffic event type ID from the intrusive weighted-entry list at +0x98/+0x9C (node +0x08 = event_type_id, +0x0C = float weight,... |
| 12 | `0x007F1E50` | `0x3F1E50` | 123 | `TrafficEventSpawner_SpawnAndRegisterEvent` | `__thiscall` | Creates a traffic event instance via FUN_007ee6e0 and invokes its virtual vt+0x0C(spawn_ctx) trigger/spawn method |
| 13 | `0x007F1ED0` | `0x3F1ED0` | 132 | `TrafficEventSpawner_Construct` | `__thiscall` | Constructor for dsf_TrafficEventSpawner |
| 14 | `0x007F2040` | `0x3F2040` | 97 | `TrafficEventSpawner_RegisterActiveEvent` | `__thiscall` | Stores event_obj in this->active_event (+0x1C), registers it with Engine->traffic_events_manager (+0x6DC) via FUN_007ed2b0, applies enabled/flag byte (+0x28)... |
| 15 | `0x007F20B0` | `0x3F20B0` | 7 | `TrafficEventLocationSpawner_ResetVtable` | `__thiscall` | Base destructor vtable reset stub setting *this = &PTR_LAB_00e2ff0c (TrafficEventSpawnerBase vtable) |
| 16 | `0x007F20C0` | `0x3F20C0` | 113 | `TrafficEventLocationSpawner_Construct` | `__thiscall` | Constructor for dsf_TrafficEventLocationSpawner (used by TrafficEventsManager.AddDeliveryVanAtLocation) |
| 17 | `0x007F2140` | `0x3F2140` | 204 | `TrafficEventLocationSpawner_Update` | `__thiscall` | 15 Hz update tick for fixed-location traffic events (e.g. delivery vans) |

### 3. SelfRightVehicleList (`Engine+0x690`, `0x007F22C0–0x007F2E00`, 15 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 18 | `0x007F22C0` | `0x3F22C0` | 349 | `SelfRightVehicleList_IsVehicleStopped` | `__cdecl` | Returns true (1) iff vehicle linear speed squared <= 4.0f (2.0 m/s, via GameVehicle_GetVelocity) AND angular velocity squared <= 0.125f (0x3E000000, via Game... |
| 19 | `0x007F2450` | `0x3F2450` | 47 | `SelfRightVehicleList_RegisterAllDeletionListeners` | `__thiscall` | Walks the tracked vehicle intrusive list (+0x154/+0x158) and registers this as a deletion listener on each vehicle via GameVehicle_RegisterDeletionListener. |
| 20 | `0x007F2480` | `0x3F2480` | 103 | `SelfRightVehicleList_DetachPlayerSlot` | `__thiscall` | Detaches and clears player self-right slot local_player_idx (0 or 1) at this + 0x350 + idx*0x10 |
| 21 | `0x007F25B0` | `0x3F25B0` | 131 | `SelfRightVehicleList_UnregisterAndClearLists` | `__thiscall` | Unregisters deletion listeners for all vehicles in the tracked list (+0x154/+0x158) and resets both parallel 24-slot fixed-pool intrusive lists (vehicles +0x... |
| 22 | `0x007F2640` | `0x3F2640` | 148 | `selfRightVehicleList_removeTableOfVehicles` | `__thiscall` | Lua native target for selfRightVehicleList.removeTableOfVehicles (per-vehicle inner call; also called by 0x007FE8F0 and 0x007F27F0) |
| 23 | `0x007F26E0` | `0x3F26E0` | 131 | `selfRightVehicleList_clear` | `__thiscall` | Lua native target for selfRightVehicleList.clear (wrapper 0x0067E8A0; also called by SelfRightVehicleList_Reset 0x007F27C0) |
| 24 | `0x007F2770` | `0x3F2770` | 77 | `SelfRightVehicleList_AttachPlayerSlot` | `__thiscall` | Called by PlayerVehicleMgr_AttachVehicle (0x007A7BF0) |
| 25 | `0x007F27C0` | `0x3F27C0` | 9 | `SelfRightVehicleList_Reset` | `__thiscall` | Called by Engine_BootstrapSubsystems (0x00536E80) immediately after constructing Engine->self_right_vehicle_list (+0x690) |
| 26 | `0x007F27D0` | `0x3F27D0` | 22 | `SelfRightVehicleList_Destruct` | `__thiscall` | Non-deleting destructor for dsf_SelfRightVehicleList |
| 27 | `0x007F27F0` | `0x3F27F0` | 186 | `selfRightVehicleList_addTableOfVehicles` | `__thiscall` | Lua native target for selfRightVehicleList.addTableOfVehicles (per-vehicle inner call; also called by 0x007FE4D0) |
| 28 | `0x007F2970` | `0x3F2970` | 536 | `SelfRightVehicleList_UpdateVehicleState` | `__thiscall` | Core 3-state vehicle self-righting FSM |
| 29 | `0x007F2B90` | `0x3F2B90` | 227 | `SelfRightVehicleList_Construct` | `__thiscall` | Constructor for dsf_SelfRightVehicleList (Engine+0x690, size 0x370) |
| 30 | `0x007F2C80` | `0x3F2C80` | 322 | `SelfRightVehicleList_Tick30Hz` | `__thiscall` | 30 Hz self-righting tick called by SelfRightVehicleList_Update (0x007F2DD0) |
| 31 | `0x007F2DD0` | `0x3F2DD0` | 47 | `SelfRightVehicleList_Update` | `__thiscall` | 120 Hz fixed-step update entry for dsf_SelfRightVehicleList |
| 32 | `0x007F2E00` | `0x3F2E00` | 42 | `SelfRightVehicleList_ScalarDeletingDestructor` | `__thiscall` | Virtual scalar deleting destructor for dsf_SelfRightVehicleList (vtable 0x00E2FFE8) |

### 4. DamageFakerVehicleList (`Engine+0x694`, `0x007F2EB0–0x007F3AF0`, 12 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 33 | `0x007F2EB0` | `0x3F2EB0` | 206 | `DamageFakerVehicleList_AreVehiclesInRange` | `__cdecl` | Tests proximity between two vehicles for fake offscreen damage |
| 34 | `0x007F2F80` | `0x3F2F80` | 87 | `DamageFakerVehicleList_RegisterAllDeletionListeners` | `__thiscall` | Walks both the victim vehicle list (+0x13C/+0x140) and attacker vehicle list (+0x3BC/+0x3C0), registering this as deletion listener on every vehicle via Game... |
| 35 | `0x007F30F0` | `0x3F30F0` | 265 | `DamageFakerVehicleList_UnregisterAndClear` | `__thiscall` | Unregisters deletion listeners on all victim (+0x13C/+0x140) and attacker (+0x3BC/+0x3C0) vehicles, then resets all four 24-slot fixed-pool intrusive lists (... |
| 36 | `0x007F3200` | `0x3F3200` | 185 | `damageFakerVehicleList_clear` | `__thiscall` | Lua native target for damageFakerVehicleList.clear (wrapper 0x00680440; also jump-thunked by 0x007F32C0) |
| 37 | `0x007F32C0` | `0x3F32C0` | 5 | `damageFakerVehicleList_clear_Thunk` | `__thiscall` | 5-byte tail-jump thunk forwarding directly to damageFakerVehicleList_clear (0x007F3200) |
| 38 | `0x007F32D0` | `0x3F32D0` | 339 | `DamageFakerVehicleList_PruneWreckedVehicles` | `__thiscall` | Walks both victim (+0x13C/+0x27C) and attacker (+0x3BC/+0x4FC) parallel vehicle/timestamp pool lists, querying GameVehicle_GetDamage() on each |
| 39 | `0x007F3430` | `0x3F3430` | 22 | `DamageFakerVehicleList_Destruct` | `__thiscall` | Non-deleting destructor for dsf_DamageFakerVehicleList |
| 40 | `0x007F3500` | `0x3F3500` | 547 | `DamageFakerVehicleList_ApplyFakeDamageForVictim` | `__thiscall` | Applies simulated collision damage between low-detail/traffic-mode (sim_mode +0x544 == 1) victim and in-range attackers |
| 41 | `0x007F3900` | `0x3F3900` | 178 | `DamageFakerVehicleList_Construct` | `__thiscall` | Constructor for dsf_DamageFakerVehicleList (Engine+0x694, size 0x50C) |
| 42 | `0x007F39C0` | `0x3F39C0` | 136 | `DamageFakerVehicleList_Tick` | `__thiscall` | 0.5 Hz tick invoked by DamageFakerVehicleList_Update (0x007F3A50) |
| 43 | `0x007F3A50` | `0x3F3A50` | 50 | `DamageFakerVehicleList_Update` | `__thiscall` | 120 Hz fixed-step update for dsf_DamageFakerVehicleList |
| 44 | `0x007F3AF0` | `0x3F3AF0` | 42 | `DamageFakerVehicleList_ScalarDeletingDestructor` | `__thiscall` | Virtual scalar deleting destructor for dsf_DamageFakerVehicleList (vtable 0x00E30044) |

### 5. RaceCheckpointList (`0x007F3B50–0x007F3D00`, 8 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 45 | `0x007F3B50` | `0x3F3B50` | 10 | `RaceCheckpointEntry_GetRouteEndDistance` | `__cdecl` | Trivial 10-byte getter returning *(float *)(entry + 0x30) (route window end distance s_max) in x87 ST0 |
| 46 | `0x007F3B60` | `0x3F3B60` | 3 | `RaceCheckpointList_NoopStub` | `__thiscall` | 3-byte no-op ret stub called by OnlineRaceManager helper FUN_007de4f0. |
| 47 | `0x007F3B70` | `0x3F3B70` | 7 | `RaceCheckpointList_GetCount` | `__thiscall` | Trivial 7-byte getter returning this->checkpoint_count (+0xB80, range 0..32) |
| 48 | `0x007F3B80` | `0x3F3B80` | 12 | `RaceCheckpointList_GetEntry` | `__thiscall` | Trivial 12-byte indexed element accessor returning &this->entries[index] (this + index * 0x5C, 32 inline entries occupying +0x000..+0xB7F) |
| 49 | `0x007F3B90` | `0x3F3B90` | 311 | `RaceCheckpointList_ComputeEntryRouteWindow` | `__thiscall` | Projects checkpoint entry onto the attached route (this->route_ptr +0xB84) via FUN_007dfe20 to obtain route distance s, then computes trigger window [s - 3.0... |
| 50 | `0x007F3CD0` | `0x3F3CD0` | 15 | `RaceCheckpointList_Clear` | `__thiscall` | Clears RaceCheckpointList by zeroing checkpoint_count (+0xB80) and route_ptr (+0xB84) |
| 51 | `0x007F3CE0` | `0x3F3CE0` | 17 | `RaceCheckpointList_Construct` | `__thiscall` | Constructor initializing checkpoint_count (+0xB80) = 0 and route_ptr (+0xB84) = NULL |
| 52 | `0x007F3D00` | `0x3F3D00` | 15 | `RaceCheckpointList_Destruct` | `__thiscall` | Destructor/teardown zeroing checkpoint_count (+0xB80) and route_ptr (+0xB84) |

### 6. CheckpointRecord Road Gate Geometry (`0x007F3D60–0x007F45B0`, 2 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 53 | `0x007F3D60` | `0x3F3D60` | 2121 | `CheckpointRecord_ComputeRoadGate` | `__thiscall` | Called by CheckpointTracker_AddCheckpoint (0x0080AFC0) to compute the road-aligned crossing gate plane and effective width for a 0x2C-byte dsf_CheckpointRecord |
| 54 | `0x007F45B0` | `0x3F45B0` | 435 | `CheckpointRecord_TestSegmentCrossing` | `__thiscall` | Called by CheckpointTracker_Update (0x0080AE10) |

### 7. AI Role-4 Handler & AbandonedVehicles (`Engine+0x6E8`, `0x007F4770–0x007F4F20`, 8 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 55 | `0x007F4770` | `0x3F4770` | 52 | `AIRole4Handler_Construct` | `__thiscall` | Installs vtable 0x00E30084 at *this and registers this as handler ID 4 on Engine+0x138 (AI vehicle manager) via FUN_0040df40(4, this). |
| 56 | `0x007F4800` | `0x3F4800` | 95 | `AbandonedVehicles_OnVehicleDeleted` | `__thiscall` | Deletion-listener callback / removal helper for dsf_AbandonedVehicles |
| 57 | `0x007F48B0` | `0x3F48B0` | 154 | `AbandonedVehicles_Construct` | `__thiscall` | Constructor for dsf_AbandonedVehicles (Engine+0x6E8) |
| 58 | `0x007F4950` | `0x3F4950` | 277 | `AbandonedVehicles_Clear` | `__thiscall` | Lua native target for AbandonedVehicles.Clear (wrapper 0x00680A40; also called by destructors 0x007F4C20 and 0x007F4F20) |
| 59 | `0x007F4A70` | `0x3F4A70` | 106 | `AbandonedVehicles_PickRandomModelId` | `__thiscall` | Queries Engine->vehicleSpecManager->vt+0x18(buf, 5) to enumerate eligible abandoned vehicle model IDs and returns a random entry via FUN_008662e0() % count, ... |
| 60 | `0x007F4C20` | `0x3F4C20` | 70 | `AbandonedVehicles_Destruct` | `__thiscall` | Non-deleting destructor for dsf_AbandonedVehicles |
| 61 | `0x007F4C70` | `0x3F4C70` | 614 | `AbandonedVehicles_SpawnVehicle` | `__thiscall` | Spawns one abandoned vehicle (backing AbandonedVehicles.Spawn) |
| 62 | `0x007F4F20` | `0x3F4F20` | 90 | `AbandonedVehicles_ScalarDeletingDestructor` | `__thiscall` | Virtual scalar deleting destructor for dsf_AbandonedVehicles |

### 8. PlayerAnalysis & Continuous Driving Trackers (`Engine+0x6EC`, `0x007F4F80–0x007F63A0`, 49 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 63 | `0x007F4F80` | `0x3F4F80` | 43 | `PlayerAnalysisChannel_Reset` | `__thiscall` | Resets dynamic state of a single PlayerAnalysis channel: score (+0xC8) = 0.0f, time_since_score (+0xCC) = 0.0f, scored_this_tick (+0xD0) = 0, positive_gain_s... |
| 64 | `0x007F4FB0` | `0x3F4FB0` | 13 | `PlayerAnalysisChannel_SetEnable` | `__thiscall` | Trivial 13-byte setter storing enabled at this->enabled (+0xD8) |
| 65 | `0x007F5020` | `0x3F5020` | 17 | `PlayerAnalysisChannel_SetPositiveGainScale` | `__thiscall` | Trivial 17-byte setter storing scale at this->positive_gain_scale (+0xF0) |
| 66 | `0x007F50A0` | `0x3F50A0` | 153 | `PlayerAnalysisChannel_TickDecay` | `__thiscall` | Per-120Hz-tick decay step for a PlayerAnalysisChannel |
| 67 | `0x007F5140` | `0x3F5140` | 72 | `PlayerAnalysisChannel_AddIgnoredVehicleRole` | `__thiscall` | Appends vehicle_role to the 3-slot inline array ignored_vehicle_roles (+0xE0, count +0xEC) if not already present |
| 68 | `0x007F5190` | `0x3F5190` | 89 | `PlayerAnalysisChannel_RemoveIgnoredVehicleRole` | `__thiscall` | Removes vehicle_role from ignored_vehicle_roles (+0xE0, count +0xEC), shifting trailing elements down by one slot. |
| 69 | `0x007F51F0` | `0x3F51F0` | 58 | `PlayerAnalysisChannel_IsVehicleRoleIgnored` | `__thiscall` | Linearly scans ignored_vehicle_roles (+0xE0, count +0xEC) and returns true (1) if vehicle_role is in the ignored set |
| 70 | `0x007F5230` | `0x3F5230` | 86 | `PlayerAnalysisChannel_AddDiscreteScore` | `__thiscall` | Applies a discrete driving event score (metric_id 0..5: Drift/Jump/Overtake/OvertakeOncoming/Trailer/PlayerCollision) to this channel |
| 71 | `0x007F5290` | `0x3F5290` | 83 | `PlayerAnalysisChannel_AddContinuousScore` | `__thiscall` | Applies a continuous per-frame metric score (metric_id 0=HighSpeedDriving, 1=SafeDriving, 2=DrivingInAnAlley) to this channel |
| 72 | `0x007F5330` | `0x3F5330` | 88 | `PlayerAnalysisChannel_InitDefaultWeights` | `__thiscall` | Populates all 6 discrete metric weights (keys 0..5 via FUN_0067da60) and all 3 continuous metric weights (keys 0..2 via 0x007F5440) with default weight 1.0f ... |
| 73 | `0x007F5390` | `0x3F5390` | 170 | `PlayerAnalysisChannel_Construct` | `__thiscall` | Constructor for 0xF4-byte dsf_PlayerAnalysisChannel |
| 74 | `0x007F5440` | `0x3F5440` | 109 | `KeyedMap16Cap3_GetOrInsert` | `__thiscall` | Operator[] lookup-or-insert on a 3-inline-node sorted KeyedMap16 (sentinel at +0x3C/+0x40, node key +0x08, float value +0x0C) |
| 75 | `0x007F54D0` | `0x3F54D0` | 22 | `PlayerAnalysis_SetZapPaused` | `__thiscall` | Called by ZapTransition_OnArriveLevel0 (0x007C4B70) and ZapTransition_OnLevelChanged (0x007C4480) |
| 76 | `0x007F5540` | `0x3F5540` | 62 | `PlayerAnalysis_BroadcastDiscreteScore` | `__thiscall` | Broadcasts a discrete event score (Drift, Jump, Overtake, etc.) to every enabled channel in the channel map (+0x4CC/+0x4D0) via PlayerAnalysisChannel_AddDisc... |
| 77 | `0x007F5580` | `0x3F5580` | 345 | `PlayerAnalysis_Update` | `__thiscall` | 120 Hz fixed-step update for dsf_PlayerAnalysis (Engine+0x6EC) |
| 78 | `0x007F56E0` | `0x3F56E0` | 64 | `PlayerAnalysis_InitDefaultChannels` | `__thiscall` | Pre-populates all 4 PlayerAnalysis channels (IDs 0..3: 0=Race, 1=Getaway, 2=Chase, 3=Mission/Extra) in the channel map (+0xC0..+0x4D3) by constructing a defa... |
| 79 | `0x007F5720` | `0x3F5720` | 64 | `PlayerAnalysis_AddChannelDiscreteScore` | `__thiscall` | Looks up channel_id via PlayerAnalysis_GetOrCreateChannel (0x007F5FA0); if channel->enabled (+0xD8) != 0, applies discrete metric_id delta via PlayerAnalysis... |
| 80 | `0x007F57F0` | `0x3F57F0` | 403 | `PlayerAnalysis_OnVehicleCollision` | `__thiscall` | Collision callback (called by FUN_008d9a90) penalizing PlayerAnalysis channels via discrete metric 5 (PlayerCollision) and resetting SafeDrivingTracker timers |
| 81 | `0x007F59C0` | `0x3F59C0` | 31 | `PlayerAnalysis_SetEnable` | `__thiscall` | Lua native target for PlayerAnalysis.SetEnable (wrapper 0x006817D0; also called by FelonyChase/FelonyGetaway/RaceManager) |
| 82 | `0x007F59E0` | `0x3F59E0` | 25 | `PlayerAnalysis_GetScore` | `__thiscall` | Returns normalized player skill score [0.0f..1.0f] at channel->score (+0xC8) in x87 ST0 for channel_id (e.g. 1=Getaway in FelonyGetaway_BuildChaserDrivingPar... |
| 83 | `0x007F5A00` | `0x3F5A00` | 26 | `PlayerAnalysis_Reset_or_ResetAll` | `__thiscall` | Lua native target for PlayerAnalysis.Reset and PlayerAnalysis.ResetAll (wrappers 0x00681880/0x00681900; also called by FelonyChase_OnCatchupWindowEnd 0x007FE... |
| 84 | `0x007F5A50` | `0x3F5A50` | 31 | `PlayerAnalysis_AddIgnoredVehicleRole` | `__thiscall` | Looks up channel_id via 0x007F5FA0 and adds vehicle_role to its ignored collision roles via PlayerAnalysisChannel_AddIgnoredVehicleRole (0x007F5140). |
| 85 | `0x007F5A70` | `0x3F5A70` | 31 | `PlayerAnalysis_RemoveIgnoredVehicleRole` | `__thiscall` | Looks up channel_id via 0x007F5FA0 and removes vehicle_role from its ignored collision roles via PlayerAnalysisChannel_RemoveIgnoredVehicleRole (0x007F5190) |
| 86 | `0x007F5A90` | `0x3F5A90` | 34 | `PlayerAnalysis_SetPositiveGainScale` | `__thiscall` | Looks up channel_id via 0x007F5FA0 and sets positive_gain_scale (+0xF0) via PlayerAnalysisChannel_SetPositiveGainScale (0x007F5020) |
| 87 | `0x007F5AC0` | `0x3F5AC0` | 100 | `PlayerAnalysis_Construct` | `__thiscall` | Constructor for dsf_PlayerAnalysis (Engine+0x6EC, size 0x4D4) |
| 88 | `0x007F5B30` | `0x3F5B30` | 54 | `PoolList_TruncateTailNodes` | `__thiscall` | Unlinks and returns in_ECX[2] trailing nodes starting from *in_ECX[1] back to the fixed-pool freelist at *in_ECX[0], updating freelist count (+4) and active ... |
| 89 | `0x007F5B70` | `0x3F5B70` | 161 | `KeyedMap16Cap3_CopyConstruct` | `__thiscall` | Copy constructor for 3-inline-node KeyedMap16 (sentinel +0x3C/+0x40, total 0x48 bytes) |
| 90 | `0x007F5C20` | `0x3F5C20` | 161 | `KeyedMap16Cap6_CopyConstruct` | `__thiscall` | Copy constructor for 6-inline-node KeyedMap16 (sentinel +0x6C/+0x70, total 0x78 bytes) |
| 91 | `0x007F5CD0` | `0x3F5CD0` | 145 | `KeyedMap16_AssignRange` | `__thiscall` | Deep-copies 16-byte {prev, next, key, val} nodes from [first, last) before sentinel into this pool list, then invokes PoolList_TruncateTailNodes (0x007F5B30)... |
| 92 | `0x007F5D70` | `0x3F5D70` | 252 | `PlayerAnalysisChannel_Assign` | `__thiscall` | Copy-assignment operator for 0xF4-byte dsf_PlayerAnalysisChannel |
| 93 | `0x007F5E70` | `0x3F5E70` | 189 | `PlayerAnalysisChannel_CopyConstruct` | `__thiscall` | Copy constructor for 0xF4-byte dsf_PlayerAnalysisChannel |
| 94 | `0x007F5F30` | `0x3F5F30` | 98 | `PlayerAnalysisChannelPool_AllocNode` | `__thiscall` | Allocates one 0x100-byte map node ({prev +0, next +4, int32 channel_id +8, dsf_PlayerAnalysisChannel value +0x0C}) from the 4-slot pool (+0xC0..+0x4CB), copy... |
| 95 | `0x007F5FA0` | `0x3F5FA0` | 121 | `PlayerAnalysis_GetOrCreateChannel` | `__thiscall` | Operator[] lookup-or-insert on PlayerAnalysis channel map (+0xC0..+0x4D3) |
| 96 | `0x007F6050` | `0x3F6050` | 10 | `DrivingInAnAlleyTracker_Construct` | `__thiscall` | Constructor for 4-byte DrivingInAnAlleyTracker (embedded at PlayerAnalysis+0xBC): zeroes *this = 0.0f. |
| 97 | `0x007F6060` | `0x3F6060` | 6 | `DrivingInAnAlleyTracker_GetMetricId` | `__thiscall` | Constant getter returning continuous metric ID 2 (DrivingInAnAlley) |
| 98 | `0x007F6070` | `0x3F6070` | 3 | `DrivingInAnAlleyTracker_GetScore` | `__thiscall` | 3-byte getter returning *this (float score delta) in x87 ST0 |
| 99 | `0x007F6080` | `0x3F6080` | 107 | `DrivingInAnAlleyTracker_Update` | `__thiscall` | Per-tick evaluator for continuous metric 2 (DrivingInAnAlley) |
| 100 | `0x007F60F0` | `0x3F60F0` | 6 | `SafeDrivingTracker_GetMetricId` | `__thiscall` | Constant getter returning continuous metric ID 1 (SafeDriving) |
| 101 | `0x007F6100` | `0x3F6100` | 15 | `SafeDrivingTracker_GetChannelScore` | `__thiscall` | Returns the per-channel SafeDriving score float in x87 ST0 by looking up channel_id in the score map via KeyedMap16Cap4_GetOrInsert (0x007F6300). |
| 102 | `0x007F6110` | `0x3F6110` | 46 | `SafeDrivingTracker_ResetChannelByStackArg` | `__thiscall` | Resets both the duration timer map (+0x00) and score output map (+0x58) entries for channel_id to 0.0f via 0x007F6300. |
| 103 | `0x007F6140` | `0x3F6140` | 66 | `SafeDrivingTracker_ResetAll` | `__thiscall` | Resets both timer and score entries to 0.0f for all 4 channels (0..3) via 0x007F6300 |
| 104 | `0x007F6190` | `0x3F6190` | 54 | `SafeDrivingTracker_ResetChannel` | `__thiscall` | Resets both timer and score entries for channel_id to 0.0f via 0x007F6300 |
| 105 | `0x007F61D0` | `0x3F61D0` | 108 | `SafeDrivingTracker_Construct` | `__thiscall` | Constructor for 0xB0-byte dsf_SafeDrivingTracker (embedded at PlayerAnalysis+0x08) |
| 106 | `0x007F6240` | `0x3F6240` | 178 | `SafeDrivingTracker_Update` | `__thiscall` | 120 Hz evaluator for continuous metric 1 (SafeDriving) |
| 107 | `0x007F6300` | `0x3F6300` | 109 | `KeyedMap16Cap4_GetOrInsert` | `__thiscall` | Operator[] lookup-or-insert on a 4-inline-node sorted KeyedMap16 (sentinel at +0x4C/+0x50, total 0x58 bytes) |
| 108 | `0x007F6370` | `0x3F6370` | 10 | `HighSpeedDrivingTracker_Construct` | `__thiscall` | Constructor for 4-byte HighSpeedDrivingTracker (embedded at PlayerAnalysis+0xB8): zeroes *this = 0.0f. |
| 109 | `0x007F6380` | `0x3F6380` | 3 | `HighSpeedDrivingTracker_GetScore` | `__thiscall` | 3-byte getter returning *this (float score delta) in x87 ST0 |
| 110 | `0x007F6390` | `0x3F6390` | 3 | `HighSpeedDrivingTracker_GetMetricId` | `__thiscall` | Constant getter returning continuous metric ID 0 (HighSpeedDriving) |
| 111 | `0x007F63A0` | `0x3F63A0` | 59 | `HighSpeedDrivingTracker_Update` | `__thiscall` | Per-tick evaluator for continuous metric 0 (HighSpeedDriving) |

### 9. Garages Manager (`Engine+0x6F0`, `0x007F63E0–0x007F6C40`, 16 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 112 | `0x007F63E0` | `0x3F63E0` | 45 | `Garages_SetRewards` | `__thiscall` | Native setter for Lua Garages.SetRewards (called from wrapper FUN_006820d0 on Engine+0x6F0) |
| 113 | `0x007F6410` | `0x3F6410` | 45 | `Garages_SetMoneyBags` | `__thiscall` | Native setter for Lua Garages.SetMoneyBags (called from wrapper FUN_006821b0 on Engine+0x6F0) |
| 114 | `0x007F6440` | `0x3F6440` | 166 | `Garages_CountSelectableVehicles` | `__thiscall` | Called during Garages_Construct (0x007F6830) |
| 115 | `0x007F6510` | `0x3F6510` | 43 | `Garages_InvokeRepairCallback` | `__cdecl` | Invokes Lua global callback _G.garageRepairVehicle() via lua_getfield + FUN_005e4760(L, 0, 0, 1) |
| 116 | `0x007F65C0` | `0x3F65C0` | 7 | `Garages_GetCount` | `__thiscall` | Trivial 7-byte getter returning this->garage_count (+0x168, max 10) |
| 117 | `0x007F65D0` | `0x3F65D0` | 72 | `Garages_ResetTimers` | `__thiscall` | Resets stay_in_garage_timer (+0x18) = 0 and repair_cooldown_timer (+0x1C) = repair_cooldown_duration (+0x170) across all garage entries (+0x000, stride 0x24,... |
| 118 | `0x007F6650` | `0x3F6650` | 86 | `Garages_CanRepairVehicle` | `__thiscall` | Returns true (1) iff garage->ownership_state (+0x14) == 2 (owned), repair_cooldown_timer (+0x1C) >= repair_cooldown_duration (+0x170) OR <= stay_in_garage_ti... |
| 119 | `0x007F66B0` | `0x3F66B0` | 33 | `Garages_GetOwnedCount` | `__thiscall` | Counts garage entries in +0x000..+0x167 (stride 0x24, count +0x168) with ownership_state (+0x14) == 2 (purchased/owned) |
| 120 | `0x007F66E0` | `0x3F66E0` | 5 | `Garages_Destruct_Thunk` | `__thiscall` | 5-byte tail-jump thunk to Garages_ResetTimers (0x007F65D0), invoked as non-virtual destructor of Engine->garages_manager (+0x6F0, slot 0x1BC) by FUN_00539350. |
| 121 | `0x007F66F0` | `0x3F66F0` | 131 | `Garages_AddGarage` | `__thiscall` | Appends a 0x24-byte dsf_GarageEntry to entries[garage_count] (+0x000, stride 0x24): copies vec4 position (+0x00), garage_id (+0x10), initial state (owned != ... |
| 122 | `0x007F6780` | `0x3F6780` | 43 | `Garages_GetPriceById` | `__thiscall` | Linearly searches entries[0..garage_count-1] for entry->garage_id (+0x10) == garage_id and returns entry->price (+0x20), or 0 if not found |
| 123 | `0x007F6830` | `0x3F6830` | 305 | `Garages_Construct` | `__thiscall` | Constructor for 0x1C0-byte dsf_Garages (Engine+0x6F0) |
| 124 | `0x007F6A70` | `0x3F6A70` | 135 | `Garages_AwardWillpower` | `__cdecl` | Awards passive garage Willpower: adds amount to ProfileSettings active_blob+0xA8 via ProfileSettings_SetWillpower, displays HUD toast string "ID:245879" via ... |
| 125 | `0x007F6B00` | `0x3F6B00` | 167 | `Garages_GetMoneyBagsMultiplier` | `__thiscall` | Queries Profile_TestAbilityFlag(6, tier, 1) (ability ID 6 = Money Bags) from tier 2 down to 0, returning money_bags_mult_level3 (+0x188), level2 (+0x184), le... |
| 126 | `0x007F6BB0` | `0x3F6BB0` | 131 | `Garages_CalcVehicleCollectionIncome` | `__thiscall` | Computes passive Willpower earned from owned vehicle collection over interval_sec |
| 127 | `0x007F6C40` | `0x3F6C40` | 962 | `Garages_Update` | `__thiscall` | Main update tick for dsf_Garages (Engine+0x6F0) |

### 10. RoadSpawnFinder & Lane Interval Introsort (`0x007F7040–0x007F9C90`, 24 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 128 | `0x007F7040` | `0x3F7040` | 286 | `RoadSpawnLane_ProjectPointToS` | `__thiscall` | Projects world_pos onto longitudinal distance s along a 0x16C-byte dsf_RoadSpawnLane according to segment_kind (+0x18): 0=unlaned road (FUN_009084a0, flipped... |
| 129 | `0x007F7170` | `0x3F7170` | 1 | `RoadSpawnFinder_NoopInitStub` | `__thiscall` | 1-byte empty ret stub called immediately after RoadSpawnFinder_Construct (0x007F7810) by 7 spawner callers (0x00801B60, 0x008020D0, 0x007F0AF0, 0x007F0D60, 0... |
| 130 | `0x007F7180` | `0x3F7180` | 1652 | `RoadSpawnFinder_SubtractOccupiedVehicles` | `__thiscall` | Projects every nearby vehicle (list sentinel +0x4BC/+0x4C0, skipping up to 10 vehicles in excluded_vehicles) onto all active dsf_RoadSpawnLane slots (count +... |
| 131 | `0x007F7800` | `0x3F7800` | 1 | `RoadSpawnFinder_NoopCleanupStub` | `__thiscall` | 1-byte empty ret destructor/cleanup stub called at scope exit of stack-allocated dsf_RoadSpawnFinder in all 8 spawner callers (0x00801B60, 0x008020D0, 0x007E... |
| 132 | `0x007F7810` | `0x3F7810` | 61 | `RoadSpawnFinder_Construct` | `__thiscall` | Constructor for stack-allocated dsf_RoadSpawnFinder (used by FelonyVehicleSpawnManager 0x00801B60/0x008020D0, TrafficEvent spawners, etc.) |
| 133 | `0x007F7850` | `0x3F7850` | 565 | `RoadSpawnFinder_SortAndFilterFreeIntervals` | `__thiscall` | Recomputes clean free-space intervals on every active dsf_RoadSpawnLane (0..lane_count-1) |
| 134 | `0x007F7A90` | `0x3F7A90` | 1284 | `RoadSpawnFinder_PopulateFromRoadSpan` | `__thiscall` | Populates up to 5 dsf_RoadSpawnLane entries from a 0x1C-byte dsf_RoadSpanQuery (kind 1=road segment capped to 200m, kind 2=junction connecting two roads) |
| 135 | `0x007F7FA0` | `0x3F7FA0` | 2711 | `RoadSpawnFinder_AdvanceToAdjacentSegment` | `__thiscall` | Advances the road spawn search to the next (search_dir==1) or previous (search_dir==2) connected road or junction segment across all 4 segment_kind cases (0=... |
| 136 | `0x007F8A50` | `0x3F8A50` | 730 | `RoadSpawnFinder_ClaimForwardSlot` | `__thiscall` | Searches all active lanes forward for the earliest free interval of length >= vehicle_len*1.5 + 2.0 + vehicle_speed*0.4 (breaking ties randomly via FUN_00866... |
| 137 | `0x007F8D30` | `0x3F8D30` | 750 | `RoadSpawnFinder_ClaimBackwardSlot` | `__thiscall` | Searches all active lanes backward (from highest s downward) for the latest free interval of length >= vehicle_len*1.5 + 2.0 + vehicle_speed*0.4 (breaking ti... |
| 138 | `0x007F9030` | `0x3F9030` | 81 | `RoadSpawnFinder_FindSpawnTransform` | `__thiscall` | Dispatcher selecting RoadSpawnFinder_ClaimForwardSlot (0x007F8A50) when search_dir == 1 or RoadSpawnFinder_ClaimBackwardSlot (0x007F8D30) when search_dir == ... |
| 139 | `0x007F9090` | `0x3F9090` | 126 | `LaneIntervalSort_PushHeap` | `__cdecl` | MSVC Dinkumware std::_Push_heap helper for 8-byte dsf_LaneIntervalEvent {float s, int32 type}, sifting up under lexicographical (s, type) max-heap order |
| 140 | `0x007F9110` | `0x3F9110` | 63 | `Pair8_CopyBackward` | `__cdecl` | MSVC Dinkumware std::_Copy_backward helper copying 8-byte elements backward from [first, last) ending at dest_end |
| 141 | `0x007F9150` | `0x3F9150` | 422 | `RoadSpawnLane_EvaluateWorldMatrix` | `__thiscall` | Evaluates a 4x4 world transform matrix at longitudinal distance s along dsf_RoadSpawnLane across all 4 segment_kind cases: 0=unlaned road (FUN_00908360, reve... |
| 142 | `0x007F9310` | `0x3F9310` | 209 | `LaneIntervalSort_Median3` | `__cdecl` | MSVC Dinkumware std::_Med3 sorting three 8-byte dsf_LaneIntervalEvent elements in place by (s, type) |
| 143 | `0x007F93F0` | `0x3F93F0` | 146 | `LaneIntervalSort_AdjustHeap` | `__cdecl` | MSVC Dinkumware std::_Adjust_heap sifting down a hole in a max-heap of 8-byte dsf_LaneIntervalEvent elements and completing via LaneIntervalSort_PushHeap (0x... |
| 144 | `0x007F9490` | `0x3F9490` | 667 | `RoadSpanQuery_ComputeCentroid` | `__thiscall` | Computes an approximate 4D world-space centroid for a dsf_RoadSpanQuery (for spatial vehicle lookup radius) |
| 145 | `0x007F9730` | `0x3F9730` | 143 | `LaneIntervalSort_MedianOfNine` | `__cdecl` | MSVC Dinkumware std::_Median pivot selector: computes Tukey ninther (4 calls to LaneIntervalSort_Median3 0x007F9310) when count > 40, else single Median3. |
| 146 | `0x007F97C0` | `0x3F97C0` | 63 | `LaneIntervalSort_MakeHeap` | `__cdecl` | MSVC Dinkumware std::_Make_heap building a max-heap over [first, last) of 8-byte dsf_LaneIntervalEvent elements via bottom-up LaneIntervalSort_AdjustHeap (0x... |
| 147 | `0x007F9810` | `0x3F9810` | 659 | `LaneIntervalSort_UnguardedPartition` | `__cdecl` | MSVC Dinkumware std::_Unguarded_partition performing 3-way Dutch-flag partitioning of 8-byte dsf_LaneIntervalEvent elements around the pivot chosen by LaneIn... |
| 148 | `0x007F9AC0` | `0x3F9AC0` | 203 | `LaneIntervalSort_InsertionSort` | `__cdecl` | MSVC Dinkumware std::_Insertion_sort sorting small runs (<= 32 elements) of 8-byte dsf_LaneIntervalEvent by (s, type), using Pair8_CopyBackward (0x007F9110) ... |
| 149 | `0x007F9BA0` | `0x3F9BA0` | 129 | `RoadSpawnLane_Copy` | `__thiscall` | Copies a 0x16C-byte dsf_RoadSpawnLane: header dwords 0..6 (+0x00..+0x1B), event_count (+0x15C), active event_count*8 bytes via _memcpy, and footer floats ran... |
| 150 | `0x007F9C30` | `0x3F9C30` | 94 | `LaneIntervalSort_SortHeap` | `__cdecl` | MSVC Dinkumware std::_Sort_heap repeatedly extracting max elements from heap [first, last) and restoring via LaneIntervalSort_AdjustHeap (0x007F93F0). |
| 151 | `0x007F9C90` | `0x3F9C90` | 242 | `LaneIntervalSort_Introsort` | `__cdecl` | MSVC Dinkumware std::_Sort (introsort) for 8-byte dsf_LaneIntervalEvent {float s, int32 type} |

### 11. RoadSpawnSearchManager (`Engine+0x6F8`) & Centroid Helpers (`0x007F9D90–0x007FA020`, 4 functions)

| # | VA | RVA | Size | Name | CC | Summary |
|---:|---|---|---:|---|---|---|
| 152 | `0x007F9D90` | `0x3F9D90` | 8 | `RoadSpawnSearchManager_Construct` | `__thiscall` | Constructor/initializer for Engine+0x6F8 (service slot 0x1BE, called by Engine_BootstrapSubsystems 0x00536E80) |
| 153 | `0x007F9DA0` | `0x3F9DA0` | 580 | `RoadSegment_ComputeSpanCentroid` | `__cdecl` | Samples 4D positions along road_segment from s_start to s_end via FUN_009081f0 at ~50m intervals and writes the averaged centroid into out_pos (for tiny span... |
| 154 | `0x007F9FF0` | `0x3F9FF0` | 40 | `RoadSpan_ComputeCentroid` | `__cdecl` | Thin wrapper unpacking {road_segment, s_start, s_end} from span[0..2] and calling RoadSegment_ComputeSpanCentroid (0x007F9DA0) |
| 155 | `0x007FA020` | `0x3FA020` | 1 | `RoadSpawnSearchManager_Destruct` | `__thiscall` | 1-byte empty non-virtual destructor stub for Engine+0x6F8 (service slot 0x1BE), invoked via FUN_005392d0(0x1be) during Engine teardown (FUN_00538b00). |

## Newly Proven Globals & Vtables

| VA | RVA | Section | Name | Type | Notes |
|---|---|---|---|---|---|
| `0x0143A12C` | `0x103A12C` | `.data` | `g_GaragesUpdateMaxDt` | `float` | Function-local static constant (0.2f) in Garages_Update (0x007F6C40) clamping frame dt spikes to 0.0f. |
| `0x0143A130` | `0x103A130` | `.data` | `g_GaragesUpdateMaxDtInitGuard` | `uint32_t` | MSVC one-time initialization guard (bit 0) for g_GaragesUpdateMaxDt (0x0143A12C) in Garages_Update (0x007F6C40). |
| `0x016DA834` | `0x12DA834` | `.data` | `g_RoadNetworkSegmentTable` | `void *` | Global base pointer to 0x34-byte road network segment table indexed by (link_word & 0x7FFF) in RoadSpawnFinder_AdvanceToAdjacentSegment (0x007F7FA0). |
| `0x00DDD4F0` | `0x9DD4F0` | `.rdata` | `g_LuaFmt_IntArg` | `const char *` | CallLuaFunction format string passed for integer argument in Garages_AwardWillpower ("garageAwardedWillpower", 0x007F6A70). |
| `0x00DDDF1C` | `0x9DDF1C` | `.rdata` | `g_LuaFmt_BoolReturn` | `const char *` | CallLuaFunction format string passed for boolean return value in Garages_Update ("garageCanAwardWillpower", 0x007F6C40) and other Lua boolean queries. |
| `0x00E2FEA8` | `0xA2FEA8` | `.rdata` | `g_TrafficFelony_Vftable` | `void *[]` | Primary vtable for dsf_TrafficFelony installed at +0x00 by TrafficFelony_Construct (0x007F1550). |
| `0x00E2FED8` | `0xA2FED8` | `.rdata` | `g_TrafficFelony_Interface04_Vftable` | `void *[]` | Secondary interface vtable for dsf_TrafficFelony installed at +0x04 by TrafficFelony_Construct (0x007F1550). |
| `0x00E2FDA0` | `0xA2FDA0` | `.rdata` | `g_TrafficFelony_Interface08_Vftable` | `void *[]` | Tertiary interface vtable for dsf_TrafficFelony installed at +0x08 by TrafficFelony_Construct (0x007F1550). |
| `0x00E2FF0C` | `0xA2FF0C` | `.rdata` | `g_TrafficEventSpawnerBase_Vftable` | `void *[]` | Base vtable for TrafficEventSpawner / TrafficEventLocationSpawner restored during destruction (0x007F1D20, 0x007F20B0). |
| `0x00E2FF24` | `0xA2FF24` | `.rdata` | `g_TrafficEventSpawner_Vftable` | `void *[]` | Primary vtable for dsf_TrafficEventSpawner installed by TrafficEventSpawner_Construct (0x007F1ED0). |
| `0x00E2FF8C` | `0xA2FF8C` | `.rdata` | `g_TrafficEventLocationSpawner_Vftable` | `void *[]` | Primary vtable for dsf_TrafficEventLocationSpawner installed by TrafficEventLocationSpawner_Construct (0x007F20C0). |
| `0x00E2FFE8` | `0xA2FFE8` | `.rdata` | `g_SelfRightVehicleList_Vftable` | `void *[]` | Primary vtable for dsf_SelfRightVehicleList (Engine+0x690) installed by SelfRightVehicleList_Construct (0x007F2B90). |
| `0x00E30044` | `0xA30044` | `.rdata` | `g_DamageFakerVehicleList_Vftable` | `void *[]` | Primary vtable for dsf_DamageFakerVehicleList (Engine+0x694) installed by DamageFakerVehicleList_Construct (0x007F3900). |
| `0x00E30084` | `0xA30084` | `.rdata` | `g_AIRole4Handler_Vftable` | `void *[]` | Vtable for AI role-4 handler installed by AIRole4Handler_Construct (0x007F4770). |
| `0x00E300C0` | `0xA300C0` | `.rdata` | `g_AbandonedVehicles_Vftable` | `void *[]` | Primary vtable for dsf_AbandonedVehicles (Engine+0x6E8) installed at +0x00 by AbandonedVehicles_Construct (0x007F48B0). |
| `0x00E300B8` | `0xA300B8` | `.rdata` | `g_AbandonedVehicles_DeletionListener_Vftable` | `void *[]` | Deletion-listener interface vtable for dsf_AbandonedVehicles installed at +0x04 by AbandonedVehicles_Construct (0x007F48B0). |


---

# Campaign C — Band 5B Exhaustive Analysis Report (`0x007FA050`–`0x0080AE10`)

**Target:** `Driver.exe` (PC 1.04, ImageBase `0x00400000`)  
**Scope:** 100% static closure of all **233 functions** across `work/band5/felony_part3.c` (77), `work/band5/felony_part4.c` (78), and `work/band5/felony_part5.c` (78).  
**Machine-readable findings:** `work/band5/b5b_findings.json`

## 1. Executive Summary

- **Functions closed (`confirmed-static`):** **233 / 233** (100% match to `b5_3_vas.txt` + `b5_4_vas.txt` + `b5_5_vas.txt`; every RVA verified `rva == va - 0x00400000`).
- **Struct fields documented:** **141** across 17 structures (including complete byte layouts for `dsf_FelonyChase`, `dsf_FelonyGetaway`, `dsf_FelonyRandomScaledTimer`, `dsf_FelonyVehicleSpawnManager`, `dsf_PatrollingVehicleSpawner`, `dsf_PatrollingVehicleTracker`, `dsf_SuspiciousVehicleManager`, and `dsf_ParkedVehicleRenderer`).
- **Globals & vtables documented:** **32** (HUD flashing palettes, road-graph base `0x016DA834`, blacklisted roads, patroller min-separation squared `62500.0f`, and all 14 subsystem vtables).
- **Audit A3-011 RESOLVED (`dsf_FelonyScaledTimer` size `0x14` vs `0x18`):** Conclusively proven **`sizeof(dsf_FelonyScaledTimer) == 0x14`**. The unreferenced 4-byte slot immediately after `+0x13` in all 3 embedded instances (`FelonyChase+0x490`, `FelonyGetaway+0x458`, `FelonyGetaway+0x478`) is `ptr32_t rng_ptr` at `+0x1C` of the enclosing **`0x20`-byte `dsf_FelonyRandomScaledTimer`** wrapper!
- **Wave 1 Lua-Unwrap Misattributions Corrected (2):**
  1. `0x00801760` (previously `Getaway_IsBeingChased`) is actually **`FelonyActiveMap_Find`** — the shared intrusive sorted-list map lookup used by *both* `FelonyChaseManager` (`0x008015D0`/`0x00801650`/`0x00801690`) and `FelonyGetawayManager` (`0x008062D0`–`0x008064B0`). The true `Getaway.IsBeingChased` method is **`0x00806380`** (`FelonyGetawayManager_IsBeingChased`).
  2. `0x00806640` (previously `PatrollingVehicleManager_Enable`) takes `void` and destroys/clears all patrolling vehicles (**`PatrollingVehicleSpawner_RemoveAllPatrollingVehicles`**). The true `Enable(bool8_t)` method is **`0x008066E0`** (`PatrollingVehicleSpawner_Enable`).
- **Bonus Bug Observed in Retail Binary:** `PatrollingVehicleTracker_CollectConnectedPatrollers` (`0x00807220`) subtracts a patroller's position from *itself* (`*(float*)(iVar5+0x74..0x80) - *(float*)(iVar5+0x74..0x80)`), always evaluating Euclidean distance squared as `0.0f` before testing road connectivity `0x00806F10`.

## 2. Resolution of Audit A3-011 (`dsf_FelonyScaledTimer` = `0x14` vs `0x18`)

Audit A3-011 flagged that all three embedded `dsf_FelonyScaledTimer` instances (`FelonyChase+0x47C`, `FelonyGetaway+0x444`, `FelonyGetaway+0x464`) had an unreferenced 4-byte slot immediately following `+0x13` (`+0x490`, `+0x458`, `+0x478`), leaving `sizeof(dsf_FelonyScaledTimer)` ambiguous between `0x14` and `0x18`.

Three Band 5B functions resolve this with 100% certainty:

1. **`FelonyChase_Construct` (`0x007FE2D0`, `felony_part3.c`):** Initializes `+0x474..+0x493` as a single `0x20`-byte object and explicitly writes **`in_ECX[0x124] = in_ECX + 0x10B`** (`*(void**)(this + 0x490) = (char*)this + 0x42C`), pointing to `FelonyChase`'s embedded RNG constructed by `FUN_00866500` at `+0x42C`. Immediately at `+0x494` begins `dsf_FelonyTimer leaving_area_timer` (`0x10` bytes).
2. **`FelonyGetaway_Construct` (`0x00803090`, `felony_part4.c`):** Initializes *two* back-to-back `0x20`-byte objects at `+0x43C..+0x45B` and `+0x45C..+0x47B`, explicitly writing **`in_ECX[0x116] = in_ECX + 0x134`** (`+0x458 -> this+0x4D0`) and **`in_ECX[0x11E] = in_ECX + 0x134`** (`+0x478 -> this+0x4D0`), both pointing to `FelonyGetaway`'s embedded RNG at `+0x4D0`. Immediately at `+0x47C` begin five contiguous `0x10`-byte `dsf_FelonyTimer`s (`+0x47C`, `+0x48C`, `+0x49C`, `+0x4AC`, `+0x4BC`).
3. **`FelonyRandomScaledTimer_ResetRandom` (`0x007FD7B0`, `felony_part3.c`):** Called on `getaway + 0x43C` inside `FelonyGetaway_Update` (`0x00804530`), reads `min` (`+0x00`), `max` (`+0x04`), invokes `FUN_00866320` on the RNG pointer at `+0x1C`, clears `has_expired` (`+0x19` = `0x08 + 0x11`), sets `is_paused` (`+0x18` = `0x08 + 0x10`), and writes `duration` (`+0x08`) = `remaining` (`+0x0C`) = `min + r * (max - min)`.

| Struct | Exact Size | Field Layout |
| :--- | :---: | :--- |
| `dsf_FelonyTimer` | `0x10` | `+0x00 float duration`, `+0x04 float remaining`, `+0x08 float step_rate`, `+0x0C bool8_t is_paused`, `+0x0D bool8_t has_expired`, `+0x0E pad[2]` |
| `dsf_FelonyScaledTimer` | **`0x14`** | `+0x00 float duration`, `+0x04 float remaining`, `+0x08 float step_rate`, `+0x0C float rate_multiplier`, `+0x10 bool8_t is_paused`, `+0x11 bool8_t has_expired`, `+0x12 pad[2]` |
| `dsf_FelonyRandomScaledTimer` | **`0x20`** | `+0x00 float min_duration`, `+0x04 float max_duration`, `+0x08 dsf_FelonyScaledTimer timer` (`0x14`B), `+0x1C ptr32_t rng_ptr` (4B) |

## 3. Recovered Felony State Machines & Enums

### 3.1 Recovered Enums

- **Vehicle Roles (`GameVehicle+0x5B8`):** `0x02 = PLAYER`, `0x0B = CHASE_TARGET_AI`, `0x0C = GETAWAY_CHASER`, `0x0D = PATROLLER`, `0x0E = CHASE_PARTICIPANT`.
- **Spawn Direction (`0x00801B60` / `0x008020D0`):** `0 = AHEAD` (`0x00E30364`), `1 = SIDE` (`0x00E30388`), `2 = BEHIND` (`0x00E3037C`).
- **Getaway Chaser Tactical Maneuver (`dsf_FelonyGetawayChaser+0x08`, `0x00802A00` / `0x00802B70`):**
  - `0 = NONE`
  - `1 = RAM_BOOST` (sets `driving_params[0x31] = 1.0f`, reverts to `0.0f`)
  - `2 = HANG_BACK` (saves `driving_params[0x1D]` into `chaser+0x0C` and sets it to `0.0f`, restores on end)
  - `3 = SPECIAL_ACTION` (invokes `FUN_0040FA70(maneuver_duration_ticks * 0.008333334f)`)
- **Group Takedown Mode (`out_params[7]` in `0x00804DB0` / `0x00805120`):**
  - `1 = POLICE_NORMAL` (`disable_busting == 0`, `boost_ticks == 0`)
  - `2 = POLICE_BOOSTED` (`disable_busting == 0`, `boost_ticks != 0`, `param[0] = 2.0f`)
  - `5 = GANG_NORMAL` (`disable_busting != 0`, `boost_ticks == 0`)
  - `6 = GANG_BOOSTED` (`disable_busting != 0`, `boost_ticks != 0`, `param[0] = 2.0f`)
- **Collision Fault / Blame Mode (`0x0080A8D0`):** `0 = PLAYER_BOOST_OR_SPEED` (`0x0080A800`), `1 = HEAD_ON_OR_FASTER` (`0x0080A7A0`), `2 = FASTER` (`0x0080A760`).

### 3.2 `FelonyChase` State Machine (`0x007FF070` every 3 ticks + `0x007FF590` every 15 ticks)

| Phase / Condition | Timer / Counter | Transition & Side Effects | Lua Callback (`felony_chase.*`) |
| :--- | :--- | :--- | :--- |
| Target Wrecked | `GetDamage() >= 1.0f` | If `!is_mission_or_custom`: `profile.chase_wrecks++`, `FUN_00509720(field_0x2584+1)`; **returns 1 (END)** | `wrecked(target)` |
| Helper Phase End | `getaway_helper_ticks (+0x4D4)` -> 0 | Rebuilds driving params (switches to full-PA overrides), route preset `+0x240` | — |
| PA Catchup Window | `PlayerAnalysis(2) == 1.0` && `helper_ticks != 0` | Disables PA ch 2, loads `catchup_window_ticks (+0x4D0) = +0x20C`, route preset `+0x23C`; on 0 re-enables/resets PA ch 2 and restores `+0x238` | `PAWindowStarted(target)` |
| Chaser Respawn | `spawn_timer (+0x474)` scaled by `deficit * spawn_mult` | Calls `FelonyChase_SpawnChaser`, `deficit--`, resets random duration `[min, max]` & resumes | `chaserAdded(target, chaser)` |
| All Chasers Wrecked | `PruneWreckedChasers() == true` | If `!is_mission_or_custom`: `profile.chases_escaped++`; flushes orphan queue; **returns 1 (END)** | `allChasersWrecked(target, last)` |
| Initial Escape Lock | `cant_escape_timer (+0x4B4)` expires | Sets `can_escape (+0x4DA) = 1` | — |
| Escaping Start/Tick | `can_escape && in_sight==0 && leaving_area full` | Unpauses & ticks `escape_timer (+0x4A4)`; on expiry ignores target in `SuspiciousVehicleManager` (`0x00807B30`), `+profile+0x2630`, **returns 1 (END)** | `escapingStarted(target, time)`, `escaped(target)` |
| Escaping Cancelled | `can_escape && in_sight > 0` | If `escape_timer` was running emits stopped; resets & pauses `escape_timer` | `escapingStopped(target)` |
| Leaving Area Warning | `Zap < L4 && dist_sq > +0x214 && prev <= +0x214` | Edge-triggered warning while player still within hard boundary | `leavingChaseAreaWarning(target)` |
| Leaving Area Start/Tick | `!in_chaser && (Zap >= L4 \|\| dist_sq > +0x21C)` | Starts `leaving_area_timer (+0x494)`, hides HUD, shows return arrow (`0x00800E10`), **pauses** `escape_timer`; on expiry **returns 1 (END)** | `leavingChaseAreaStarted(target, time)`, `escapingStopped`, `leftChaseArea(target)` |
| Returned to Area | `in_chaser \|\| (Zap < L4 && dist_sq <= +0x21C)` | Resets `leaving_area_timer`, restores HUD, **resumes** `escape_timer` if mid-escape (with remaining scaled time) | `leavingChaseAreaStopped(target)`, `escapingStarted` |

### 3.3 `FelonyGetaway` State Machine (`0x00804530` every 3 ticks + `0x00803D40` every 15 ticks)

| Phase / Condition | Timer / Counter | Transition & Side Effects | Lua Callback (`felony_getaway.*`) |
| :--- | :--- | :--- | :--- |
| Evader Wrecked | `GetDamage() >= 1.0f` | If `!is_mission_or_custom`: `profile.getaway_wrecks++`; **returns 1 (END)** | `wrecked(evader)` |
| Chaser Spawn Helper | `chase_helper_ticks (+0x520) != 0` | Ticks `spawn_timer (+0x43C)` scaled by `abs(min(chaser_count - req, min_clamp)) * mult`; spawns up to `maximum_num_chasers`, resets via `0x007FD7B0`; pushes `PA(1, 1.0f)` | `chaserAdded(evader, chaser)` |
| Tactical Maneuvers | `maneuver_timer (+0x45C)` | Rolls group takedown boost (`+0x51C`) or per-chaser maneuver `1/2/3` (`0x00802B70`); ticked/reverted by `0x00802B20`/`0x00802A00` | — |
| Dynamic PA Blending | Every update tick | Blends 8 chaser driving params with cubic weight `t^3` where `t = PlayerAnalysis(1)` (`0x00804E30`) | — |
| Busting Stage 1 (Delay) | `!disable_busting && in_busted_radius > 0 && speed <= +0x1C8` | Starts & ticks `busted_delay_timer (+0x49C)` | — |
| Busting Stage 2 (Active) | `busted_delay_timer` expired | Starts & ticks `busted_timer (+0x48C)`; on expiry `+profile.getaway_wrecks`, **returns 1 (END)** | `bustedStarted(evader, time)`, `busted(evader)` |
| Busting Interrupted | `disable_busting \|\| in_busted_radius==0 \|\| speed > +0x1C8` | Resets & pauses *both* `busted_delay_timer` and `busted_timer` | `bustedStopped(evader)` (if active) |
| Escaping Start/Tick | `can_escape (+0x544) && in_radius==0 && leaving_area full` | Starts & ticks `escape_timer (+0x47C)`; on expiry increments `profile+0x2598`, `FUN_00509720`, and per-vehicle-class stat `profile+0x2084[class]++`, **returns 1 (END)** | `escapingStarted(evader, time)`, `escaped(evader)` |
| Leaving Area Start/Tick | `!in_evader && (Zap >= L4 \|\| dist_sq > +0x1B8)` | Starts `leaving_area_timer (+0x4BC)`, hides HUD (`hideFelonyCounter`), **pauses both** `busted_timer` & `escape_timer`; on expiry **returns 1 (END)** | `leavingGetawayAreaStarted`, `bustedStopped`, `escapingStopped`, `leftGetawayArea` |

## 4. Standalone C11 Reconstruction Spec (`FelonyTimer` / `FelonyScaledTimer` / `FelonyChase`)

Verified with `gcc -std=c11 -Wall -Wextra -Werror`.

```c
/*
 * Standalone C11 Reconstruction Spec:
 *   - dsf_FelonyTimer              (0x10 bytes: 0x007FD7F0, 0x007FFB10)
 *   - dsf_FelonyScaledTimer        (0x14 bytes: 0x007FF070, 0x00804530 — Audit A3-011 resolved)
 *   - dsf_FelonyRandomScaledTimer  (0x20 bytes: 0x007FD7B0, 0x007FE2D0, 0x00803090)
 *   - dsf_FelonyChase state transitions (0x007FF070 + 0x007FF590 + 0x007FE700/0x007FE7C0)
 *
 * Target: Driver: San Francisco (Driver.exe PC 1.04)
 * Strictly preserves IEEE-754 float clamp-to-0 and ratio-equality (== 1.0f) semantics.
 */
#ifndef DSF_FELONY_STATE_SPEC_H
#define DSF_FELONY_STATE_SPEC_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef uint8_t  dsf_bool8_t;
typedef uint32_t dsf_ptr32_t;

/* 0x10-byte basic countdown timer (0x007FD7F0 / 0x007FFB10) */
typedef struct dsf_FelonyTimer {
    float       duration;     /* +0x00 */
    float       remaining;    /* +0x04 */
    float       step_rate;    /* +0x08 */
    dsf_bool8_t is_paused;    /* +0x0C */
    dsf_bool8_t has_expired;  /* +0x0D */
    uint8_t     _pad_0e[2];   /* +0x0E..+0x0F */
} dsf_FelonyTimer;

/* 0x14-byte rate-scaled countdown timer (Audit A3-011 resolved: exact size 0x14) */
typedef struct dsf_FelonyScaledTimer {
    float       duration;        /* +0x00 */
    float       remaining;       /* +0x04 */
    float       step_rate;       /* +0x08 */
    float       rate_multiplier; /* +0x0C */
    dsf_bool8_t is_paused;       /* +0x10 */
    dsf_bool8_t has_expired;     /* +0x11 */
    uint8_t     _pad_12[2];      /* +0x12..+0x13 */
} dsf_FelonyScaledTimer;

/* 0x20-byte randomized scaled timer (0x007FD7B0 / 0x007FE2D0 / 0x00803090) */
typedef struct dsf_FelonyRandomScaledTimer {
    float                 min_duration; /* +0x00 */
    float                 max_duration; /* +0x04 */
    dsf_FelonyScaledTimer timer;        /* +0x08..+0x1B (exact 0x14 bytes) */
    dsf_ptr32_t           rng_ptr;      /* +0x1C (points to parent RNG: +0x42C / +0x4D0) */
} dsf_FelonyRandomScaledTimer;

_Static_assert(sizeof(dsf_FelonyTimer) == 0x10, "dsf_FelonyTimer must be 0x10 bytes");
_Static_assert(sizeof(dsf_FelonyScaledTimer) == 0x14, "dsf_FelonyScaledTimer must be 0x14 bytes");
_Static_assert(sizeof(dsf_FelonyRandomScaledTimer) == 0x20, "dsf_FelonyRandomScaledTimer must be 0x20 bytes");
_Static_assert(offsetof(dsf_FelonyRandomScaledTimer, timer) == 0x08, "embedded timer at +0x08");
_Static_assert(offsetof(dsf_FelonyRandomScaledTimer, rng_ptr) == 0x1C, "rng_ptr at +0x1C");

/* Exact match to FelonyTimer_IsFull (0x007FD7F0) */
static inline bool dsf_felony_timer_is_full(const dsf_FelonyTimer *t) {
    return (t->remaining / t->duration) == 1.0f;
}

/* Exact match to FelonyTimer_Tick (0x007FFB10) */
static inline void dsf_felony_timer_tick(dsf_FelonyTimer *t) {
    if (!t->is_paused) {
        float rem = t->remaining - t->step_rate;
        if (rem < 0.0f) {
            rem = 0.0f;
        }
        t->remaining = rem;
        if (rem == 0.0f) {
            t->has_expired = 1u;
        }
    }
}

/* Exact match to inline reset-and-pause pattern in 0x007FF070 / 0x007FF590 / 0x00804530 */
static inline void dsf_felony_timer_reset_paused(dsf_FelonyTimer *t) {
    t->has_expired = 0u;
    t->remaining   = t->duration;
    t->is_paused   = 1u;
}

/* Exact match to inline scaled timer advance in 0x007FF070 (+0x47C) & 0x00804530 (+0x444/+0x464) */
static inline void dsf_felony_scaled_timer_tick(dsf_FelonyScaledTimer *t, float multiplier) {
    t->rate_multiplier = multiplier;
    if (!t->is_paused) {
        float rem = t->remaining - (t->rate_multiplier * t->step_rate);
        if (rem < 0.0f) {
            rem = 0.0f;
        }
        t->remaining = rem;
        if (rem == 0.0f) {
            t->has_expired = 1u;
        }
    }
}

/* Exact match to FelonyRandomScaledTimer_ResetRandom (0x007FD7B0) */
static inline void dsf_felony_random_scaled_timer_reset(
    dsf_FelonyRandomScaledTimer *rt,
    float unit_rand_0_1,
    bool auto_resume)
{
    float d = unit_rand_0_1 * (rt->max_duration - rt->min_duration) + rt->min_duration;
    rt->timer.has_expired = 0u;
    rt->timer.is_paused   = auto_resume ? 0u : 1u;
    rt->timer.duration    = d;
    rt->timer.remaining   = d;
}

/* FelonyChase termination outcomes (return 1 paths in 0x007FF070 & 0x007FF590) */
typedef enum dsf_FelonyChaseResult {
    DSF_CHASE_CONTINUE             = 0,
    DSF_CHASE_END_TARGET_WRECKED   = 1, /* Lua: wrecked              (0x007FF070) */
    DSF_CHASE_END_CHASERS_WRECKED  = 2, /* Lua: allChasersWrecked    (0x007FF070) */
    DSF_CHASE_END_TARGET_ESCAPED   = 3, /* Lua: escaped              (0x007FF070) */
    DSF_CHASE_END_LEFT_CHASE_AREA  = 4  /* Lua: leftChaseArea        (0x007FF590) */
} dsf_FelonyChaseResult;

/* Event bitmask emitted during a single FelonyChase simulation or area tick */
enum dsf_FelonyChaseEvents {
    DSF_CHASE_EVT_PA_WINDOW_STARTED      = 1u << 0,
    DSF_CHASE_EVT_PA_WINDOW_ENDED        = 1u << 1,
    DSF_CHASE_EVT_HELPER_ENDED           = 1u << 2,
    DSF_CHASE_EVT_SPAWN_CHASER           = 1u << 3,
    DSF_CHASE_EVT_ESCAPING_STARTED       = 1u << 4,
    DSF_CHASE_EVT_ESCAPING_STOPPED       = 1u << 5,
    DSF_CHASE_EVT_LEAVING_AREA_WARNING   = 1u << 6,
    DSF_CHASE_EVT_LEAVING_AREA_STARTED   = 1u << 7,
    DSF_CHASE_EVT_LEAVING_AREA_STOPPED   = 1u << 8
};

/* Core FelonyChase state slice matching offsets +0x474..+0x4DF */
typedef struct dsf_FelonyChaseState {
    /* Settings mirrored from +0x204..+0x264 */
    float   escape_time;
    int32_t pa_catchup_duration_ticks;
    float   leaving_area_warning_dist_sq;
    float   chase_area_radius_sq;
    int32_t is_mission_or_custom;
    float   spawn_multiplier;

    /* Embedded timers (+0x474..+0x4C3) */
    dsf_FelonyRandomScaledTimer spawn_timer;        /* +0x474 */
    dsf_FelonyTimer             leaving_area_timer; /* +0x494 */
    dsf_FelonyTimer             escape_timer;       /* +0x4A4 */
    dsf_FelonyTimer             cant_escape_timer;  /* +0x4B4 */

    /* Runtime counters & flags (+0x4C4..+0x4DF) */
    float       prev_player_dist_sq;     /* +0x4C4 */
    int32_t     pending_chaser_deficit;  /* +0x4C8 */
    int32_t     active_chasers_in_sight; /* +0x4CC */
    int32_t     catchup_window_ticks;    /* +0x4D0 */
    int32_t     getaway_helper_ticks;    /* +0x4D4 */
    dsf_bool8_t can_escape;              /* +0x4DA */
} dsf_FelonyChaseState;

/* Mirrors FelonyChase_Update (0x007FF070) core state transitions */
static inline dsf_FelonyChaseResult dsf_felony_chase_step(
    dsf_FelonyChaseState *s,
    float target_damage,
    bool all_chasers_wrecked,
    int32_t chasers_in_sight,
    float player_analysis_ch2,
    float spawn_rand_0_1,
    uint32_t *out_events)
{
    uint32_t ev = 0u;

    if (target_damage >= 1.0f) {
        if (out_events) *out_events = ev;
        return DSF_CHASE_END_TARGET_WRECKED;
    }

    /* Getaway helper countdown (+0x4D4) */
    if (s->getaway_helper_ticks != 0) {
        s->getaway_helper_ticks -= 1;
        if (s->getaway_helper_ticks == 0) {
            ev |= DSF_CHASE_EVT_HELPER_ENDED;
        }
    }

    /* PlayerAnalysis catchup window (+0x4D0) */
    if (s->catchup_window_ticks == 0) {
        if (player_analysis_ch2 == 1.0f && s->getaway_helper_ticks != 0) {
            s->catchup_window_ticks = s->pa_catchup_duration_ticks;
            ev |= DSF_CHASE_EVT_PA_WINDOW_STARTED;
        }
    } else {
        s->catchup_window_ticks -= 1;
        if (s->catchup_window_ticks == 0) {
            ev |= DSF_CHASE_EVT_PA_WINDOW_ENDED;
        }
    }

    /* Scaled chaser respawn timer (+0x474..+0x493) */
    float deficit_f = (float)(uint32_t)s->pending_chaser_deficit;
    dsf_felony_scaled_timer_tick(&s->spawn_timer.timer, deficit_f * s->spawn_multiplier);
    if (s->spawn_timer.timer.has_expired) {
        ev |= DSF_CHASE_EVT_SPAWN_CHASER;
        s->pending_chaser_deficit -= 1;
        dsf_felony_random_scaled_timer_reset(&s->spawn_timer, spawn_rand_0_1, true);
    }

    if (all_chasers_wrecked) {
        if (out_events) *out_events = ev;
        return DSF_CHASE_END_CHASERS_WRECKED;
    }

    s->active_chasers_in_sight = chasers_in_sight;

    /* Initial grace timer (+0x4B4) gates can_escape (+0x4DA) */
    dsf_felony_timer_tick(&s->cant_escape_timer);
    if (s->cant_escape_timer.has_expired) {
        s->can_escape = 1u;
    }

    /* Escape state machine (+0x4A4, gated on leaving_area_timer being full) */
    if (s->can_escape) {
        if (s->active_chasers_in_sight == 0) {
            if (dsf_felony_timer_is_full(&s->leaving_area_timer)) {
                if (dsf_felony_timer_is_full(&s->escape_timer)) {
                    s->escape_timer.is_paused = 0u;
                    ev |= DSF_CHASE_EVT_ESCAPING_STARTED;
                }
                dsf_felony_timer_tick(&s->escape_timer);
                if (s->escape_timer.has_expired) {
                    if (out_events) *out_events = ev;
                    return DSF_CHASE_END_TARGET_ESCAPED;
                }
            }
        } else {
            if (!dsf_felony_timer_is_full(&s->escape_timer)) {
                ev |= DSF_CHASE_EVT_ESCAPING_STOPPED;
            }
            dsf_felony_timer_reset_paused(&s->escape_timer);
        }
    }

    if (out_events) *out_events = ev;
    return DSF_CHASE_CONTINUE;
}

/* Mirrors FelonyChase_UpdateArea (0x007FF590) boundary & timer-pause transitions */
static inline dsf_FelonyChaseResult dsf_felony_chase_area_step(
    dsf_FelonyChaseState *s,
    float player_dist_sq,
    int32_t requested_zap_level,
    int32_t zap_level_four,
    bool player_in_any_chaser,
    uint32_t *out_events)
{
    uint32_t ev = 0u;
    if (s->is_mission_or_custom != 0) {
        if (out_events) *out_events = ev;
        return DSF_CHASE_CONTINUE;
    }

    if (requested_zap_level < zap_level_four &&
        player_dist_sq > s->leaving_area_warning_dist_sq &&
        s->prev_player_dist_sq <= s->leaving_area_warning_dist_sq)
    {
        ev |= DSF_CHASE_EVT_LEAVING_AREA_WARNING;
    }

    bool outside = (!player_in_any_chaser) &&
                   (requested_zap_level >= zap_level_four ||
                    player_dist_sq > s->chase_area_radius_sq);

    if (outside) {
        if (dsf_felony_timer_is_full(&s->leaving_area_timer)) {
            s->leaving_area_timer.is_paused = 0u;
            ev |= DSF_CHASE_EVT_LEAVING_AREA_STARTED;
            if (!dsf_felony_timer_is_full(&s->escape_timer)) {
                s->escape_timer.is_paused = 1u;
                ev |= DSF_CHASE_EVT_ESCAPING_STOPPED;
            }
        }
        dsf_felony_timer_tick(&s->leaving_area_timer);
        if (s->leaving_area_timer.has_expired) {
            if (out_events) *out_events = ev;
            return DSF_CHASE_END_LEFT_CHASE_AREA;
        }
    } else {
        if (!dsf_felony_timer_is_full(&s->leaving_area_timer)) {
            ev |= DSF_CHASE_EVT_LEAVING_AREA_STOPPED;
            if (!dsf_felony_timer_is_full(&s->escape_timer)) {
                s->escape_timer.is_paused = 0u;
                ev |= DSF_CHASE_EVT_ESCAPING_STARTED;
            }
        }
        dsf_felony_timer_reset_paused(&s->leaving_area_timer);
    }

    s->prev_player_dist_sq = player_dist_sq;
    if (out_events) *out_events = ev;
    return DSF_CHASE_CONTINUE;
}

#endif /* DSF_FELONY_STATE_SPEC_H */
```

## 5. Exhaustive 233-Function Inventory

### 1. Road-Network Spawn Candidate Search, Introsort & Scorers (Part 3: `0x007FA050`–`0x007FD4B0`) (44 functions)

| VA | RVA | Size | Canonical Name | Notes |
| :--- | :--- | ---: | :--- | :--- |
| `0x007FA050` | `0x3FA050` | 4578 | `RoadSpawnSearch_CollectCandidates` | BFS over Atlas road network (stride 0x34 at DAT_016DA834) from closest road to origin (FUN_009066E0) collecting up to 100 0x1C-byte dsf_RoadSpawnCandidate intervals (count at out+0xAF0). Tracks up to 60 visited segments, counts turns where dot(dirA,dirB) < 0.866 (30 deg), applies optional filter vt+0x04, excludes blacklisted road indices DAT_00FE7ACC/DAT_00FE7AD0 when DAT_00FE7AD4==0, and clips intervals outside 120m (14400.0f) radius around every local player via player_position (0x007A7B30) and line-circle intersection FUN_00BA73D0. |
| `0x007FB240` | `0x3FB240` | 314 | `RoadSpawnSearch_SelectBestCandidate` | Scores every 0x1C-byte candidate via scorer->vt+0x08(candidate, scored_list), sorts descending by score (+0x18) with RoadSpawnCandidate_IntroSort (0x007FBE10), copies highest-scoring candidate to out_best, and returns 1 if non-empty else 0. |
| `0x007FB380` | `0x3FB380` | 535 | `RoadSpawnSearch_SelectTopNCandidates` | Filters candidates via scorer->vt+0x04, scores via scorer->vt+0x08, sorts descending via 0x007FBE10, and copies up to scorer->max_results (+0x04) top entries into out_list (count at +0xAF0, zeroing score slot). |
| `0x007FB5A0` | `0x3FB5A0` | 116 | `RoadSpawnCandidate_PushHeap` | STL std::_Push_heap specialized for 0x1C-byte dsf_RoadSpawnCandidate, maintaining min-heap on float score (+0x18) for descending heapsort. |
| `0x007FB620` | `0x3FB620` | 58 | `RoadSpawnCandidate_CopyBackward` | STL std::_Copy_backward specialized for 0x1C-byte (7-dword) dsf_RoadSpawnCandidate elements. |
| `0x007FB660` | `0x3FB660` | 199 | `RoadSpawnCandidate_MedianOf3` | STL std::_Med3 specialized for 0x1C-byte dsf_RoadSpawnCandidate sorting descending by float score (+0x18). |
| `0x007FB730` | `0x3FB730` | 177 | `RoadSpawnCandidate_AdjustHeap` | STL std::_Adjust_heap sift-down for 0x1C-byte dsf_RoadSpawnCandidate, delegating final sift-up to RoadSpawnCandidate_PushHeap (0x007FB5A0). |
| `0x007FB7F0` | `0x3FB7F0` | 103 | `RoadSpawnCandidate_MoveBackwardWrapper` | Wrapper invoking RoadSpawnCandidate_CopyBackward (0x007FB620) and returning dest_end - (last - first) for 0x1C-byte stride. |
| `0x007FB860` | `0x3FB860` | 208 | `RoadSpawnCandidate_TukeyMedian` | STL std::_Median pivot selector for 0x1C-byte dsf_RoadSpawnCandidate: uses 9-element Tukey ninther when count > 40, else single MedianOf3 (0x007FB660). |
| `0x007FB930` | `0x3FB930` | 121 | `RoadSpawnCandidate_MakeHeap` | STL std::_Make_heap building heap over [first, last) of 0x1C-byte dsf_RoadSpawnCandidate via RoadSpawnCandidate_AdjustHeap (0x007FB730). |
| `0x007FB9B0` | `0x3FB9B0` | 724 | `RoadSpawnCandidate_UnguardedPartition` | STL std::_Unguarded_partition 3-way Dutch-national-flag partition for 0x1C-byte dsf_RoadSpawnCandidate descending by score (+0x18), writing equal-range [mid1, mid2] to out_bounds. |
| `0x007FBC90` | `0x3FBC90` | 151 | `RoadSpawnCandidate_InsertionSort` | STL std::_Insertion_sort for small (<=32) ranges of 0x1C-byte dsf_RoadSpawnCandidate descending by score (+0x18). |
| `0x007FBD60` | `0x3FBD60` | 175 | `RoadSpawnCandidate_SortHeap` | STL std::_Sort_heap repeatedly extracting root of 0x1C-byte dsf_RoadSpawnCandidate heap via RoadSpawnCandidate_AdjustHeap (0x007FB730). |
| `0x007FBE10` | `0x3FBE10` | 357 | `RoadSpawnCandidate_IntroSort` | STL std::_Sort introsort driver for 0x1C-byte dsf_RoadSpawnCandidate: partitions via 0x007FB9B0, falls back to heapsort (0x007FB930/0x007FBD60) when depth budget exhausts, finishes <=32 slices with insertion sort (0x007FBC90). |
| `0x007FBF80` | `0x3FBF80` | 7 | `RoadSpawnScorerVariantA_Destroy` | Destructor for road spawn scorer variant A (vtable 0x00E30358), resetting vtable to base 0x00E30328. Called from 0x007EF3A0, 0x007F0D60, 0x006715E0. |
| `0x007FBF90` | `0x3FBF90` | 10 | `RoadSpawnScorerVariantA_SetTargetVehicle` | Stores target vehicle pointer at this+0x08 for scorer variant A (vtable 0x00E30358). |
| `0x007FBFA0` | `0x3FBFA0` | 14 | `RoadSpawnScorerVariantA_SetTargetDistance` | Stores target spawn distance at this+0x0C for scorer variant A (vtable 0x00E30358). |
| `0x007FBFC0` | `0x3FBFC0` | 7 | `RoadSpawnScorerAhead_Destroy` | Destructor for ahead/forward direction spawn scorer (vtable 0x00E30364, direction index 0 in 0x00801B60/0x008020D0), resetting vtable to base 0x00E30328. |
| `0x007FBFD0` | `0x3FBFD0` | 10 | `RoadSpawnScorerAhead_SetTargetVehicle` | Stores target vehicle pointer at this+0x08 for ahead/forward spawn scorer (vtable 0x00E30364). |
| `0x007FBFE0` | `0x3FBFE0` | 14 | `RoadSpawnScorerAhead_SetTargetDistance` | Stores target spawn distance at this+0x0C for ahead/forward spawn scorer (vtable 0x00E30364). |
| `0x007FC010` | `0x3FC010` | 7 | `RoadSpawnScorerVariantC_Destroy` | Destructor for road spawn scorer variant C (vtable 0x00E30370, called by 0x006717F0), resetting vtable to base 0x00E30328. |
| `0x007FC020` | `0x3FC020` | 10 | `RoadSpawnScorerVariantC_SetTargetVehicle` | Stores target vehicle pointer at this+0x08 for scorer variant C (vtable 0x00E30370). |
| `0x007FC030` | `0x3FC030` | 14 | `RoadSpawnScorerVariantC_SetTargetDistance` | Stores target spawn distance at this+0x0C for scorer variant C (vtable 0x00E30370). |
| `0x007FC050` | `0x3FC050` | 7 | `RoadSpawnScorerBehind_Destroy` | Destructor for behind/backward direction spawn scorer (vtable 0x00E3037C, direction index 2 in 0x00801B60/0x008020D0), resetting vtable to base 0x00E30328. |
| `0x007FC060` | `0x3FC060` | 10 | `RoadSpawnScorerBehind_SetTargetVehicle` | Stores target vehicle pointer at this+0x08 for behind/backward spawn scorer (vtable 0x00E3037C). |
| `0x007FC070` | `0x3FC070` | 14 | `RoadSpawnScorerBehind_SetTargetDistance` | Stores target spawn distance at this+0x0C for behind/backward spawn scorer (vtable 0x00E3037C). |
| `0x007FC0A0` | `0x3FC0A0` | 543 | `RoadSpawnRingScorer_Construct` | Constructs multi-point ring spawn scorer (vtable 0x00E30334): sets max_results (+0x04) = slot_count and initializes 10 0x1C-byte best-candidate slots at +0xC4..+0x1DB with direction sentinel 2 at entry+0x10. |
| `0x007FC2C0` | `0x3FC2C0` | 7 | `RoadSpawnRingScorer_Destroy` | Destructor for RoadSpawnRingScorer (vtable 0x00E30334), resetting vtable to base 0x00E30328. |
| `0x007FC2E0` | `0x3FC2E0` | 7 | `RoadSpawnScorerSide_Destroy` | Destructor for side/flanking direction spawn scorer (vtable 0x00E30388, direction index 1 in 0x00801B60/0x008020D0), resetting vtable to base 0x00E30328. |
| `0x007FC2F0` | `0x3FC2F0` | 10 | `RoadSpawnScorerSide_SetTargetVehicle` | Stores target vehicle pointer at this+0x08 for side/flanking spawn scorer (vtable 0x00E30388). |
| `0x007FC300` | `0x3FC300` | 14 | `RoadSpawnScorerSide_SetTargetDistance` | Stores target spawn distance at this+0x0C for side/flanking spawn scorer (vtable 0x00E30388). |
| `0x007FC580` | `0x3FC580` | 70 | `RoadSpawnRandomScorer_Construct` | Constructs randomized road spawn scorer (vtable 0x00E3034C): sets max_results (+0x04), initializes embedded RNG via FUN_00866500, and seeds it with QueryPerformanceCounter via framework_seed. |
| `0x007FC5D0` | `0x3FC5D0` | 7 | `RoadSpawnRandomScorer_Destroy` | Destructor for RoadSpawnRandomScorer (vtable 0x00E3034C), resetting vtable to base 0x00E30328. |
| `0x007FC5E0` | `0x3FC5E0` | 25 | `RoadSpawnRandomScorer_SetParams` | Stores two configuration dwords at this+0x08 and this+0x0C on RoadSpawnRandomScorer. |
| `0x007FC660` | `0x3FC660` | 36 | `RoadSpawnScorerVariantA_Construct` | Constructs road spawn scorer variant A (vtable 0x00E30358): max_results=1, target_vehicle=NULL, target_distance=100.0f (0x42C80000). |
| `0x007FC690` | `0x3FC690` | 36 | `RoadSpawnScorerAhead_Construct` | Constructs ahead/forward direction spawn scorer (vtable 0x00E30364): max_results=1, target_vehicle=NULL, target_distance=100.0f (0x42C80000). |
| `0x007FC6C0` | `0x3FC6C0` | 36 | `RoadSpawnScorerVariantC_Construct` | Constructs road spawn scorer variant C (vtable 0x00E30370): max_results=1, target_vehicle=NULL, target_distance=100.0f (0x42C80000). |
| `0x007FC6F0` | `0x3FC6F0` | 36 | `RoadSpawnScorerBehind_Construct` | Constructs behind/backward direction spawn scorer (vtable 0x00E3037C): max_results=1, target_vehicle=NULL, target_distance=100.0f (0x42C80000). |
| `0x007FC720` | `0x3FC720` | 544 | `RoadSpawnRingScorer_BuildTargetRing` | Generates N = this->slot_count (+0x04) evenly spaced world target points at angle step 2*pi/N (optionally shifted by +2*pi/N when half_step_offset!=0) around (cx,cy,cz,cw) at radius into this+0x24 (stride 0x10). |
| `0x007FC940` | `0x3FC940` | 36 | `RoadSpawnScorerSide_Construct` | Constructs side/flanking direction spawn scorer (vtable 0x00E30388): max_results=1, target_vehicle=NULL, target_distance=100.0f (0x42C80000). |
| `0x007FD090` | `0x3FD090` | 178 | `RoadSpawnRingScorer_ComputeInverseDistA` | Evaluates candidate midpoint position via FUN_007F9FF0 and returns 1.0f / euclidean_dist_4d (or 1.0f if dist == 0.0f). Used by 0x007FD150. |
| `0x007FD150` | `0x3FD150` | 350 | `RoadSpawnRingScorer_ScoreExclusive` | Virtual vt+0x08 ring scorer (exclusive variant): finds nearest target point in this+0x24 via 0x007FD090; if score <= slot best (+0xDC+slot*0x1C) returns 0.0f, else zeroes displaced candidate's score in scored_list, claims slot at +0xC4+slot*0x1C, and returns score. |
| `0x007FD3F0` | `0x3FD3F0` | 178 | `RoadSpawnRingScorer_ComputeInverseDistB` | Identical inverse-distance scorer (1.0f / dist, 1.0f if dist == 0) used by non-exclusive ring scorer 0x007FD4B0. |
| `0x007FD4B0` | `0x3FD4B0` | 317 | `RoadSpawnRingScorer_ScoreNonExclusive` | Virtual vt+0x08 ring scorer (non-exclusive variant): finds nearest target point in this+0x24 via 0x007FD3F0; if score > slot best, displaces previous candidate in scored_list and updates slot, but always returns computed score. |

### 2. Felony Bootstrap, Record Queue & Timer Primitives (Part 3: `0x007FD650`–`0x007FD850`, `0x007FFB10`) (8 functions)

| VA | RVA | Size | Canonical Name | Notes |
| :--- | :--- | ---: | :--- | :--- |
| `0x007FD650` | `0x3FD650` | 1 | `FelonySystem_InitStub` | 1-byte no-op ret called during Engine_BootstrapSubsystems (0x00536E80). |
| `0x007FD670` | `0x3FD670` | 54 | `FelonyEventRecordList_FindByKeyPair` | Linearly scans fixed array of 0x5C-byte (23-dword) records (count at this+0xB80, max 32) matching entry[0]==key0 && entry[1]==key1. Called by 0x0070C720. |
| `0x007FD720` | `0x3FD720` | 82 | `FelonyEventRecordList_Push` | Appends a 0x5C-byte record at this + count*0x5C (count at +0xB80), copying 5 header dwords, byte-length dword at +0x58, and inline payload at +0x14 via _memcpy_s, then increments count. |
| `0x007FD7B0` | `0x3FD7B0` | 50 | `FelonyRandomScaledTimer_ResetRandom` | AUDIT A3-011 PROOF: Draws uniform random duration in [min_duration (+0x00), max_duration (+0x04)] via RNG at this+0x1C (FUN_00866320), clears has_expired (+0x19), sets is_paused (+0x18)=1, and writes duration (+0x08) = remaining (+0x0C) = rand_dur. Proves 0x20-byte dsf_FelonyRandomScaledTimer wrapping 0x14-byte dsf_FelonyScaledTimer (+0x08..+0x1B) + 4B rng_ptr (+0x1C). |
| `0x007FD7F0` | `0x3FD7F0` | 31 | `FelonyTimer_IsFull` | Returns 1 if remaining (+0x04) / duration (+0x00) == 1.0f (timer untouched/at full duration), else 0. |
| `0x007FD810` | `0x3FD810` | 30 | `FelonyChase_SetSettings` | Copies 0x9D dwords (0x274 bytes) of chase settings into this+0x20..+0x293 and immediately pushes updated params to active AI via FelonyChase_ApplySettingsToActiveAI (0x007FFCA0). |
| `0x007FD830` | `0x3FD830` | 4 | `FelonyChase_GetSettings` | Returns pointer to embedded chase settings block at this+0x20. |
| `0x007FD850` | `0x3FD850` | 3 | `FelonyChase_GetTargetVehiclePtr` | 3-byte identity getter returning &this->target_vehicle (+0x00). Called by FelonyChaseManager_IsTargetVehicle (0x00801020). |

### 3. `dsf_FelonyChase` Core, AI, HUD & `dsf_FelonyChaseManager` (Parts 3–4: `0x007FD8C0`–`0x008017C0`) (53 functions)

| VA | RVA | Size | Canonical Name | Notes |
| :--- | :--- | ---: | :--- | :--- |
| `0x007FD8C0` | `0x3FD8C0` | 500 | `FelonyChase_FindClosestAIChaser` | Iterates chasers[0..chaser_count-1] (+0x294, stride 0x24), filters is_ai_chaser (+0x09) != 0, computes horizontal XZ squared distance to target_vehicle (+0x00) via GameVehicle_GetWorldMatrix and FUN_004085D0, writes closest chaser (or NULL) to *out_vehicle. |
| `0x007FDAC0` | `0x3FDAC0` | 79 | `FelonyChase_ActivatePendingAI` | Deferred AI activation pass: calls FelonyChase_CreateTargetAI (0x007FFFF0) if getaway_ai_agent (+0x04)==NULL && ai_pending (+0x08)!=0, and FelonyChase_CreateChaserAI (0x007FFDF0) for every chaser where ai_agent (+0x04)==NULL && ai_active (+0x0C)!=0. |
| `0x007FDB10` | `0x3FDB10` | 134 | `FelonyChase_PromoteChaserToAI` | Finds vehicle in chasers (+0x294), sets is_ai_chaser (+0x09)=1, assigns vehicle role 0xE and physics priority 6, applies chaser collision/softness settings (+0x288/+0x228), activates chaser AI (0x00800170) and HUD markers (0x008006B0). |
| `0x007FDBA0` | `0x3FDBA0` | 576 | `FelonyChase_UpdateChaserVisibility` | Computes horizontal XZ squared distance from each chaser to target_vehicle against radius_sq (+0x200), updating chaser->in_sight (+0x08) and *out_in_sight_count. Emits Lua felony_chase.triggerCopLostAudio when a player-driven chaser (!is_ai_chaser) transitions out of sight while other chasers remain in sight. |
| `0x007FDED0` | `0x3FDED0` | 429 | `FelonyChase_AddChaser` | Appends undamaged (damage < 1.0) vehicle as 0x24-byte dsf_FelonyChaseChaser into chasers[10] (+0x294, count +0x3FC). Marks is_ai_chaser=0 if vehicle_role==2 (player), else sets role 0xE / priority 6. Emits Lua felony_chase.chaserAdded, enables siren/lights unless disable_sirens_flag (+0x1C8)!=0, and activates AI + HUD for AI chasers. |
| `0x007FE080` | `0x3FE080` | 197 | `FelonyChase_RemoveChaserInternal` | Turns off chaser siren/lights (if !disable_sirens_flag), emits Lua felony_chase.chaserRemoved, and for AI chasers resets softness/flags, deactivates AI (0x007FFFB0), destroys HUD markers (0x00800AC0), and pushes vehicle onto orphan_queue (+0x400, count +0x428). |
| `0x007FE150` | `0x3FE150` | 136 | `FelonyChase_AddChaserList` | Batch-adds unique vehicles from fixed list (count at list[10]) up to chaser cap 10 via FelonyChase_AddChaser (0x007FDED0), decrementing pending_chaser_deficit (+0x4C8) and clamping it to [0, 10]. |
| `0x007FE1E0` | `0x3FE1E0` | 222 | `FelonyChase_PruneWreckedChasers` | Scans chasers (+0x294) for damage >= 1.0: invokes FelonyChase_RemoveChaserInternal (0x007FE080), sets is_wrecked (+0x0A)=1, records *out_last_wrecked, compacts out non-AI wrecked chasers, and returns true iff wrecked_count == initial_chaser_count (all chasers wrecked). |
| `0x007FE2D0` | `0x3FE2D0` | 405 | `FelonyChase_Construct` | Constructs dsf_FelonyChase (0x4E0 bytes): clears target slot/handles (-1), inits settings (+0x20) via FUN_006834F0, zeroes chaser/orphan counts, initializes RNG at +0x42C (FUN_00866500 + QPC seed), initializes 0x20-byte dsf_FelonyRandomScaledTimer at +0x474 (setting rng_ptr +0x490 = this+0x42C, resolving Audit A3-011), initializes 3 0x10-byte dsf_FelonyTimers (+0x494/+0x4A4/+0x4B4), clears state/HUD flags (+0x4C4..+0x4DF), and disables SuspiciousVehicleManager. |
| `0x007FE470` | `0x3FE470` | 80 | `FelonyChase_CountActiveAIChasers` | Returns 0 if is_mission_or_custom (+0x220) == 1, otherwise counts chasers in +0x294 that currently have a non-NULL ai_agent (+0x04). |
| `0x007FE4D0` | `0x3FE4D0` | 244 | `FelonyChase_SetTargetVehicle` | Binds target getaway vehicle at this+0x00: sets role 0xE, configures health/softness (+0x22C/+0x228), adds to selfRightVehicleList (0x007F27F0), registers with 0x007ADC70, enables damage flag (+0x28C), activates target AI (0x00800190) and creates target HUD markers (0x008001E0). |
| `0x007FE5D0` | `0x3FE5D0` | 220 | `FelonyChase_FlushOrphanQueue` | Drains orphan_queue (+0x400, count +0x428) FIFO, resolving each vehicle's SNV via SNVMgr_FindByGameVehicle (0x007A5560) and handing it to Engine->orphanage_manager->vt+0x04. |
| `0x007FE6B0` | `0x3FE6B0` | 67 | `FelonyChase_SpawnChaser` | Spawns a replacement AI chase chaser around target_vehicle (+0x00) using settings (+0x20) via FelonyVehicleSpawnMgr_SpawnChaseChaser (0x008020D0) and adds it via FelonyChase_AddChaser (0x007FDED0). |
| `0x007FE700` | `0x3FE700` | 186 | `FelonyChase_OnCatchupWindowStart` | Triggered when PlayerAnalysis channel 2 reaches 1.0 during getaway helper phase: disables PlayerAnalysis ch 2, loads catchup_window_ticks (+0x4D0) from settings (+0x20C), rebuilds getaway driving params (0x007FFBF0), switches non-scripted AI route preset to +0x23C, and emits Lua felony_chase.PAWindowStarted. |
| `0x007FE7C0` | `0x3FE7C0` | 139 | `FelonyChase_OnCatchupWindowEnd` | Triggered when catchup_window_ticks (+0x4D0) reaches 0: re-enables and resets PlayerAnalysis channel 2, rebuilds normal getaway driving params (0x007FFBF0), and restores normal AI route preset (+0x238) if not on a scripted route. |
| `0x007FE890` | `0x3FE890` | 87 | `FelonyChase_IsPlayerInAnyChaser` | Returns 1 if local player 0 or 1's zapController->attached_vehicle_380 matches any chaser's game_vehicle in this+0x294, else 0. |
| `0x007FE8F0` | `0x3FE8F0` | 419 | `FelonyChase_End` | Idempotent chase teardown (guarded by is_active +0x4DF): stops PlayerAnalysis ch 2, re-enables SuspiciousVehicleManager (0x00808530) and PatrollingVehicleSpawner (0x008066E0), removes leaving-area arrow and HUD, removes all chasers via 0x007FE080, cleans up target AI/selfRight/registration, emits Lua felony_chase.ended, flushes orphan queue, and resets chaser_count=0. |
| `0x007FF070` | `0x3FF070` | 1302 | `FelonyChase_Update` | Core FelonyChase tick (called every 3 sim ticks by FelonyChaseManager_Update). Checks target wrecked (>=1.0 -> Lua wrecked, +chase_wrecks, return 1), activates pending AI, ticks getaway_helper_ticks (+0x4D4) and catchup_window_ticks (+0x4D0) with PlayerAnalysis ch 2, ticks scaled spawn_timer (+0x47C, rate = pending_chaser_deficit * spawn_mult) to spawn replacement chasers and reset random interval [min,max], prunes wrecked chasers (-> Lua allChasersWrecked, +chases_escaped, return 1), updates chaser visibility (+0x4CC), ticks cant_escape_timer (+0x4B4 -> can_escape +0x4DA), and manages escape_timer (+0x4A4, gated on leaving_area_timer full -> Lua escapingStarted/escapingStopped/escaped, ignores target in SuspiciousVehicleManager, +profile+0x2630, return 1). |
| `0x007FF590` | `0x3FF590` | 1255 | `FelonyChase_UpdateArea` | Chase area boundary monitor (called every 15 ticks when is_mission_or_custom==0). Computes player-to-target distance squared; emits leavingChaseAreaWarning on crossing +0x214 while ZapLevel < g_ZapLevel_Four (0x00F2DD7C). If player is not in any chaser and (ZapLevel >= g_ZapLevel_Four \|\| dist_sq > +0x21C), starts/ticks leaving_area_timer (+0x494), hides chase HUD, shows return arrow (0x00800E10), pauses escape_timer (+0x4A4), and terminates chase on expiration (Lua leftChaseArea, return 1). On return inside area, resets leaving_area_timer, restores HUD, and resumes escape_timer if mid-escape. |
| `0x007FFA80` | `0x3FFA80` | 135 | `FelonyChase_ShutdownAndOrphanTarget` | Calls FelonyChase_End (0x007FE8F0); if target_vehicle still has vehicle_role==0xE, transfers it to Engine->orphanage_manager via SNVMgr_FindByGameVehicle, then clears target_vehicle=NULL. |
| `0x007FFB10` | `0x3FFB10` | 59 | `FelonyTimer_Tick` | Advances 0x10-byte countdown timer when is_paused (+0x0C) == 0: remaining = max(0.0f, remaining - step_rate); sets has_expired (+0x0D) = 1 when remaining == 0.0f. |
| `0x007FFBF0` | `0x3FFBF0` | 125 | `FelonyChase_BuildGetawayDrivingParams` | Copies base 0xD4-byte getaway driving params from this+0x20. In normal helper mode (catchup_window_ticks==0 && getaway_helper_ticks!=0), sets param[0x1B] = normal_rb_mult (+0x234) * radius (+0x1FC). During PA catchup window or post-helper mode, clears +0x2E and overrides rubberband params [0x15,0x16,0x1A..0x1D] from +0x244..+0x258. |
| `0x007FFCA0` | `0x3FFCA0` | 276 | `FelonyChase_ApplySettingsToActiveAI` | Re-applies chaser driving params (+0xF4 or global DAT_00FE8A24 when param_flag!=0) and group takedown params (+0x1CC) to all active chaser AIs, and rebuilds/applies getaway driving params and active route preset (+0x23C catchup, +0x240 post-helper, +0x238 normal) to target AI. |
| `0x007FFDC0` | `0x3FFDC0` | 48 | `FelonyChase_DeactivateTargetAI` | Clears getaway_ai_agent (+0x04) and ai_pending (+0x08) and detaches target vehicle AI via FUN_0040EDA0. |
| `0x007FFDF0` | `0x3FFDF0` | 440 | `FelonyChase_CreateChaserAI` | Ensures spatial proxy on chaser vehicle, requests AI controller (role 0xC, group 2) via FUN_0040E320/0x0040D590, constructs pursuit objective (classId 0x6A) targeting *this, enters AI state 5, applies driving params (+0xF4 or DAT_00FE8A24 if chaser->param_flag!=0) and group takedown params (+0x1CC), and optionally applies alternate softness (+0x284). |
| `0x007FFFB0` | `0x3FFFB0` | 52 | `FelonyChase_DeactivateChaserAI` | Clears chaser->ai_agent (+0x04) and chaser->ai_active (+0x0C), detaching AI via FUN_0040EDA0. |
| `0x007FFFF0` | `0x3FFFF0` | 374 | `FelonyChase_CreateTargetAI` | Ensures spatial proxy on target_vehicle (+0x00), requests AI controller (role 0xB, group 2), enters flee AI state 8 with route preset (+0x238) when has_scripted_route (+0x1F8)==0 or scripted-route state 4 with route +0x1F8, and applies FelonyChase_BuildGetawayDrivingParams (0x007FFBF0). |
| `0x00800170` | `0x400170` | 17 | `FelonyChase_ActivateChaserAI` | Sets chaser->ai_active (+0x0C) = 1 and invokes FelonyChase_CreateChaserAI (0x007FFDF0). |
| `0x00800190` | `0x400190` | 9 | `FelonyChase_ActivateTargetAI` | Sets target ai_pending (+0x08) = 1 and invokes FelonyChase_CreateTargetAI (0x007FFFF0). |
| `0x008001A0` | `0x4001A0` | 55 | `FelonyChase_ClearLeavingAreaArrow` | Clears leaving_area_arrow_active (+0x4DE) = 0, destroys 3D world arrow marker (+0x18) via FUN_008154E0, and resets handle to -1. |
| `0x008001E0` | `0x4001E0` | 876 | `FelonyChase_CreateTargetHudMarkers` | When hud_active (+0x4DD) != 0, creates target vehicle's 4 HUD markers: minimap icon (+0x0C, type 3), escape-radius ring (+0x10, type 0x6C, diameter = 2*radius), overhead 3D damage bar (+0x14, type 0x61 at height+0.5m), 3D world target arrow (+0x18, type 5), and red vehicle trail (DAT_0143A5B4). |
| `0x00800550` | `0x400550` | 209 | `FelonyChase_UpdateTargetHudMarkers` | Fades in target escape-radius ring alpha over 10 steps (fade_step +0x1C), sets ring color from DAT_0143A5EC[escape_flash_phase (+0x4D9)], and updates overhead damage bar (+0x14) from GameVehicle_GetDamage. |
| `0x00800630` | `0x400630` | 113 | `FelonyChase_DestroyTargetHudMarkers` | Destroys target HUD markers (+0x0C, +0x10, +0x14, +0x18), resets all four handles to -1, and clears target vehicle trail. |
| `0x008006B0` | `0x4006B0` | 457 | `FelonyChase_CreateChaserHudMarkers` | When hud_active (+0x4DD) != 0, creates chaser overhead 3D damage bar (chaser+0x18, type 0x61 at height+0.5m) and chaser light trail (DAT_0143A5C4). |
| `0x00800880` | `0x400880` | 563 | `FelonyChase_UpdateChaserHudMarkers` | Updates AI chaser minimap marker: switches between large in-sight icon (chaser+0x10, type 0xEF police or 3 if disable_sirens==1) and small out-of-sight dot (chaser+0x14, type 4), applies flashing palette DAT_0143A5D4/DAT_0143A5E0[phase], and updates overhead damage bar (chaser+0x18). |
| `0x00800AC0` | `0x400AC0` | 137 | `FelonyChase_DestroyChaserHudMarkers` | Destroys chaser HUD handles (+0x10, +0x14, +0x18, +0x1C), resets them to -1, and clears chaser light trail if hud_active. |
| `0x00800B50` | `0x400B50` | 434 | `FelonyChase_UpdateZapReturnArrow` | If HUD or leaving-area arrow is active: clears all chaser return arrows (+0x1C) when zap-return-arrow setting (+0x290)==0 or player is already driving a chaser; otherwise attaches blue return arrow (type 5) to the closest AI chaser returned by FelonyChase_FindClosestAIChaser (0x007FD8C0). |
| `0x00800D10` | `0x400D10` | 110 | `FelonyChase_DisableHud` | Clears hud_in_chase_area (+0x4DB) when param==0 or hud_script_enabled (+0x4DC) when param!=0; if hud_active (+0x4DD) was 1, destroys target and all chaser HUD markers and sets hud_active=0. |
| `0x00800D80` | `0x400D80` | 134 | `FelonyChase_EnableHud` | Sets hud_in_chase_area (+0x4DB) or hud_script_enabled (+0x4DC); when both are 1 and !hud_active, sets hud_active=1, resets fade steps, recreates target and AI chaser HUD markers, and updates zap return arrow. |
| `0x00800E10` | `0x400E10` | 171 | `FelonyChase_ShowLeavingAreaArrow` | Sets leaving_area_arrow_active (+0x4DE)=1, creates 3D target return arrow at this+0x18 (type 5, color DAT_0143A5A4..B0), and updates zap return arrow. |
| `0x00800EC0` | `0x400EC0` | 129 | `FelonyChase_UpdateHud` | Advances hud_flash_phase (+0x4D8, mod 3) and escape_flash_phase (+0x4D9, mod 4 when can_escape && active_chasers_in_sight==0), updates target and all chaser HUD markers, and refreshes zap return arrow. |
| `0x00800F60` | `0x400F60` | 47 | `FelonyChaseManager_UpdateHudDivider` | 6-tick divider (+0x32) iterating active chases list (+0x24 sentinel) and calling FelonyChase_UpdateHud (0x00800EC0). Called from 0x00762F50. |
| `0x00801020` | `0x401020` | 53 | `FelonyChaseManager_IsTargetVehicle` | Scans active chases list (+0x24 sentinel), returning 1 if any active FelonyChase has target_vehicle == vehicle, else 0. |
| `0x008010E0` | `0x4010E0` | 9 | `Chase_IsAChaseActive` | Returns active_chase_count (+0x10) != 0. Native backing for Lua Chase.IsAChaseActive. |
| `0x00801220` | `0x401220` | 73 | `FelonyChaseManager_Destroy` | Destructor (vtables 0x00E30560 / 0x00E30554): destroys ObjectPool 0x2E, unregisters vehicle role handler 0xE via FUN_008C6820, and resets vtables to purecall. |
| `0x00801270` | `0x401270` | 115 | `FelonyChaseManager_Init` | Bootstrap initializer called by Engine_BootstrapSubsystems (0x00536E80): creates ObjectPool 0x2E (capacity 1), registers vehicle role handler 0xE (0x008C67F0) and AI group 2 listener (0x0040DF40 on this+4), and zeroes tick dividers +0x30..+0x32. |
| `0x008012F0` | `0x4012F0` | 152 | `FelonyChaseManager_Update` | 3-tick divider (+0x30) update loop: ticks FelonyChase_Update (0x007FF070) on every active chase node; when a chase returns 1, calls FelonyChase_ShutdownAndOrphanTarget (0x007FFA80), frees via ClassFactory_FreeObject or GameAllocator_Free (classId 0x5B), and returns list node to free list (+0x08/+0x0C/+0x10). |
| `0x00801390` | `0x401390` | 184 | `FelonyChaseManager_UpdateAreaAndHud` | 15-tick divider (+0x31) running FelonyChase_UpdateArea (0x007FF590) with completed-chase cleanup/freeing, plus 6-tick divider (+0x32) running FelonyChase_UpdateHud (0x00800EC0). Called from 0x0049A080. |
| `0x008015D0` | `0x4015D0` | 51 | `Chase_AddChaser` | Looks up active FelonyChase for target via FelonyActiveMap_Find (0x00801760) and forwards chaser list to FelonyChase_AddChaserList (0x007FE150). |
| `0x00801650` | `0x401650` | 51 | `FelonyChaseManager_SetSettings` | Looks up active FelonyChase for target via FelonyActiveMap_Find (0x00801760) and calls FelonyChase_SetSettings (0x007FD810). Called by LuaWrap_Chase_SetSettings. |
| `0x00801690` | `0x401690` | 34 | `FelonyChaseManager_GetSettings` | Looks up active FelonyChase for target via FelonyActiveMap_Find (0x00801760) and returns FelonyChase_GetSettings (0x007FD830). Called by LuaWrap_Chase_SetSettings. |
| `0x00801760` | `0x401760` | 73 | `FelonyActiveMap_Find` | CORRECTED FROM WAVE1 (was misnamed Getaway_IsBeingChased): Shared sorted doubly-linked list map lookup (sentinel at this+0x1C, node next +0x04, key +0x08) called by BOTH FelonyChaseManager (0x008015D0/0x00801650/0x00801690) and FelonyGetawayManager (0x008062D0..0x008064B0). Writes matching node pointer or sentinel to *out_iter; the true Getaway_IsBeingChased is 0x00806380. |
| `0x008017C0` | `0x4017C0` | 93 | `FelonyChaseManager_ScalarDeletingDtor` | MSVC scalar deleting destructor for FelonyChaseManager (destroys ObjectPool 0x2E, unregisters role 0xE, frees memory if flags & 1). |

### 4. `dsf_FelonyVehicleSpawnManager` (Part 4: `0x008018B0`–`0x008028C0`) (12 functions)

| VA | RVA | Size | Canonical Name | Notes |
| :--- | :--- | ---: | :--- | :--- |
| `0x008018B0` | `0x4018B0` | 103 | `FelonyVehicleSpawnMgr_PickRandomModelUID` | Draws uniform float [0,1) from embedded RNG (+0x00) and performs weighted CDF selection over model_entries[0..count-1] (+0x48, stride 0x528, total_weight at +0x1A14). Returns model_uid or default 1 if empty. |
| `0x00801920` | `0x401920` | 1 | `FelonyVehicleSpawnMgr_ShutdownStub` | 1-byte no-op ret called during shutdown (0x005394D0). |
| `0x00801930` | `0x401930` | 106 | `FelonyVehicleSpawnMgr_Reset` | Resets model_type_count (+0x1A10)=0, total_weight (+0x1A14)=0.0f, exclusion_center (+0x1A18)=(0,0,0,1), and exclusion_radius (+0x1A28)=0.0f. Called by Engine_BootstrapSubsystems (0x00536E80). |
| `0x008019C0` | `0x4019C0` | 51 | `FelonyVehicleSpawnMgr_Construct` | Constructs FelonyVehicleSpawnManager: initializes embedded RNG (+0x00, FUN_00866500), sets model_type_count (+0x1A10)=0, and seeds RNG via QueryPerformanceCounter + framework_seed. |
| `0x00801A80` | `0x401A80` | 223 | `FelonyVehicleSpawnMgr_SpawnAtMatrix` | Checks exclusion zone (+0x1A18 center, +0x1A28 radius): if radius > 0 and dist_sq(pos, center) < radius^2 outputs NULL; otherwise spawns vehicle via FUN_008C5C80. |
| `0x00801B60` | `0x401B60` | 1373 | `FelonyVehicleSpawnMgr_SpawnGetawayChaser` | Spawns a getaway chaser near evader: selects Ahead(0)/Side(1)/Behind(2) scorer via weights at settings+0x17C[0..2] (or forces Ahead when escaping), searches road network via 0x007FA050/0x007FB240 at max(132.0f, dist*1.1f), finds clear lane slot (0x007F7A90/0x007F9030), picks weighted model UID (0x008018B0), resolves vehicle spec & paint, and spawns via 0x00801A80. |
| `0x008020D0` | `0x4020D0` | 1365 | `FelonyVehicleSpawnMgr_SpawnChaseChaser` | Spawns a chase chaser near target using chase settings spawn distance (+0x24C), direction weights (+0x250[0..2]), and clearance (+0x25C) through the same road-search + lane-placement + 0x00801A80 spawn pipeline as 0x00801B60. |
| `0x00802630` | `0x402630` | 185 | `FelonyVehicleSpawnMgr_SpawnPatrollerAtMatrix` | Picks random model UID (0x008018B0) if model_type_count (+0x1A10) != 0, queries VehicleSpecManager paint/color config (FUN_0088C1A0), and spawns patrolling vehicle at transform via 0x00801A80. |
| `0x008026F0` | `0x4026F0` | 164 | `FelonyVehicleSpawnMgr_AddModelType` | Adds a weighted 0x528-byte model entry to model_entries (+0x48), accumulates weight into total_weight (+0x1A14), copies entry via 0x008028C0, increments count (+0x1A10), and returns pointer to new entry. |
| `0x008027A0` | `0x4027A0` | 180 | `FelonySpawnModelHashTable_Copy` | Deep-copies the 0x520-byte fixed-pool hash table (64 16-byte nodes + 67 bucket pointers at +0x40C..+0x517 + list head at +0x518) embedded inside a 0x528-byte dsf_FelonySpawnModelEntry. |
| `0x00802860` | `0x402860` | 77 | `FelonyVehicleSpawnMgr_AllocAndConstruct` | Allocates 0x1A2C bytes via GameAllocator_Allocate (0x00C28780), initializes embedded RNG, zeroes model_type_count (+0x1A10), and seeds RNG with QPC. |
| `0x008028C0` | `0x4028C0` | 75 | `FelonySpawnModelEntry_CopyConstruct` | Copy-constructs a 0x528-byte dsf_FelonySpawnModelEntry (model_uid +0x00, weight +0x04, and 0x520-byte hash table via 0x008027A0). |

### 5. `dsf_FelonyGetaway` Core, Tactical Maneuvers, HUD & `dsf_FelonyGetawayManager` (Parts 4–5: `0x00802910`–`0x00806520`) (48 functions)

| VA | RVA | Size | Canonical Name | Notes |
| :--- | :--- | ---: | :--- | :--- |
| `0x00802910` | `0x402910` | 30 | `FelonyGetaway_SetSettings` | Copies 0x76 dwords (0x1D8 bytes) of getaway settings into this+0x04..+0x1DB and immediately reapplies AI driving/takedown params via 0x00805120. |
| `0x00802930` | `0x402930` | 4 | `FelonyGetaway_GetSettings` | Returns pointer to embedded getaway settings block at this+0x04. |
| `0x00802970` | `0x402970` | 53 | `FelonyGetaway_IsAChaser` | Linearly scans chasers[0..chaser_count-1] (+0x1DC, stride 0x38, count +0x40C) returning 1 if any chaser matches vehicle, else 0. Alias: Getaway_IsAChaser. |
| `0x008029C0` | `0x4029C0` | 64 | `FelonyGetaway_ActivatePendingChasers` | Iterates chasers (+0x1DC, stride 0x38) and invokes FelonyGetaway_CreateChaserAI (0x00805210) for any entry with ai_controller (+0x04)==NULL && pending_ai_activation (+0x1D)!=0. |
| `0x00802A00` | `0x402A00` | 203 | `FelonyGetaway_TickOrCancelChaserManeuvers` | Decrements maneuver_ticks_remaining (+0x14) for every chaser in active maneuver_state (+0x08 != 0). On expiry or force_cancel, restores driving params (clears param[0x31] for state 1 RAM_BOOST, restores saved param[0x1D] from chaser+0x0C for state 2 HANG_BACK) and resets state/ticks to 0. |
| `0x00802AD0` | `0x402AD0` | 69 | `FelonyGetaway_EndGroupTakedownBoost` | Clears group_takedown_boost_ticks (+0x51C)=0 and reapplies normal group takedown params (0x00804DB0 -> AIVehicleAgent_SetGroupTakedownParams) to lead chaser 0 if active. |
| `0x00802B20` | `0x402B20` | 80 | `FelonyGetaway_UpdateTacticalManeuvers` | Per-tick tactical maneuver coordinator: cancels boosts/maneuvers if chaser_count <= required_num_chasers (+0x144), ends group boost if chaser_count < 3, else counts down group_takedown_boost_ticks (+0x51C) or ticks individual chaser maneuvers via 0x00802A00. |
| `0x00802B70` | `0x402B70` | 1030 | `FelonyGetaway_TriggerTacticalManeuver` | Triggered when maneuver/destroy scaled timer (+0x464) expires: with probability settings+0x114 (and >=3 chasers) starts group takedown boost (+0x51C = settings+0x118, canceling individual maneuvers); otherwise finds nearest & farthest idle chasers and rolls weighted maneuver 1=RAM_BOOST (param[0x31]=1.0f), 2=HANG_BACK (zero param[0x1D]), or 3=SPECIAL_ACTION (FUN_0040FA70(ticks*1/120)) using weights at settings+0x108[0..2]. |
| `0x00803090` | `0x403090` | 505 | `FelonyGetaway_Construct` | Constructs dsf_FelonyGetaway (0x545+ bytes): clears evader (+0x00), inits settings (+0x04) via FUN_006855E0, zeroes chaser/orphan counts, initializes TWO 0x20-byte dsf_FelonyRandomScaledTimers at +0x43C and +0x45C (setting both rng_ptr fields +0x458 and +0x478 to this+0x4D0, resolving Audit A3-011!), initializes FIVE 0x10-byte dsf_FelonyTimers (+0x47C..+0x4CB), initializes RNG at +0x4D0 (FUN_00866500 + QPC seed), and sets default HUD/siren/escape flags (+0x518..+0x544). |
| `0x00803290` | `0x403290` | 84 | `FelonyGetaway_CountActiveAIChasers` | Returns 0 if is_mission_or_custom (+0x1BC) == 1, otherwise counts chasers in +0x1DC with non-NULL ai_controller (+0x04). |
| `0x008032F0` | `0x4032F0` | 445 | `FelonyGetaway_AddChaser` | Deduplicates and appends undamaged (damage < 1.0) vehicle as 0x38-byte dsf_FelonyGetawayChaser into chasers[10] (+0x1DC, count +0x40C). Sets role 0xC, registers with 0x007ADC70, emits Lua felony_getaway.chaserAdded, enables siren/lights if sirens_enabled (+0x543), applies softness (+0x194), activates AI (0x00805360), and creates chaser HUD markers (0x008053A0). |
| `0x008034B0` | `0x4034B0` | 219 | `FelonyGetaway_RemoveChaserInternal` | Emits Lua felony_getaway.chaserRemoved, disables siren/lights if sirens_enabled (+0x543), deactivates AI (0x008050E0), destroys HUD markers (0x00805970), unregisters via 0x007ADC90, and appends vehicle to orphan_queue (+0x410, count +0x438). |
| `0x00803590` | `0x403590` | 220 | `FelonyGetaway_FlushOrphanQueue` | Drains orphan_queue (+0x410, count +0x438) FIFO into Engine->orphanage_manager->vt+0x04 after resolving SNV via SNVMgr_FindByGameVehicle (0x007A5560). |
| `0x00803670` | `0x403670` | 255 | `FelonyGetaway_SpawnChaser` | First attempts to hijack a nearby road-connected patrolling vehicle within (patroller_radius - 20.0m) via PatrollingVehicleTracker_FindNearbyConnectedPatroller (0x008070E0) and removes it from patrollers; if none found, spawns fresh chaser via FelonyVehicleSpawnMgr_SpawnGetawayChaser (0x00801B60, force_ahead when escape_timer is running). Assigns role 0xC / priority 6 and adds via 0x008032F0. |
| `0x008037B0` | `0x4037B0` | 220 | `FelonyGetaway_End` | Tears down active getaway: stops PlayerAnalysis channel 1, removes all chasers via 0x008034B0, hides felony HUD (0x00805CD0), emits Lua felony_getaway.ended, clears evader_vehicle=NULL, flushes orphan queue (0x00803590), and zeroes chaser_count=0. |
| `0x00803CA0` | `0x403CA0` | 51 | `FelonyGetaway_AddChaserList` | Appends vehicles from fixed list (count at list[10]) up to chaser cap 10 via FelonyGetaway_AddChaser (0x008032F0). |
| `0x00803D40` | `0x403D40` | 1493 | `FelonyGetaway_UpdateArea` | Getaway area boundary monitor (15-tick divider when is_mission_or_custom==0). Checks player distance to evader and ZapLevel vs g_ZapLevel_Four (0x00F2DD7C), emitting leavingGetawayAreaWarning on crossing +0x1B0. When player is not in evader and (ZapLevel >= g_ZapLevel_Four \|\| dist_sq > +0x1B8), ticks leaving_area_timer (+0x4BC), hides HUD, pauses busted_timer (+0x48C) and escape_timer (+0x47C), and returns 1 on expiry (Lua leftGetawayArea). Resumes paused timers & HUD on return. |
| `0x00804320` | `0x404320` | 520 | `FelonyGetaway_UpdateChaserDistances` | Per-chaser distance & health update: removes wrecked chasers (>=1.0), computes 4D squared distance to evader, updates chaser->is_in_chase_radius (+0x1C) against +0x14C, counts busted-radius (+0x1D8) and HUD-radius (+0x154) chasers, emits Lua felony_getaway.triggerFelErngAudio on inward crossing of +0x1C0, decrements revert_to_patrolling_ticks (+0x18) when beyond patroller_radius_sq (+0x13C) removing chaser at 0, and flushes orphan queue. |
| `0x00804530` | `0x404530` | 2123 | `FelonyGetaway_Update` | Core FelonyGetaway tick (called every 3 sim ticks by FelonyGetawayManager_Update). Checks evader wrecked (-> Lua wrecked, +getaway_wrecks, return 1), activates pending chaser AIs, ticks scaled spawn_timer (+0x444, reset via FelonyRandomScaledTimer_ResetRandom 0x007FD7B0) during chase_helper_ticks (+0x520) and pushes PlayerAnalysis ch 1, ticks scaled maneuver timer (+0x464 -> 0x00802B70) and tactical maneuvers (0x00802B20), reapplies dynamic PA-blended driving params (0x00804E30) and group takedown params, runs distance check (0x00804320), runs two-stage busting state machine (busted_delay_timer +0x49C -> busted_timer +0x48C when !disable_busting && in_busted_radius && speed <= busted_min_speed -> Lua bustedStarted/bustedStopped/busted, +getaway_wrecks, return 1), ticks cant_escape_timer (+0x4AC -> can_escape +0x544), and runs escape_timer (+0x47C -> Lua escapingStarted/escapingStopped/escaped, +profile stats, return 1). |
| `0x00804DB0` | `0x404DB0` | 116 | `FelonyGetaway_BuildGroupTakedownParams` | Copies 11-dword base group takedown params from this+0xD8 and selects mode at out_params[7]: disable_busting==0 -> 1 (police normal) or 2 (police boosted, param[0]=2.0f when +0x51C!=0); disable_busting!=0 -> 5 (gang normal) or 6 (gang boosted, param[0]=2.0f). |
| `0x00804E30` | `0x404E30` | 687 | `FelonyGetaway_BuildChaserDrivingParams` | Builds 0xD4-byte chaser driving params from chaser->ai_controller+0xCA8 (or base settings +0x04) and blends 8 rubberband/performance floats with full-PA overrides (+0x11C..+0x130 and 50.0f) using cubic weight t^3 where t = PlayerAnalysis(1) (FUN_007F59E0). |
| `0x008050E0` | `0x4050E0` | 52 | `FelonyGetaway_DeactivateChaserAI` | Clears chaser->ai_controller (+0x04) and pending_ai_activation (+0x1D), detaching AI via FUN_0040EDA0. |
| `0x00805120` | `0x405120` | 237 | `FelonyGetaway_ApplySettingsToActiveChasers` | Rebuilds and reapplies driving params (0x00804E30) and group takedown params (modes 1/2/5/6) to all active chaser AIs in this+0x1DC. |
| `0x00805210` | `0x405210` | 333 | `FelonyGetaway_CreateChaserAI` | Ensures spatial proxy on chaser vehicle, allocates AI controller (role 6, group 3) via FUN_0040E320/0x0040D590, creates pursuit objective (classId 0x6A) targeting evader (*this), enters AI state 5, applies PA-blended driving params (0x00804E30) and group takedown params (0x00804DB0). |
| `0x00805360` | `0x405360` | 17 | `FelonyGetaway_ActivateChaserAI` | Sets chaser->pending_ai_activation (+0x1D) = 1 and invokes FelonyGetaway_CreateChaserAI (0x00805210). |
| `0x00805380` | `0x405380` | 1 | `FelonyGetaway_OnLeaveAreaStub` | 1-byte no-op ret called by FelonyGetaway_UpdateArea (0x00803D40) when leavingGetawayAreaStarted fires. |
| `0x00805390` | `0x405390` | 1 | `FelonyGetaway_OnReturnAreaStub` | 1-byte no-op ret called by FelonyGetaway_UpdateArea (0x00803D40) when leavingGetawayAreaStopped fires. |
| `0x008053A0` | `0x4053A0` | 760 | `FelonyGetaway_CreateChaserHudMarkers` | When hud_active (+0x542) != 0, creates chaser's chase-radius ring (chaser+0x28, type 0x6C, diameter 2*radius), overhead 3D damage bar (+0x2C, type 0x61), 3D arrow (+0x30, type 5, color DAT_0143A928[phase]), and light trail (DAT_0143A958). |
| `0x008056A0` | `0x4056A0` | 713 | `FelonyGetaway_UpdateChaserHudMarkers` | Fades in chaser radius ring alpha over 10 steps (chaser+0x34), toggles minimap icon between large in-radius icon (+0x20, type 0xEF police or 3 enemy) and small out-of-radius dot (+0x24, type 4), updates flashing palette colors (DAT_0143A968/74/80/28), and updates overhead damage bar (+0x2C). |
| `0x00805970` | `0x405970` | 139 | `FelonyGetaway_DestroyChaserHudMarkers` | Destroys all 5 chaser HUD marker handles (+0x20..+0x30), resets them to -1, and clears chaser vehicle trail when hud_active (+0x542) != 0. |
| `0x00805A00` | `0x405A00` | 502 | `FelonyGetaway_UpdateHud` | Finds minimum chaser prev_dist_sq (+0x10) to choose fast (+0x160) vs slow (+0x15C) flash rate against threshold (+0x158), advances hud_flash_accum (+0x530, mod 2.0 -> phase +0x52C) and escape_flash_accum (+0x538, mod 3.0 -> phase +0x534), updates all chaser HUD markers (0x008056A0), and notifies audio (0xD5BC56F1) + Lua when chasers_on_hud_count (+0x528) changes. |
| `0x00805C00` | `0x405C00` | 207 | `FelonyGetaway_EnableHud` | Sets hud_in_getaway_area (+0x540) or hud_script_enabled (+0x541); when both are 1 and !hud_active, activates HUD, creates markers for all chasers, calls Lua showFelonyCounter(is_enemy), and sets minimap flash state 2 via gamer_tag_manager->vt+0x21C. |
| `0x00805CD0` | `0x405CD0` | 180 | `FelonyGetaway_DisableHud` | Clears hud_in_getaway_area (+0x540) or hud_script_enabled (+0x541); if hud_active (+0x542) was 1, destroys all chaser HUD markers, calls Lua hideFelonyCounter, sets minimap flash state 1, and clears hud_active=0. |
| `0x00805DA0` | `0x405DA0` | 47 | `FelonyGetawayManager_UpdateHudDivider` | 6-tick divider (+0x32) iterating active getaways (+0x24 sentinel) and calling FelonyGetaway_UpdateHud (0x00805A00). Called from 0x00762F50. |
| `0x00805DD0` | `0x405DD0` | 9 | `Getaway_IsAGetawayActive` | Returns active_getaway_count (+0x10) != 0. Native backing for Lua Getaway.IsAGetawayActive. |
| `0x00805DE0` | `0x405DE0` | 54 | `FelonyGetawayManager_IsAnyChaser` | Scans all active getaways (+0x24 sentinel) calling FelonyGetaway_IsAChaser (0x00802970), returning 1 if vehicle is a chaser in any active getaway. |
| `0x00805F20` | `0x405F20` | 73 | `FelonyGetawayManager_Destroy` | Destructor (vtables 0x00E3075C / 0x00E30750): destroys ObjectPool 0x2D, unregisters vehicle role handler 0xC via FUN_008C6820, and resets vtables to purecall. |
| `0x00805F70` | `0x405F70` | 115 | `FelonyGetawayManager_Init` | Bootstrap initializer called by Engine_BootstrapSubsystems (0x00536E80): creates ObjectPool 0x2D (capacity 1), registers vehicle role handler 0xC (0x008C67F0) and AI group 3 listener (0x0040DF40 on this+4), and zeroes tick dividers +0x30..+0x32. |
| `0x00805FF0` | `0x405FF0` | 152 | `FelonyGetawayManager_Update` | 3-tick divider (+0x30) update loop: ticks FelonyGetaway_Update (0x00804530) on every active getaway; when a getaway returns 1, calls FelonyGetaway_End (0x008037B0), frees via ClassFactory_FreeObject or GameAllocator_Free (classId 0x5B), and recycles list node. |
| `0x00806090` | `0x406090` | 184 | `FelonyGetawayManager_UpdateAreaAndHud` | 15-tick divider (+0x31) running FelonyGetaway_UpdateArea (0x00803D40) with completed-getaway teardown/freeing, plus 6-tick divider (+0x32) running FelonyGetaway_UpdateHud (0x00805A00). Called from 0x0049A080. |
| `0x00806150` | `0x406150` | 111 | `Getaway_StopAll` | Tears down and frees every active FelonyGetaway via FelonyGetaway_End (0x008037B0), resets node pool free list (+0x08..+0x10) and active sentinel (+0x24). Called by EngineCutsceneController_SuspendWorld (0x00825320). |
| `0x008062D0` | `0x4062D0` | 51 | `FelonyGetawayManager_SetSettings` | Looks up active getaway for evader via FelonyActiveMap_Find (0x00801760) and calls FelonyGetaway_SetSettings (0x00802910). Called by LuaWrap_Getaway_SetSettings. |
| `0x00806310` | `0x406310` | 34 | `FelonyGetawayManager_GetSettings` | Looks up active getaway for evader via FelonyActiveMap_Find (0x00801760) and returns FelonyGetaway_GetSettings (0x00802930). Called by LuaWrap_Getaway_SetSettings. |
| `0x00806340` | `0x406340` | 51 | `Getaway_AddChaser` | Looks up active getaway for evader via FelonyActiveMap_Find (0x00801760) and forwards chaser list to FelonyGetaway_AddChaserList (0x00803CA0). |
| `0x00806380` | `0x406380` | 39 | `FelonyGetawayManager_IsBeingChased` | True native target of Lua Getaway.IsBeingChased: calls FelonyActiveMap_Find (0x00801760) on this+0x08 and returns iter != this+0x24. |
| `0x008063B0` | `0x4063B0` | 57 | `FelonyGetawayManager_IsChaserOf` | Looks up active getaway for evader via FelonyActiveMap_Find (0x00801760) and returns FelonyGetaway_IsAChaser (0x00802970) if found, else 0. |
| `0x008064B0` | `0x4064B0` | 34 | `FelonyGetawayManager_GetSettingsForTracker` | Duplicate/specialized settings lookup (identical to 0x00806310) called by PatrollingVehicleManager_UpdateProximityTrigger (0x00807640) to read chase_radius_sq (+0x148 relative to settings = +0x14C on getaway). |
| `0x00806520` | `0x406520` | 93 | `FelonyGetawayManager_ScalarDeletingDtor` | MSVC scalar deleting destructor for FelonyGetawayManager (destroys ObjectPool 0x2D, unregisters role 0xC, frees memory if flags & 1). |

### 6. `dsf_PatrollingVehicleSpawner`, Road-Graph DFS & `dsf_PatrollingVehicleTracker` (Part 5: `0x008065D0`–`0x00807A80`) (25 functions)

| VA | RVA | Size | Canonical Name | Notes |
| :--- | :--- | ---: | :--- | :--- |
| `0x008065D0` | `0x4065D0` | 4 | `PatrollingVehicleManager_IsEnabled` | Returns is_enabled (+0x7D). Called by EngineCutsceneController_SuspendWorld (0x00825320). |
| `0x00806610` | `0x406610` | 42 | `PatrollingVehicleSpawner_Construct` | Constructs PatrollingVehicleSpawner (vtables 0x00E307AC / 0x00E307A4): zeroes active_patroller_count (+0x30) and initializes embedded RNG (+0x34, FUN_00866500). |
| `0x00806640` | `0x406640` | 158 | `PatrollingVehicleSpawner_RemoveAllPatrollingVehicles` | CORRECTED FROM WAVE1 (was misnamed PatrollingVehicleManager_Enable): Iterates patroller_vehicles[0..count-1] (+0x08, count +0x30), removes each from PatrollingVehicleTracker (0x008078F0), removes from traffic (0x0076FBD0/0x007704F0), destroys via VehicleManager (0x008C9520), and zeroes count. The true Enable(bool) is 0x008066E0. |
| `0x008066E0` | `0x4066E0` | 19 | `PatrollingVehicleSpawner_Enable` | True native target of PatrollingVehicleManager.Enable: writes is_enabled (+0x7D) = enable and calls PatrollingVehicleSpawner_RemoveAllPatrollingVehicles (0x00806640) when disabled. Called by FelonyChase_End and EngineCutsceneController_Suspend/RestoreWorld. |
| `0x00806890` | `0x406890` | 38 | `PatrollingVehicleSpawner_RegisterWithTracker` | Forwards newly spawned patrolling vehicle to Engine's PatrollingVehicleTracker via PatrollingVehicleTracker_AddPatroller (0x00807890). |
| `0x008068C0` | `0x4068C0` | 102 | `PatrollingVehicleSpawner_Destroy` | Destructor (vtables 0x00E307AC / 0x00E307A4): removes all patrolling vehicles (0x00806640), unregisters vehicle role 0xD (0x008C6820) and traffic role 0xD (0x007705B0), and resets vtables to purecall. |
| `0x00806930` | `0x406930` | 150 | `PatrollingVehicleSpawner_Init` | Bootstrap initializer called by Engine_BootstrapSubsystems (0x00536E80): clears patrollers, registers role 0xD with VehicleManager (0x008C67F0) and TrafficManager (0x00770580 on this+4), seeds RNG with QPC, and sets divider=0, is_enabled=0, spawning_enabled=1, max_patrollers=5. |
| `0x008069D0` | `0x4069D0` | 848 | `PatrollingVehicleManager_UpdateSpawner` | 40-tick divider (+0x7C) patrolling cop spawner: when is_enabled && spawning_enabled && active_count < max_patrollers, queries TrafficManager spawn points at 40.0m (FUN_0076F520), rejects points within 250m (62500.0f in DAT_0143AA34) of existing patrollers, selects a random candidate, spawns via 0x00802630, sets role 0xD / priority 6, injects into traffic (0x00770220), and registers with tracker (0x00806890); destroys vehicle on traffic injection failure. |
| `0x00806D80` | `0x406D80` | 30 | `PatrollingVehicleSpawner_ScalarDeletingDtor` | MSVC scalar deleting destructor calling PatrollingVehicleSpawner_Destroy (0x008068C0) and freeing memory if flags & 1. |
| `0x00806DC0` | `0x406DC0` | 325 | `RoadGraph_IsSegmentReachableWithinDist` | Recursive DFS over Atlas road graph (DAT_016DA834, stride 0x34) checking whether target_seg is reachable from (road_seg, dir) along outgoing road/junction edges (0x00906F10/F80/E80/EF0/DC0/DE0) within max_dist. |
| `0x00806F10` | `0x406F10` | 455 | `RoadGraph_AreVehiclesConnectedWithinDist` | Resolves current road segment for veh_a and veh_b (from cached spatial tracker 0x008CE490 or fallback Atlas_ClosestRoadIndexAndDistanceAlong 0x00906580) and tests bidirectional reachability within max_road_dist via RoadGraph_IsSegmentReachableWithinDist (0x00806DC0). |
| `0x008070E0` | `0x4070E0` | 316 | `PatrollingVehicleTracker_FindNearbyConnectedPatroller` | Scans tracked patrollers (+0x08, stride 8, count +0xA8) and outputs the first patroller within Euclidean max_radius AND road-graph distance 2*max_radius (0x00806F10) of target (or NULL). Used by FelonyGetaway_SpawnChaser (0x00803670) to recruit existing patrollers. |
| `0x00807220` | `0x407220` | 283 | `PatrollingVehicleTracker_CollectConnectedPatrollers` | Scans tracked patrollers (+0x08) and appends road-connected patrollers (0x00806F10 within 2*max_radius) to out_list (count at +0x50). Note: decompile shows self-subtraction of *piVar7+0x74..0x80 (yielding 0.0 < max_radius^2, likely an original game bug where target pos was meant to be subtracted from patroller pos). |
| `0x00807370` | `0x407370` | 226 | `PatrollingVehicleTracker_CreatePatrollerMarker` | When hud_enabled (+0xAC) != 0, creates a 10x10 cyan (0xFFFFB600) minimap dot marker (type 4) via FUN_00817080 and stores handle in entry->marker_id (+0x04). |
| `0x008074E0` | `0x4074E0` | 100 | `PatrollingVehicleTracker_DisableHud` | Destroys minimap markers for all tracked patrollers (+0x08..+0xA7), resets handles to -1, and clears hud_enabled (+0xAC) = 0. |
| `0x00807550` | `0x407550` | 100 | `PatrollingVehicleTracker_OnPatrollerAdded` | Creates minimap marker (0x00807370), registers deletion listener on vehicle (GameVehicle_RegisterDeletionListener), and emits Lua felony_patrollingVehicleManager.patrollerAdded. |
| `0x008075C0` | `0x4075C0` | 127 | `PatrollingVehicleTracker_OnPatrollerRemoved` | Destroys minimap marker if hud_enabled (+0xAC) != 0 and emits Lua felony_patrollingVehicleManager.patrollerRemoved. |
| `0x00807640` | `0x407640` | 504 | `PatrollingVehicleManager_UpdateProximityTrigger` | 40-tick divider (+0xAD): if watched_vehicle (+0x04) is in an active getaway (0x00806380), converts every tracked patroller within getaway chase_radius_sq (settings+0x148) AND road-graph 2*radius (settings+0x14C, 0x00806F10) into an active getaway chaser by removing it from tracker and calling Getaway_AddChaser (0x00806340). |
| `0x00807840` | `0x407840` | 71 | `PatrollingVehicleTracker_ClearAll` | Removes all tracked patrollers (notifying 0x008075C0 and unregistering deletion listeners), zeroes patroller_count (+0xA8), and clears watched_vehicle (+0x04)=NULL. |
| `0x00807890` | `0x407890` | 92 | `PatrollingVehicleTracker_AddPatroller` | Deduplicated append into patroller_entries[20] (+0x08, stride 8, max 0x14): initializes marker_id=-1, increments count (+0xA8), and calls OnPatrollerAdded (0x00807550). |
| `0x008078F0` | `0x4078F0` | 125 | `PatrollingVehicleManager_RemovePatrollingVehicle` | Finds vehicle in patroller_entries (+0x08), calls OnPatrollerRemoved (0x008075C0), unregisters deletion listener, shifts trailing 8-byte entries down, and decrements patroller_count (+0xA8). |
| `0x008079D0` | `0x4079D0` | 22 | `PatrollingVehicleTracker_Destroy` | Destructor (vtable 0x00E307DC): calls PatrollingVehicleTracker_ClearAll (0x00807840) and resets vtable to purecall. |
| `0x008079F0` | `0x4079F0` | 31 | `PatrollingVehicleTracker_Init` | Bootstrap initializer called by Engine_BootstrapSubsystems (0x00536E80): clears watched_vehicle and all entries (0x00807840), sets hud_enabled (+0xAC)=1 and divider (+0xAD)=0. |
| `0x00807A10` | `0x407A10` | 63 | `PatrollingVehicleTracker_EraseEntry` | Fixed-vector erase helper on patroller_entries (+0x08, count at +0xA0 relative to array base): shifts 8-byte entries left by one, decrements count, and writes pos to *out_next. |
| `0x00807A80` | `0x407A80` | 42 | `PatrollingVehicleTracker_ScalarDeletingDtor` | MSVC scalar deleting destructor for PatrollingVehicleTracker (vtable 0x00E307DC, calls ClearAll and frees memory if flags & 1). |

### 7. `dsf_SuspiciousVehicleManager` (Part 5: `0x00807B30`–`0x00808580`) (11 functions)

| VA | RVA | Size | Canonical Name | Notes |
| :--- | :--- | ---: | :--- | :--- |
| `0x00807B30` | `0x407B30` | 90 | `SuspiciousVehicleManager_AddIgnoredVehicle` | Adds an escaped chase target to ignore_list[5] (+0x54, count +0x68, deduped, registering deletion listener) so it will not immediately re-trigger a suspicious-vehicle chase. Called by FelonyChase_Update (0x007FF070). |
| `0x00807B90` | `0x407B90` | 591 | `SuspiciousVehicleManager_CreateMarkers` | When hud_enabled (+0x6C) != 0, creates overhead 3D suspicious icon (type 0x4B at height+1.3m, handle entry+0x04) and 10x10 red (0xFF0000FF) minimap dot (type 4, handle entry+0x08). |
| `0x00807EE0` | `0x407EE0` | 82 | `SuspiciousVehicleManager_OnVehicleAdded` | Creates markers (0x00807B90) and emits Lua felony_suspiciousVehicleManager.suspiciousVehicleAdded. |
| `0x00807FA0` | `0x407FA0` | 52 | `SuspiciousVehicleManager_EnableHud` | If hud_enabled (+0x6C) == 0, creates markers for all tracked entries (+0x14, stride 0x0C, count +0x50) and sets hud_enabled = 1. |
| `0x00808060` | `0x408060` | 204 | `SuspiciousVehicleManager_ClearAll` | Unregisters deletion listeners, destroys 3D & minimap markers if hud_enabled, emits Lua felony_suspiciousVehicleManager.suspiciousVehicleRemoved for each entry, and zeroes entry_count (+0x50). |
| `0x00808130` | `0x408130` | 131 | `SuspiciousVehicleManager_AddVehicle` | Deduplicated append into entries[5] (+0x14, stride 0x0C, count +0x50): registers deletion listener, initializes marker handles to -1, increments count, and calls OnVehicleAdded (0x00807EE0). |
| `0x00808300` | `0x408300` | 22 | `SuspiciousVehicleManager_Destroy` | Destructor (vtable 0x00E30858): calls SuspiciousVehicleManager_ClearAll (0x00808060) and resets vtable to purecall. |
| `0x00808320` | `0x408320` | 45 | `SuspiciousVehicleManager_Init` | Bootstrap initializer called by Engine_BootstrapSubsystems (0x00536E80): clears all entries, resets watched_vehicle (+0x10)=NULL, cop_model_uid (+0x08)=-1, damage_limit (+0x0C)=0.2f, hud_enabled (+0x6C)=1, divider (+0x6D)=0, is_enabled (+0x04)=0. |
| `0x00808350` | `0x408350` | 470 | `SuspiciousVehicleManager_Update` | 3-tick divider (+0x6D): when is_enabled && watched_vehicle!=NULL && entry_count<5, runs spatial vehicle query (0x00556AA0, radius 300m) with filter vtable 0x00E30850 (using cop_model_uid, damage_limit, ignore_list), tests dist_sq vs 22500.0f (150m) via FUN_0040F650, and adds matching vehicles via 0x00808130. |
| `0x00808530` | `0x408530` | 27 | `SuspiciousVehicleManager_Enable` | Sets is_enabled (+0x04) = enable; calls ClearAll (0x00808060) if disabled, else EnableHud (0x00807FA0). Called by FelonyChase_Construct and FelonyChase_End. |
| `0x00808580` | `0x408580` | 42 | `SuspiciousVehicleManager_ScalarDeletingDtor` | MSVC scalar deleting destructor for SuspiciousVehicleManager (vtable 0x00E30858, calls ClearAll and frees memory if flags & 1). |

### 8. `dsf_ParkedVehicleRenderer` & `0x5C`-Byte Candidate Introsort (Part 5: `0x00808680`–`0x0080A5D0`) (23 functions)

| VA | RVA | Size | Canonical Name | Notes |
| :--- | :--- | ---: | :--- | :--- |
| `0x00808680` | `0x408680` | 589 | `ParkedVehicleRenderer_PopulatePlayerSlots` | Populates up to 50 0x400-byte render instance blocks (at +0x4020 + player_idx*0xC800) and visibility structs (stride 0x20) from sorted 0x5C-byte parked-vehicle candidates (at +0x10 + player_idx*0x11FC), copying VehicleSpec dimensions/wheel/chassis params and invoking FUN_00899140. |
| `0x008088E0` | `0x4088E0` | 111 | `ParkedVehicleRenderer_SetEnabled` | Toggles is_enabled (+0x259C), sets model_buckets_dirty (+0x259D)=1, clears per-player candidate counts (+0x1208, stride 0x11FC) on disable, or records current sim time (+0x25A0 from Engine->engine_slot_0x3B4+0x20) on enable. |
| `0x00808950` | `0x408950` | 290 | `ParkedVehicleRenderer_SubmitBoundsForCulling` | If TrafficSpooler_AllTrafficVehiclesLoaded() is false, zeroes per-player candidate counts and marks dirty; otherwise submits each active player's AABB bounds (+0x1D020) via FUN_0050F600 and FUN_006B6D20. |
| `0x00808A80` | `0x408A80` | 278 | `ParkedVehicleRenderer_FlushVisibleInstances` | Waits on async_task_group (+0x25AC) via AsyncTaskGroup_Wait, queries active player index (0x00697CF0), lazily initializes render slots (+0x32D0, stride 0x40 via FUN_006C13F0), and submits every visible parked vehicle instance (0x400-byte block) via FUN_008A9520. |
| `0x00809370` | `0x409370` | 354 | `ParkedVehicleRenderer_RebuildModelBuckets` | Queries loaded traffic models via FUN_005A6920, groups them into 25 (0x19) class buckets by *(uint8_t*)(VehicleProvider_HasModelInfo(model)+0x1B), and flattens them into +0x2408 (count +0x24D0) with {start,count} table at +0x24D4. |
| `0x008094E0` | `0x4094E0` | 133 | `ParkedVehicleRenderer_Destroy` | Destructor (vtable 0x00E30928): destroys 50 render slots (FUN_006C1320), frees 3 heap arrays (+0x25B0/+0x25C0/+0x25D0), waits & releases async_task_group (+0x25AC), resets vtable to 0x00DE2390, and unlinks node (+0x04/+0x08) from intrusive list. |
| `0x00809570` | `0x409570` | 813 | `ParkedVehicleRenderer_Construct` | Constructs ParkedVehicleRenderer (vtable 0x00E30928): links into global intrusive list PTR_LOOP_00F0507C/00F05080 (callback LAB_0080A590), acquires AsyncTaskGroup (+0x25AC), allocates 3 buffers (0x640, 0x640, 800 bytes), constructs 100 0x400-byte instance blocks (+0x4020) and 50 render slots (+0x32D0 via FUN_006C15A0), and initializes 4 AABB vec4s at +0x1D020. |
| `0x008098A0` | `0x4098A0` | 636 | `ParkedVehicleRenderer_QueryPlayerArea` | Selects search radius 350.0m (0x43AF0000) around Shift camera (FUN_007CC270) when zapController[player_idx].camera_level_float >= 1.25f, else 200.0m (0x43480000) around active Camera_GetMatrix; queries ATRD type 0x12 via AtrdProvider_DispatchOwnedWrappers (vtable 0x00E30920), sorts 0x5C-byte candidates via 0x0080A5D0 (cmp LAB_008085F0), and calls PopulatePlayerSlots (0x00808680). |
| `0x00809B20` | `0x409B20` | 250 | `ParkedVehicleRenderer_Update` | Per-frame update: if is_enabled (+0x259C) and traffic spooler loaded, throttles refreshes to every 0.33s (+0x25A0), rebuilds model buckets (0x00809370) if dirty, and runs QueryPlayerArea (0x008098A0) for each local player. |
| `0x00809C20` | `0x409C20` | 121 | `ParkedVehicleCandidate_PushHeap` | STL std::_Push_heap specialized for 0x5C-byte (23-dword) parked-vehicle candidate entries using function-pointer comparator. |
| `0x00809CA0` | `0x409CA0` | 58 | `ParkedVehicleCandidate_CopyBackward` | STL std::_Copy_backward specialized for 0x5C-byte (23-dword) parked-vehicle candidate entries. |
| `0x00809CE0` | `0x409CE0` | 74 | `ParkedVehicleVec4Array_Resize` | Resizes dynamic array of 16-byte vec4 elements ({data, cap, count} at +0x00/+0x04/+0x08), zero-initializing newly appended elements. Also shared by 0x006C15A0 and ShiftSecondaryFrameOwner_Construct (0x008C8670). |
| `0x00809D30` | `0x409D30` | 214 | `ParkedVehicleCandidate_MedianOf3` | STL std::_Med3 specialized for 0x5C-byte parked-vehicle candidate entries with comparator callback. |
| `0x00809E10` | `0x409E10` | 184 | `ParkedVehicleCandidate_AdjustHeap` | STL std::_Adjust_heap sift-down for 0x5C-byte parked-vehicle candidate entries, delegating sift-up to 0x00809C20. |
| `0x00809ED0` | `0x409ED0` | 95 | `ParkedVehicleCandidate_MoveBackwardWrapper` | Wrapper invoking ParkedVehicleCandidate_CopyBackward (0x00809CA0) and returning adjusted pointer for 0x5C-byte stride. |
| `0x00809F30` | `0x409F30` | 82 | `ParkedVehicleModelArray_AppendRange` | Appends dword model IDs [first, last) into fixed-capacity array dest_array (count stored at dest_array+0xC8). Called by 0x00809370. |
| `0x00809F90` | `0x409F90` | 177 | `ParkedVehicleCandidate_TukeyMedian` | STL std::_Median pivot selector for 0x5C-byte parked-vehicle candidates (Tukey ninther when count > 40, else single 0x00809D30). |
| `0x0080A050` | `0x40A050` | 113 | `ParkedVehicleCandidate_MakeHeap` | STL std::_Make_heap for 0x5C-byte parked-vehicle candidates calling 0x00809E10. |
| `0x0080A0D0` | `0x40A0D0` | 810 | `ParkedVehicleCandidate_UnguardedPartition` | STL std::_Unguarded_partition 3-way partition for 0x5C-byte parked-vehicle candidates using comparator callback. |
| `0x0080A400` | `0x40A400` | 218 | `ParkedVehicleCandidate_InsertionSort` | STL std::_Insertion_sort for <=32 slices of 0x5C-byte parked-vehicle candidates. |
| `0x0080A4E0` | `0x40A4E0` | 175 | `ParkedVehicleCandidate_SortHeap` | STL std::_Sort_heap for 0x5C-byte parked-vehicle candidates calling 0x00809E10. |
| `0x0080A5B0` | `0x40A5B0` | 30 | `ParkedVehicleRenderer_ScalarDeletingDtor` | MSVC scalar deleting destructor calling ParkedVehicleRenderer_Destroy (0x008094E0) and freeing memory if flags & 1. |
| `0x0080A5D0` | `0x40A5D0` | 341 | `ParkedVehicleCandidate_IntroSort` | STL std::_Sort introsort driver for 0x5C-byte parked-vehicle candidates (cutoff 32, heapsort fallback 0x0080A050/0x0080A4E0, insertion sort 0x0080A400). |

### 9. Collision Blame / Aggressor Resolver (Part 5: `0x0080A760`–`0x0080A8D0`) (4 functions)

| VA | RVA | Size | Canonical Name | Notes |
| :--- | :--- | ---: | :--- | :--- |
| `0x0080A760` | `0x40A760` | 59 | `CollisionBlame_ResolveFasterVehicle` | Collision fault mode 2: compares \|impact_speed_A\| vs \|impact_speed_B\| (+0x04 in 0x134-byte per-vehicle impact blocks) and outputs the faster vehicle's GameVehicle* (PhysicsVehicle+0xA50). |
| `0x0080A7A0` | `0x40A7A0` | 87 | `CollisionBlame_ResolveHeadOnOrFaster` | Collision fault mode 1: blames vehicle A only when impact speeds have opposing/zero product (speed_A * speed_B <= 0.0f) AND \|speed_B\| < \|speed_A\|; otherwise blames vehicle B. |
| `0x0080A800` | `0x40A800` | 206 | `CollisionBlame_ResolvePlayerBoostOrSpeed` | Collision fault mode 0: checks whether vehicle A is a local player (0..1 via PlayerVehicleMgr_GetPlayerVehicle) currently boosting/ramming (FUN_007A8050(0, idx) != 0) to blame A immediately; otherwise falls back to \|speed_B\| < \|speed_A\|. |
| `0x0080A8D0` | `0x40A8D0` | 386 | `CollisionBlame_DetermineAggressorVehicle` | Top-level collision aggressor resolver called by 0x004994B0: returns vehicle_a if vehicle_b (+0x0C) == NULL; aligns the two 0x134-byte (0x4D-dword) impact blocks (+0xC0 and +0x1F4) by matching physics handle (0x008CE360/0x008ABB60 vs evt+0x1E0), then dispatches mode 0->0x0080A800, 1->0x0080A7A0, 2->0x0080A760 (default vehicle_b). |

### 10. `dsf_CheckpointTracker` & Vehicle Bumper Helpers (Part 5: `0x0080AA70`–`0x0080AE10`) (5 functions)

| VA | RVA | Size | Canonical Name | Notes |
| :--- | :--- | ---: | :--- | :--- |
| `0x0080AA70` | `0x40AA70` | 266 | `GameVehicle_GetFrontBumperWorldPos` | Computes world-space front bumper position by fetching 120Hz cached world matrix (0x008D5150, max_age=1/30s) and adding matrix * (0, 0, +0.5 * GameVehicle_GetLength(), 0) to row3. |
| `0x0080AB80` | `0x40AB80` | 296 | `GameVehicle_GetRearBumperWorldPos` | Computes world-space rear bumper position (switching to towed trailer via GameVehicle_GetChildVehicle if present) by adding matrix * (0, 0, -0.5 * GameVehicle_GetLength(), 0) to row3. |
| `0x0080AD20` | `0x40AD20` | 85 | `CheckpointTracker_RemoveAllCheckpoints` | Resets checkpoint node pool (+0x00..+0x0B), zeroes 24-bucket hash table (0x60 bytes at +0x46C), and clears every registered tracker node's (+0xE48 list) triggered-checkpoint list (+0x24..+0x2C, +0x120 sentinel). |
| `0x0080AD80` | `0x40AD80` | 105 | `CheckpointTrackerNode_SetVehicle` | Operates on deletion-listener base at CheckpointTrackerNode+0x0C: unregisters old vehicle (+0x14 = node+0x20), binds new vehicle, registers deletion listener, and initializes prev_position (+0x04..+0x13 = node+0x10..+0x1F) from GameVehicle_GetRearBumperWorldPos (0x0080AB80). |
| `0x0080AE10` | `0x40AE10` | 414 | `CheckpointTracker_Update` | Per-frame checkpoint sweep: when checkpoint_count (+0x08)!=0 && tracker_count (+0x4D8)!=0, computes each tracked vehicle's front bumper pos (0x0080AA70), sweeps segment (prev_pos -> curr_pos) against every untriggered checkpoint (+0x4C8 list) via FUN_007F45B0, records hit via 0x004880D0, emits Lua checkpointTracker.checkpointCallback(tracker_id, checkpoint_id), and updates prev_pos. |

