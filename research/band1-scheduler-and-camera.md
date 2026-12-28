# Campaign C Band 1 — Exhaustive Closure: FrameScheduler, SimClock & Camera System (140 / 140 = 100%)

Combines verified 100% static closures of `0x0085CF00–0x0085E200` (FrameScheduler / MainLoop), `0x0079D800–0x0079E000` (SimClock), and `0x005AA3C0–0x005ADFE0` (3-Service Camera System).

---

# Campaign C — Band 1A Exhaustive Analysis Report
## MainLoop, 64-Bit QPC FrameScheduler, SimClock / Time Scaling & Adjacent TU Functions

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`, image base `0x00400000`)  
**Scope:** 100% closure of all **38 functions** in `work/band1/batch1a_vas.txt` (`0x0085CF60..0x0085E180` + `0x0079D900..0x0079DCE0`).  
**Primary Sources:** `work/band1/scheduler_and_simclock.c` (35 decompiled functions), `work/slices/p2_mainloop.c` (`0x0079DAE0`), [FelonyAndSim.h](../types/include/FelonyAndSim.h), and direct x86 PE disassembly of `Driver.exe` for the 3 functions omitted by export truncation (`0x0079DAE0`, `0x0079DB50`, `0x0079DCE0`) and exact FP/register verification.  
**Machine-Readable Output:** `work/band1/b1a_findings.json` (**38 functions**, **58 fields**, **14 globals**, **19 constants**).

---

## 1. Key Architectural & Audit Discoveries

1. **Exact `Engine+0x2C` Identification (`dsf_FrameScheduler *`)**:
   - `ApplicationBase_Init` (`0x0085CD80`, vtable `0x00E37224[1]`) creates ClassFactory service `0x0B` (`dsf_FrameScheduler`), stores it in **both** `Engine+0x2C` (`engine_slot_0x02C`) and `ApplicationBase+0x08`, and registers its embedded 60.0 Hz (`0x00DD70D4`) `message_pump_task` (`ApplicationBase+0x18`, vtable `0x00E37218`, `vt+0x04 = 0x0085CD30`) onto it via `FrameScheduler_RegisterTask` (`0x0085D7A0`).
   - `MainLoop_Run` (`0x0085CF60`) passes `this->frame_scheduler` (`+0x08`) into `FrameScheduler_DispatchTasks` (`0x0085D820`), and `ApplicationBase_Destruct` (`0x0085D390`) destroys `Engine+0x2C` via `FrameScheduler_Destroy` (`0x0085D710`).
2. **Resolution of Campaign A Audit A3-008 (`dsf_SimClock120Hz + 0x04`)**:
   - Audit A3-008 flagged `Engine+0x7C + 0x04` as unverified `float`. Direct disassembly of the 120 Hz task's `OnAdvanceTicks` (`0x0053A940`) proves it writes **`fstp dword ptr [esi + 4]`** (with `esi = Engine->sim_clock_120hz`) using `0x0053A740`, which computes **`1.0f - ((float)remaining_ticks / QPF) / ((float)period_ticks / QPF)`** — the exact normalized `[0, 1]` interpolation alpha consumed by `ShiftRenderOwner_RenderFrame` (`0x006B1490`).
3. **Exact `TimeMgr` (`Engine+0xCC`) & Dual-Factor `Sim_SetSpeed` Chain**:
   - Two `.data` floats scale simulation speed: `g_SimBaseRateScale` (`0x00F2D3EC`, default `1.0f`, written by `0x0079DAB0`) and `g_SimSpeed` (`0x00F2D3F0`, default `1.0f`, read by `Sim_GetSpeed` `0x0079DAA0`, written by `Sim_SetSpeed` `0x0079DAE0`).
   - Both forward `g_SimBaseRateScale * g_SimSpeed` to `TimeMgr_SetGlobalSimRate` (`0x007975E0`) -> `TimeMgr::SetRate` (`0x00797520`) on `Engine+0xCC`.
   - `dsf_TimeMgr` embeds the 120 Hz `dsf_ScheduledTask` at **`+0x168`** (so `TimeMgr+0x188` is `sim_task.is_paused`), forwarding to `0x0053A910` -> `0x0053A7E0`: when `effective_hz == 0.0f` it sets `is_paused = 1` and notifies `Engine+0x30` (`pause_menu_flow_manager`) with event `15` (`0x0F`); on resume (`!= 0.0f`) it clears `is_paused`, rescales `remaining_ticks` proportionally, and notifies `Engine+0x30` with event `16` (`0x10`).
4. **Honest TU Boundaries & Negative Findings (No Hallucinations)**:
   - **`0x0085DC50..0x0085E180` (16 functions)** are **NOT** FrameScheduler code — a translation-unit boundary starts at `0x0085DC50`, containing `dsf_AnimClipHandle` (10 functions wrapping `0x00BCxxxx` clip duration/root-motion/sampling) and `dsf_AnimControlInstance` (6 functions for a `0x248`-byte animation control-parameter + 8-event container, including an original Reflections clamping bug in `0x0085E010`: `n = (8 - count) - n`).
   - **`0x0079D900`, `0x0079D990`, `0x0079D9C0` (3 functions)** belong to `dsf_ReplayConfigFlowState` (vtable `0x00E2D0C0`, derived from FSM base `0x00E2C2C8`), whose `OnEnter` (`0x0079D820`) queries Lua `isInReplayConfig()`.
   - **`0x0079DB50`** is a 5-byte state-flag clearer called solely by FSM state ctor `0x00792720` (`vtable 0x00E2C71C`) on `this+0x160`.
   - **`0x0079DCE0`** is a 410-byte **4-bit IMA ADPCM audio decoder** (`ImaAdpcm_DecodeBlock`) using standard tables at `0x00F2D460` / `0x00F2D4A0` and a 5-pass 10-sample first-block smoothing filter — unrelated to SimClock.
   - **No native pause refcount** exists in `0x0079D800..0x0079E000` or `Engine+0xCC` (`TimeMgr+0x188` is a boolean `sim_task.is_paused`), and **`Engine+0x790`** is not a SimClock object (it is read only by player/vehicle helpers `0x007AA130`/`0x007AA200`/`0x007AA2B0`).

---

## 2. Exhaustive Function Closure Table (All 38 Functions)

| # | VA | RVA | Size | CC | Name | Subsystem | Verified Role |
|---:|---|---|---:|---|---|---|---|
| 1 | `0x0085CF60` | `0x45CF60` | 878 | `__thiscall` | `MainLoop_Run` | `mainloop` | QPC frame pacing, overrun dispatch, 0.03333f fixed-step override, `FrameScheduler_DispatchTasks`, 120 Hz perf flush, focus pause (events 3/4) |
| 2 | `0x0085D2E0` | `0x45D2E0` | 169 | `__thiscall` | `GameApp_Run` | `mainloop` | Creates ClassFactory `0x49` into `Engine+0x124`, calls `vt+0x04`, runs `MainLoop_Run`, shuts down or fast-exits via `Engine+0x0C` + `__exit(0)` |
| 3 | `0x0085D390` | `0x45D390` | 275 | `__thiscall` | `ApplicationBase_Destruct` | `mainloop` | Reverse teardown of `0x0085CD80` services (`0x0F`, `0x0D`, `perf_handle`, `0x0C`, `0x02`, `Engine+0x2C`, slot `8`, pool `0`, `0x0E`, slot `0`, `0x00BC9140`, embedded task unlink) |
| 4 | `0x0085D4B0` | `0x45D4B0` | 161 | `__cdecl` | `FrameOverrunCallbackList_Dispatch` | `mainloop` | Mutation-safe sentinel-cursor traversal of circular callback list `0x00F0473C` with `&overrun_seconds` |
| 5 | `0x0085D5A0` | `0x45D5A0` | 114 | `__cdecl` | `Engine_DestroyNonVirtualSlot_0x0085D5A0` | `core` | Destroys `Engine[slot]` (slot `8` = `+0x20`) via non-virtual dtor `0x00868EF0` + pool/heap free (`0x5B` check) and clears slot |
| 6 | `0x0085D620` | `0x45D620` | 114 | `__cdecl` | `Engine_DestroyFilesystemSlot` | `core` | Destroys `Engine[slot]` (slot `0` = `+0x00`) via non-virtual dtor `0x0085B490` + pool/heap free (`0x5B` check) and clears slot |
| 7 | `0x0085D6A0` | `0x45D6A0` | 111 | `__cdecl` | `Engine_DestroyServiceSlot` | `core` | Generic polymorphic Engine slot destructor (`vt[0](1)` if heap `0x5B`, else `vt[0](0)` + `ClassFactory_FreeObject`) and clears slot (24+ callers) |
| 8 | `0x0085D710` | `0x45D710` | 90 | `__stdcall` | `FrameScheduler_Destroy` | `mainloop` | Unlinks circular sentinel `{next, prev}` of `dsf_FrameScheduler` (`Engine+0x2C`) and frees via pool or `GameAllocator_Free` |
| 9 | `0x0085D770` | `0x45D770` | 30 | `__thiscall` | `ApplicationBase_ScalarDeletingDestructor` | `mainloop` | Vtable `0x00E37224[0]`: calls `ApplicationBase_Destruct` + `GameAllocator_Free` if `(flags & 1)` |
| 10 | `0x0085D790` | `0x45D790` | 13 | `__thiscall` | `FrameScheduler_GetFirstTask` | `mainloop` | Returns `(*this != 0) ? (*this - 4) : 0`, mapping intrusive hook `+0x04` back to `dsf_ScheduledTask *` |
| 11 | `0x0085D7A0` | `0x45D7A0` | 127 | `__thiscall` | `FrameScheduler_RegisterTask` | `mainloop` | Clears `is_paused`, sets `remaining_ticks = period_ticks = (int64)(QPF / rate_hz)`, unlinks and appends `task+0x04` to scheduler tail |
| 12 | `0x0085D820` | `0x45D820` | 392 | `__thiscall` | `FrameScheduler_DispatchTasks` | `mainloop` | 64-bit QPC earliest-deadline loop: selects min unpaused `remaining_ticks`, advances all unpaused (`vt+0x08`), reloads & fires due task (`vt+0x04`), returns min next wait capped at 1.0s |
| 13 | `0x0085D9B0` | `0x45D9B0` | 38 | `__thiscall` | `FrameScheduler_UnregisterTask` | `mainloop` | Unlinks `task+0x04` from circular doubly-linked list and resets self-links |
| 14 | `0x0085DA60` | `0x45DA60` | 36 | `__thiscall` | `Win32Application_ScalarDeletingDestructor` | `mainloop` | Vtable `0x00E37234[0]`: sets vptr `0x00E37234`, calls `ApplicationBase_Destruct` + `GameAllocator_Free` if `(flags & 1)` |
| 15 | `0x0085DAD0` | `0x45DAD0` | 272 | `__thiscall` | `Window_MessagePump` | `mainloop` | Vtable `0x00E37234[2]` (fired at 60 Hz by `0x0085CD30`): drains Win32 messages, sets `*out_quit` on `WM_QUIT` or `+0x48`, compares top-level foreground HWND to `Engine+0x40->vt+0x08()` for `*out_unfocused` |
| 16 | `0x0085DC50` | `0x45DC50` | 3 | `__thiscall` | `AnimClipHandle_ConstructDefault` | `animation` | Trivial default ctor (`mov eax, ecx; ret`) — TU boundary at `0x0085DC50` |
| 17 | `0x0085DC60` | `0x45DC60` | 11 | `__thiscall` | `AnimClipHandle_ConstructFromPtr` | `animation` | Stores `this->clip = clip_ptr` (`+0x00`) and returns `this` |
| 18 | `0x0085DC70` | `0x45DC70` | 1 | `__thiscall` | `AnimClipHandle_Destruct` | `animation` | 1-byte no-op destructor (`ret`) |
| 19 | `0x0085DC90` | `0x45DC90` | 7 | `__thiscall` | `AnimClipHandle_GetDuration` | `animation` | Tail-jumps to `0x00BCAC50(this->clip)` returning `*(float *)(clip + 0x24)` |
| 20 | `0x0085DCE0` | `0x45DCE0` | 30 | `__thiscall` | `AnimClipHandle_GetStartTranslation` | `animation` | Calls `0x00BCB0A0(this->clip, out_pos, scratch)` returning start translation `vec4` |
| 21 | `0x0085DD00` | `0x45DD00` | 30 | `__thiscall` | `AnimClipHandle_GetStartRotation` | `animation` | Calls `0x00BCB5F0(this->clip, out_quat, scratch)` returning start rotation quaternion |
| 22 | `0x0085DD20` | `0x45DD20` | 3 | `__thiscall` | `AnimClipHandle_GetZeroFloat` | `animation` | Constant stub (`fldz; ret`) returning `0.0f` |
| 23 | `0x0085DD70` | `0x45DD70` | 83 | `__thiscall` | `AnimClipHandle_SamplePose` | `animation` | Samples animation clip at `sample_time` with duration `0x00BCAC50` via `0x00BC94B0`/`0x00BCAFE0`/`0x00BCA740`/`0x00BC9BF0` |
| 24 | `0x0085DE50` | `0x45DE50` | 124 | `__thiscall` | `AnimClipHandle_GetRootTranslationDelta` | `animation` | Computes component-wise `end_pos[0..3] - start_pos[0..3]` via `0x00BCB0A0` and 4x SSE `subss` |
| 25 | `0x0085DED0` | `0x45DED0` | 168 | `__thiscall` | `AnimClipHandle_GetRootRotationDelta` | `animation` | Calls `0x00BCB5F0`, conjugates `q_start` (`xorps 0x80000000` on XYZ), returns `q_end * conj(q_start)` via `Quat_Mul` (`0x0040B490`) |
| 26 | `0x0085DFE0` | `0x45DFE0` | 39 | `__thiscall` | `AnimControlInstance_PushEvent` | `animation` | Pushes 1 `uint32_t` event into `events[8]` (`+0x214`) if `event_count` (`+0x210`) `< 8` |
| 27 | `0x0085E010` | `0x45E010` | 77 | `__thiscall` | `AnimControlInstance_PushEvents` | `animation` | Batch-appends `count` events via `memcpy` into `+0x214` (original bug: `count = (8 - event_count) - count` on overflow) |
| 28 | `0x0085E090` | `0x45E090` | 117 | `__thiscall` | `AnimControlInstance_Reset` | `animation` | Zeros `0x248`-byte `dsf_AnimControlInstance` (incl. two `0x38`B blocks), seeds `+0x84` from LCG PRNG `0x00BA6BA0`, sets `+0x04 = owner_or_asset` |
| 29 | `0x0085E110` | `0x45E110` | 11 | `__thiscall` | `AnimControlInstance_ClearActiveHeaders` | `animation` | Zeros dwords at `+0x00`, `+0x08`, and `+0x40` |
| 30 | `0x0085E130` | `0x45E130` | 77 | `__thiscall` | `AnimControlInstance_FindParam` | `animation` | Linear scan over `param_count` (`+0x8C`, max 16) 24-byte `dsf_AnimControlParam` entries at `+0x90` |
| 31 | `0x0085E180` | `0x45E180` | 234 | `__thiscall` | `AnimControlInstance_SetParam` | `animation` | Writes 1/4/2 floats by `desc->type` (`0..3`); type `3` recursively fans out to child scalar params `desc+0x10`/`desc+0x14` |
| 32 | `0x0079D900` | `0x39D900` | 126 | `__thiscall` | `ReplayConfigFlowState_OnExit` | `ui/flow` | Vtable `0x00E2D0C0[4]`: calls `0x0085A8F0`/`0x0085C7D0`, unregisters 8 event IDs (`0x31..0x43`) + `0x42` if `is_in_replay_config (+0x160)` |
| 33 | `0x0079D990` | `0x39D990` | 41 | `__thiscall` | `ReplayConfigFlowState_Construct` | `ui/flow` | Initializes base `0x00E2C2C8`, embedded `+0x08` helper (`0x0085C990`), clears `+0x160`/`+0x161`, installs vtable `0x00E2D0C0` |
| 34 | `0x0079D9C0` | `0x39D9C0` | 87 | `__thiscall` | `ReplayConfigFlowState_Update` | `ui/flow` | Vtable `0x00E2D0C0[2]`: ticks `+0x08` via `0x0085CC70`; if `+0x161` and `*(Engine+0x370 + 0x90) == -1`, posts event `10` to `Engine+0x30` |
| 35 | `0x0079DAA0` | `0x39DAA0` | 7 | `__cdecl` | `Sim_GetSpeed` | `mainloop` | Returns `g_SimSpeed` (`0x00F2D3F0`, float, default `1.0f`) |
| 36 | `0x0079DAE0` | `0x39DAE0` | 39 | `__cdecl` | `Sim_SetSpeed` | `mainloop` | Writes `g_SimSpeed = speed`, calls `TimeMgr_SetGlobalSimRate(g_SimBaseRateScale * speed)` (`0x007975E0` -> `0x00797520`) |
| 37 | `0x0079DB50` | `0x39DB50` | 32 | `__thiscall` | `FlowStateFlags5_Clear` | `ui/flow` | Zeros 5 bytes `this[0..4]` and returns `this` (sole caller: `0x00792720` on `state+0x160`) |
| 38 | `0x0079DCE0` | `0x39DCE0` | 410 | `__cdecl` | `ImaAdpcm_DecodeBlock` | `audio` | Decodes up to `min(req, max_out, 11025)` 4-bit IMA ADPCM samples via `0x00F2D460`/`0x00F2D4A0`, plus 5x10 `0.5f` smoothing on first block |

---

## 3. Recovered Native Struct Layouts

### 3.1 `dsf_FrameScheduler` (`Engine+0x2C`, ClassFactory `0x0B`, `sizeof == 0x08`)
```c
typedef struct dsf_FrameScheduler {
    ptr32_t list_next; /* +0x00 sentinel next (points to task+0x04 or self) */
    ptr32_t list_prev; /* +0x04 sentinel prev (points to tail task+0x04 or self) */
} dsf_FrameScheduler;
```

### 3.2 `dsf_ScheduledTask` (`sizeof == 0x28` base; `0x30` scaled simulation subclass)
Verified across `0x0085D790`, `0x0085D7A0`, `0x0085D820`, `0x0085D9B0` (confirming Audit A3-001 `+0x04 list_next`, `+0x08 list_prev`) and `0x0053A740`/`0x0053A7E0`/`0x0053A910`/`0x0053A940`/`0x0053A970`:
```c
typedef struct dsf_ScheduledTask {
    ptr32_t  vftable;         /* +0x00 vt+0x04 OnTick(), vt+0x08 OnAdvanceTicks(int64) */
    ptr32_t  list_next;       /* +0x04 intrusive circular list next (hook base) */
    ptr32_t  list_prev;       /* +0x08 intrusive circular list prev */
    uint32_t _pad_0c;         /* +0x0C int64 alignment */
    int64_t  remaining_ticks; /* +0x10 signed 64-bit QPC ticks until next fire */
    int64_t  period_ticks;    /* +0x18 signed 64-bit QPC reload period = (int64)(QPF / rate_hz) */
    bool8_t  is_paused;       /* +0x20 non-zero freezes task in DispatchTasks */
    uint8_t  _pad_21[0x07];   /* +0x21..+0x27 */
    /* Scaled simulation subclass extension (TimeMgr+0x168): */
    /* float speed_scale;        +0x28 written by 0x0053A910 */
    /* float base_rate_hz;       +0x2C 120.0f, passed to RegisterTask in 0x0053A970 */
} dsf_ScheduledTask;
```

### 3.3 `dsf_ApplicationBase` / `dsf_Win32Application` (`Engine+0x28`, ClassFactory `0x0A`)
```c
typedef struct dsf_Win32Application {
    ptr32_t           vftable;                     /* +0x00 0x00E37224 base -> 0x00E37234 Win32 */
    bool8_t           pause_on_focus_loss_enabled; /* +0x04 init 1 in 0x0085CEE7 */
    uint8_t           _pad_05[3];
    ptr32_t           frame_scheduler;             /* +0x08 == Engine+0x2C (dsf_FrameScheduler*) */
    ptr32_t           perf_handle;                 /* +0x0C from perf_mgr->vt+0x08, freed vt+0x0C */
    ptr32_t           performance_manager;         /* +0x10 == Engine+0x08 */
    uint32_t          _pad_14;
    dsf_ScheduledTask message_pump_task;           /* +0x18 vtable 0x00E37218, 60.0 Hz */
    ptr32_t           message_pump_owner;          /* +0x40 (task+0x28) == this */
    bool8_t           quit_requested;              /* +0x44 (task+0x2C) MainLoop_Run exit flag */
    bool8_t           is_unfocused;                /* +0x45 (task+0x2D) foreground != main HWND */
    uint8_t           _pad_46[2];
    bool8_t           force_quit_flag;             /* +0x48 Win32 derived; set in 0x0085DA20 */
    uint8_t           _pad_49[3];
} dsf_Win32Application;
```

### 3.4 `dsf_FrameOverrunCallbackList` (`0x00F0473C`) & `dsf_FrameOverrunCallbackNode`
```c
typedef struct dsf_FrameOverrunCallbackNode {
    struct dsf_FrameOverrunCallbackNode *next; /* +0x00 */
    struct dsf_FrameOverrunCallbackNode *prev; /* +0x04 */
    void (__cdecl *callback)(const float *overrun_seconds); /* +0x08 */
} dsf_FrameOverrunCallbackNode;

