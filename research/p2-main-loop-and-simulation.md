# Phase 3 (P2) — Main Loop & Simulation Scheduling Deep Dive

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`)  
**Primary Evidence:** Bounded Ghidra decompilation slice (`work/slices/p2_mainloop.c`, 22 functions) + `bindings/lua.jsonl` (`simulation.*`).

---

## 1. End-to-End Frame Execution Architecture

Driver: San Francisco drives gameplay on a **fixed 120 Hz simulation timestep** (`0x3C088889 = 1/120.0f = 0.008333334s`) decoupled from the variable-rate Win32 QPC outer render loop via `Engine+0x7C` (tick clock) and `g_SimSpeed` (time scaling).

```mermaid
flowchart TD
    CRT["___tmainCRTStartup (0x00C2FA52)"] --> WinMain["WinMain (0x00864CE0)\nHamsterMainWnd, -offline, Engine+0x1C/+0x40/+0x28"]
    WinMain --> AppRun["GameApp_Run (0x0085D2E0)\nCreates Engine+0x124 (ClassFactory 0x49)"]
    AppRun --> MainLoop["MainLoop_Run (0x0085CF60)\nQPC/QPF pacing, Engine+0x08 vt+0x18/+0x20"]
    MainLoop -->|"Frame budget throttle"| Sleep["FrameThrottle (0x0085D4B0)"]
    MainLoop -->|"Per-frame dispatch"| StepFrame["FrameDispatcher (0x0085D820)"]
    StepFrame --> FrameUpd["Engine_FrameUpdate (0x00598870)\nInputMgr__Update -> 0x4AA170 -> 0x846DE0 -> Engine+0x80 vt+0x08"]
    FrameUpd --> Sim120["Simulation_Tick120Hz (0x00538270)\ndt = 1/120s (0x3C088889)"]
    Sim120 --> Tick1["1. Replay record gate (Engine+0x22C+0x4E588 != 2)"]
    Tick1 --> Tick2["2. Increment 120Hz tick counter: *(Engine+0x7C)+8 += 1"]
    Tick2 --> Tick3["3. Physics step: Engine+0x78 vt+0x0C + 0x00522500(1/120)"]
    Tick3 --> Tick4["4. Traffic / Spool / World: 0x59F610, 0x76D8C0, 0x7D20A0"]
    Tick4 --> Tick5["5. Player & Input: PlayerController__Update (0x7A88E0), 0x7A7E40"]
    Tick5 --> Tick6["6. Felony / Chase / Getaway / Checkpoints:\n0x8012F0, 0x805FF0, 0x8069D0, 0x807640, 0x80AE10"]
    Tick6 --> Tick7["7. Vehicle & Lua Sync: 0x8C96F0, 0x8DA680, 0x64F300"]
    Sim120 -.->|"Cutscenes (0x008261A0)"| Cutscene["EngineCutsceneController\nSaves/restores simSpeed, 120Hz clock, Replay pause, Camera"]
