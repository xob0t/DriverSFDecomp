# Wave 3 (P8) — Audio (Wwise), Speech/Commentary, Bink & Cutscenes Analysis

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`)  
**Source Slice:** `work/wave3/p8_audio_cutscene.c` (22 functions)  
**Machine-Readable Output:** `work/wave3/p8_findings.json`

---

## 1. Subsystem Ownership & Engine Singleton Corrections

Cross-referencing the 22 decompiled functions against `work/exports/engine_offsets.jsonl` and `work/slices/p2_mainloop.c` establishes exact `dsf_Engine` ownership for the audio, video, and cutscene subsystems (upgrading several earlier hypotheses):

| `Engine` Offset | Slot | Confirmed Service Type | Previous Label | Key Methods in P8 |
|---|---:|---|---|---|
| `+0x050` | `0x14` | `dsf_AudioManager*` (`g_AudioManager @ 0x0143D0FC`) | `audio_speech_state_manager` | `0x0084A3B0`, `0x00848390`, `0x00848240`, `0x00849F10` |
| `+0x054` | `0x15` | `dsf_MusicManager*` | `freedrive_music_track_manager` | `0x0084E400` (Pause), `0x0084EA70` (Noop stub) |
| `+0x060` | `0x18` | `dsf_BinkPlayer*` | `engine_slot_0x060` | `0x0084EFF0` (Ctor), `0x0084FEF0`/`0x0084FF20` (Vol) |
| `+0x064` | `0x19` | `dsf_WwiseMotionManager*` | `wwise_motion_manager` | `0x0084B3B0` (Disable), `0x0084B410` (Enable) |
| `+0x268` | `0x9A` | `dsf_WorldAudioZoneService*` | `engine_slot_0x268` | `0x0053F130` (Init; spawns `+0x1B4`/`+0x1B8`) |
| `+0x26C` | `0x9B` | `dsf_SoundAmbienceOverrideService*` | `sound_ambience_override_service` | `0x0053BD30` (`OverrideAmbience`/`RestoreAmbience`) |
| `+0x278` | `0x9E` | `dsf_VehicleSirenAudioService*` | `one_shot_sound_manager` | `0x0054EB10` (`SetSirenActive`) |
| `+0x284` | `0xA1` | `dsf_SoundTransitionAmbienceService*` | `sound_transition_ambience_service` | `0x0054C710` (`Sound_DoZapAmbience`) |
| `+0x29C` | `0xA7` | `dsf_SoundAudioStateService*` | `sound_audio_state_service` | `0x0053D1E0` (`ExitAudioState`/`SimulationResume`) |
| `+0x728` | `0x1CA` | `dsf_OneShotSoundManager*` | `one_shot_sound_manager_728` | `0x0072DA70` (`UpdatePosition`), `0x0072E1E0` |
| `+0x72C` | `0x1CB` | `dsf_SpeechManager*` | `speech_manager` | `Speech_IsPlaying` (`0x0072EE80`), `Speech_Stop` (`0x0072F3D0`) |
| `+0x730` | `0x1CC` | `dsf_CommentaryManager*` | `commentary_manager` | `0x00732C80`, `0x007336F0`, `0x00734190` |
| `+0x748` | `0x1D2` | `dsf_FMVVideoManager*` | `fmv_bink_pip_video_manager` | Flags `+0xA4` bit 0, `+0xA9`, `+0xAA` |
| `+0x754` | `0x1D5` | `dsf_CutsceneDirector*` | `splitScreenStatePtr` | `0x00824210` (`Cutscene_Stop`), `0x00825320`/`0x00825A70` |

---

## 2. Wwise Initialization, Memory Pools & Bank/Package Loading

### 2.1 `AudioManager_InitWwise` (`0x0084A3B0`)
Bootstraps the entire AudioKinetic Wwise stack on `Engine+0x050` (also mirrored to global `0x0143D0FC`):

1. **Memory & Streaming Managers**:
   - Calls `AK::MemoryMgr::Init` wrapper (`0x00C99D10`) with `uMaxNumPools = 20` (`0x14`).
   - Creates `AK::StreamMgr` and overrides `AkDeviceSettings`: `uIOMemorySize = 0x100000` (1 MB), `uGranularity = 0x40000` (256 KB), `uSchedulerTypeFlags = 1` (blocking), `fTargetAutoStmBufferLength = 380.0f` ms (`0x43BE0000`), `uMaxConcurrentIO = -1`.
   - Initializes custom low-level I/O (`0x0084DBF0` / `0x0084D350`) and widens `"Media/WWiseDefault.pck"` (`0x00E36BC8`) via `MultiByteToWideChar` on a dynamic stack buffer (`_alloca_probe_16`).
2. **Custom Wwise Memory Pools**:
   - **`FilePackagesPool`** (`+0xA2C`, copied to I/O sub-object `+0x930`): `0x88000` bytes (544 KB), block `0x40`, fixed-size, 16-byte aligned.
   - **`PrepareEventPool`** (`+0xA30`, passed to `AkInitSettings.uPrepareEventMemoryPoolID`): `0x4B000` bytes (300 KB), block `0x400`, fixed-size.
   - **`StaticBanksPool`** (`+0xA34`): `0x42B800` bytes (~4.17 MB), block `0x400`, fixed-size.
   - **Default SoundEngine / Lower-Engine Pools**: `AkInitSettings.uDefaultPoolSize = 0x599999` (~5.60 MB; confirmed runtime patch site `Wwise_DefaultPoolSize_Imm @ 0x0084A650`) and `AkPlatformInitSettings.uLEngineDefaultPoolSize = 0x300000` (3 MB), both with ratio threshold `0.9f` (`0x3F666666`).
3. **File Packages & Static Banks**:
   - Mounts `"Media/WWiseDefault.pck"` into `this + 0x944` via `0x00847CD0`.
   - Initializes the locale package manager at `this + 0x104` via `0x008476D0` (handles `AUDIO:sounds/locale_%d.pck` and `AUDIO:sounds/locale_global.pck`).
   - Initializes `AK::SoundEngine` (`+0x9548 = 1`), `AK::MusicEngine` (`+0x9549 = 1`), Vorbis software codec (`company=0, codec=4`, `CreateVorbisFilePlugin` & `0x00CADC40`), and DSP plugins (`0x008480C0`).
   - Registers default game object `0xFFFFFFFE` (`+0xA40`, `"SoundSystem Default Object"`) used by `AudioManager_PostDefaultEvent` (`0x00848390`, 19 callers).
   - Loads initial static banks via `Engine+0x5C` (`0x0084BD20`): bank 0 (`0x00DF7A04`) and bank 1 (`"Bootup"`).
   - Initializes two 36-byte `AkListenerPosition` structs at `+0x9E4` and `+0xA08` (for single-player & 2-player split-screen: front `(0,0,-1)`, top `(0,1,0)`, pos `(0,0,0)`).
   - Instantiates `WwiseMotion` (`ClassFactory 0x19` -> `Engine+0x64`, init via `0x0084B120`) and registers embedded pause-menu listener `this + 0x28` with `Engine+0x30` (`pause_menu_flow_manager`, `vt+0x08`).

### 2.2 Dynamic Speech Bank Loading (`SpeechChunkProvider_LoadBank` @ `0x0048F310`)
Parses mounted audio metadata chunks using a stack `ChunkReader` (`0x5638` bytes):
- **`CMMS` (`0x534D4D43` — Commentary Mission)**: extracts `uint16_t` ID via `0x0048F1D0` and formats **`"Speech_%05d"`** (`0x00DDA010`).
- **`CMFD` (`0x44464D43` — Commentary FreeDrive)**: extracts `uint16_t` ID via `0x0048F090` and formats **`"Speech_%02d"`** (`0x00DDA004`).
- Sets `bank_load_state (+0x10) = 1` (`LOADING`), hashes the formatted name via `AK::SoundEngine::GetIDFromString` into `wwise_bank_id (+0x0C)`, and issues an asynchronous `AK::SoundEngine::LoadBank(bank_id, &LAB_0048EFE0, this, -1)`. On immediate error (`!= AK_Success`), sets `bank_load_state = 3` (`FAILED`).

### 2.3 World Audio Zone Bootstrap (`WorldAudioZoneService_Init` @ `0x0053F130`)
Called by `LevelChunkLoader_MountCoreArchives` (`0x0048A5A0`) immediately after creating `Engine+0x268` (`ClassFactory 0x9A`). Creates two companion audio provider slots (`ClassFactory 0x6D -> Engine+0x1B4`, `0x6E -> Engine+0x1B8`), allocates and activates 2 Wwise emitters (`this+0x20`, stride `0x1C`) via `AudioManager::0x0084AA20` + `0x0084C1A0(1)`, runs `0x0053E8F0`, and seeds `default_zone_hash (+0x04) = 0xFAE1C422`.

---

## 3. Volume Mixing, Audio States, Ambience & Zap Ducking

```mermaid
flowchart LR
    AudioMgr["AudioManager (Engine+0x50)\nuser_vol +0x50..+0x5C\nmix_duck[3] +0x60..+0x68"] -->|"0x00849F10\n-3dB / -1dB"| Bink["BinkPlayer (Engine+0x60)\n0x0084FF20 / 0x0084FEF0"]
    AudioMgr -->|"0x00848390\nGameObj 0xFFFFFFFE"| Wwise["AK::SoundEngine::PostEvent"]
    Motion["WwiseMotion (Engine+0x64)\n0x0084B3B0 / 0x0084B410"] -->|"0xFB44E4D8/0x762BDE55\n0xA1572694/0xF19826D3"| AudioMgr
    ZapAmb["SoundTransitionAmbience (Engine+0x284)\nSound_DoZapAmbience 0x0054C710"] -->|"All players: Slot 5\n0x0054BBB0 / 0x0054BC60"| AudioState["SoundAudioStateService (Engine+0x29C)\n12 slots +0x04, mask +0x124"]
    ZapAmb -->|"Split-screen:\n0x119FF84B / 0xA291DC3A"| Wwise
    Cutscene["CutsceneDirector (Engine+0x754)\nSuspend 0x00825320 / Stop 0x00824210\nRestore 0x00825A70"] -->|"Save/Restore 0..2"| AudioMgr
    Cutscene -->|"Pause/Resume"| Music["MusicManager (Engine+0x54)\n0x0084E400 / 0x0084E430"]
    Cutscene -->|"Disable/Enable"| Motion