typedef struct dsf_FrameOverrunCallbackList {
    dsf_FrameOverrunCallbackNode *head_next; /* +0x00 @ 0x00F0473C */
    dsf_FrameOverrunCallbackNode *head_prev; /* +0x04 @ 0x00F04740 */
} dsf_FrameOverrunCallbackList;
```

### 3.5 `dsf_SimClock120Hz` (`Engine+0x7C`) & `dsf_TimeMgr` (`Engine+0xCC`)
- **`dsf_SimClock120Hz` (`Engine+0x7C`)**:
  - `+0x00`: `uint32_t frame_tick_reset` (zeroed in `Engine_FrameUpdate` `0x00598870`)
  - `+0x04`: `float interp_alpha` (**Audit A3-008 resolved**: written by `0x0053A940` via `0x0053A740` = `1.0f - (remaining_sec / period_sec)`)
  - `+0x08`: `int32_t tick_count_120hz` (incremented in `Simulation_Tick120Hz` `0x00538270`)
- **`dsf_TimeMgr` (`Engine+0xCC`)**:
  - `+0x168`: `dsf_ScheduledTask sim_task` (with `+0x188` = `sim_task.is_paused`, `+0x190` = `speed_scale`, `+0x194` = `base_rate_hz = 120.0f`)
  - Global speed state: `g_SimBaseRateScale` (`0x00F2D3EC`, default `1.0f`) and `g_SimSpeed` (`0x00F2D3F0`, default `1.0f`).

### 3.6 Adjacent TU Structs Verified in Band 1A
- **`dsf_AnimClipHandle`** (`sizeof == 0x04`): `+0x00 void *clip` (`clip+0x24 = float duration`).
- **`dsf_AnimControlInstance`** (`sizeof == 0x248`): `+0x00 state_00`, `+0x04 owner_or_asset`, `+0x08 block_a[0x38]`, `+0x40 block_b[0x38]`, `+0x84 float random_phase`, `+0x8C uint32_t param_count`, `+0x90 dsf_AnimControlParam params[16]` (stride `0x18`: `+0x00 param_id`, `+0x04 float values[4]`, `+0x14 desc`), `+0x210 uint32_t event_count`, `+0x214 uint32_t events[8]`, `+0x234 bool8_t`, `+0x238 uint32_t`, `+0x23C float`, `+0x240 float`, `+0x244 uint32_t`.
- **`dsf_ReplayConfigFlowState`** (`vtable 0x00E2D0C0`): `+0x00 vftable`, `+0x08 fsm_helper[0x158]`, `+0x160 bool8_t is_in_replay_config`, `+0x161 bool8_t pending_flow_transition`.
- **`dsf_ImaAdpcmState`** (`sizeof == 0x14`): `+0x00 int16_t predictor`, `+0x02 uint8_t step_index`, `+0x03 uint8_t nibble_toggle`, `+0x04 int32_t byte_offset`, `+0x08 int32_t samples_to_decode`, `+0x0C int32_t max_output_samples`, `+0x10 int32_t base_byte_offset`.

---

## 4. Standalone C11 Reconstruction Specification

Designed to match `src/dsf_reconstructions.h` conventions (portable C11, `-std=c11 -Wall -Wextra -Werror`, zero OS dependencies by injecting `qpc_freq_hz` directly).

### 4.1 64-Bit QPC Discrete-Event `FrameScheduler` (`0x0085D7A0`, `0x0085D820`, `0x0085D9B0`, `0x0053A740`, `0x0053A7E0`)

```c
typedef struct dsf_c11_ScheduledTask dsf_c11_ScheduledTask;

typedef void (*dsf_task_on_tick_fn)(dsf_c11_ScheduledTask *task, void *user);
typedef void (*dsf_task_on_advance_fn)(dsf_c11_ScheduledTask *task, int64_t step_ticks, void *user);

struct dsf_c11_ScheduledTask {
    dsf_c11_ScheduledTask *next;       /* circular intrusive link (mirrors +0x04) */
    dsf_c11_ScheduledTask *prev;       /* circular intrusive link (mirrors +0x08) */
    int64_t                remaining_ticks; /* mirrors +0x10 */
    int64_t                period_ticks;    /* mirrors +0x18 */
    bool                   is_paused;       /* mirrors +0x20 */
    float                  base_rate_hz;    /* mirrors +0x2C */
    float                  speed_scale;     /* mirrors +0x28 */
    dsf_task_on_tick_fn    on_tick;         /* mirrors vt+0x04 */
    dsf_task_on_advance_fn on_advance;      /* mirrors vt+0x08 */
    void                  *user;
};