```

---

## 2. Bootstrap, Pacing & Time Scaling

1. **Process Entry (`0x00864CE0`)**:
   - Registers `"HamsterMainWnd"` (`Hamster_WndProc` @ `0x008641C0`), reads `HKLM\SOFTWARE\Ubisoft\Driver San Francisco\launcherLanguage`, checks `-offline`.
   - Instantiates core engine services via `ClassFactory` (`0x0086A4C0`): ID `0x07` → `Engine+0x1C` (Sys/Args), ID `0x10` → `Engine+0x40` (Platform Window), ID `0x0A` → `Engine+0x28` (Graphics Device), ID `0x49` → `Engine+0x124` (Main Loop Host in `0x0085D2E0`).
   - Subsystem initialization (`Engine_BootstrapSubsystems` @ `0x00536E80`, 5,032 bytes) wires 97 `Engine` manager slots, while `0x00538B00` tears them down in reverse order (stopping script controller first, then freeing `Engine+0x654`, `+0x680`, `+0x688`, and ClassFactory slots via `0x0085D6A0`).
2. **Outer Loop (`0x0085CF60`)**:
   - Uses `QueryPerformanceCounter` / `QueryPerformanceFrequency` (cached in `_DAT_00FEA750` guarded by `_DAT_00FEA754 & 1`).
   - Queries target frame rate from `Engine+0x08` vtable `+0x18`, throttles excess budget in `0x0085D4B0`, invokes frame step `0x0085D820`, and triggers periodic/present flush at `Engine+0x08` vtable `+0x20`.
   - Monitors window focus/pause booleans (`this+0x04`, `this+0x45`), sending pause/resume messages (`3` / `4`) to `Engine+0x30` vtable `+0x10`.
3. **Pause, Slow-Mo & Time Scaling (`g_SimSpeed`)**:
   - `Sim_GetSpeed()` (`0x0079DAA0`) returns global float `_g_SimSpeed`.
   - `Sim_SetSpeed(float speed)` (`0x0079DAE0`) stores `_g_SimSpeed = speed` and calls `0x007975E0(DAT_00F2D3EC * speed)` to scale downstream simulation/audio time.
   - `simulation.pause()` (`0x00647230`) calls `Sim_SetSpeed(0.0f)`.
   - `simulation.setSpeed(s)` (`0x00647270`) calls `Sim_SetSpeed(s)`.
   - Shift slow-motion (`zapcontroller.setZapSlowMotionMultiplier`, `singlePlayerZapSlowDownMultiplier = 0.2`) feeds into the same `Sim_SetSpeed` pipeline via `0x007BD970`/`0x007BDA60`.
4. **Engine Cutscene State Suspension (`0x008261A0` → `0x00825320` / `0x00825A70`)**:
   - On cutscene entry (`0x00825320`): pauses live replay (`0x0073A720(1)` if `ReplayMode == 1`), snapshots `spoolsystem` centers, saves camera state + FOV, saves `Sim_GetSpeed()` and forces `Sim_SetSpeed(1.0f)`, snapshots the 120 Hz tick counter (`*(Engine+0x7C)+8` into `this+0x1CC`), disables traffic/AI/felony HUD, and emits Lua `enterEngineCutscene`.
   - On cutscene exit (`0x00825A70`): restores `Sim_SetSpeed`, rewrites `*(Engine+0x7C)+8` back to the saved 120 Hz tick, restores traffic, camera, audio, unpauses replay (`0x0073A720(0)`), and emits `exitEngineCutscene`.
5. **Native → Lua Callback Bridge (`CallLuaFunction` @ `0x005E47A0`)**:
   - Invoked by 185+ native callers (and `0x005AC8B0` `cameraControllerUpdateSimulationTime`).
   - Format string supports input args `'b'` (bool), `'d'` (double→float), `'g'` (`GameVehicle*` via `0x006504E0`), `'i'` (int→number), `'s'` (string), followed by `'>'` and output pointers (`b`/`d`/`i`/`s`).

---

## 3. Confirmed Native Anchor Table

| VA | RVA | Canonical Name | Status | Role |
|---|---|---|---|---|
| `0x00864CE0` | `0x464CE0` | `WinMain` | `confirmed-static` | Entry from CRT, `"HamsterMainWnd"`, creates core `Engine` services |
| `0x0085D2E0` | `0x45D2E0` | `GameApp_Run` | `confirmed-static` | Allocates `Engine+0x124` (ClassFactory `0x49`) & runs main loop |
| `0x0085CF60` | `0x45CF60` | `MainLoop_Run` | `confirmed-static` | QPC frame pacing, focus pause/resume, per-frame dispatch |
| `0x00598870` | `0x198870` | `Engine_FrameUpdate` | `confirmed-runtime` | Per-frame `InputMgr__Update` + scheduler `Engine+0x80` vt+0x08 |
| `0x00538270` | `0x138270` | `Simulation_Tick120Hz` | `confirmed-runtime` | Fixed `1/120s` step: increments `*(Engine+0x7C)+8`, ticks physics/AI/player/felony/vehicles |
| `0x0079DAA0` | `0x39DAA0` | `Sim_GetSpeed` | `confirmed-static` | Reads `_g_SimSpeed` (`simulation.getSpeed`) |
| `0x0079DAE0` | `0x39DAE0` | `Sim_SetSpeed` | `confirmed-static` | Writes `_g_SimSpeed` & scales `0x007975E0` (`simulation.pause`/`setSpeed`) |
| `0x008261A0` | `0x4261A0` | `EngineCutsceneController_Update` | `confirmed-static` | 4-state cutscene machine calling `0x00825320` (suspend) & `0x00825A70` (restore) |
| `0x005AC8B0` | `0x1AC8B0` | `CameraController_Tick` | `confirmed-static` | Updates active cameras & fires `cameraControllerUpdateSimulationTime` |
| `0x005E47A0` | `0x1E47A0` | `CallLuaFunction` | `confirmed-runtime` | Variadic native→Lua bridge (`b/d/g/i/s > b/d/i/s`) |
---

<!-- WAVE2_ADDENDUM -->
# Wave 2b Addendum (P2) — Main Loop, QPC Scheduler & 120 Hz Simulation Deep Dive

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`)  
**Primary Evidence:** Full static analysis of all 22 decompiled functions in `work/wave2/p2_deep.c`, cross-referenced with `work/slices/p2_mainloop.c`, `types/include/Engine.h`, and `work/exports/{engine_offsets,callgraph,strings}.jsonl`.  
**Machine-Readable Output:** `work/wave2/p2_findings.json` (22 functions, 112 struct fields).