```

- **Volume & Ducking Pipeline (`0x00848240`, `0x00849F10`, `0x0084A3B0`)**:
  - Four user volumes (`+0x50..+0x5C`) initialize to `0.7f` (`0x3F333333`); `+0x58` and `+0x5C` push directly to global RTPCs `0x54A1233D` and `0xCD070185`, while `+0x54` (gated by flags `+0x9C`/`+0x9D`) drives RTPC `0x731CA47E`.
  - Three mix/ducking multipliers (`mix_duck_volumes[3]` at `+0x60..+0x68`, default `1.0f`) mark pending RTPC hashes `+0x6C = 0xF096DDC8`, `+0x70 = 0x0D81A959`, `+0x74 = 0x3C35AA78` when updated via `AudioManager_SetMixDuckVolume` (`0x00849F10`).
  - Channels 0 and 1 simultaneously propagate to `BinkPlayer` (`Engine+0x60` / slot `0x18`) with linear trim factors **`0.70789796f`** (`-3.0 dB` via `0x0084FF20`) and **`0.8912f`** (`-1.0 dB` via `0x0084FEF0`), keeping FMV/PIP audio locked to the live game mix.
- **Bitmask Audio State Stack (`SoundAudioStateService_ExitState` @ `0x0053D1E0`, `Engine+0x29C`)**:
  - Maintains 12 `0x18`-byte state slots (`+0x04..+0x123`) tracked by `active_state_mask (+0x124)`. Each slot stores `{enter_cb, exit_cb, ctx, param_a, param_b, flag_a, flag_b}`.
  - Exit callbacks are suppressed when `this->suppress_exit_callbacks (+0x01) != 0`, **except** when `ReplayMgr` (`Engine slot 0x8B`) is in `DSF_REPLAY_PLAYBACK` (`+0x4E588 == 2`).
- **Shift/Zap Ambience & Split-Screen Ducking (`Sound_DoZapAmbience` @ `0x0054C710`, `Engine+0x284`)**:
  - Skipped during active Replay playback (`mode == 2` with `replayMgr+0x4E9F4 != 0`, unless `== 3 && +0x4E380 == 0`).
  - Stops two ability audio loops on `Engine+0x288`, updates `player_in_zap[local_id]` (`+0x03 + local_id`), and checks consensus across `*(int *)Engine->localPlayerCount` (`Engine+0x744`).
  - When all local players enter/exit Zap, transitions **audio state slot `5`** on `Engine+0x29C` (`enter = 0x0054BBB0`, `exit = 0x0054BC60`, guarded by `+0x10`). In split-screen when only one player shifts, posts Wwise events `0x119FF84B` (enter) / `0xA291DC3A` (exit) via `0x0084CDC0`.
- **Ambience Overrides (`0x0053BD30`, `Engine+0x26C`)**: Linearly scans up to 128 `0x20`-byte records from `Engine+0x1B0` (`0x0048E6E0`), matching hash at `record+0x1C` (e.g., `"CopsOnTheWay"`, `"Amb_Mis_Frozen_Play"`), or clears override on `0` (`RestoreAmbience`).
- **Music Pause & Wwise Motion (`0x0084E400`, `0x0084EA70`, `0x0084B3B0`, `0x0084B410`)**:
  - `MusicManager_Pause` (`0x0084E400`) checks `wwise_music_emitter (+0x30)` and posts `0xBC727D72` (plus `0x7AC4ED39` when `pause_secondary != 0`). `0x0084EA70` is a 3-byte `ret 4` no-op stub.
  - `WwiseMotion_Disable`/`Enable` guard on `is_disabled (+0x20)` and post symmetric event pairs (`0xFB44E4D8`/`0x762BDE55` vs `0xA1572694`/`0xF19826D3`) to `AudioManager_PostDefaultEvent`.
- **Vehicle Sirens (`0x0054EB10`, `Engine+0x278`)**: Thin enable/disable dispatcher (`0x0054E540` stop / `0x0054EA30` start) called from emergency light toggles (`0x008D2F50`) and `GameVehicle_Deactivate` (`0x008D4B50`).

---

## 4. OneShotSound & Commentary Dispatch

### 4.1 `OneShotSoundManager` (`Engine+0x728`)
- **`OneShotSound_UpdatePosition` (`0x0072DA70`)**: Enforces strict vector invariants (position `xyz` non-NaN & `w == 1.0f`; orientation/velocity `xyz` non-NaN & `w == 0.0f`), traverses the intrusive list at sentinel `+0x190` (`head = +0x194`, `next = +0x04`, `handle = +0x0C`), and forwards to `0x0084C9E0`.
- **`OneShotSound_PlayUIOrCountdown` (`0x0072E1E0`)**: Hashes string event names (`"Menu_Move"`, `"HUD_Gen_Timer_01_OneShot"`, `"HUD_Online_CarSwap_Play"`) via `AK::SoundEngine::GetIDFromString`, optionally rejects duplicates via `0x0084C890`, and dispatches via `0x0084CC90(id, 0, 0, 5)`.

### 4.2 `CommentaryManager` (`Engine+0x730`)
A massive (`>= 0x1C588`-byte) dialogue director integrating vehicle occupants, Lua callbacks, PIP/FMV preemption, and `SpeechManager` (`Engine+0x72C`):
- **Candidate Table Rebuild (`Commentary_ForceEventChange` @ `0x00732C80`)**:
  - Supports LIAB debug override (`+0x1C3F9`, name `+0x1C3E8`).
  - Queries player vehicle (`+0x1C29C`) seats `1..3` (`0x008CEA10` -> `*(seat+0x35C)`, `0x008CD320` -> notifies `Engine slot 0xAC` via `0x00736080`), defaulting to `"dritanner"`.
  - Populates the 250-entry (`0xFA`) active candidate table (`+0x1B96C`) from 4 embedded event-bank arrays:
    1. `+0x128FC` (20 character-priority banks, exact match on `bank+0x348`)
    2. `+0x0082C` (60 generic/freedrive banks, substring match + `_rand()` pick, gated by Lua `isMissionActive` & `+0x1C528`)
    3. `+0x0E0C4` & `+0x17134` (20+20 unconditionally loaded global/mission banks)
    4. Fallback non-felony Tanner events from `+0x0082C` when not driving as Tanner.
- **Trigger, Variation, Preemption & Queuing (`Commentary_TriggerEvent` @ `0x00734190`)**:
  - Gates on `disabled_all (+0x1C3DC)`, `disabled_trigger (+0x1C3DD)`, `ambient_blocked (+0x1C52A)`, `ambient_cooldown_timer (+0x1C3B8 > 1.0f)`, and a `1/20` freedrive throttle (`framework_random() % 20`).
  - Resolves exact name, `'X'`-prefixed alternate (`0x58` at byte 0) if already played, or numbered variants `"%s_%02d"` (`1..5`).
  - For high-priority events (`priority < 0x41`), inspects `PIP` (`Engine+0x74C`), `FMVVideoManager` (`Engine+0x748`: `(+0xA9 || +0xAA) && !(+0xA4 & 1)`), and `Speech_IsPlaying` (`Engine+0x72C`), preempting active PIP (`PIP_Deactivate`) and/or active commentary (`Commentary_StopCommentary`) when the new event's priority exceeds `current_event (+0x1C0F0)`.
  - Deduplicates and enqueues into an **11-slot circular buffer** (`+0x1BD54`, stride `0x54`: `name[64]`, `timestamp`, `event_ptr`, `is_dispatched`, `lua_cb_ref`, `lua_cb_arg`; cursors `+0x1C3C0..+0x1C3C8`), or routes `playback_mode == 3` into the dedicated deferred slot (`+0x1C534..+0x1C584`). Failed triggers shift into a 5-entry diagnostic history (`+0x1C124..+0x1C263`).
- **Stop & Callback Teardown (`Commentary_StopCommentary` @ `0x007336F0`)**: Marks chained follow-ups consumed, shifts 3-deep event history (`+0x1C0F0..+0x1C0F8`), flushes the queue (`0x00731AD0`), calls `Speech_Stop` (`0x0072F3D0`) on `Engine+0x72C`, and invokes + unrefs both deferred (`+0x1C580`) and active (`+0x1C0FC`) Lua completion callbacks.

---

## 5. Bink Video Player & Engine Cutscene Director

### 5.1 `BinkPlayer` (`Engine+0x060` / slot `0x18`, `BinkPlayer_Construct` @ `0x0084EFF0`)
- Primary vtable `0x00E36E50`; allocates memory buffer via `Engine+0x1C` (`vt+0x98 -> +0x4C0`) and a 1x1 `0xFF` fallback texture via `Engine+0x0C` (`0x00BAD8A0 -> +0xB0`).
- Initializes **2 double-buffered frame slots** at `+0x518` (stride `0x78`), each containing **4 plane descriptors** (`vtable 0x00E36E30`, 20 bytes each — Y, cR, cB, Alpha planes), 8 `-1` handles, and a ready flag (`+0x70 = 1`).
- Defaults to `1280x720` (`+0x4DC`, `+0x4E0`), pulls live audio volumes from `Engine+0x50` (`0x008482B0 -> +0x504`, `0x008482C0 -> +0x508`), hooks `Engine+0x30` (`pause_menu_flow_manager`) for pause/resume notifications, and spawns async loader thread **`"BinkOpen_Handler"`** (`entry = 0x0084EE80`, 32 KB stack).

### 5.2 Engine Cutscene Lifecycle (`CutsceneDirector_Stop` @ `0x00824210`, `CutsceneMoodTrack_ActivateMood` @ `0x0082AF00`)
- **Suspend (`0x00825320`)**: Snapshots `AudioManager::mix_duck_volumes[0..2]` into `CutsceneDirector+0x1D4..+0x1DF`, pauses music (`0x0084E400(0)`), calls `0x0084EA70(1)`, disables `WwiseMotion` (`0x0084B3B0`), saves 120 Hz clock (`+0x1CC`), spool centers (`+0x188`), and `VehicleLodSpooler` state (`+0x168..+0x181`).
- **Mood Injection (`0x0082AF00`)**: Formats `"CS_%d"` from `cutscene_id (+0x0C)` into inline buffer `+0x88` (len `+0xA4`), reads start activation float, and calls Lua `AddCutsceneMood(moodName, instanceName, startActivation)` (`moodfunctions.lua`), then updates `Engine+0x334` (`cityState`) per local player (`Engine+0x744`) and sets `mood_applied (+0xA8) = 1`.
- **Stop (`0x00824210`)**: Restores audio state (`Engine+0x29C -> 0x0053D060`), re-enables `WwiseMotion` (`0x0084B410`), clears `saved_sim_clock_120hz_ticks (+0x1CC) = -1` if the scene has no mood/time override, stops `(*active_scene)->vt+0x18()`, restores both saved spool centers on `Engine+0x210` and up to 2 saved vehicles on `Engine+0x218` (unlock/re-request/lock 3-pass), and transitions `state (+0x04) = 4` (`STOPPING`), whereupon `EngineCutsceneController_Update` invokes `RestoreWorld` (`0x00825A70`) to restore `mix_duck_volumes[0..2]` via `0x00849F10`, resume music (`0x0084E430`), and emit `exitEngineCutscene`.