typedef struct dsf_c11_FrameScheduler {
    dsf_c11_ScheduledTask sentinel;         /* next/prev self-linked when empty */
    float                 qpc_freq_float;   /* mirrors g_QpcFreqFloat (0x00FEA750) */
} dsf_c11_FrameScheduler;
```

**Exact Behavioral Contracts:**
1. **`dsf_sched_init(sched, qpc_freq_hz)`**: Self-links `sentinel.next = sentinel.prev = &sentinel`; stores `qpc_freq_float = (float)qpc_freq_hz`.
2. **`dsf_sched_register_task(sched, task, rate_hz)`** (`0x0085D7A0`):
   - `task->is_paused = false;`
   - `int64_t period = (int64_t)(sched->qpc_freq_float / rate_hz);` (truncation toward zero, matching x86 `_ftol2`).
   - `task->remaining_ticks = period; task->period_ticks = period;`
   - Unlinks `task` if already linked, then inserts immediately before `&sched->sentinel` (tail append).
3. **`dsf_sched_unregister_task(task)`** (`0x0085D9B0`): Unlinks `task` and resets `task->next = task->prev = task`.
4. **`dsf_sched_pause_task(task, paused)`**: Sets `task->is_paused = paused` without altering `remaining_ticks` (mirrors `0x0053A805` when `hz == 0.0f`).
5. **`dsf_sched_set_task_frequency(sched, task, hz)`** (`0x0053A7E0`):
   - If `hz == 0.0f`: sets `task->is_paused = true` and returns.
   - Else: `task->is_paused = false;` computes `new_period = (int64_t)((1.0f / hz) * sched->qpc_freq_float)` and rescales `remaining_ticks` proportionally: `rem_ratio = ((float)task->remaining_ticks / QPF) / ((float)task->period_ticks / QPF); task->remaining_ticks = (int64_t)(rem_ratio * ((float)new_period / QPF) * QPF); task->period_ticks = new_period;` (guarded for `period_ticks > 0`).
6. **`dsf_sched_task_interp_alpha(sched, task)`** (`0x0053A740`):
   - Returns `1.0f - (((float)task->remaining_ticks / QPF) / ((float)task->period_ticks / QPF))`.
7. **`dsf_sched_advance_all(sched, step_ticks)`** (inner loop of `0x0085D820`):
   - For every `task` in list order where `!task->is_paused`: `task->remaining_ticks -= step_ticks; if (task->on_advance) task->on_advance(task, step_ticks, task->user);`.
8. **`dsf_sched_dispatch_tasks(sched, budget_ticks)`** (`0x0085D820`, returns `int64_t out_next_wait`):
   - `int64_t next_wait = (int64_t)sched->qpc_freq_float;` (1.0s cap).
   - If list empty, return `next_wait`.
   - Loop:
     1. Start `min_task = first task`; scan remaining tasks: if `!t->is_paused && (min_task->is_paused || t->remaining_ticks < min_task->remaining_ticks)`, `min_task = t`.
     2. `bool will_fire = (!min_task->is_paused) && (budget_ticks >= min_task->remaining_ticks);`
     3. `int64_t step = will_fire ? min_task->remaining_ticks : budget_ticks;`
     4. Call `dsf_sched_advance_all(sched, step)`.
     5. If `!will_fire`: return `(min_task->remaining_ticks < next_wait) ? min_task->remaining_ticks : next_wait;` (exact match to `0x0085D972..0x0085D99C`).
     6. `budget_ticks -= step; min_task->remaining_ticks = min_task->period_ticks; if (min_task->on_tick) min_task->on_tick(min_task, min_task->user);` and repeat.

### 4.2 `SimTimeController` (`0x0079DAA0`, `0x0079DAB0`, `0x0079DAE0`, `0x007975E0`, `0x00797520`)

```c
typedef void (*dsf_pause_event_fn)(uint32_t event_id, void *user); /* 15=sim_pause, 16=sim_resume */