---

## 1. Corrections to Earlier Phase 3 Hypotheses

Direct decompilation of the 22 deep-dive targets in `work/wave2/p2_deep.c` disproved five preliminary P2 function labels and established their true native subsystems:

| VA | Earlier Hypothesis | Verified Role (`confirmed-static`) | Proof in `p2_deep.c` / `p2_mainloop.c` |
|---|---|---|---|
| `0x0085D4B0` | `FrameThrottle` (sleep/wait) | **`FrameOverrunCallbackList_Dispatch`** | Does not call `Sleep`; safely iterates global circular callback list `0x00F0473C` and invokes `node->callback(&overrun_sec)` when elapsed QPC frame time exceeds `1 / target_hz`. |
| `0x0075CA50` | `ReplayTick` | **`MinimapManager_InitialiseHUD`** | One-shot lazy initializer on `Engine+0x760` (`minimap_manager`, init `0x0075C9F0`) gated in `Simulation_Tick120Hz` on `ReplayMode != 2` and `*(Engine+0x760 + 0x11168) == 0`; initializes 2 split-screen viewports (stride `0x1A120`), acquires icons `0xAE`/`0x27`/`0x45` from `Engine+0x3C0`, and registers markers on `Engine+0x764`. |
| `0x00522500` | `PhysicsStep` | **`ParticleSystemManager_PreUpdateAsync`** | Operates on `Engine+0x2FC` (`particle_system_manager`) 64-slot emitter array (`+0x9D110`, `+0xA00D0` accum dt); paired directly with `ParticleSystemManager_PostUpdateSync` (`0x00523320`) across `AsyncTaskGroup_Wait(+0xA01D0)`. Actual physics step is `(*(Engine+0x78))->vt+0x0C()` two calls earlier. |
| `0x0076D8C0` | `TrafficTick` | **`PIPManager_Update`** | Runs on `Engine+0x74C` (`pip_manager`): polls `Engine+0x748` Bink status, calls `PIP_Deactivate` (`0x0076D380`), fires `OneShotSound_PlayGUI("GUI_PipAudio_Play")`, and double-EMA-filters player vehicle delta-velocity into `+0x74..+0xA0`. |
| `0x0064F300` | `LuaTick` | **`CivilianTrafficManager_Update`** | Rate-divided **4 Hz** (`countdown = 0x1E = 30` at `+0x7C4`) update on `Engine+0x3D0` (`civilian_traffic_manager`, init `0x0064EBD0`) managing road-lane interloper vehicles (`+0x7BC`) via `Engine->trafficManager` (`0x0076FEC0`/`0x0076F890`/`0x00770220`). |

---

## 2. Exact End-to-End Ordered Execution Pipeline

```mermaid
flowchart TD
    ML["MainLoop_Run (0x0085CF60)\nQPC delta, focus pause check (+0x04 && +0x45)\nmax_step = 1 / Engine+0x08->vt+0x18()"]
    ML -->|"elapsed > max_step or wrap"| OV["FrameOverrunCallbackList_Dispatch (0x0085D4B0)\nIterates 0x00F0473C with overrun_sec"]
    ML -->|"budget_ticks"| FS["FrameScheduler_DispatchTasks (0x0085D820)\n64-bit QPC earliest-deadline loop\nvt+0x08(step_ticks) on all unpaused, vt+0x04() on due"]
    ML -->|"periodic interval"| PER["Engine+0x08->vt+0x20()\nPerformanceManager periodic flush"]

    FS -->|"Per-frame task"| EFU["Engine_FrameUpdate (0x00598870)\n1. *(Engine+0x7C)+0 = 0\n2. Gate: Engine+0x28->vt+0x10() == 0\n3. InputMgr__Update(0)\n4. OnlineSession_FrameUpdate (0x004AA170)\n5. GameFlowDeferredLua_FrameUpdate (0x00846DE0)\n6. Engine+0x80->vt+0x08()"]

    FS -->|"Fixed 120 Hz task\n(period = QPF / 120)"| SIM["Simulation_Tick120Hz (0x00538270)\n58 ordered stages; 40Hz/4Hz/3Hz dividers;\n2 AsyncTaskGroup_Wait barriers"]

    FS -->|"Render task"| R0["Render Pass Chain\n0x0049C100 -> 0x005D6B40 -> 0x00698D00\n-> 0x006B2B50 -> 0x006B52C0 -> 0x006B4410"]
    R0 --> R1["ShiftRenderOwner_RenderFrame (0x006B1490)\nReads *(Engine+0x7C+4), uploads constants,\ntraverses world sectors + imposters,\nsubmits command_sink (+0x10)->vt+0x10"]
```

### 2.1 Outer Loop & 64-Bit QPC Discrete-Event Accumulator (`0x0085CF60` -> `0x0085D820`)

1. **Frame Budget Clamping (`MainLoop_Run` @ `0x0085CF60`)**:
   - Reads `QueryPerformanceCounter` and lazily caches `QueryPerformanceFrequency` as float in `_DAT_00FEA750` (guarded by `_DAT_00FEA754 & 1`).
   - Queries target step rate from `Engine->performance_manager` (`Engine+0x08`, `vt+0x18`) and computes `max_step_ticks = QPF / target_hz`.
   - If actual elapsed ticks exceed `max_step_ticks` (or underflow), computes `overrun_sec = (elapsed - max_step_ticks) / QPF`, notifies all listeners in `FrameOverrunCallbackList_Dispatch` (`0x0085D4B0`), and clamps `budget_ticks = max_step_ticks`.
   - If `(*(Engine+0x1C))->vt+0x10() != 0` (deterministic/fixed-step mode), substitutes a fixed step budget instead of wall-clock QPC delta.
2. **Discrete-Event Earliest-Deadline Loop (`FrameScheduler_DispatchTasks` @ `0x0085D820`)**:
   - `this` (`dsf_FrameScheduler`) holds a circular intrusive doubly-linked list of `dsf_ScheduledTask` objects (list node embedded at `task+0x04`):
     - `+0x00`: `vtable *` (`vt+0x04 = OnTick()`, `vt+0x08 = OnAdvanceTicks(uint64_t step_ticks)`)
     - `+0x10`: `int64_t remaining_ticks` (QPC ticks until next trigger)
     - `+0x18`: `int64_t period_ticks` (fixed QPC reload interval — e.g., `QPF / 120` for 120 Hz simulation)
     - `+0x20`: `bool8_t is_paused`
   - In each inner loop iteration:
     1. Finds the unpaused task (`is_paused == 0`) with the minimum `remaining_ticks`.
     2. Computes `step_ticks = min(budget_ticks, min_task->remaining_ticks)` (if all tasks are paused or none fit in `budget_ticks`, `fired = false`).
     3. Subtracts `step_ticks` from every unpaused task's `remaining_ticks` and invokes `task->vt+0x08(step_ticks)` on each.
     4. If `!fired`, writes `min(*out_next_wait, min_task->remaining_ticks)` into `*out_next_wait` and returns.
     5. If `fired`, decrements `budget_ticks -= step_ticks`, reloads `min_task->remaining_ticks = min_task->period_ticks`, calls **`min_task->vt+0x04()`**, and loops until `budget_ticks` is exhausted.
   - This single mechanism guarantees exact fixed-step accumulation (0, 1, or N `Simulation_Tick120Hz` steps per visual frame) with zero floating-point drift, while keeping render and per-frame tasks cleanly decoupled.