typedef struct dsf_c11_SimTimeController {
    float                   sim_speed;        /* mirrors g_SimSpeed (0x00F2D3F0), init 1.0f */
    float                   base_rate_scale;  /* mirrors g_SimBaseRateScale (0x00F2D3EC), init 1.0f */
    uint32_t                pause_refcount;   /* C11 host-side composable pause stack (native uses boolean sim_task.is_paused) */
    dsf_c11_FrameScheduler *scheduler;
    dsf_c11_ScheduledTask  *sim_task;         /* mirrors TimeMgr+0x168 (base_rate_hz = 120.0f) */
    dsf_pause_event_fn      on_pause_event;   /* optional callback for Engine+0x30 events 15/16 */
    void                   *user;
} dsf_c11_SimTimeController;
```

**Exact Behavioral Contracts:**
1. **`dsf_sim_time_init(ctrl, sched, sim_task, base_hz)`**: Sets `sim_speed = 1.0f`, `base_rate_scale = 1.0f`, `pause_refcount = 0`, `sim_task->base_rate_hz = base_hz` (`120.0f`), `sim_task->speed_scale = 1.0f`.
2. **`dsf_sim_time_get_speed(ctrl)`** (`0x0079DAA0`): Returns `ctrl->sim_speed`.
3. **`dsf_sim_time_effective_rate(ctrl)`**: Returns `(ctrl->pause_refcount > 0) ? 0.0f : (ctrl->base_rate_scale * ctrl->sim_speed)`.
4. **`dsf_sim_time_apply_rate(ctrl)`** (`0x00797520` -> `0x0053A910` -> `0x0053A7E0`):
   - Computes `float rate = dsf_sim_time_effective_rate(ctrl);`
   - Checks edge transition against `bool was_paused = ctrl->sim_task->is_paused;`:
     - If `!was_paused && rate == 0.0f`: fires `on_pause_event(15, user)` (`0x0F`).
     - If `was_paused && rate != 0.0f`: fires `on_pause_event(16, user)` (`0x10`).
   - Updates `ctrl->sim_task->speed_scale = rate;` and calls `dsf_sched_set_task_frequency(ctrl->scheduler, ctrl->sim_task, ctrl->sim_task->base_rate_hz * rate);`.
5. **`dsf_sim_time_set_speed(ctrl, speed)`** (`0x0079DAE0`): Writes `ctrl->sim_speed = speed;` and calls `dsf_sim_time_apply_rate(ctrl)`.
6. **`dsf_sim_time_set_base_scale(ctrl, scale)`** (`0x0079DAB0`): Writes `ctrl->base_rate_scale = scale;` and calls `dsf_sim_time_apply_rate(ctrl)`.
7. **`dsf_sim_time_push_pause(ctrl)` / `dsf_sim_time_pop_pause(ctrl)`** (composable C11 extension): Increments/decrements `pause_refcount` (clamped at 0) and calls `dsf_sim_time_apply_rate(ctrl)` so nested pause requests cleanly freeze/restore `sim_speed` without clobbering `ctrl->sim_speed`.


---

# Campaign C — Band 1B Analysis Report (`0x005AA3C0`–`0x005AB700`)

- **Target:** `Driver.exe` PC 1.04 (`image_base = 0x00400000`)
- **Scope:** First half of the Reflections Camera Controller translation unit (`work/band1/batch1b_vas.txt`, **51 functions**, `0x005AA3C0`–`0x005AB700`)
- **Sources:** `work/band1/camera_part1.c` (35 functions: `0x005AA3C0`–`0x005AB540`) + direct PE `.text`/`.rdata` Capstone disassembly of `Driver.exe` for the 16 getter/setter functions truncated from `camera_part1.c` (`0x005AB570`–`0x005AB700`) and cross-verification of callees, Lua wrappers, and vtables.
- **Closure:** **51 / 51 functions** (`confirmed-static`), **40 struct fields**, **4 globals**.

## Key Architectural Discoveries

1. **`Engine+0x348` (slot `0xD2`) is `dsf_CameraSystem*` (vtable `0x00DE5090`) — NOT `mission_activity_manager`:**
   - Previously unmapped (`_pad_348`) in `Engine.h` and labeled `hypothesis: mission_activity_manager` in `engine-manager-table.md`.
   - Statically confirmed as the top-level camera facade (`this` for `0x005AA3C0`–`0x005AB450`) via `Engine_GetSlot(0xD2)` in `LuaWrap_camera_newBehaviour`, `camera.CreateCamera`, all `camera.*` Lua property wrappers, `IntelligentCamera.*`, and `AbilityController_*`.
   - Owns `is_suspended` at `+0x04` (checked by `CameraController_Tick` @ `0x005AC8B0`), and creates/destroys three child Engine services:
     - **`Engine+0x2C0` (slot `0xB0`)**: Camera sub-controller (2 per-viewport ClassFactory `0x0B` instances via `0x0060DBF0`/`0x0060DC00`, ticked via vtable `+0x08` in `0x005AAB90`).
     - **`Engine+0x34C` (slot `0xD3`)**: `dsf_CameraController*` (vtable `0x00DE5128`, active camera `KeyedMap16` at `+0x08..+0xBC`, handle allocator `0x005AC5A0`).
     - **`Engine+0x350` (slot `0xD4`)**: `dsf_CameraSceneManager*` (cutscene/spline/blend scene manager, init `0x005AE4B0`, suspend `0x005ACC10`, resume `0x005ADAF0`, tick `0x005ADFE0`).
2. **Complete Camera Behaviour Type Taxonomy (`dsf_Camera+0x1F0`, enum `0..9`):**

| `behaviour_type` | ClassFactory ID | Factory Function | Ctor / Init | Lua `newBehaviour` Name | Near Z | Far Z |
|---:|---:|---|---|---|---:|---:|
| `0` | `0x97` | `CameraSystem_CreateBaseCamera` (`0x005AA4C0`) | `0x005B5A20` | *(default / nil)* | `0.02f` (default) | `20000.0f` |
| `1` | `0x98` | `CameraSystem_SetBehaviourDynamicVehicleChase` (`0x005AA520`) | `0x005B09C0` | `Dynamic_Vehicle_Chase` | `0.02f` | `20000.0f` |
| `2` | `0x9D` | `CameraSystem_SetBehaviourVehicleChaseTarget` (`0x005AA5B0`) | `0x005B4720` | *(native `0x007E3590`)* | `0.02f` | `20000.0f` |
| `3` | `0x99` | `CameraSystem_SetBehaviourDynamicVehicleBumper` (`0x005AA640`) | `0x005B5630` | `Dynamic_Vehicle_Bumper` | `0.014f` | `20000.0f` |
| `4` | `0x9B` | `CameraSystem_SetBehaviourDriverEye` (`0x005AA6D0`) | `0x005B7C70` | `Driver_Eye` | `0.0035f` | `20000.0f` |
| `5` | `0x9C` | `CameraSystem_SetBehaviourDriverEyeTarget` (`0x005AA7F0`) | `0x005B8E20` | *(native `0x007E3590`)* | `0.0035f` | `20000.0f` |
| `6` | `0x9F` | `CameraSystem_CreateZapCamera` (`0x005AA880`) | `0x005A9B60` | *(Zap / Shift)* | `0.02f` | `20000.0f` |
| `7` | `0xA0` | `CameraSystem_CreateSphericalCamera` (`0x005AA970`) | `0x005A9B60` | `Spherical` | `0.02f` | `20000.0f` |
| `8` | `0xA3` | `CameraSystem_CreateIntelligentCamera` (`0x005AAA50`) | `0x005BB0E0` | `ICam` (`IntelligentCamera`) | `0.02f` | `20000.0f` |
| `9` | `0x9A` | `CameraSystem_SetBehaviourBonnet` (`0x005AA760`) | `0x005CD460` | `Bonnet` | `0.0026f` | `20000.0f` |

3. **Camera Effect Broadcast & Listener Architecture (`0x005AAD70`–`0x005AB3B0`):**
   - Every `dsf_Camera` embeds a `dsf_CameraEffectSystem` at `+0x208` supporting 4 effect slots (`type 1` at `+0x120`, `type 2 = Ram` at `+0x15C`, `type 3 = Nitro` at `+0x7C`, `type 4` at `+0x20C`) and a 4-slot listener array at `+0x21C` (`count` at `+0x22C`).
   - `AbilityController` drives Nitro (`0x005AB260`) and Ram (`0x005AB310`, `0x005AAEB0`, `0x005AAF10`) camera effects per viewport by passing a 32-byte `dsf_CameraEffectParams` value struct, and registers/unregisters `PlayerAbilityController+0x04` across all active cameras (`0x005AAF70`/`0x005AAFF0`).
4. **Complete `dsf_Camera` Transform/Projection/Metadata Accessor Block (`0x005AB4B0`–`0x005AB700`):**
   - 1-to-1 confirmed against `camera.matrix`, `camera.prev_matrix`, `camera.fov`, `camera.aspect_ratio`, `camera.nearz`, `camera.farz`, `camera.viewport`, and `camera.stepType` Lua wrappers; every mutator sets `matrices_dirty` (`+0x204 = 1`).

## Exhaustive Function Table (51 / 51 Functions)

| # | VA | RVA | Size | CC | Name | Signature | Summary |
|---:|---|---|---:|---|---|---|---|
| 1 | `0x005AA3C0` | `0x1AA3C0` | 173 | `__thiscall` | `CameraSystem_Initialize` | `void __thiscall CameraSystem_Initialize(dsf_CameraSystem *this)` | Initializes the Engine+0x348 (slot 0xD2) CameraSystem facade. |
| 2 | `0x005AA4A0` | `0x1AA4A0` | 30 | `__thiscall` | `CameraSystem_AllocateCameraHandle` | `uint32_t __thiscall CameraSystem_AllocateCameraHandle(dsf_CameraSystem *this)` | Facade wrapper that tail-jumps to CameraController_AllocateHandle (0x005AC5A0) on Engine+0x34C (dsf_CameraController), returning a unique non-colliding uint32_t camera handle (skipping 0xFFFFFFFF). |
| 3 | `0x005AA4C0` | `0x1AA4C0` | 93 | `__thiscall` | `CameraSystem_CreateBaseCamera` | `void __thiscall CameraSystem_CreateBaseCamera(dsf_CameraSystem *this, uint32_t camera_handle)` | Instantiates ClassFactory ID 0x97 (base/null-behaviour dsf_Camera), initializes it via 0x005B5A20(camera_handle) (which calls 0x005A9B60(handle, 0) setting behaviour_type=0), and registers it in Engine+0x34C (dsf_CameraController) via 0x005AC730(cam, &camera_handle, 0). |
| 4 | `0x005AA520` | `0x1AA520` | 139 | `__thiscall` | `CameraSystem_SetBehaviourDynamicVehicleChase` | `void __thiscall CameraSystem_SetBehaviourDynamicVehicleChase(dsf_CameraSystem *this, uint32_t camera_handle, dsf_GameVehicle *vehicle, void *pad)` | Instantiates ClassFactory ID 0x98 ('Dynamic_Vehicle_Chase' behaviour, LuaWrap_camera_newBehaviour switch case 2), initializes via 0x005B09C0(handle, vehicle, pad, 1) (behaviour_type=1), registers into Engine+0x34C via 0x005AC730(cam, &handle, 1) (preserving prior camera state), and sets near_z=0. |
| 5 | `0x005AA5B0` | `0x1AA5B0` | 142 | `__thiscall` | `CameraSystem_SetBehaviourVehicleChaseTarget` | `void __thiscall CameraSystem_SetBehaviourVehicleChaseTarget(dsf_CameraSystem *this, uint32_t camera_handle, dsf_GameVehicle *vehicle, dsf_GameVehicle *target_vehicle, void *pad)` | Instantiates ClassFactory ID 0x9D (target-tracking chase subclass of 0x98, behaviour_type=2), initializes via 0x005B4720(handle, vehicle, target_vehicle, pad) (calls 0x005B09C0(handle, vehicle, pad, 2), stores target_vehicle at +0x694, calls GameVehicle::0x008CE0F0(1)), registers via 0x005AC730(cam, &handle, 0), and sets near_z=0. |
| 6 | `0x005AA640` | `0x1AA640` | 137 | `__thiscall` | `CameraSystem_SetBehaviourDynamicVehicleBumper` | `void __thiscall CameraSystem_SetBehaviourDynamicVehicleBumper(dsf_CameraSystem *this, uint32_t camera_handle, dsf_GameVehicle *vehicle, void *pad)` | Instantiates ClassFactory ID 0x99 ('Dynamic_Vehicle_Bumper' behaviour, LuaWrap_camera_newBehaviour switch case 4), initializes via 0x005B5630(handle, vehicle, pad) (behaviour_type=3), registers via 0x005AC730(cam, &handle, 1), and sets near_z=0. |
| 7 | `0x005AA6D0` | `0x1AA6D0` | 139 | `__thiscall` | `CameraSystem_SetBehaviourDriverEye` | `void __thiscall CameraSystem_SetBehaviourDriverEye(dsf_CameraSystem *this, uint32_t camera_handle, dsf_GameVehicle *vehicle, void *pad)` | Instantiates ClassFactory ID 0x9B ('Driver_Eye' cockpit behaviour, LuaWrap_camera_newBehaviour switch case 7), initializes via 0x005B7C70(handle, vehicle, pad, 4) (behaviour_type=4), registers via 0x005AC730(cam, &handle, 1), and sets near_z=0. |
| 8 | `0x005AA760` | `0x1AA760` | 137 | `__thiscall` | `CameraSystem_SetBehaviourBonnet` | `void __thiscall CameraSystem_SetBehaviourBonnet(dsf_CameraSystem *this, uint32_t camera_handle, dsf_GameVehicle *vehicle, void *pad)` | Instantiates ClassFactory ID 0x9A ('Bonnet' hood-camera behaviour, LuaWrap_camera_newBehaviour switch case 9), initializes via 0x005CD460(handle, vehicle, pad) (behaviour_type=9), registers via 0x005AC730(cam, &handle, 1), and sets near_z=0. |
| 9 | `0x005AA7F0` | `0x1AA7F0` | 137 | `__thiscall` | `CameraSystem_SetBehaviourDriverEyeTarget` | `void __thiscall CameraSystem_SetBehaviourDriverEyeTarget(dsf_CameraSystem *this, uint32_t camera_handle, dsf_GameVehicle *vehicle, dsf_GameVehicle *target_vehicle)` | Instantiates ClassFactory ID 0x9C (target-tracking Driver_Eye subclass of 0x9B, behaviour_type=5), initializes via 0x005B8E20(handle, vehicle, target_vehicle) (calls 0x005B7C70(handle, vehicle, 0, 5), stores target_vehicle at +0x518, calls GameVehicle::0x008CE0F0(8)), registers via 0x005AC730(cam, &handle, 0), and sets near_z=0. |
| 10 | `0x005AA880` | `0x1AA880` | 240 | `__thiscall` | `CameraSystem_CreateZapCamera` | `dsf_Camera ** __thiscall CameraSystem_CreateZapCamera(dsf_CameraSystem *this, dsf_Camera **out_camera, uint32_t camera_handle)` | Instantiates ClassFactory ID 0x9F (dsf_ZapCamera, behaviour_type=6) for Shift/Zap aerial camera mode. |
| 11 | `0x005AA970` | `0x1AA970` | 210 | `__thiscall` | `CameraSystem_CreateSphericalCamera` | `dsf_Camera ** __thiscall CameraSystem_CreateSphericalCamera(dsf_CameraSystem *this, dsf_Camera **out_camera, uint32_t camera_handle, const dsf_vec4f *center, float radius, float damping, float rotation, uint8_t user_control)` | Instantiates ClassFactory ID 0xA0 ('Spherical' orbit camera behaviour, LuaWrap_camera_newBehaviour switch case 8, behaviour_type=7). |
| 12 | `0x005AAA50` | `0x1AAA50` | 170 | `__thiscall` | `CameraSystem_CreateIntelligentCamera` | `dsf_Camera ** __thiscall CameraSystem_CreateIntelligentCamera(dsf_CameraSystem *this, dsf_Camera **out_camera, uint32_t camera_handle)` | Instantiates ClassFactory ID 0xA3 (dsf_IntelligentCamera / 'ICam', behaviour_type=8), initializes via 0x005BB0E0(handle) (0x005A9B60(handle, 8)), registers via 0x005AC730(cam, &handle, 0), and sets cam+0x40FE (is_multiplayer_mode) to 1 if *(int*)(Engine+0x630 + 0x3C) != 0 (active online session) or *(uint8_t*)(Engine+0x3B0) != 0 (split-screen/session active), else 0. |
| 13 | `0x005AAB70` | `0x1AAB70` | 30 | `__thiscall` | `CameraSystem_DeleteBehaviour` | `void __thiscall CameraSystem_DeleteBehaviour(dsf_CameraSystem *this, uint32_t camera_handle)` | Facade wrapper that tail-jumps to camera_deleteBehaviour (0x005AC9A0) on Engine+0x34C (dsf_CameraController), stripping the camera's active behaviour and replacing it with a base ClassFactory 0x97 camera. |
| 14 | `0x005AAB90` | `0x1AAB90` | 99 | `__thiscall` | `CameraSystem_TickRealTime` | `void __thiscall CameraSystem_TickRealTime(dsf_CameraSystem *this)` | Real-time (pass=1) camera subsystem tick. |
| 15 | `0x005AAC30` | `0x1AAC30` | 64 | `__thiscall` | `CameraSystem_GetCameraByHandle` | `dsf_Camera ** __thiscall CameraSystem_GetCameraByHandle(dsf_CameraSystem *this, dsf_Camera **out_camera, uint32_t camera_handle)` | Looks up an active dsf_Camera* by unique handle. |
| 16 | `0x005AAC70` | `0x1AAC70` | 64 | `__thiscall` | `CameraSystem_GetCameraByViewport` | `dsf_Camera ** __thiscall CameraSystem_GetCameraByViewport(dsf_CameraSystem *this, dsf_Camera **out_camera, int32_t viewport_index)` | Looks up the active dsf_Camera* assigned to viewport_index (0=P1, 1=P2). |
| 17 | `0x005AACB0` | `0x1AACB0` | 64 | `__thiscall` | `CameraSystem_GetCameraByType` | `dsf_Camera ** __thiscall CameraSystem_GetCameraByType(dsf_CameraSystem *this, dsf_Camera **out_camera, int32_t behaviour_type)` | Looks up the first active dsf_Camera* matching behaviour_type (enum 0. |
| 18 | `0x005AACF0` | `0x1AACF0` | 30 | `__thiscall` | `CameraSystem_DeleteCamera` | `void __thiscall CameraSystem_DeleteCamera(dsf_CameraSystem *this, uint32_t camera_handle)` | Facade wrapper that tail-jumps to camera_delete (0x005AC810) on Engine+0x34C (dsf_CameraController), removing and freeing the camera with the given handle. |
| 19 | `0x005AAD10` | `0x1AAD10` | 39 | `__thiscall` | `CameraSystem_Suspend` | `void __thiscall CameraSystem_Suspend(dsf_CameraSystem *this)` | Suspends camera updates during cutscenes/world suspension. |
| 20 | `0x005AAD40` | `0x1AAD40` | 39 | `__thiscall` | `CameraSystem_Resume` | `void __thiscall CameraSystem_Resume(dsf_CameraSystem *this)` | Resumes camera updates after world suspension. |
| 21 | `0x005AAD70` | `0x1AAD70` | 150 | `__cdecl` | `CameraSystem_StopViewportEffect` | `void __cdecl CameraSystem_StopViewportEffect(dsf_CameraEffectParams params, int32_t viewport_index)` | Snapshots the active camera map at Engine+0x34C+0x08 via 0x005AA2E0, iterates all cameras matching Camera_GetViewport(cam) == viewport_index, and invokes CameraEffectSystem_StopEffect (0x005AEC60) on cam+0x208 with the 32-byte params copy (dispatches by params. |
| 22 | `0x005AAE10` | `0x1AAE10` | 150 | `__cdecl` | `CameraSystem_UpdateViewportEffect` | `void __cdecl CameraSystem_UpdateViewportEffect(dsf_CameraEffectParams params, int32_t viewport_index)` | Snapshots the active camera map at Engine+0x34C+0x08 via 0x005AA2E0, iterates all cameras matching Camera_GetViewport(cam) == viewport_index, and invokes CameraEffectSystem_UpdateEffect (0x005AEC90) on cam+0x208 with the 32-byte params copy (dispatches by params. |
| 23 | `0x005AAEB0` | `0x1AAEB0` | 90 | `__thiscall` | `CameraSystem_UpdateRamEffectValues` | `void __thiscall CameraSystem_UpdateRamEffectValues(dsf_CameraSystem *this, int32_t viewport_index, float param_0, float param_1)` | Updates runtime float parameters of the Ram ability camera effect (effect_type=2, handler at CameraEffectSystem+0x15C / 0x005D0EF0) for viewport_index. |
| 24 | `0x005AAF10` | `0x1AAF10` | 86 | `__thiscall` | `CameraSystem_UpdateRamEffectState` | `void __thiscall CameraSystem_UpdateRamEffectState(dsf_CameraSystem *this, int32_t viewport_index, int32_t ram_state)` | Updates the integer state field (+0x64) of the Ram ability camera effect (effect_type=2, handler 0x005D0EF0) for viewport_index. |
| 25 | `0x005AAF70` | `0x1AAF70` | 113 | `__thiscall` | `CameraSystem_RegisterEffectListener` | `void __thiscall CameraSystem_RegisterEffectListener(dsf_CameraSystem *this, void *listener)` | Snapshots the active camera map at Engine+0x34C+0x08 via 0x005AA2E0 and invokes CameraEffectSystem_AddListener (0x005AED60, appends unique listener pointer into fixed 4-slot array at cam+0x208+0x21C, count at +0x22C) on every camera. |
| 26 | `0x005AAFF0` | `0x1AAFF0` | 113 | `__thiscall` | `CameraSystem_UnregisterEffectListener` | `void __thiscall CameraSystem_UnregisterEffectListener(dsf_CameraSystem *this, void *listener)` | Snapshots the active camera map at Engine+0x34C+0x08 via 0x005AA2E0 and invokes CameraEffectSystem_RemoveListener (0x005AEDC0, linear-searches and erases listener from 4-slot array at cam+0x208+0x21C, decrementing count at +0x22C) on every camera. |
| 27 | `0x005AB1C0` | `0x1AB1C0` | 159 | `__cdecl` | `CameraSystem_StartViewportEffect` | `void __cdecl CameraSystem_StartViewportEffect(dsf_CameraEffectParams params, int32_t viewport_index)` | Snapshots the active camera map at Engine+0x34C+0x08 via 0x005AA2E0, iterates all cameras matching Camera_GetViewport(cam) == viewport_index, and invokes CameraEffectSystem_StartEffect (0x005AEB50(cam, params)) on cam+0x208 (dispatches by params. |
| 28 | `0x005AB260` | `0x1AB260` | 169 | `__thiscall` | `CameraSystem_SetNitroEffect` | `void __thiscall CameraSystem_SetNitroEffect(dsf_CameraSystem *this, int32_t viewport_index, uint8_t enable, float param_0, float param_1, float param_2, float param_3, float param_4, float param_5)` | Enables or disables the Nitro ability camera effect (effect_type=3, handler at CameraEffectSystem+0x7C) for viewport_index. |
| 29 | `0x005AB310` | `0x1AB310` | 146 | `__thiscall` | `CameraSystem_SetRamEffect` | `void __thiscall CameraSystem_SetRamEffect(dsf_CameraSystem *this, int32_t viewport_index, uint8_t enable, float param_0, float param_1, float max_zoom_out_dist, float shake_scale)` | Enables or disables the Ram ability camera effect (effect_type=2, handler at CameraEffectSystem+0x15C) for viewport_index. |
| 30 | `0x005AB3B0` | `0x1AB3B0` | 145 | `__thiscall` | `CameraSystem_SetEffectType4` | `void __thiscall CameraSystem_SetEffectType4(dsf_CameraSystem *this, uint8_t enable, float param_0, float param_1, int32_t viewport_index)` | Enables or disables camera effect type 4 (handler at CameraEffectSystem+0x20C / 0x005D02D0 / 0x005D02F0 / 0x005D0320) for viewport_index. |
| 31 | `0x005AB450` | `0x1AB450` | 69 | `__thiscall` | `CameraSystem_ScalarDeletingDestructor` | `void __thiscall CameraSystem_ScalarDeletingDestructor(dsf_CameraSystem *this, uint8_t flags)` | Scalar deleting destructor (vtable 0x00DE5090 slot 0) for dsf_CameraSystem (Engine+0x348). |
| 32 | `0x005AB4B0` | `0x1AB4B0` | 78 | `__thiscall` | `Camera_InterpolateRenderMatrix` | `void __thiscall Camera_InterpolateRenderMatrix(dsf_Camera *this, float alpha)` | Interpolates between this->prev_matrix (+0x148) and this->matrix (+0x108) using factor alpha via matrix/transform interpolation helper 0x00BA86E0(out, &prev_matrix, &matrix, alpha, 1, 2), copies the 64-byte result into this->render_matrix (+0xC8), and sets this->matrices_dirty (+0x204) = 1. |
| 33 | `0x005AB500` | `0x1AB500` | 45 | `__thiscall` | `Camera_SnapshotPreviousState` | `void __thiscall Camera_SnapshotPreviousState(dsf_Camera *this)` | Vtable slot +0x1C (index 7) of dsf_Camera (0x00DE50B8; also reached via thunk 0x005A9B20). |
| 34 | `0x005AB530` | `0x1AB530` | 7 | `__thiscall` | `Camera_GetViewport` | `int32_t __thiscall Camera_GetViewport(const dsf_Camera *this)` | Returns this->viewport (+0x1EC: 0=player 0 viewport, 1=player 1 viewport, 2=unassigned). |
| 35 | `0x005AB540` | `0x1AB540` | 33 | `__thiscall` | `Camera_SetMatrix` | `void __thiscall Camera_SetMatrix(dsf_Camera *this, const dsf_mat44f *matrix)` | Copies 16 dwords (64-byte 4x4 transform matrix) from matrix into this->matrix (+0x108) and sets this->matrices_dirty (+0x204) = 1. |
| 36 | `0x005AB570` | `0x1AB570` | 7 | `__thiscall` | `Camera_GetMatrix` | `dsf_mat44f * __thiscall Camera_GetMatrix(dsf_Camera *this)` | Returns pointer to this->matrix (+0x108: lea eax, [ecx+0x108]; ret). |
| 37 | `0x005AB580` | `0x1AB580` | 33 | `__thiscall` | `Camera_SetPrevMatrix` | `void __thiscall Camera_SetPrevMatrix(dsf_Camera *this, const dsf_mat44f *prev_matrix)` | Copies 16 dwords (64-byte 4x4 matrix) from prev_matrix into this->prev_matrix (+0x148) and sets this->matrices_dirty (+0x204) = 1. |
| 38 | `0x005AB5B0` | `0x1AB5B0` | 7 | `__thiscall` | `Camera_GetPrevMatrix` | `dsf_mat44f * __thiscall Camera_GetPrevMatrix(dsf_Camera *this)` | Returns pointer to this->prev_matrix (+0x148: lea eax, [ecx+0x148]; ret). |
| 39 | `0x005AB5C0` | `0x1AB5C0` | 7 | `__thiscall` | `Camera_GetFov` | `float __thiscall Camera_GetFov(const dsf_Camera *this)` | Returns this->fov_radians (+0x1E0: fld dword ptr [ecx+0x1E0]; ret). |
| 40 | `0x005AB600` | `0x1AB600` | 24 | `__thiscall` | `Camera_SetFov` | `void __thiscall Camera_SetFov(dsf_Camera *this, float fov_radians)` | Writes fov_radians into this->fov_radians (+0x1E0) and sets this->matrices_dirty (+0x204) = 1. |
| 41 | `0x005AB620` | `0x1AB620` | 24 | `__thiscall` | `Camera_SetPrevFov` | `void __thiscall Camera_SetPrevFov(dsf_Camera *this, float prev_fov_radians)` | Writes prev_fov_radians into this->prev_fov_radians (+0x1E4, interpolated against +0x1E0 in 0x005AC110 and snapshotted in 0x005AB500) and sets this->matrices_dirty (+0x204) = 1. |
| 42 | `0x005AB640` | `0x1AB640` | 7 | `__thiscall` | `Camera_GetAspectRatio` | `float __thiscall Camera_GetAspectRatio(const dsf_Camera *this)` | Returns this->aspect_ratio (+0x1E8: fld dword ptr [ecx+0x1E8]; ret). |
| 43 | `0x005AB650` | `0x1AB650` | 24 | `__thiscall` | `Camera_SetAspectRatio` | `void __thiscall Camera_SetAspectRatio(dsf_Camera *this, float aspect_ratio)` | Writes aspect_ratio into this->aspect_ratio (+0x1E8) and sets this->matrices_dirty (+0x204) = 1. |
| 44 | `0x005AB670` | `0x1AB670` | 7 | `__thiscall` | `Camera_GetNearZ` | `float __thiscall Camera_GetNearZ(const dsf_Camera *this)` | Returns raw this->near_z (+0x1D8: fld dword ptr [ecx+0x1D8]; ret; default 0. |
| 45 | `0x005AB680` | `0x1AB680` | 24 | `__thiscall` | `Camera_SetNearZ` | `void __thiscall Camera_SetNearZ(dsf_Camera *this, float near_z)` | Writes near_z into this->near_z (+0x1D8) and sets this->matrices_dirty (+0x204) = 1. |
| 46 | `0x005AB6A0` | `0x1AB6A0` | 7 | `__thiscall` | `Camera_GetFarZ` | `float __thiscall Camera_GetFarZ(const dsf_Camera *this)` | Returns this->far_z (+0x1DC: fld dword ptr [ecx+0x1DC]; ret; default 20000. |
| 47 | `0x005AB6B0` | `0x1AB6B0` | 24 | `__thiscall` | `Camera_SetFarZ` | `void __thiscall Camera_SetFarZ(dsf_Camera *this, float far_z)` | Writes far_z into this->far_z (+0x1DC) and sets this->matrices_dirty (+0x204) = 1. |
| 48 | `0x005AB6D0` | `0x1AB6D0` | 7 | `__thiscall` | `Camera_GetBehaviourType` | `int32_t __thiscall Camera_GetBehaviourType(const dsf_Camera *this)` | Returns this->behaviour_type (+0x1F0: mov eax, [ecx+0x1F0]; ret; enum 0. |
| 49 | `0x005AB6E0` | `0x1AB6E0` | 13 | `__thiscall` | `Camera_SetBehaviourType` | `void __thiscall Camera_SetBehaviourType(dsf_Camera *this, int32_t behaviour_type)` | Writes behaviour_type into this->behaviour_type (+0x1F0: mov eax, [esp+4]; mov [ecx+0x1F0], eax; ret 4). |
| 50 | `0x005AB6F0` | `0x1AB6F0` | 7 | `__thiscall` | `Camera_GetHandle` | `uint32_t __thiscall Camera_GetHandle(const dsf_Camera *this)` | Returns this->handle (+0x1F4: mov eax, [ecx+0x1F4]; ret), the unique uint32_t handle assigned by CameraController_AllocateHandle (0x005AC5A0). |
| 51 | `0x005AB700` | `0x1AB700` | 7 | `__thiscall` | `Camera_GetStepType` | `int32_t __thiscall Camera_GetStepType(const dsf_Camera *this)` | Returns this->step_type (+0x1F8: mov eax, [ecx+0x1F8]; ret; 0='Simulation', 1='RealTime'). |

## Recovered Struct Layouts

### `dsf_Engine`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x2C0` | 4 | `camera_sub_controller_0x2C0` | `void *` | `0x005AA3C0` | Engine slot 0xB0 created by CameraSystem_Initialize (0x005AA3C0) via ClassFactory_CreateService(0xB0), initialized by 0x0060DBF0 -> 0x0060E2A0 (2 per-viewport ClassFactory 0x0B objects), ticked via vtable +0x08 in CameraSystem_TickRealTime (0x005AAB90), destroyed in CameraSystem_ScalarDeletingDestructor (0x005AB450). |
| `0x348` | 4 | `camera_system` | `dsf_CameraSystem *` | `0x005AA3C0` | Engine slot 0xD2 (previously _pad_348 in Engine.h and hypothesis mission_activity_manager in engine-manager-table.md). Statically proven to be dsf_CameraSystem* (vtable 0x00DE5090), passed as ECX by Engine_GetSlot(0xD2) in LuaWrap_camera_newBehaviour, camera.CreateCamera, camera.* Lua property wrappers, IntelligentCamera.*, AbilityController_*, and read at +0x04 by CameraController_Tick (0x005AC8B0). |
| `0x34C` | 4 | `camera_controller` | `dsf_CameraController *` | `0x005AA3C0` | Engine slot 0xD3 (Engine.h: camera), created by CameraSystem_Initialize (0x005AA3C0) via ClassFactory_CreateService(0xD3), initialized by 0x005AC600 (vtable 0x00DE5128), owns active camera map (+0x08..+0xBC) and handle allocator. |
| `0x350` | 4 | `camera_scene_manager` | `dsf_CameraSceneManager *` | `0x005AA3C0` | Engine slot 0xD4 (Engine.h: camera_0x350), created by CameraSystem_Initialize (0x005AA3C0) via ClassFactory_CreateService(0xD4), initialized by 0x005AE4B0, suspended/resumed by 0x005AAD10/0x005AAD40, ticked by 0x005AAB90 -> 0x005ADFE0. |