### 2.2 Per-Frame Update Phase (`Engine_FrameUpdate` @ `0x00598870`)

Executed once per visual frame when `(*(Engine+0x28))->vt+0x10() == 0` (graphics device ready/not lost):

1. Clears `*(uint32_t *)(Engine->sim_clock_120hz + 0x00) = 0`.
2. `InputMgr__Update(0)` (`0x00852F10`): polls raw Win32/DirectInput/XInput hardware state.
3. `OnlineSession_FrameUpdate()` (`0x004AA170`):
   - Always pumps Quazal (`0x004DEA90`).
   - If global online session state `_DAT_0118E64C == 2`: calls `0x004A77A0`, `0x004EBE70` (`Engine+0x584`), `0x004C5160` (`Engine+0x5B4/+0x5BC/+0x5C4`), prunes timed-out entries (>15s / >20s) on `Engine+0x644` using `sim_clock_120hz`, and if host (`Engine+0x5BC+0x48C == 1`) in active lobby/match (`Engine+0x630+0x38 == 0x2D`) with team-switch enabled (`Engine+0x644+0x11C != 0`), pairs or balances team-switch requests via `0x004FF4D0`/`0x004FF560`.
4. `GameFlowDeferredLua_FrameUpdate()` (`0x00846DE0`): dispatches queued Lua `EnableFreeDrive` (`+0x01`) and `LaunchSplitScreenGame` + `PartyBusManager_DeactivateLoadingScreen` (`+0x02`).
5. Tail-calls `(*(Engine+0x80))->vt+0x08()` (frame-level subsystem coordinator).

### 2.3 Fixed 120 Hz Simulation Phase (`Simulation_Tick120Hz` @ `0x00538270`)

Exact ordered execution phases within each `1/120s` (`0.008333334f = 0x3C088889`) step:

| Phase | Order | Call / Target | `this` / Engine Slot | Cadence | Role & Notes |
|---|---|---|---|---|---|
| **A. Clock & Lazy Init** | 1 | `MinimapManager_InitialiseHUD` (`0x0075CA50`) | `Engine+0x760` | One-shot | Gated on `ReplayMode != 2`, `*(Engine+0x760+0x11168)==0`, `g_TrafficSettingsTable != 0`. |
| | 2 | `*(Engine+0x7C)+8 += 1` | `Engine+0x7C` | **120 Hz** | Increments canonical `sim_clock_120hz->tick_count_120hz`. |
| | 3 | `NetworkClock_Tick120Hz` (`0x004EE050`) | `Engine+0x584` | **120 Hz** | Updates `sim_time_sec (+0x0C)` & `sim_time_ms (+0x18)` (local or Quazal-slewed). |
| **B. Core Physics & Async FX Kickoff** | 4–8 | `Engine+0x2BC->vt+8`, `0x0055A8B0` (if `DAT_0120DBC4==0`), `0x005979B0` (`Engine+0x2E8`), `0x008897F0`, `0x00591610` | `+0x2BC`, `+0x2A8`, `+0x2E8`, world | **120 Hz** | Controller, character manager, world sub-managers. |
| | 9–10 | `(*(Engine+0x78))->vt+0x0C()`, `0x00889800` | `Engine+0x78` | **120 Hz** | Primary physics world step + post-step hook. |
| | 11 | **`ParticleSystemManager_PreUpdateAsync(1/120)`** (`0x00522500`) | `Engine+0x2FC` | **120 Hz** | **Async kickoff:** time-sliced particle sim (`total/4 + 1`), lightmap sample, audio, sets `+0xA01E0 = 1`. |
| **C. Overlapped Mid-Tick Work** | 12–19 | `0x00544B30` (Audio/Ambience), `0x00519080`, `0x00513B80`, `0x0081DBB0` (Billboards), **`SpoolSystem_UpdateCenters`** (`0x0059F610`), **`PIPManager_Update`** (`0x0076D8C0`), `0x008458A0`, **`WorldFxSlotMgr_Tick120Hz`** (`0x0052B860`, 12 slots) | `+0x268/+0x26C`, `+0x204`, `+0x74C`, `+0x2F4` | **120 Hz** | Runs in parallel while particle worker threads execute! |
| **D. Particle Sync Barrier** | 20 | **`ParticleSystemManager_PostUpdateSync`** (`0x00523320`) | `Engine+0x2FC` | **120 Hz** | **`AsyncTaskGroup_Wait(+0xA01D0)`**: collects async particles, submits decals (`0x00499170`), tests player vehicle OBB for impact/proximity sub-emitters. |
| **E. Player, Zap & Scoring** | 21–24 | `thunk_0x0051D5B0`, `0x007D20A0` (Zap/Markers), **`PlayerController::Update`** (`0x007A88E0`), **`PlayerVehicleMgr_UpdateVehicleFocus`** (`0x007A7E40`) | `+0x678`, `+0x688`, `+0x684` | **120 Hz** | Stunts/overtaking, driving input (or locked brake), 180s online AFK watchdog, vehicle focal points. |
| **F. Missions, Races & Felony AI** | 25–32 | `0x007F2DD0` (`selfRight`), `0x007F3A50` (`damageFaker`), `0x007E2550` (`radiusCallback`), `0x007DF760` (`raceMgr`), `0x007DEE40` (`onlineRace`, wrongWay/missedCP), `0x0080AE10` (`checkpointTracker`), `0x007D53C0`, `0x00808350` (`suspiciousVeh`) | `+0x690..+0x710` | **120 Hz** | Vehicle recovery, race/checkpoint callbacks, suspicious vehicle tracking. |
| | 33–34 | **`PatrollingVehicleManager_UpdateProximityTrigger`** (`0x00807640`), **`PatrollingVehicleManager_UpdateSpawner`** (`0x008069D0`) | `Engine+0x70C`, `Engine+0x708` | **3 Hz** (`÷40`) | Patrol-vs-felon detection (`Getaway_AddChaser`) & 250m-spaced patrol spawning. |
| | 35–36 | **`FelonyChaseManager_Update`** (`0x008012F0`), **`FelonyGetawayManager_Update`** (`0x00805FF0`) | `Engine+0x704`, `Engine+0x700` | **40 Hz** (`÷3`) | Active chase & getaway state machines + finished-instance teardown. |
| **G. Vehicle Simulation & Sync** | 37–44 | `0x007ECDF0` (`interestingVeh`), `0x007E3590`, `0x0068CDC0`, `0x007E61F0`, `0x008DA680(sim_time_ms)` (CarSwap), `0x007EA0C0`, `0x0080BEB0` (Orphanage), `0x007D66E0` | `+0x6D8`, `+0x794`, `+0x148` | **120 Hz** | Interesting vehicles, car-swap completion (`swapFinished`), orphan cleanup. |
| | 45 | **`VehicleManager_Update(1)`** (`0x008C96F0`) | `Engine+0x794` | **120 Hz** | Active vehicle list pre-pass -> parallel batch -> **`AsyncTaskGroup_Wait(+0xC27C)`** -> post-pass (`0x008CDE90`) -> vehicle spooling (`0x008F86A0`). |
| **H. Traffic, World & Post-Tick** | 46–49 | `Engine+0x6C0->vt+0x10` (GhostCar), `0x0053AC90`, `0x007EDDF0`, **`CivilianTrafficManager_Update`** (`0x0064F300`) | `+0x6C0`, `+0x3D0` | 120 Hz / **4 Hz** (`÷30`) | Ghost car step + 4 Hz civilian road-lane interloper management. |
| | 50–64 | `0x007F5580`, `0x004876C0(0)` (Assist), `0x007A6610`, `0x007A2630` (Traffic/Network), `0x007EAFE0`, `0x007F6C40` (Garage willpower), `0x0058DD90`, `0x00596260` (CityGrid), `thunk_0x00BA6B60`, `0x00598320(0)`, `0x0040E180`, `(*(Engine+0x148))->vt+0x10`, `0x00693750`, `0x0081ADE0(0)`, `0x00809B20` (TrafficSpooler), `0x007CE570` | world / traffic / network | **120 Hz** | Traffic network sync, city zone grid, orphanage finalize, traffic spooler. |

### 2.4 Render Submission Boundary (`0x0049C100` -> ... -> `ShiftRenderOwner_RenderFrame` @ `0x006B1490`)