### `dsf_CameraSystem`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x0` | 4 | `vtable` | `void *` | `0x005AB450` | Primary vtable pointer (0x00DE5090; slot 0 = CameraSystem_ScalarDeletingDestructor @ 0x005AB450). |
| `0x4` | 1 | `is_suspended` | `bool8_t` | `0x005AAD10` | Camera system suspend flag. Cleared to 0 by CameraSystem_Initialize (0x005AA3C0) and CameraSystem_Resume (0x005AAD40); set to 1 by CameraSystem_Suspend (0x005AAD10). Checked by CameraController_Tick (0x005AC8B0) to gate real-time pass=1 camera ticks. |

### `dsf_CameraController`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x8` | 180 | `camera_map` | `dsf_KeyedMap16` | `0x005AAD70` | Embedded keyed intrusive map/pool of (uint32_t handle -> dsf_Camera*) starting at +0x08 (list sentinel at +0xB4, head at +0xB8). Snapshotted via 0x005AA2E0((int)EngineSingleton->camera + 8) in 0x005AAD70, 0x005AAE10, 0x005AAF70, 0x005AAFF0, 0x005AB1C0. |

### `dsf_Camera`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0xC8` | 64 | `render_matrix` | `dsf_mat44f` | `0x005AB4B0` | Interpolated 4x4 camera-to-world render transform written by Camera_InterpolateRenderMatrix (0x005AB4B0) from prev_matrix (+0x148) and matrix (+0x108). |
| `0x108` | 64 | `matrix` | `dsf_mat44f` | `0x005AB540` | Current tick 4x4 camera-to-world transform matrix. Written by Camera_SetMatrix (0x005AB540), read by Camera_GetMatrix (0x005AB570), snapshotted into prev_matrix in Camera_SnapshotPreviousState (0x005AB500), interpolated in Camera_InterpolateRenderMatrix (0x005AB4B0). |
| `0x148` | 64 | `prev_matrix` | `dsf_mat44f` | `0x005AB580` | Previous tick 4x4 camera-to-world transform matrix used for sub-frame interpolation. Written by Camera_SnapshotPreviousState (0x005AB500) and Camera_SetPrevMatrix (0x005AB580), read by Camera_GetPrevMatrix (0x005AB5B0) and Camera_InterpolateRenderMatrix (0x005AB4B0). |
| `0x1D8` | 4 | `near_z` | `float` | `0x005AB680` | Near clipping plane distance in meters (default 0.02f; overridden per behaviour: 0.02f chase, 0.014f bumper, 0.0035f driver_eye, 0.0026f bonnet). Read by Camera_GetNearZ (0x005AB670), written by Camera_SetNearZ (0x005AB680). |
| `0x1DC` | 4 | `far_z` | `float` | `0x005AB6B0` | Far clipping plane distance in meters (default 20000.0f = 0x469C4000). Read by Camera_GetFarZ (0x005AB6A0), written by Camera_SetFarZ (0x005AB6B0). |
| `0x1E0` | 4 | `fov_radians` | `float` | `0x005AB5C0` | Current field of view in radians (default 1.308f rad). Read by Camera_GetFov (0x005AB5C0) and Camera_SnapshotPreviousState (0x005AB500), written by Camera_SetFov (0x005AB600). |
| `0x1E4` | 4 | `prev_fov_radians` | `float` | `0x005AB620` | Previous tick field of view in radians for sub-frame interpolation. Snapshotted from fov_radians (+0x1E0) in Camera_SnapshotPreviousState (0x005AB500), written by Camera_SetPrevFov (0x005AB620). |
| `0x1E8` | 4 | `aspect_ratio` | `float` | `0x005AB640` | Viewport aspect ratio (e.g. 16/9 or 4/3). Read by Camera_GetAspectRatio (0x005AB640), written by Camera_SetAspectRatio (0x005AB650). |
| `0x1EC` | 4 | `viewport` | `int32_t` | `0x005AB530` | Assigned viewport index (0=player 0, 1=player 1, 2=unassigned). Read by Camera_GetViewport (0x005AB530). |
| `0x1F0` | 4 | `behaviour_type` | `int32_t` | `0x005AB6D0` | Camera behaviour enum (0=Base/0x97, 1=DynamicVehicleChase/0x98, 2=VehicleChaseTarget/0x9D, 3=DynamicVehicleBumper/0x99, 4=DriverEye/0x9B, 5=DriverEyeTarget/0x9C, 6=ZapCamera/0x9F, 7=Spherical/0xA0, 8=IntelligentCamera/0xA3, 9=Bonnet/0x9A). Read by Camera_GetBehaviourType (0x005AB6D0), written by Camera_SetBehaviourType (0x005AB6E0). |
| `0x1F4` | 4 | `handle` | `uint32_t` | `0x005AB6F0` | Unique camera handle allocated by CameraController_AllocateHandle (0x005AC5A0). Read by Camera_GetHandle (0x005AB6F0). |
| `0x1F8` | 4 | `step_type` | `int32_t` | `0x005AB700` | Camera tick step mode (0='Simulation', 1='RealTime'). Read by Camera_GetStepType (0x005AB700), written by Camera_SetStepType (0x005AB710, called with 1 in CameraSystem_CreateZapCamera 0x005AA880). |
| `0x204` | 1 | `matrices_dirty` | `bool8_t` | `0x005AB540` | Dirty flag triggering view/projection/view-proj recomputation in 0x005AB930. Set to 1 by 0x005AB4B0, 0x005AB500, 0x005AB540, 0x005AB580, 0x005AB600, 0x005AB620, 0x005AB650, 0x005AB680, 0x005AB6B0. |
| `0x208` | 560 | `effect_system` | `dsf_CameraEffectSystem` | `0x005AAD70` | Embedded camera effects & modifier listener subsystem (size 0x230, spanning +0x208..+0x437; subclass fields start at +0x438). Accessed via cam+0x208 in 0x005AAD70 (StopEffect), 0x005AAE10 (UpdateEffect), 0x005AAF70 (AddListener), 0x005AAFF0 (RemoveListener), and 0x005AB1C0 (StartEffect). |

### `dsf_CameraEffectParams`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x0` | 4 | `param_0` | `float` | `0x005AB260` | Effect float parameter 0 (Nitro/Ram/EffectType4 parameter, or -FLT_MAX sentinel in 0x005AAF10). |
| `0x4` | 4 | `param_1` | `float` | `0x005AB260` | Effect float parameter 1 (Nitro/Ram/EffectType4 parameter, or -FLT_MAX sentinel in 0x005AAF10). |
| `0x8` | 4 | `param_2` | `float` | `0x005AB260` | Effect float parameter 2 (Nitro param_2, or Ram cameraMaxZoomOutDistance in 0x005AB310). |
| `0xC` | 4 | `param_3` | `float` | `0x005AB260` | Effect float parameter 3 (Nitro param_3, or Ram cameraShakeScale in 0x005AB310). |
| `0x10` | 4 | `param_4_or_state` | `uint32_t` | `0x005AAEB0` | Nitro float param_4 (0x005AB260) or Ram integer state (0 in 0x005AB310, ram_state in 0x005AAF10, 5 no-change sentinel in 0x005AAEB0). |
| `0x14` | 4 | `param_5` | `float` | `0x005AB260` | Nitro float param_5 (0x005AB260). |
| `0x18` | 4 | `flags` | `uint32_t` | `0x005AB260` | Reserved/flags dword (zero-initialized by all effect builders 0x005AAEB0..0x005AB3B0). |
| `0x1C` | 4 | `effect_type` | `int32_t` | `0x005AB260` | Effect type discriminator (1=EffectType1/+0x120, 2=Ram/+0x15C, 3=Nitro/+0x7C, 4=EffectType4/+0x20C). |

### `dsf_ZapCamera`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x49C` | 16 | `target_vec` | `dsf_vec4f` | `0x005AA880` | Initialized to {0.0f, 0.0f, 0.0f, 1.0f} by CameraSystem_CreateZapCamera (0x005AA880). |
| `0x4BC` | 4 | `param_4bc` | `float` | `0x005AA880` | Initialized to 10.0f (0x41200000) by CameraSystem_CreateZapCamera (0x005AA880). |
| `0x4C0` | 4 | `catchup_or_blend_factor` | `float` | `0x005AA880` | Initialized to 0.5f (0x3F000000) via 0x005B9180 in CameraSystem_CreateZapCamera (0x005AA880). |
| `0x4E4` | 1 | `flag_4e4` | `bool8_t` | `0x005AA880` | Initialized to 1 by CameraSystem_CreateZapCamera (0x005AA880). |

### `dsf_SphericalCamera`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x440` | 16 | `center` | `dsf_vec4f` | `0x005AA970` | Orbit center position vector copied from param_3 in CameraSystem_CreateSphericalCamera (0x005AA970). |
| `0x458` | 4 | `radius` | `float` | `0x005AA970` | Orbit radius copied from param_4 in CameraSystem_CreateSphericalCamera (0x005AA970). |
| `0x460` | 1 | `flag_460` | `bool8_t` | `0x005AA970` | Initialized to 1 in CameraSystem_CreateSphericalCamera (0x005AA970) and cleared to 0 by rotation setter 0x005BA5D0. |
| `0x462` | 1 | `user_control` | `bool8_t` | `0x005AA970` | Enables user manual orbit control; copied from param_7 in CameraSystem_CreateSphericalCamera (0x005AA970). |
| `0x46C` | 4 | `rotation` | `float` | `0x005AA970` | Orbit rotation rate/angle set via 0x005BA5D0 in CameraSystem_CreateSphericalCamera (0x005AA970). |
| `0x470` | 4 | `damping` | `float` | `0x005AA970` | Orbit damping factor set via 0x005BA560 in CameraSystem_CreateSphericalCamera (0x005AA970). |

### `dsf_IntelligentCamera`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x40FE` | 1 | `is_multiplayer_mode` | `bool8_t` | `0x005AAA50` | Set to 1 in CameraSystem_CreateIntelligentCamera (0x005AAA50) when *(int*)(Engine+0x630 + 0x3C) != 0 (online session active) or *(uint8_t*)(Engine+0x3B0) != 0 (split-screen/session active), else 0. |

## Globals & Vtables

| VA | RVA | Section | Name | Type | Notes |
|---|---|---|---|---|---|
| `0x00FE7228` | `0xBE7228` | `.data` | `EngineSingleton` | `dsf_Engine *` | Global singleton pointer to dsf_Engine (lazy-initialized via Engine_GetSingleton @ 0x0040A690 across dsf_CameraSystem methods). |
| `0x00DE5090` | `0x9E5090` | `.rdata` | `vtable_dsf_CameraSystem` | `void *[1]` | Vtable for dsf_CameraSystem (Engine+0x348, slot 0xD2). Slot 0 (+0x00) = CameraSystem_ScalarDeletingDestructor (0x005AB450). Referenced directly by PTR_FUN_00de5090 in 0x005AB450. |
| `0x00DE50B8` | `0x9E50B8` | `.rdata` | `vtable_dsf_Camera` | `void *[12]` | Primary vtable for base dsf_Camera. Slot 7 (+0x1C) = Camera_SnapshotPreviousState (0x005AB500). |
| `0x00DE9890` | `0x9E9890` | `.rdata` | `g_CameraBehaviourLuaEnumTable` | `dsf_LuaEnumEntry[6]` | Null-terminated {name, enum_id} table mapping Lua camera.newBehaviour strings: Driver_Eye=7, Dynamic_Vehicle_Chase=2, Dynamic_Vehicle_Bumper=4, Spherical=8, Bonnet=9. |


---

# Campaign C — Band 1C Exhaustive Analysis Report (`0x005AB710`–`0x005ADFE0`)

**Target:** `Driver.exe` PC 1.04 (ImageBase `0x00400000`, SHA-256 `847224A7DF8536E653A6D39C65D9A242E7A42F4E9D87F14A3D02DCABCF5DC34B`)
**Scope:** 100% closure of all **51 functions** in `work/band1/batch1c_vas.txt` (`0x005AB710`–`0x005ADFE0`, second half of the Reflections Camera Controller TU).
**Counts:** **51 functions** | **89 struct fields** (across 7 types) | **17 globals/vtables**

> **Slice Truncation Note:** `work/band1/camera_part2.c` contained the first **35** functions (`0x005AB710`–`0x005ACBD0`) because `DecompileSlice.java` defaults to `maxFuncs = 35`. The remaining **16** functions (`0x005ACC10`–`0x005ADFE0`) — plus register/stack-cleanup verification of Ghidra-elided `__thiscall` sites (`0x005AB7B0`, `0x005AB7E0`, `0x005AB930`, `0x005ABBF0`, `0x005ABF50`, `0x005AC110`, `0x005AC460`, `0x005AC540`, `0x005AC5A0`, `0x005AC810`) — were statically disassembled and verified directly from `Driver.exe` using Capstone/PE inspection (without running Ghidra).

---

## Architectural Overview

Band 1C spans three camera classes plus a two-function embedded IMA-ADPCM codec gap:

1. **`dsf_Camera` (`0x005AB710`–`0x005AC3F0`, 20 functions)** — Base camera class with dual vtables: primary `0x00DE50B8` (`+0x00`) and secondary render-listener interface `0x00DE50B4` (`+0x04`, tracked globally in `g_CameraRegistry` `0x016ED53C[128]`). Owns lazy-rebuilt `view_matrix` (`+0x08`), `proj_matrix` (`+0x48`), `view_proj_matrix` (`+0x88`), `render_world_matrix` (`+0xC8`), simulation `world_matrix` (`+0x108`) / `prev_world_matrix` (`+0x148`), FOV/clip/aspect/viewport/step-type parameters, normalized screen-UV projection (`Camera_ProjectWorldToScreenUV`), and `SimClock120Hz`-interpolated submission to renderer cameras (`Camera_SyncToRenderCamera`).
2. **`dsf_CameraController` (`Engine+0x34C`, slot `0xD3`, vtable `0x00DE5128`, `0x005AC460`–`0x005ACB00`, 13 functions)** — Owns the monotonic `camera_id` allocator (`+0x04`), inline 10-entry `KeyedMap16` mapping `camera_id -> dsf_Camera*` (`+0x08..+0xB8`), ObjectPools `0x20` (cap 10) and `0x21` (cap 1), camera lifecycle (`RegisterOrReplaceCamera`, `camera_delete`, `camera_deleteBehaviour`), and two-pass `CameraController_Tick` (including periodic Lua `cameraControllerUpdateSimulationTime`).
3. **`dsf_CameraSceneManager` (`Engine+0x350`, slot `0xD4`, `0x005ACB90`–`0x005ACC10`, `0x005AD4F0`–`0x005ADFE0`, 16 functions)** — Scripted cutscene/camera-scene director (`camera.AddScene`, `camera.ClearScene`, `SplineBuffer`). Owns a 6-state playback machine (`+0x20`: `0=Idle, 1=Active, 2=Hold, 3=PausedSim, 4=PausedSimHold, 5=Suspended`), an inline 25-node doubly-linked action timeline (`+0x28..+0x168`), a 99-entry (`0x63`) `0x50`-byte `SplineBuffer` keyframe array (`+0x254..+0x2194`), target camera binding (`+0x23C..+0x248`, supporting modes 1/2/4/7 including IntelligentCamera takeover), audio pause/listener sync on `Engine+0x25C`, and replay-timer synchronization on `Engine+0x748`.
4. **Embedded IMA-ADPCM Gap (`0x005ACC30`–`0x005ACDA0`, 2 functions)** — Two standard 4-bit-to-16-bit IMA-ADPCM decoders (`ImaAdpcm_DecodeChunkAndSmooth`, `ImaAdpcm_DecodeStreamAndSmooth`) using the canonical IMA step-index table (`0x00F08760`) and 89-entry step table (`0x00F087A0`) with a 5-pass 10-sample midpoint smoother, situated inside the `0x005ACC30`–`0x005AD4A7` gap between `CameraSceneManager_Suspend` and `CameraSceneManager_ContinueScene` (`0x005AD4B0`).

---

## Exhaustive Function Table (All 51 Functions)