Callgraph analysis (`work/exports/callgraph.jsonl`) traces the render submission chain from the top-level render callback `0x0049C100` -> `0x005D6B40` -> `0x00698D00` -> `0x006B2B50` -> `0x006B52C0` -> `0x006B4410` -> **`ShiftRenderOwner_RenderFrame` (`0x006B1490`)**:

1. **Scope & Prepass:** `0x00BA95A0(4)` -> `0x006B0080()` -> `0x006B0920()` (clears cached-replay flag `+0x1AC` on stock frames).
2. **Render Clock & Constants:** Reads `*(Engine->sim_clock_120hz + 0x04)` (`render_frame_time`), uploads view/proj/negated-forward matrices and global shader constant buffers (`0x00BA99F0`/`0x00BA9B60` into `DAT_00F40164..00F40A34`), binds city zone mood from `Engine->cityState` (`Engine+0x334`, stride `0x2EB0`).
3. **World Sector Iteration & Retry:** Clamps far clip `<= 20000.0f`; traverses world sectors via `ShiftRequest_Activate` (`0x006B8840`) + `ShiftRequest_IterateWorldSectors` (`0x006B6F80`), invoking `sector->scheduler_context->vt+0x04`. Return `1` queues for reverse-order retry pass under `DAT_0123EC34 = 1`; return `2` deduplicates into `ShiftRenderOwner+0x46C3B8` (count `+0x46C3B4`).
4. **Scenery, Imposters & GPU Resolve Submit:** Submits `Engine+0x2C8` (`0x00595A40`), `Engine+0x1FC` (`0x006C3510`), and `Engine->imposterManager` (`Engine+0x018` -> `0x006B24F0`/`0x006B3440`), writes half-texel offsets `(±0.5/w, ±0.5/h)` from `+0x1C0/+0x1C4`, issues final draw/resolve submission via **`(*(this+0x10))->vt+0x10(...)`**, sets `+0x1A8 = +0x1AB = 1`, and closes render scope (`0x00BA9650`, `0x00BA9640`).

---

## 3. Four-Layer Pause, Slow-Mo & Time Synchronization Mechanics

1. **OS / Focus Pause (`MainLoop_Run` @ `0x0085CF60`)**: When `this+0x04 && this+0x45` are both non-zero, `FrameScheduler_DispatchTasks` is bypassed entirely and `Engine->pause_menu_flow_manager` (`Engine+0x30`, `vt+0x10`) receives pause (`3`) / resume (`4`) notifications.
2. **Per-Task Scheduler Pause (`FrameScheduler_DispatchTasks` @ `0x0085D820`)**: Setting `task->is_paused (+0x20) = 1` freezes any individual scheduled task without losing its accumulated `remaining_ticks (+0x10)`.
3. **Gameplay Time Scale (`Sim_SetSpeed` @ `0x0079DAE0` -> `TimeMgr_SetGlobalSimRate` @ `0x007975E0`)**:
   - `Sim_SetSpeed(speed)` writes `_g_SimSpeed = speed` and calls `TimeMgr_SetGlobalSimRate(DAT_00F2D3EC * speed)`.
   - `TimeMgr_SetGlobalSimRate` loads `ECX = Engine->timeMgr` (`Engine+0x0CC`) and calls `0x00797520(scaled_rate)` (the shared native target of `simulation.pause`, `simulation.start`, `simulation.setSpeed`, and Shift 0.2x slow-mo), which coordinates `TimeMgr` (`+0x188 paused`), `Engine+0x030` (`pause_menu_flow_manager`), and `Engine+0x25C` (`sound_mission_music_manager`).
4. **Online Quazal Clock Slewing (`NetworkClock_Tick120Hz` @ `0x004EE050`)**:
   - In single-player (`sync_mode != 1`), `Engine+0x584+0x0C` is exact `tick_count_120hz * (1/120.0f)`.
   - In multiplayer (`sync_mode == 1`), `0x004EE050` tracks the Quazal session clock (`0x009371D0`/`0x0095B3F0`), slewing drift proportionally (`*0.1` normal, `*0.005` when `*(Engine->game_mode_manager+4)==1`) with a hard cap of `0.007333333s` per `0.008333334s` tick so monotonic simulation time advances by at least `1 ms/tick` (and hard-snaps + broadcasts `0x004EE530` if drift exceeds `0.5s`).