| # | VA | RVA | Size | Class / Scope | Name | Signature | Summary |
|---:|---|---|---:|---|---|---|---|
| 1 | `0x005AB710` | `0x1AB710` | 13 | `dsf_Camera` | `Camera_SetStepType` | `void __thiscall Camera_SetStepType(dsf_Camera *this, int32_t step_type)` | Writes `step_type` (`+0x1F8`: 0=sim pass/clock+4, 1=render pass/clock+0). |
| 2 | `0x005AB730` | `0x1AB730` | 53 | `dsf_Camera` | `Camera_GetEffectiveNearZ` | `float __thiscall Camera_GetEffectiveNearZ(const dsf_Camera *this)` | Returns `near_z` (`+0x1D8`), scaled by `56.0f / fov_radians` if `+0x205 != 0`. |
| 3 | `0x005AB770` | `0x1AB770` | 33 | `dsf_Camera` | `Camera_SetRenderWorldMatrix` | `void __thiscall Camera_SetRenderWorldMatrix(dsf_Camera *this, const dsf_mat44f *matrix)` | Copies 64-byte matrix to `render_world_matrix` (`+0xC8`) and sets `matrices_dirty = 1`. |
| 4 | `0x005AB7A0` | `0x1AB7A0` | 7 | `dsf_Camera` | `Camera_GetRenderWorldMatrix` | `dsf_mat44f * __thiscall Camera_GetRenderWorldMatrix(dsf_Camera *this)` | Returns `&this->render_world_matrix` (`+0xC8`). |
| 5 | `0x005AB7B0` | `0x1AB7B0` | 42 | `dsf_Camera` | `Camera_GetPosition` | `dsf_vec4f * __thiscall Camera_GetPosition(const dsf_Camera *this, dsf_vec4f *out_pos)` | Copies `render_world_matrix` row 3 (`+0xF8..+0x104`) to `out_pos` and returns `out_pos`. |
| 6 | `0x005AB7E0` | `0x1AB7E0` | 114 | `dsf_Camera` | `Camera_GetForwardVector` | `dsf_vec4f * __thiscall Camera_GetForwardVector(const dsf_Camera *this, dsf_vec4f *out_forward)` | Copies negated `render_world_matrix` row 2 (`+0xE8..+0xF4`, `-Z` look axis) to `out_forward`. |
| 7 | `0x005AB890` | `0x1AB890` | 147 | `dsf_Camera` | `Camera_CopyStateFrom` | `void __thiscall Camera_CopyStateFrom(dsf_Camera *this, uint32_t camera_id, const dsf_Camera *src, bool8_t skip_transform_and_fov)` | Vslot `+0x14`: transfers clip/aspect/viewport/id (and optionally transforms+FOV) on behaviour swap. |
| 8 | `0x005AB930` | `0x1AB930` | 651 | `dsf_Camera` | `Camera_UpdateMatrices` | `void __thiscall Camera_UpdateMatrices(dsf_Camera *this)` | Rebuilds `view_matrix` (`+0x08`), `proj_matrix` (`+0x48`, persp or ortho override), and `view_proj_matrix` (`+0x88`) if dirty (`+0x204`). |
| 9 | `0x005ABBC0` | `0x1ABBC0` | 16 | `dsf_Camera` | `Camera_GetViewProjMatrix` | `const dsf_mat44f * __thiscall Camera_GetViewProjMatrix(dsf_Camera *this)` | Calls `Camera_UpdateMatrices`, returns `&this->view_proj_matrix` (`+0x88`). |
| 10 | `0x005ABBD0` | `0x1ABBD0` | 13 | `dsf_Camera` | `Camera_GetViewMatrix` | `const dsf_mat44f * __thiscall Camera_GetViewMatrix(dsf_Camera *this)` | Calls `Camera_UpdateMatrices`, returns `&this->view_matrix` (`+0x08`). |
| 11 | `0x005ABBE0` | `0x1ABBE0` | 13 | `dsf_Camera` | `Camera_GetProjectionMatrix` | `const dsf_mat44f * __thiscall Camera_GetProjectionMatrix(dsf_Camera *this)` | Calls `Camera_UpdateMatrices`, returns `&this->proj_matrix` (`+0x48`). |
| 12 | `0x005ABBF0` | `0x1ABBF0` | 145 | `dsf_Camera` | `Camera_ProjectWorldToScreenUV` | `void __thiscall Camera_ProjectWorldToScreenUV(dsf_Camera *this, dsf_vec4f *out_screen, dsf_vec4f world_pos)` | Transforms `world_pos` by `view_proj_matrix`, perspective-divides x/y, maps NDC to top-left `[0,1]` UV. |
| 13 | `0x005ABC90` | `0x1ABC90` | 49 | `dsf_Camera` | `Camera_ctor` | `void __thiscall Camera_ctor(dsf_Camera *this)` | Installs vtables `0x00DE50B8`/`0x00DE50B4` and appends `this+0x04` to `g_CameraRegistry` (`0x016ED53C`). |
| 14 | `0x005ABCD0` | `0x1ABCD0` | 37 | `dsf_Camera` | `Camera_dtor` | `void __thiscall Camera_dtor(dsf_Camera *this)` | Unregisters `this+0x04` from `g_CameraRegistry` via `0x005A8C70` and restores purecall vtable. |
| 15 | `0x005ABD30` | `0x1ABD30` | 540 | `dsf_Camera` | `Camera_Initialize` | `void __thiscall Camera_Initialize(dsf_Camera *this, uint32_t camera_id, int32_t behavior_type)` | Initializes identity transforms, `near=0.02`, `far=20000`, `fov=1.308`, aspect, `viewport=2`, flags. |
| 16 | `0x005ABF50` | `0x1ABF50` | 437 | `dsf_Camera` | `Camera_SetViewport` | `void __thiscall Camera_SetViewport(dsf_Camera *this, int32_t viewport_id)` | Vslot `+0x20`: detaches previous camera on vp 0/1, updates `ImposterManager` distances, sets `+0x1EC`. |
| 17 | `0x005AC110` | `0x1AC110` | 308 | `dsf_Camera` | `Camera_SyncToRenderCamera` | `void __thiscall Camera_SyncToRenderCamera(dsf_Camera *this, void *render_camera)` | Vslot `+0x08`: interpolates world matrix & FOV via `SimClock120Hz` and pushes state to renderer camera vslots. |
| 18 | `0x005AC250` | `0x1AC250` | 70 | `dsf_Camera` | `Camera_GetDisplayAspectRatio` | `float __cdecl Camera_GetDisplayAspectRatio(void)` | Queries display mode via `Engine+0x1C` vslot `+0x20`; returns `1.7777778f` (16:9) or `1.3333334f` (4:3). |
| 19 | `0x005AC2A0` | `0x1AC2A0` | 327 | `dsf_Camera` | `Camera_ComputeViewportAspectRatio` | `float __cdecl Camera_ComputeViewportAspectRatio(int32_t viewport_index)` | Returns full-screen aspect or split-screen adjusted aspect using `g_SplitScreenViewportRects` (`0x00F0862C`). |
| 20 | `0x005AC3F0` | `0x1AC3F0` | 57 | `dsf_Camera` | `Camera_ScalarDeletingDtor` | `void __thiscall Camera_ScalarDeletingDtor(dsf_Camera *this, uint8_t flags)` | Vslot `+0x00`: unregisters camera and frees `this` via `GameAllocator_Free` if `flags & 1`. |
| 21 | `0x005AC460` | `0x1AC460` | 73 | `dsf_CameraController` | `CameraController_FindByViewport` | `dsf_Camera ** __thiscall CameraController_FindByViewport(dsf_CameraController *this, dsf_Camera **out_cam, int32_t viewport_id)` | Scans `camera_map` for camera with `viewport_id` (`0x005AB530`) == `viewport_id`. |
| 22 | `0x005AC4B0` | `0x1AC4B0` | 73 | `dsf_CameraController` | `CameraController_FindByBehaviorType` | `dsf_Camera ** __thiscall CameraController_FindByBehaviorType(dsf_CameraController *this, dsf_Camera **out_cam, int32_t behavior_type)` | Scans `camera_map` for camera with `behavior_type` (`0x005AB6D0`) == `behavior_type`. |
| 23 | `0x005AC500` | `0x1AC500` | 43 | `dsf_CameraController` | `CameraController_SetAllCamerasFlag1FC` | `void __thiscall CameraController_SetAllCamerasFlag1FC(dsf_CameraController *this, uint8_t value)` | Sets `*(uint8_t*)(cam + 0x1FC) = value` on all cameras in `camera_map`. |
| 24 | `0x005AC540` | `0x1AC540` | 86 | `dsf_CameraController` | `CameraController_FindById` | `dsf_Camera ** __thiscall CameraController_FindById(dsf_CameraController *this, dsf_Camera **out_cam, uint32_t camera_id)` | Looks up `camera_id` in `KeyedMap16` (`+0x08`) via `0x007EF8E0`. |
| 25 | `0x005AC5A0` | `0x1AC5A0` | 95 | `dsf_CameraController` | `CameraController_AllocateCameraId` | `uint32_t __thiscall CameraController_AllocateCameraId(dsf_CameraController *this)` | Allocates next unused `uint32_t` camera ID (skipping `0xFFFFFFFF`), stores in `+0x04`, returns in `EAX`. |
| 26 | `0x005AC600` | `0x1AC600` | 141 | `dsf_CameraController` | `CameraController_Initialize` | `void __thiscall CameraController_Initialize(dsf_CameraController *this)` | Creates ObjectPools `0x20`(10) and `0x21`(1), spawns default IntelligentCamera (`0xA3`), initializes tick fields. |
| 27 | `0x005AC690` | `0x1AC690` | 160 | `dsf_CameraController` | `CameraController_dtor` | `void __thiscall CameraController_dtor(dsf_CameraController *this)` | Deactivates/frees all mapped cameras, resets inline `KeyedMap16`, destroys pools `0x20`/`0x21`. |
| 28 | `0x005AC730` | `0x1AC730` | 210 | `dsf_CameraController` | `CameraController_RegisterOrReplaceCamera` | `void __thiscall CameraController_RegisterOrReplaceCamera(dsf_CameraController *this, dsf_Camera *new_cam, const uint32_t *camera_id_ptr, bool8_t keep_transform)` | Inserts or replaces camera entry, transferring state via `CopyStateFrom` (`+0x14`) and calling `Update` (`+0x1C`). |
| 29 | `0x005AC810` | `0x1AC810` | 152 | `dsf_CameraController` | `camera_delete` | `void __thiscall camera_delete(dsf_CameraController *this, uint32_t camera_id)` | Lua `camera.delete`: deactivates/frees camera and unlinks its `KeyedMap16` node. |
| 30 | `0x005AC8B0` | `0x1AC8B0` | 236 | `dsf_CameraController` | `CameraController_Tick` | `void __thiscall CameraController_Tick(dsf_CameraController *this, int32_t pass)` | Updates pass-0 or pass-1 cameras and triggers Lua `cameraControllerUpdateSimulationTime` every N ticks. |
| 31 | `0x005AC9A0` | `0x1AC9A0` | 254 | `dsf_CameraController` | `camera_deleteBehaviour` | `void __thiscall camera_deleteBehaviour(dsf_CameraController *this, uint32_t camera_id)` | Lua `camera.deleteBehaviour`: replaces camera behaviour with base null camera (`classId 0x97`). |
| 32 | `0x005ACAA0` | `0x1ACAA0` | 84 | `dsf_CameraMap` | `CameraMap_FindOrInsert` | `dsf_CameraMapInsertResult * __thiscall CameraMap_FindOrInsert(dsf_CameraMap *this, dsf_CameraMapInsertResult *out_res, const dsf_CameraMapEntry *kv)` | Finds or inserts `{camera_id, cam}` into `KeyedMap16` (`0x007EF8E0` / `KeyedMap16_Insert`). |
| 33 | `0x005ACB00` | `0x1ACB00` | 30 | `dsf_CameraController` | `CameraController_ScalarDeletingDtor` | `void __thiscall CameraController_ScalarDeletingDtor(dsf_CameraController *this, uint8_t flags)` | Vtable `0x00DE5128` slot `+0x00`: calls `CameraController_dtor` and optionally frees `this`. |
| 34 | `0x005ACB90` | `0x1ACB90` | 7 | `dsf_CameraSceneManager` | `CameraSceneManager_GetOutputState` | `dsf_CameraSceneOutput * __thiscall CameraSceneManager_GetOutputState(dsf_CameraSceneManager *this)` | Returns `this + 0x16C` (scene FOV, matrices, up vector, behavior type). |
| 35 | `0x005ACBD0` | `0x1ACBD0` | 7 | `dsf_CameraSceneManager` | `CameraSceneManager_GetActiveTargetBinding` | `dsf_CameraSceneTarget * __thiscall CameraSceneManager_GetActiveTargetBinding(dsf_CameraSceneManager *this)` | Returns `this + 0x23C` (16-byte active scene target camera binding). |
| 36 | `0x005ACC10` | `0x1ACC10` | 19 | `dsf_CameraSceneManager` | `CameraSceneManager_Suspend` | `void __thiscall CameraSceneManager_Suspend(dsf_CameraSceneManager *this)` | Saves `state` (`+0x20`) to `saved_state` (`+0x24`) and transitions `state = 5` (Suspended). |
| 37 | `0x005ACC30` | `0x1ACC30` | 337 | `ImaAdpcm` | `ImaAdpcm_DecodeChunkAndSmooth` | `void __cdecl ImaAdpcm_DecodeChunkAndSmooth(dsf_ImaAdpcmChunkState *state, const uint8_t **in_buf_ptr, int16_t *out_pcm)` | Codec gap: decodes <=11025 4-bit IMA-ADPCM samples (`0x00F08760`/`0x00F087A0`) + 5-pass 10-sample midpoint smoother. |
| 38 | `0x005ACDA0` | `0x1ACDA0` | 410 | `ImaAdpcm` | `ImaAdpcm_DecodeStreamAndSmooth` | `void __cdecl ImaAdpcm_DecodeStreamAndSmooth(const uint8_t **in_buf_ptr, dsf_ImaAdpcmStreamState *state, int16_t *out_pcm)` | Codec gap (called by `0x005AD250`): stateful streaming IMA-ADPCM decoder + initial-chunk 5-pass smoother. |
| 39 | `0x005AD4F0` | `0x1AD4F0` | 7 | `dsf_CameraSceneManager` | `CameraSceneManager_GetSplineNodeCount` | `uint32_t __thiscall CameraSceneManager_GetSplineNodeCount(const dsf_CameraSceneManager *this)` | Returns `spline_node_count` (`+0x2194`). |
| 40 | `0x005AD500` | `0x1AD500` | 149 | `dsf_CameraSceneManager` | `CameraSceneManager_GetSplineNode` | `dsf_CameraSplineNode * __thiscall CameraSceneManager_GetSplineNode(dsf_CameraSceneManager *this, uint32_t index)` | Returns `&spline_nodes[index]` (`+0x254 + index*0x50`) or static identity fallback `0x01224F90`. |
| 41 | `0x005AD5A0` | `0x1AD5A0` | 55 | `dsf_CameraSceneManager` | `CameraSceneManager_AppendSplineNode` | `void __thiscall CameraSceneManager_AppendSplineNode(dsf_CameraSceneManager *this, dsf_CameraSplineNode node)` | Appends `0x50`-byte `SplineBuffer` node if `spline_node_count < 99` (`0x63`). |
| 42 | `0x005AD5E0` | `0x1AD5E0` | 268 | `dsf_CameraSceneManager` | `CameraSceneManager_AddAction` | `void __thiscall CameraSceneManager_AddAction(dsf_CameraSceneManager *this, void *action)` | Schedules action onto scene timeline (sequential or parallel batch) and links into inline node pool (`+0x28..+0x160`). |
| 43 | `0x005AD6F0` | `0x1AD6F0` | 694 | `dsf_CameraSceneManager` | `CameraSceneManager_SetTargetBinding` | `void __thiscall CameraSceneManager_SetTargetBinding(dsf_CameraSceneManager *this, const dsf_CameraSceneTarget *binding)` | Tears down previous temp target camera and spawns/configures new mode (1/2/4/7 via jump table `0x005AD9A8`). |
| 44 | `0x005AD9D0` | `0x1AD9D0` | 135 | `dsf_CameraSceneManager` | `CameraSceneManager_EnterPausedSceneMode` | `void __thiscall CameraSceneManager_EnterPausedSceneMode(dsf_CameraSceneManager *this, void *sound_arg1, void *sound_arg2)` | Calls `Sim_SetSpeed(0.0f)`, sets `state=3`, pauses sound (`Engine+0x25C`), sets scene camera `step_type=1`. |
| 45 | `0x005ADAF0` | `0x1ADAF0` | 27 | `dsf_CameraSceneManager` | `CameraSceneManager_Resume` | `void __thiscall CameraSceneManager_Resume(dsf_CameraSceneManager *this)` | Restores `state = saved_state` if `state == 5`; re-enters paused scene mode if restored `state == 3`. |
| 46 | `0x005ADB10` | `0x1ADB10` | 456 | `dsf_CameraSceneManager` | `CameraSceneManager_ResetState` | `void __thiscall CameraSceneManager_ResetState(dsf_CameraSceneManager *this)` | Destroys all queued actions, exits paused audio state, clears target binding, resets timeline/spline/flags. |
| 47 | `0x005ADCE0` | `0x1ADCE0` | 250 | `dsf_CameraSceneManager` | `CameraSceneManager_ActivateSceneCamera` | `void __thiscall CameraSceneManager_ActivateSceneCamera(dsf_CameraSceneManager *this)` | Saves/detaches viewport-0 camera, binds `scene_camera_id` to vp0, sets initial matrix & clip planes. |
| 48 | `0x005ADDE0` | `0x1ADDE0` | 103 | `dsf_CameraSceneManager` | `CameraSceneManager_CaptureInitialViewportCamera` | `void __thiscall CameraSceneManager_CaptureInitialViewportCamera(dsf_CameraSceneManager *this)` | Snapshots current viewport-0 camera FOV (`+0x16C`) and world matrix (`+0x170`) once per scene. |
| 49 | `0x005ADE50` | `0x1ADE50` | 223 | `dsf_CameraSceneManager` | `CameraSceneManager_DeactivateSceneCamera` | `void __thiscall CameraSceneManager_DeactivateSceneCamera(dsf_CameraSceneManager *this)` | Releases IntelligentCamera (mode 7) or detaches scene camera and restores `saved_gameplay_camera_id` to vp0. |
| 50 | `0x005ADF30` | `0x1ADF30` | 150 | `dsf_CameraSceneManager` | `camera_ClearScene` | `void __thiscall camera_ClearScene(dsf_CameraSceneManager *this)` | Lua `camera.ClearScene`: deactivates scene camera, resets FOV/up/matrix/clip flag, tail-calls `ResetState`. |
| 51 | `0x005ADFE0` | `0x1ADFE0` | 1012 | `dsf_CameraSceneManager` | `CameraSceneManager_Tick` | `void __thiscall CameraSceneManager_Tick(dsf_CameraSceneManager *this, int32_t pass)` | Steps scene clock (`+1/120s` or `Engine+0x748`), evaluates actions, updates audio listener, drives `scene_camera`. |

---

## Recovered Struct Layouts

### 1. `dsf_Camera` (Base size `>= 0x208`; derived scene camera accesses `+0x438`)

| Offset | Size | Field | Type | Evidence / Notes |
|---:|---:|---|---|---|
| `0x000` | 4 | `vftable` | `void **` | Primary vtable `0x00DE50B8` (`+0x00` dtor, `+0x08` SyncToRenderCamera, `+0x14` CopyStateFrom, `+0x18` Deactivate, `+0x1C` Update, `+0x20` SetViewport, `+0x28`/`+0x2C` imposter dists) |
| `0x004` | 4 | `render_listener_vftable` | `void **` | Secondary vtable `0x00DE50B4`; pointer `this+0x04` registered in `g_CameraRegistry` (`0x016ED53C`) |
| `0x008` | 64 | `view_matrix` | `dsf_mat44f` | Rebuilt by `Camera_UpdateMatrices`; row 3 (`+0x38..+0x44`) = `-(R^T * pos)`, `w=1` |
| `0x048` | 64 | `proj_matrix` | `dsf_mat44f` | Perspective or ortho override (`0x00F086E4`); row 3 receives `proj_row3_offset` |
| `0x088` | 64 | `view_proj_matrix` | `dsf_mat44f` | `proj_matrix * view_matrix`; used by `Camera_ProjectWorldToScreenUV` |
| `0x0C8` | 64 | `render_world_matrix` | `dsf_mat44f` | Active render world matrix; row 2 (`+0xE8`) = `+Z` back, row 3 (`+0xF8`) = world pos |
| `0x108` | 64 | `world_matrix` | `dsf_mat44f` | Current simulation-tick world matrix |
| `0x148` | 64 | `prev_world_matrix` | `dsf_mat44f` | Previous simulation-tick world matrix for sub-tick interpolation |
| `0x188` | 64 | `aux_vectors_188` | `dsf_vec4f[4]` | Four `(0, 0, 0, 1)` vectors initialized in `Camera_Initialize` |
| `0x1C8` | 16 | `proj_row3_offset` | `dsf_vec4f` | Added to `proj_matrix` row 3 (`+0x78..+0x84`) in perspective mode |
| `0x1D8` | 4 | `near_z` | `float` | Near clip plane (default `0.02f`) |
| `0x1DC` | 4 | `far_z` | `float` | Far clip plane (default `20000.0f`) |
| `0x1E0` | 4 | `fov_radians` | `float` | Current FOV in radians (default `1.308f`) |
| `0x1E4` | 4 | `prev_fov_radians` | `float` | Previous-tick FOV in radians |
| `0x1E8` | 4 | `aspect_ratio` | `float` | Viewport aspect ratio |
| `0x1EC` | 4 | `viewport_id` | `int32_t` | `0` = P1, `1` = P2, `2` = unassigned |
| `0x1F0` | 4 | `behavior_type` | `int32_t` | Behaviour type enum (`8` = IntelligentCamera) |
| `0x1F4` | 4 | `camera_id` | `uint32_t` | Unique camera handle from `CameraController_AllocateCameraId` |
| `0x1F8` | 4 | `step_type` | `int32_t` | `0` = sim pass (`SimClock+4`), `1` = render/unpaused pass (`SimClock+0`) |
| `0x1FC` | 1 | `flag_1fc` | `bool8_t` | Bulk-toggled via `CameraController_SetAllCamerasFlag1FC` |
| `0x1FD` | 1 | `flag_1fd` | `bool8_t` | Zeroed in `Camera_Initialize` |
| `0x204` | 1 | `matrices_dirty` | `bool8_t` | Dirty flag for `Camera_UpdateMatrices` |
| `0x205` | 1 | `scale_near_z_by_fov` | `bool8_t` | Enables `(56.0f / fov_radians) * near_z` scaling (default `1`) |
| `0x438` | 4 | `scene_subtype_param_438` | `uint32_t` | Derived scene camera field written from `dsf_CameraSceneManager+0x204` |

### 2. `dsf_CameraController` (`Engine+0x34C`, slot `0xD3`, size `>= 0xCC`)

| Offset | Size | Field | Type | Evidence / Notes |
|---:|---:|---|---|---|
| `0x00` | 4 | `vftable` | `void **` | `0x00DE5128` (`+0x00` = `CameraController_ScalarDeletingDtor`) |
| `0x04` | 4 | `last_allocated_id` | `uint32_t` | Monotonic ID cursor (init `0xFFFFFFFF`) |
| `0x08` | 4 | `camera_map_free_head` | `void *` | `KeyedMap16` inline pool free-list head (base of map) |
| `0x0C` | 4 | `camera_map_free_count` | `uint32_t` | Free node count |
| `0x10` | 4 | `camera_map_active_count` | `uint32_t` | Active camera entry count |
| `0x14` | 160 | `camera_map_inline_nodes` | `uint8_t[160]` | 10 inline 16-byte nodes (`prev, next, uint32_t camera_id, dsf_Camera*`) |
| `0xB4` | 8 | `camera_map_sentinel` | `void *[2]` | Doubly-linked list sentinel (`+0xB4` prev, `+0xB8` next/head) |
| `0xC0` | 4 | `lua_sim_tick_counter` | `int32_t` | Counter toward `lua_sim_tick_interval` |
| `0xC4` | 4 | `lua_sim_tick_interval` | `int32_t` | Default `2` ticks per `cameraControllerUpdateSimulationTime` Lua call |
| `0xC8` | 1 | `lua_sim_update_enabled` | `bool8_t` | Enables Lua simulation-time callback |
| `0xC9` | 1 | `tick_disabled` | `bool8_t` | Master tick gate |

### 3. `dsf_CameraSceneManager` (`Engine+0x350`, slot `0xD4`, size `>= 0x21E0`)

| Offset | Size | Field | Type | Evidence / Notes |
|---:|---:|---|---|---|
| `0x0004` | 4 | `saved_gameplay_camera_id` | `uint32_t` | Detached vp0 camera ID restored on deactivate |
| `0x0008` | 4 | `scene_camera_id` | `uint32_t` | Dedicated scene camera handle |
| `0x000C` | 4 | `parallel_remaining` | `uint32_t` | Remaining actions in parallel batch (`AddAction`) |
| `0x0010` | 4 | `parallel_max_duration` | `float` | Max duration within parallel batch |
| `0x0014` | 4 | `timeline_cursor` | `float` | Cumulative scheduling cursor (s) |
| `0x0018` | 4 | `elapsed_time` | `float` | Active scene playback time (s) |
| `0x001C` | 4 | `scene_start_time_1c` | `float` | Zeroed on first `AddAction` |
| `0x0020` | 4 | `state` | `int32_t` | `0`=Idle, `1`=Active, `2`=Hold, `3`=PausedSim, `4`=PausedSimHold, `5`=Suspended |
| `0x0024` | 4 | `saved_state` | `int32_t` | Saved across `Suspend`/`Resume` |
| `0x0028` | 12 | `action_pool_{alloc_ptr,free_count,action_count}` | `struct` | Inline 25-node action list allocator header |
| `0x0034` | 300 | `action_pool_storage` | `uint8_t[300]` | 25 inline 12-byte action list nodes (`prev, next, action*`) |
| `0x0160` | 8 | `action_list_sentinel` | `void *[2]` | Action list sentinel (`+0x160` prev, `+0x164` head) |
| `0x0168` | 4 | `current_action_node` | `void *` | First unfinished action node iterator |
| `0x016C` | 4 | `scene_fov` | `float` | Scene output FOV (rad; reset to `1.0472f`) |
| `0x0170` | 64 | `scene_matrix` | `dsf_mat44f` | Current evaluated scene camera world matrix |
| `0x01B0` | 64 | `scene_prev_matrix` | `dsf_mat44f` | Previous-tick scene camera world matrix |
| `0x01F0` | 16 | `scene_up_vec` | `dsf_vec4f` | Reset to `(0, 1, 0, 0)` in `camera_ClearScene` |
| `0x0200` | 4 | `scene_behavior_type` | `int32_t` | Pushed to `scene_camera` via `0x005AB6E0` |
| `0x0204` | 4 | `scene_extra_438` | `uint32_t` | Pushed to `scene_camera+0x438` |
| `0x0208` | 52 | `action_tracking_block` | `uint8_t[52]` | 13-dword tracking/blend state passed by value via `0x005D47E0` |
| `0x023C` | 16 | `active_target_binding` | `dsf_CameraSceneTarget` | `{target_ptr, target_camera_id, target_camera_mode, target_camera_created}` |
| `0x024C` | 1 | `scene_camera_active` | `bool8_t` | Scene manager owns viewport 0 |
| `0x024D` | 1 | `snapshot_captured` | `bool8_t` | Initial viewport-0 pose captured |
| `0x024F` | 1 | `has_actions` | `bool8_t` | At least one action queued |
| `0x0250` | 1 | `sync_to_replay` | `bool8_t` | Sync `elapsed_time` to `Engine+0x748` frame/rate |
| `0x0251` | 1 | `audio_paused` | `bool8_t` | Simulation audio paused on `Engine+0x25C` |
| `0x0252` | 1 | `apply_to_camera` | `bool8_t` | Apply scene pose to `scene_camera` (default `1`) |
| `0x0254` | 7920 | `spline_nodes` | `dsf_CameraSplineNode[99]` | `SplineBuffer`: 99 `0x50`-byte keyframes (`transform` + 4 floats incl. `fov_radians` at `+0x44`) |
| `0x2194` | 4 | `spline_node_count` | `uint32_t` | Active `SplineBuffer` node count (`0..99`) |
| `0x2198` | 64 | `last_audio_listener_matrix` | `dsf_mat44f` | Deduplication cache for paused-hold audio listener updates |
| `0x21D8` | 4 | `last_audio_listener_behavior` | `int32_t` | Cached camera `behavior_type` for audio listener updates |
| `0x21DC` | 1 | `use_custom_clip_planes` | `bool8_t` | Uses preset-15 near/far clip planes (`0x0049A2D0`/`0x0049A390`) |

### 4. `dsf_Engine` Slots Observed in Band 1C

| Offset | Slot | Current `Engine.h` Name | Band 1C Static Refinement |
|---:|---:|---|---|
| `0x348` | `0xD2` | `_pad_348` | **`dsf_CameraSystem *camera_system`** — top-level facade (`+0x04` `suspended` flag checked by `CameraController_Tick`) |
| `0x34C` | `0xD3` | `camera` | **`dsf_CameraController *`** — camera registry, ID allocator, `CameraController_Tick` |
| `0x350` | `0xD4` | `camera_0x350` | **`dsf_CameraSceneManager *`** — scripted scene timeline, `SplineBuffer`, `camera.ClearScene` |
| `0x748` | `0x1D2` | `_pad_748` | **Replay/cutscene frame timer** — `+0x9C` float rate (`0x0076BF80`), `+0xA0` int frame (`0x0076BF70`), `+0xA9`/`+0xAA` active flags |