---

## 4. Summary of Newly Discovered Structs & Key Offsets

All 112 verified fields are emitted in `work/wave2/p2_findings.json`. Highlights:

- **`dsf_ScheduledTask`** (`0x0085D820`): `+0x00 vtable` (`vt+0x04 OnTick`, `vt+0x08 OnAdvanceTicks`), `+0x04/+0x08 list_next/prev`, `+0x10 int64 remaining_ticks`, `+0x18 int64 period_ticks`, `+0x20 bool is_paused`.
- **`dsf_SimClock120Hz`** (`Engine+0x7C`): `+0x00` zeroed in `Engine_FrameUpdate`, `+0x04 render_frame_time` (read in `ShiftRenderOwner_RenderFrame`), `+0x08 tick_count_120hz`.
- **`dsf_NetworkClock`** (`Engine+0x584`): `+0x0C sim_time_sec`, `+0x10 pending_slew_offset_sec`, `+0x14 max_slew_per_tick_sec`, `+0x18 sim_time_ms`, `+0x1C sync_mode`.
- **`dsf_ParticleSystemManager`** (`Engine+0x2FC`): `+0x44330 default_subemitter_template`, `+0x9D110 emitters[64]`, `+0x9EE10/+0x9F150/+0x9F250/+0x9F550` per-emitter parallel arrays, `+0xA00B0 particle_pool_base` (stride `0x78`), `+0xA00D0 emitter_accum_dt[64]`, `+0xA01D0 async_task_group`, `+0xA01E0 async_update_in_flight`, `+0xA01E4 time_scale_multiplier`, `+0xA0278 expired_emitter_bitmask`.
- **`dsf_VehicleManager`** (`Engine+0x794`): `+0x6DC8 active_vehicle_count`, `+0x71A0 active_vehicle_list_head`, `+0xC27C physics_async_task_group`, `+0x19ED0 peak_vehicle_count`, `+0x19ED4 suppress_vehicle_spool_update`.
- **`PlayerController`** (`Engine+0x688`): `+0x048 player0_driving_state` (stride `0x26C`), `+0x538..+0x544` online AFK watchdog state (`180.0s` -> `Network_lobbySyncFailure(0x16)`), `+0x54C/+0x54D` watchdog enable gates.
- **`dsf_MinimapManager`** (`Engine+0x760`): `+0x11168 hud_ready_state`, `+0x19FA8/+0x19FAC` player 0 marker handles (stride `0x1A120`), `+0x34248..+0x34272` shared handles/count/init flags.
- **`dsf_PIPManager`** (`Engine+0x74C`): `+0x0C..+0x0E` active/playing/audio flags, `+0x74/+0x84/+0x94` EMA-filtered vehicle sway vectors.
- **`dsf_FelonyChaseManager` (`+0x704`) / `dsf_FelonyGetawayManager` (`+0x700`)**: identical pool/list layout (`+0x08..+0x10` free pool, `+0x24/+0x28` circular list, `+0x30` 40 Hz divider `= 3`).
- **`dsf_PatrollingVehicleSpawner` (`+0x708`) & `dsf_PatrollingVehicleTracker` (`+0x70C`)**: 3 Hz dividers (`= 0x28 = 40`) at `+0x7C` and `+0xAD`; patroller arrays at `+0x08`.
- **`dsf_CivilianTrafficManager`** (`Engine+0x3D0`): `+0x7BC interloper_list_head`, `+0x7C4` 4 Hz divider (`= 0x1E = 30`).
- **`dsf_SpoolCenterTracker`** (`0x0059F610`): `+0x00 entries[2]` (stride `0x1C`), `+0x38 entry_count`.
- **`dsf_ShiftRenderPassContext` & `dsf_ShiftRenderOwner`** (`0x006B1490`): `+0x0C render_context`, `+0x10 command_sink`, `+0x98/+0xD8` view/proj matrices, `+0x1A8/+0x1AB/+0x1AC` frame/cache flags, `+0x1C0/+0x1C4` viewport dims, `+0x1C8/+0x1CC` clip planes, `+0x1E4/+0x1E8` cached descriptors; `ShiftRenderOwner+0x46C3B4/+0x46C3B8` deferred scheduler queue.
