# Campaign C Band 4 — Exhaustive Closure: Native Replay Engine (498 / 498 = 100%)

Combines verified 100% static closures of `0x007387D0–0x00757B80` (`Replay::System`, ZLib 1.2.5 level-7 codec, `ReplayStream`/`ReplayMemStream`/`ReplayFileStream`, `ReplayHeaderPage.metadata_payload` Director Track wire format, 44-byte `ReplayVehicleSample`, all 11 event clients `0..10`, 100% of all 28 active vehicle opcodes, 12 prop opcodes, and 2 authentic PC 1.04 cross-endian bugs).

---

# Campaign C — Band 4A Report: Native Replay Engine Part 1 & Part 2 (`0x007387D0–0x00742E70`)

**Target:** `Driver.exe` (Driver: San Francisco PC 1.04)  
**Scope:** 100% exhaustive static closure of all **166 functions** (`work/band4/b4_1_vas.txt` [83] + `work/band4/b4_2_vas.txt` [83]) from `work/band4/replay_part1.c` and `work/band4/replay_part2.c`.  
**Structured Output:** `work/band4/b4a_findings.json`

## 1. Closure Summary

| Metric | Count |
|---|---:|
| Functions documented (`confirmed-static`, `subsystem="replay"`) | **166** / 166 (100%) |
| Newly proven / refined struct fields | **110** across 9 structs |
| Proven globals / vtables / lookup tables | **19** |

### Module Breakdown across the 166 Functions

| # | Range | Count | Module / Class | Key Responsibilities |
|---:|---|---:|---|---|
| 1 | `0x007387D0–0x0073B8B0` | 34 | `Replay::System` + `ReplayLog` + Containers | Core state machine (`IDLE`/`RECORDING`/`PLAYBACK`/`SAVING`), 4-state fade/seek FSM, recording pause gap excision, async 6 ms budgeted save pump, seek-point queries, `\ReplayLog\replay_log.txt` logger |
| 2 | `0x0073BAB0–0x0073D370` | 22 | `Replay::Camera` + IMA ADPCM Audio | 12 camera modes (`0..11`), 40-byte keyframe interpolation, FOV-scaled sound attenuation, interior vehicle occlusion (`mode==10`), plus two 4-bit IMA ADPCM PCM decoders (`0x0073BB40`/`0x0073BCB0`) |
| 3 | `0x0073D380–0x0073F220` | 50 | `Replay::DirectorTrack` + List/Pool Helpers | 2048-entry recorded camera/speed timeline + 128-shot custom Film Director timeline, 50 Hz header serialization/deserialization & BE byte-swap (`"tttvt ssbbbb"`), shot split/resize/sanitize (`0.042s` epsilon) |
| 4 | `0x0073F2D0–0x0073F8C0` | 8 | `Replay` ZLib 1.2.5 Codec & Scratch Heap | Level-7 `Replay_Compress` (`0x0073F4C0`) / `Replay_Decompress` (`0x0073F600`), 8-byte block header parser `Replay_CompressedMemorySize` (`0x0073F2D0`), 32-slot best-fit `0x46000`-byte scratch allocator |
| 5 | `0x0073F980–0x0073FB40` | 5 | `ReplayFileStream` (vtable `0x00E2A088`) | Async `FileLayer` backend (`0x8000` zero header pre-write, **100 MiB / `0x6400000`** max write capacity, clean wait-and-close) |
| 6 | `0x0073FB70–0x007400B0` | 5 | `ReplayFreeCamController` | 6-DOF & orbit-look-at camera controller (`0xCC` B), 7 analog axes (`0xA0..0xA6`), Havok physics collision push-out (`0x0073FCB0`), 7-bit change/clamp status mask |
| 7 | `0x00740DA0–0x00742E70` | 42 | `FilmDirectorUI` (`ReplaySystem+0x4EA10`) | 18-state Film Director editor FSM (`0..17`), 40s timeline windowing, shot creation/cycle/split/backup/undo, virtual keyboard title prompt, OK/Confirm/Progress modal dialogs, seek stepping |

## 2. Key Architectural Discoveries

### 2.1 `dsf_ReplaySystem` Embedded Subobject Map (`Engine + 0x22C`)
Decompilation of `ReplaySystem_Update` (`0x0073A090`), `ReplaySystem_SetMode` (`0x0073AA90`), `ReplaySystem_RestartLiveRecording` (`0x0073B230`), `ReplaySystem_Shutdown` (`0x0073B2B0`), and `ReplaySystem_RefreshCameraAndVehicles` (`0x00738DA0`) proves the exact embedded layout of `dsf_ReplaySystem`:

| Offset in `dsf_ReplaySystem` | Size | Type / Field | Proven Details |
|---|---:|---|---|
| `+0x43B54` | `0x1C4` | `dsf_ReplayCamera camera` | `mode` (`+0x00`), `camera_handle` (`+0x04`), `current_camera` (`+0x08`), `camera_flag_1fd` (`+0x0C`), 4x40B keyframes (`+0x10..+0xAF`), `cached_matrix` (`+0xB0`), `cached_fov` (`+0xF0`), `snap_prev_transform` (`+0xF4`), `pending_cut_flush` (`+0xF5`), embedded `dsf_ReplayFreeCamController` (`+0xF8`). |
| `+0x43D18` | `0xA644` | `dsf_ReplayDirectorTrack director_track` | 2048-node recorded camera pool (`+0x00..+0xA013`, sentinel at `ReplaySystem+0x4DD24`), 128-node custom shot pool (`+0xA014..+0xA627`), `scripted_cam_active` (`+0xA640` = `ReplaySystem+0x4E358`), `preserve_track_on_reload` (`+0xA641` = `ReplaySystem+0x4E359`). |
| `+0x4E380` | `4` | `int32_t seek_spool_pending` | Set to `1` on seek execution (`0x0073A090`); gates seek fade-in and `IsReadyForPlaybackTick` (`0x00738D20`). |
| `+0x4E580..+0x4E9BC` | `0x440` | Core mode/stream/path/clip fields | `event_client_list_head` (`+0x4E580`), `mode` (`+0x4E588`), `active_stream` (`+0x4E58C`), `source_storage` (`+0x4E590`), `custom_path[0x404]` (`+0x4E594`), `playback_speed`/`playback_time`, `save_output_stream`, `clip_start`/`clip_end`, `save_buffer_ref`, `save_destination`. |
| `+0x4E9C0` | `20` | `uint32_t saved_stream_sizes[5]` | Per-storage saved byte counts written by `ReplaySystem_UpdateSaving` (`0x00739140`) and queried by `ReplaySystem_GetSavedStreamSize` (`0x00740E00`). |
| `+0x4E9DD..+0x4E9DE` | `2` | `save_is_file_destination`, `save_complete_flag` | Controls final clip-end seek point append (RAM only) and async save completion in `0x00739140`. |
| `+0x4E9E0..+0x4E9E8` | `12` | `pause_refcount`, `pause_start_time`, `record_time_origin` | Recording pause/resume (`0x00739CB0`/`0x00739D30`) excises pause gaps `>= 0.1f` s by advancing `record_time_origin += (dt - 0.1f)`. |
| `+0x4E9EC..+0x4EA07` | `28` | Playback/seek FSM fields | `skip_auto_film_director_ui` (`+0x4E9EC`), `is_playback_audio_paused` (`+0x4E9ED`), `seek_settle_countdown` (`+0x4E9F0`, set to `50` on seek -> 4.0x sim settle), `seek_state` (`+0x4E9F4`: `0=IDLE, 1=FADE_OUT, 2=SEEK, 3=SETTLE_AND_FADE_IN`), `pending_seek_point` (`+0x4E9F8`), `seek_start_timestamp` (`+0x4EA00`). |
| `+0x4EA10` | `0x4754` | `dsf_FilmDirectorUI film_director_ui` | Embedded 18-state Film Director editor UI (`cur_state` at `+0x4EA10`, `next_state` at `+0x4EA14`, `InputActionMap*` at `+0x4EA18`, 128-shot undo buffer at `+0x320C`, embedded `ReplayFreeCamController` at `+0x4614`). |

### 2.2 Complete `ReplayHeaderPage.metadata_payload` Binary Wire Format (`file + 0x0220`)
Recovered byte-for-byte from `0x0073D4A0`, `0x0073D520`, `0x0073D880`, `0x0073D8D0`, `0x0073DC80`, `0x0073EE10`, and `0x0073F050` (`0x3408` = 13,320 bytes used inside the `0x7DE0`-byte payload area):

```c
/* 40-byte (0x28 B) packed custom Film Director shot; BE swap descriptor: "tttvt ssbbbb" */
typedef struct dsf_ReplaySerializedShot {
    float    pos[3];          /* +0x00..+0x0B world position */
    float    rot_quat[4];     /* +0x0C..+0x1B orientation; all-zero => look_at_player = 1 */
    float    fov;             /* +0x1C..+0x1F vertical FOV in radians */
    uint16_t start_time_50hz; /* +0x20..+0x21 (start_time - base_time) * 50.0f (20 ms ticks) */
    uint16_t duration_50hz;   /* +0x22..+0x23 duration * 50.0f */
    uint8_t  camera_mode;     /* +0x24 camera mode (10 = custom free/track cam) */
    uint8_t  speed_preset;    /* +0x25 index into g_ReplaySpeedPresets (0..5) */
    uint8_t  option_flag_35;  /* +0x26 per-shot camera toggle (dsf_DirectorShot+0x35) */
    uint8_t  pad;             /* +0x27 */
} dsf_ReplaySerializedShot;

typedef struct dsf_ReplayHeaderMetadata { /* file +0x0220 / ReplayStream +0x0228 */
    uint32_t                 recorded_entry_count;    /* +0x0000 (<= 2048) */
    uint32_t                 custom_shot_count;       /* +0x0004 (<= 128) */
    dsf_ReplaySerializedShot custom_shots[128];       /* +0x0008..+0x1407 (0x1400 B) */
    uint16_t                 rec_timestamps_50hz[2048]; /* +0x1408..+0x2407 (0x1000 B) */
    uint8_t                  rec_camera_modes[2048];  /* +0x2408..+0x2C07 (0x0800 B) */
    uint8_t                  rec_speed_presets[2048]; /* +0x2C08..+0x3407 (0x0800 B) */
} dsf_ReplayHeaderMetadata; /* total used = 0x3408 B */
```

- **Speed presets (`0x0073D380` / `DAT_00e29f2c`):** `0 = 1.0x`, `1 = 4.0x`, `2 = 2.0x`, `3 = 0.5x`, `4 = 0.25x`, `5 = 0.1x`.
- **Post-load sanitization (`0x0073E4C0`):** Uses `0.042f` s (`~2.1` ticks at 50 Hz) epsilon to close micro-gaps, drop degenerate shots `< 0.042s`, and snap first/last shots to clip bounds.

### 2.3 ZLib 1.2.5 Level-7 Codec & `0x46000`-Byte Scratch Allocator (`0x0073F2D0–0x0073F8C0`)
- **ZLib version:** Built against ZLib `"1.2.5"` (`z_stream` = `0x38` bytes), using custom `zalloc` (`LAB_0073f2b0`) and `zfree` (`LAB_0073f280`) callbacks routed to a stack-local `dsf_ReplayZLibScratchHeap` (`0x190` B) wrapping a single `0x46000`-byte (280 KiB) scratch buffer acquired from `Replay::MemoryManager` (`0x00736E10` / freed via `0x00736E60`).
- **Best-fit allocator (`0x0073F7A0`):** Manages up to 32 `12`-byte block descriptors `{bool8_t is_free, uint32_t ptr, uint32_t size}`, splitting the tightest fitting free block on allocation and returning `0xFFFFFFFF` on OOM.
- **Framing:** Every compressed block begins with `{uint32_t block_size, uint32_t uncompressed_size}` (`Replay_CompressedMemorySize` @ `0x0073F2D0`), followed by `block_size - 8` bytes of RFC 1950 level-7 deflate stream.

### 2.4 `ReplayFileStream` (vtable `0x00E2A088`, `0x0073F980–0x0073FB40`)
- Inherits `dsf_ReplayStream` (`0x8598` B, base vtable `0x00E2A3B0`).
- **`OpenBackend` (`0x0073FA00`):** In `WRITE` mode (`mode == 1`), opens via `FileLayer_Open(path, 2)`, writes a `0x8000`-byte zeroed placeholder header from `g_ReplayZeroHeaderPage` (`0x0124AB10`), spins on async completion (`0x008574E0`), and sets `file_size_or_capacity` (`+0x89A4`) to **`0x6400000` (100 MiB)**. In `READ` mode (`mode == 0`), opens via `FileLayer_Open(path, 0)` and records `FileLayer_GetSize` (`0x00857450`) into `+0x89A4`.
- **`CloseBackend` (`0x0073F980`):** Waits for pending async I/O, snapshots final file size into `+0x89A4`, closes handle, resets `file_handle` (`+0x89A0`) to `-1`.

### 2.5 `Replay::Camera` (12 Modes), `ReplayFreeCamController`, and Embedded IMA ADPCM Codec
- **12 Camera Modes (`0x0073CE90`):** `0=None`, `1=Static/Default`, `2=DynamicVehicleChase`, `3=DynamicVehicleBumper` (clears `g_ReplayCameraNonBumperFlag` `0x00F3CFE8`), `4=DriverEye`, `5=Bonnet`, `6=Action/TrackCam` (secondary keyframes + FOV sound attenuation), `7=FreeCam`, `8/11=Cutscene/Shift`, `9=Scripted/HeliCam`, `10=DirectorCustomCam` (enables interior vehicle hiding `GameVehicle_SetHideFlagBit1` via `0x0073C900` + FOV sound attenuation).
- **`ReplayFreeCamController` (`0x0073FB80–0x007400B0`):** Embedded at both `ReplayCamera+0xF8` and `FilmDirectorUI+0x4614`. Reads 7 analog axes (`0xA0..0xA6`) with cubic response curves, profile Y-invert (`active_blob+0x29`), orbit radius `[5..98m]` & height `[-25..4m]` clamping around player anchor, and Havok collision resolution (`0x0073FCB0`).
- **Embedded IMA ADPCM Decoders (`0x0073BB40` block / `0x0073BCB0` stream):** Standard 4-bit IMA ADPCM -> 16-bit PCM decoders (`index_table` at `0x00F28B30`, 89-entry `step_table` at `0x00F28B70`, max `0x2B11` = 11,025 samples/chunk) with a 5-pass 10-sample linear smoothing filter at chunk start to suppress decode-edge clicks.

### 2.6 `FilmDirectorUI` 18-State Editor FSM (`0x00741010–0x00742E70`, driven by `0x00744A90`)
| State | Role | Band 4A Entry / Update Functions |
|---:|---|---|
| `0` | Inactive | Destroys `InputActionMap` (`0x00742660` / `0x00741200`) |
| `1` | Full-Replay Preview | Entry: `FilmDirectorUI_EnterState1_Preview` (`0x00741660`) |
| `2` | Main Director Timeline | Entry: `FilmDirectorUI_EnterState2_MainTimeline` (`0x00741760`) |
| `3` | Error Fade & Exit | Entry: `0x00742B40`, Update: `0x007418F0` -> Pause flow `10` |
| `4`, `5`, `7`, `8`, `13` | Async Save / Export States | Progress dialog (`0x00742AB0`), reload (`0x00742550`) |
| `6` | Trim Clip Start/End | Entry: `FilmDirectorUI_EnterState6_TrimClip` (`0x00741CC0`) |
| `9` | Edit Camera Shots | Entry: `0x00741E00` (snapshots 128-shot undo buffer `+0x320C`); helpers `0x00741940–0x00741C00` |
| `10` | Resize Selected Shot | Entry: `FilmDirectorUI_EnterState10_ResizeShot` (`0x00741FE0`) |
| `11` | Position Custom Free-Cam | Entry: `FilmDirectorUI_EnterState11_PositionCustomCam` (`0x007420E0`) |
| `12` | Prompt Clip Name (OSK) | Entry: `0x00742360`, Update: `0x007423B0` |
| `14`, `15` | Commit Saved Clip | Entry: `FilmDirectorUI_EnterState14_CommitSavedClip` (`0x00742410`) |
| `16`, `17` | Prepare & Execute Upload | Entry: `FilmDirectorUI_EnterState16_PrepareUpload` (`0x007424F0`), trigger `0x00742E70` |

## 3. Complete 166-Function Inventory (Band 4A)

| # | VA | RVA | Size | CC | Name | Summary |
|---:|---|---|---:|---|---|---|
| 1 | `0x007387D0` | `0x3387D0` | 460 | `__thiscall` | `ReplaySystem_SetPlaybackSourceData` | Configures playback source storage (this+0x4E590), updates refcounted save memory buffer pointer (this+0x4E9B8), resets custom_path_len (this+0x4E998), validates source arguments by storage enum (0/1 RAM, 2 live DNG, 3 custom RAM, 4 saved file, default falls back to 2), and copies custom filename via ReplayPathString_Assign (0x0073B6B0) |
| 2 | `0x007389B0` | `0x3389B0` | 219 | `__cdecl` | `ReplaySystem_HasValidLiveReplay` | Checks whether a playable live replay exists |
| 3 | `0x00738A90` | `0x338A90` | 147 | `__cdecl` | `ReplaySystem_InvalidateLiveReplayFile` | When replayMgr is null or not recording (mode!=1), formats HDD:%s\replays\dng.replay and opens+closes it with FileLayer_Open(path, 1) to truncate/invalidate the live replay file on disk. |
| 4 | `0x00738B30` | `0x338B30` | 209 | `__thiscall` | `ReplaySystem_GetPrevSeekTime` | Finds the greatest seek-point timestamp in [trim_start_seek_idx..trim_end_seek_idx] strictly less than (or <= if inclusive) time |
| 5 | `0x00738C10` | `0x338C10` | 198 | `__thiscall` | `ReplaySystem_GetNextSeekTime` | Finds the smallest seek-point timestamp in [trim_start_seek_idx..trim_end_seek_idx] strictly greater than (or >= if inclusive) time |
| 6 | `0x00738CE0` | `0x338CE0` | 59 | `__thiscall` | `ReplaySystem_GetCurrentTime` | Returns current replay timestamp in seconds: in playback mode (mode==2) returns this->playback_time (+0x4E9A0); otherwise computes (float)sim_clock_120hz->tick * (1.0f/120.0f) - this->record_time_origin (+0x4E9E8) |
| 7 | `0x00738D20` | `0x338D20` | 127 | `__thiscall` | `ReplaySystem_IsReadyForPlaybackTick` | Returns false if mode==0, or if active_stream is still buffering/waiting and spoolsystem_IsStalled() is true while seek_state (+0x4E9F4) is idle (0) or settled (3 with +0x4E380==0); otherwise returns true |
| 8 | `0x00738DA0` | `0x338DA0` | 144 | `__thiscall` | `ReplaySystem_RefreshCameraAndVehicles` | Applies the active director camera via FUN_00737a50(force_cut), ticks VehicleManager_Update(0), bumps seek_settle_countdown (+0x4E9F0) to at least 2 if camera mode (+0x43B54) or flag (+0x43B60) changed or force_cut is true, and calls current_camera->Update() (vtbl+0x1C) twice. |
| 9 | `0x00738E30` | `0x338E30` | 126 | `__thiscall` | `ReplaySystem_RecordSeekPoint` | Queries current logical stream write offset via FUN_007465c0, appends {current_time, stream_offset} to active_stream->header.seek_points[seek_point_count++], and updates trim_end_seek_idx (+0x4EA0C) to seek_point_count - 1. |
| 10 | `0x00738EB0` | `0x338EB0` | 102 | `__thiscall` | `ReplaySystem_WriteSyncMarkerEvent` | Writes a zero-payload keyframe synchronization marker event (client_id=0x0B, is_keyframe=1, timestamp=GetCurrentTime(), payload=NULL, size=0) via ReplayStream_WriteEvent (0x007467D0). |
| 11 | `0x00739140` | `0x339140` | 666 | `__thiscall` | `ReplaySystem_UpdateSaving` | Per-frame tick for DSF_REPLAY_SAVING (mode==3) |
| 12 | `0x007393E0` | `0x3393E0` | 1521 | `__thiscall` | `ReplaySystem_OpenStream` | Instantiates and opens ReplayMemStream (storage 0/1/3) or ReplayFileStream (storage 2/4) into this->active_stream (+0x4E58C) |
| 13 | `0x007399E0` | `0x3399E0` | 717 | `__thiscall` | `ReplaySystem_StartLiveRecording` | Resets record_time_origin, opens HDD:%s\replays\dng.replay as ReplayFileStream with 0x80000 B ring buffer, writes header defaults (version=0x25, seek_point_count=0, meta_floats=-1.0f), resets director track (0x0073D900(1)), invokes event client OnRecordStart (vtbl+0x18) and WriteKeyframe (vtbl+0x0C), records initial camera mode 6 if not in cutscene, writes initial seek point and 0x0B sync marker. |
| 14 | `0x00739CB0` | `0x339CB0` | 114 | `__thiscall` | `ReplaySystem_PauseRecordingInternal` | Called when pause_refcount transitions 0->1 during recording |
| 15 | `0x00739D30` | `0x339D30` | 286 | `__thiscall` | `ReplaySystem_ResumeRecordingInternal` | Called when pause_refcount transitions 1->0 during recording |
| 16 | `0x00739E60` | `0x339E60` | 254 | `__thiscall` | `ReplaySystem_UpdatePlaybackAudioPause` | Synchronizes audio/character pause state during playback based on (playback_speed == 0.0f \|\| engine_slot_0x370->vtbl+0x20()) |
| 17 | `0x00739F60` | `0x339F60` | 257 | `__thiscall` | `ReplaySystem_RequestSeek` | Locates the latest seek point in [trim_start_seek_idx..trim_end_seek_idx] with time_key <= target_time |
| 18 | `0x0073A090` | `0x33A090` | 1675 | `__thiscall` | `ReplaySystem_Update` | Main per-frame update of Replay::System |
| 19 | `0x0073A720` | `0x33A720` | 61 | `__thiscall` | `ReplaySystem_SetRecordingPaused` | Refcounted pause/resume on this->pause_refcount (+0x4E9E0) while mode==1 (RECORDING); invokes PauseRecordingInternal (0x00739CB0) on 0->1 and ResumeRecordingInternal (0x00739D30) on 1->0. |
| 20 | `0x0073A760` | `0x33A760` | 469 | `__thiscall` | `ReplaySystem_RecordFlag` | Records a highlight/flag timestamp into the 4-float header.meta_floats[4] ring (stream+0x18), replacing the first out-of-range or oldest slot, then writes a seek point (FUN_0074c320), event client keyframes, and 0x0B sync marker |
| 21 | `0x0073A940` | `0x33A940` | 328 | `__thiscall` | `ReplaySystem_StartPlayback` | Opens playback stream via ReplaySystem_OpenStream(source_storage, false), registers all seek-point offsets (FUN_00746280), sets trim indices [0..count-1], deserializes director track from header.metadata_payload (0x0073F050) unless preserve_track_on_reload (+0x4E359) is set, seeks to start (0x00739F60 + FUN_00746000), and activates FilmDirectorUI state 2 (+0x4EA14) unless skip_auto_film_director_ui (+0x4E9EC) is set. |
| 22 | `0x0073AA90` | `0x33AA90` | 879 | `__thiscall` | `ReplaySystem_SetMode` | Master state transition between IDLE(0), RECORDING(1), and PLAYBACK(2) (rejects direct SAVING(3) with log) |
| 23 | `0x0073AE00` | `0x33AE00` | 1061 | `__thiscall` | `ReplaySystem_SaveClip` | Initiates async trimmed clip export (mode=3): captures clip_start/clip_end seek points, re-opens source stream at clip_start_offset, opens destination ReplayMemStream (dest 0/1, 0x280000 B buffer) or ReplayFileStream (dest 4, saved.replay), initializes output header (version=0x25, meta_floats=-1.0f) and serializes director track (0x0073D8D0), stops sim, sets mode=3. |
| 24 | `0x0073B230` | `0x33B230` | 121 | `__thiscall` | `ReplaySystem_RestartLiveRecording` | Restarts live recording cleanly while preserving the last recorded camera mode (*(this+0x4DD24)+0x0C), scripted_cam_active (+0x4E358), and pause_refcount (+0x4E9E0) across a SetMode(0)->SetMode(1) cycle. |
| 25 | `0x0073B2B0` | `0x33B2B0` | 244 | `__thiscall` | `ReplaySystem_Shutdown` | Destructor/shutdown for dsf_ReplaySystem: forces SetMode(0), destroys object pool 0x1A, clears _DAT_0124a910, shuts down FilmDirectorUI (0x00741200), releases save_buffer_ref, and tears down all 15 embedded replay sub-managers/clients including ReplayDirectorTrack (0x0073D370) and ReplayCamera (0x0073CC00). |
| 26 | `0x0073B3B0` | `0x33B3B0` | 17 | `__thiscall` | `ReplaySystem_GetActiveStreamHeader` | Returns pointer to active_stream->header.format_version (active_stream + 0x10), or NULL if active_stream (+0x4E58C) is null. |
| 27 | `0x0073B3D0` | `0x33B3D0` | 17 | `__thiscall` | `ReplaySystem_GetSaveStreamHeader` | Returns pointer to save_output_stream->header.format_version (save_output_stream + 0x10), or NULL if save_output_stream (+0x4E9A4) is null. |
| 28 | `0x0073B4A0` | `0x33B4A0` | 77 | `__thiscall` | `PoolAllocator_AllocPairNode16` | Shared fixed-pool allocator for 16-byte hash/list nodes (free/bump ptr +0x00, recycled count +0x04, active count +0x08); writes 8-byte key/value pair into node+8 and advances pool |
| 29 | `0x0073B4F0` | `0x33B4F0` | 101 | `__thiscall` | `ReplaySystem_GetActiveDuration` | Returns seek_points[trim_end_seek_idx].time_key - seek_points[trim_start_seek_idx].time_key, or 0.0f if active_stream is null or the trimmed seek range is empty. |
| 30 | `0x0073B560` | `0x33B560` | 172 | `__thiscall` | `ReplayClientMap_InsertOrFind` | 13-bucket (% 0x0D) chained hash map insert/lookup (buckets at this+0xCC, list head at +0x100) backed by PoolAllocator_AllocPairNode16 (0x0073B4A0) |
| 31 | `0x0073B6B0` | `0x33B6B0` | 52 | `__thiscall` | `ReplayPathString_Assign` | Copies null-terminated C-string src into fixed 0x404-byte buffer at this via _memcpy_s and writes string length to *(uint32_t*)(this + 0x404). |
| 32 | `0x0073B720` | `0x33B720` | 158 | `__thiscall` | `StdString_FindLastOf` | MSVC std::string::find_last_of implementation on SSO string (+0x04 inline/heap ptr, +0x14 length, +0x18 capacity) |
| 33 | `0x0073B7C0` | `0x33B7C0` | 225 | `__cdecl` | `ReplayLog_GetExeDirectory` | Calls GetModuleFileNameA(NULL, buf, 260), locates last path separator via StdString_FindLastOf(DAT_00ee15d8, -1, 2), and writes the executable directory prefix into out_std_string. |
| 34 | `0x0073B8B0` | `0x33B8B0` | 497 | `__cdecl` | `ReplayLog_WriteError` | Replay diagnostic logger (24 callers) |
| 35 | `0x0073BAB0` | `0x33BAB0` | 37 | `__thiscall` | `ReplayCamera_SetPrimaryKeyframes` | Copies two 40-byte (10-float: vec4 pos, quat rot, fov, time) camera keyframes into this+0x10 and this+0x38 (used by camera modes 8, 9, 11). |
| 36 | `0x0073BAE0` | `0x33BAE0` | 40 | `__thiscall` | `ReplayCamera_SetSecondaryKeyframes` | Copies two 40-byte (10-float) camera keyframes into this+0x60 and this+0x88 (used by camera mode 6). |
| 37 | `0x0073BB10` | `0x33BB10` | 8 | `__thiscall` | `ReplayCamera_RequestSnapCut` | Sets this->snap_prev_transform (+0xF4) = 1 so the next ApplyTransform snaps previous matrix/FOV to current without motion-blur interpolation across a cut. |
| 38 | `0x0073BB20` | `0x33BB20` | 20 | `__cdecl` | `ReplayCamera_IsVehicleAttachedMode` | Returns 1 iff cam_mode is in [2..5] (DynamicVehicleChase=2, DynamicVehicleBumper=3, DriverEye=4, Bonnet=5); otherwise returns 0. |
| 39 | `0x0073BB40` | `0x33BB40` | 337 | `__cdecl` | `ReplayAudio_DecodeImaAdpcmBlock` | IMA ADPCM 4-bit-to-16-bit PCM block decoder: decodes up to 0x2B11 (11,025) samples using 16-entry index_table (DAT_00f28b30) and 89-entry step_table (DAT_00f28b70, clamped 0..0x58), applies 5-pass 10-sample linear smoothing at block start to suppress clicks, and stores final {predictor, step_index} into state. |
| 40 | `0x0073BCB0` | `0x33BCB0` | 410 | `__cdecl` | `ReplayAudio_DecodeImaAdpcmStream` | Streaming IMA ADPCM decoder tracking byte_pos (state+4), nibble_toggle (state+3), max_samples (state+12), and base_offset (state+16) |
| 41 | `0x0073C3C0` | `0x33C3C0` | 86 | `__thiscall` | `ReplayCamera_ResetToElevatedIdentity` | If current_camera (+0x08) is non-null, resets cached_matrix (+0xB0) to identity with Y=+50.0f (+0xE4), and applies it via Camera_SetPrevMatrix, Camera_SetMatrix, and Camera_SetFov(pi/2). |
| 42 | `0x0073C420` | `0x33C420` | 23 | `__thiscall` | `ReplayCamera_SetCameraFlag1FD` | Stores camera_flag_1fd at this+0x0C and mirrors it to current_camera+0x1FD when current_camera (+0x08) is active. |
| 43 | `0x0073C440` | `0x33C440` | 140 | `__thiscall` | `ReplayCamera_ApplyTransform` | Applies matrix and FOV to current_camera (+0x08) |
| 44 | `0x0073C4D0` | `0x33C4D0` | 51 | `__thiscall` | `ReplayCamera_UpdateFreeCam` | When current_camera (+0x08) is active and mode (+0x00) == 7 (FreeCam), updates embedded ReplayFreeCamController (this+0xF8) via 0x007400B0 and applies its world_matrix (+0xF8) and fov (+0x150) via ReplayCamera_ApplyTransform. |
| 45 | `0x0073C510` | `0x33C510` | 21 | `__thiscall` | `ReplayCamera_SetCustomTransform` | Thin forwarding thunk to ReplayCamera_ApplyTransform (0x0073C440). |
| 46 | `0x0073C530` | `0x33C530` | 420 | `__thiscall` | `ReplayCamera_InterpolateKeyframes` | Interpolates two 10-float camera keyframes at timestamp: clamps alpha in [0,1], slerps orientation quaternions (FUN_00516490), lerps position and FOV, builds 4x4 matrix (FUN_00420490), and applies via ReplayCamera_ApplyTransform. |
| 47 | `0x0073C6E0` | `0x33C6E0` | 165 | `__thiscall` | `ReplayCamera_Init` | Constructor for dsf_ReplayCamera (embedded at ReplaySystem+0x43B54): zeroes mode/current_camera/flags, defaults all 4 keyframe FOVs and cached_fov to pi/2 (0x3FC90FDB), initializes cached_matrix (+0xB0) to identity, initializes embedded ReplayFreeCamController (+0xF8 via 0x0073FB80), and allocates camera_handle (+0x04) via CameraSystem_AllocateCameraHandle. |
| 48 | `0x0073C790` | `0x33C790` | 66 | `__thiscall` | `ReplayCamera_DestroyActiveCamera` | Deletes current_camera (+0x08) via CameraSystem_DeleteCamera(camera_handle), zeroes current_camera and snap_prev_transform (+0xF4), and restores DAT_00f3cfe8 = 1. |
| 49 | `0x0073C7E0` | `0x33C7E0` | 275 | `__thiscall` | `ReplayCamera_CreateDefault` | Creates a base camera for camera_handle (+0x04) via CameraSystem_CreateBaseCamera (logging error and deleting if m_CurrentCamera != NULL), copies limits DAT_00f091ac/DAT_00f091b0 to cam+0x43C/+0x440, sets identity matrix, and calls cam->vtbl+0x20(0) |
| 50 | `0x0073C900` | `0x33C900` | 757 | `__thiscall` | `ReplayCamera_UpdateVehicleInteriorOcclusion` | Queries active vehicles (FUN_008c62e0) |
| 51 | `0x0073CC00` | `0x33CC00` | 78 | `__thiscall` | `ReplayCamera_Shutdown` | Destructor for dsf_ReplayCamera: deletes active camera if present, restores DAT_00f3cfe8=1, clears snap_prev_transform, and calls ReplayFreeCamController_DtorStub (0x0073FB70). |
| 52 | `0x0073CC50` | `0x33CC50` | 535 | `__thiscall` | `ReplayCamera_Update` | Updates active replay camera: interpolates secondary keyframes for mode 6 and primary keyframes for modes 8/9/11, sets FOV-scaled sound attenuation ((1 - normFov)*4.0f in modes 6/10, 1.0f otherwise) on 'PlayerVehicle', 'Challengers', and 'Collision' categories via Sound_SetAttenuationFactor, updates vehicle interior occlusion (0x0073C900), and flushes pending_cut_flush (+0xF5) via FUN_0055ae60. |
| 53 | `0x0073CE90` | `0x33CE90` | 1057 | `__thiscall` | `ReplayCamera_SetMode` | Switches Replay::Camera among all 12 modes (0=None, 1=Static/Default, 2=DynamicVehicleChase, 3=DynamicVehicleBumper [clears DAT_00f3cfe8], 4=DriverEye, 5=Bonnet, 6=Action/TrackCam, 7=FreeCam, 8/11=Cutscene/Shift, 9=Scripted/HeliCam, 10=DirectorCustomCam) |
| 54 | `0x0073D2E0` | `0x33D2E0` | 88 | `__cdecl` | `ReplayMath_InverseLerpClamped` | Computes clamp((value - min_val) / (max_val - min_val), 0.0f, 1.0f), returning 0.0f when max_val == min_val |
| 55 | `0x0073D340` | `0x33D340` | 37 | `__cdecl` | `ReplayVec3_Assign` | Writes three 32-bit values (x, y, z) into dst[0..2] |
| 56 | `0x0073D370` | `0x33D370` | 1 | `__thiscall` | `ReplayDirectorTrack_DtorStub` | Empty 1-byte ret destructor stub for dsf_ReplayDirectorTrack called during ReplaySystem_Shutdown (0x0073B2B0). |
| 57 | `0x0073D380` | `0x33D380` | 216 | `__cdecl` | `ReplayDirector_QuantizeSpeedPreset` | Quantizes an arbitrary float playback speed to the nearest Film Director speed preset index: 0=1.0x, 1=4.0x, 2=2.0x, 3=0.5x, 4=0.25x, 5=0.1x. |
| 58 | `0x0073D4A0` | `0x33D4A0` | 117 | `__thiscall` | `ReplayDirectorTrack_SerializeRecordedEntries` | Serializes up to 2048 recorded camera/speed timeline entries into ReplayHeaderPage.metadata_payload: count at +0x0000, 50Hz u16 relative timestamps at +0x1408, u8 camera modes at +0x2408, u8 speed presets at +0x2C08. |
| 59 | `0x0073D520` | `0x33D520` | 365 | `__thiscall` | `ReplayDirectorTrack_SerializeCustomShots` | Serializes up to 128 custom dsf_DirectorShot objects into 40-byte (0x28 B) packed records (pos[3], quat[4] or zero if look_at_player, fov, u16 start_50hz, u16 dur_50hz, u8 mode, u8 speed, u8 flag_35) and returns shot_count (+0xA01C). |
| 60 | `0x0073D6A0` | `0x33D6A0` | 21 | `__thiscall` | `ReplayDirectorTrack_ResetPlaybackShotState` | Clears active_shot (+0xA62C), out_of_range_shot (+0xA630), and entered_mid_shot (+0xA638). |
| 61 | `0x0073D6C0` | `0x33D6C0` | 92 | `__thiscall` | `ReplayDirectorTrack_FindRecordedEntryAtTime` | Non-const overload: scans rec_list (+0xA010) for the latest recorded entry with timestamp <= time, returning sentinel (this+0xA00C) if empty or before start. |
| 62 | `0x0073D720` | `0x33D720` | 92 | `__thiscall` | `ReplayDirectorTrack_FindRecordedEntryAtTimeConst` | Const overload of 0x0073D6C0: scans rec_list (+0xA010) for the latest recorded entry with timestamp <= time, returning sentinel (this+0xA00C) if empty or before start. |
| 63 | `0x0073D780` | `0x33D780` | 82 | `__thiscall` | `ReplayDirectorTrack_FindShotAtTime` | Walks custom shot_list (+0xA624) to locate the dsf_DirectorShot node covering time (start_time <= time <= start_time + duration), returning sentinel (this+0xA620) if none. |
| 64 | `0x0073D840` | `0x33D840` | 59 | `__thiscall` | `ReplayDirectorTrack_FindFirstShotAfterTime` | Upper-bound search on custom shot_list (+0xA624): returns first node with shot->start_time > time, or sentinel (this+0xA620). |
| 65 | `0x0073D880` | `0x33D880` | 69 | `__thiscall` | `ReplayDirectorTrack_ByteSwapHeaderMetadata` | Big-endian byte-swap helper for ReplayHeaderPage.metadata_payload: swaps rec_entry_count (+0x00) and shot_count (+0x04) via FUN_00859560, swaps shot_count 40-byte shot records using format descriptor 'tttvt ssbbbb', and swaps rec_entry_count u16 timestamps using descriptor DAT_00dde39c. |
| 66 | `0x0073D8D0` | `0x33D8D0` | 45 | `__thiscall` | `ReplayDirectorTrack_SerializeToHeader` | Serializes both recorded camera entries (0x0073D4A0) and custom shots (0x0073D520) into ReplayHeaderPage.metadata_payload and writes shot_count at header_meta+0x04. |
| 67 | `0x0073D900` | `0x33D900` | 54 | `__thiscall` | `ReplayDirectorTrack_ClearRecordedEntries` | Resets the 2048-entry recorded timeline pool and circular list (+0x00..+0x08, +0xA00C/+0xA010); when reset_cam_state is true also clears recorded_base_cam_mode (+0xA628), shift_or_cutscene_cam_override (+0xA63C), and scripted_cam_active (+0xA640). |
| 68 | `0x0073D940` | `0x33D940` | 22 | `__thiscall` | `ReplayDirectorTrack_SetLastRecordedSpeedPreset` | Overwrites speed_preset (node+0x10) on the tail node of rec_list (+0xA00C) if the list is non-empty. |
| 69 | `0x0073D960` | `0x33D960` | 50 | `__thiscall` | `ReplayDirectorTrack_GetRecordedCameraModeAtTime` | Queries recorded entry at time via 0x0073D720 and returns its camera_mode (+0x0C), defaulting to mode 1. |
| 70 | `0x0073D9A0` | `0x33D9A0` | 46 | `__thiscall` | `ReplayDirectorTrack_SetRecordedCameraModeAtTime` | Queries recorded entry at time via 0x0073D6C0 and updates its camera_mode (+0x0C). |
| 71 | `0x0073D9D0` | `0x33D9D0` | 90 | `__thiscall` | `ReplayDirectorTrack_IsTimeEditable` | Returns true iff a recorded timeline entry exists at time and its camera_mode is NOT a locked shift/cutscene/scripted mode (8, 9, or 11). |
| 72 | `0x0073DA30` | `0x33DA30` | 40 | `__thiscall` | `ReplayDirectorTrack_HasShotAtTime` | Returns true iff FindShotAtTime (0x0073D780) returns a valid shot node (!= sentinel this+0xA620). |
| 73 | `0x0073DA60` | `0x33DA60` | 61 | `__thiscall` | `ReplayDirectorTrack_GetShotAtTime` | Stores pointer to the dsf_DirectorShot covering time into *out_shot, or NULL if no custom shot covers time. |
| 74 | `0x0073DAA0` | `0x33DAA0` | 104 | `__thiscall` | `ReplayDirectorTrack_GetSpeedMultiplierAtTime` | Resolves effective playback speed multiplier at time: prefers custom shot's speed_preset (+0x0C), else recorded entry's speed_preset (+0x10), indexing float table g_ReplaySpeedPresets (DAT_00e29f2c); defaults to 1.0f. |
| 75 | `0x0073DB10` | `0x33DB10` | 86 | `__thiscall` | `ReplayDirectorTrack_FindPrevShotNode` | Finds the last custom shot node whose start_time <= time, returning sentinel (this+0xA620) if shot_list is empty or all shots start after time. |
| 76 | `0x0073DB80` | `0x33DB80` | 151 | `__thiscall` | `ReplayDirectorTrack_TrimRecordedStart` | Trims recorded timeline entries prior to trim_start_time: clamps the entry active at trim_start_time to start at trim_start_time and erases all earlier nodes via PoolList_EraseRange (0x0073F0E0). |
| 77 | `0x0073DC20` | `0x33DC20` | 84 | `__thiscall` | `ReplayDirectorTrack_TrimRecordedEnd` | Erases and recycles all recorded timeline entries with timestamp > trim_end_time. |
| 78 | `0x0073DC80` | `0x33DC80` | 253 | `__thiscall` | `ReplayDirectorTrack_DeserializeRecordedEntries` | Resets recorded timeline pool and unpacks up to min(count, 2048) entries from ReplayHeaderPage.metadata_payload: timestamp = u16 * 0.02f + base_time, cam_mode, speed_preset. |
| 79 | `0x0073DD80` | `0x33DD80` | 169 | `__thiscall` | `ReplayDirectorTrack_CreateEmptyShot` | If shot_count < 128, allocates a new dsf_DirectorShot (ClassFactory class 0x82), initializes start_time/duration, and inserts sorted by start_time into shot_list via FUN_0059e120. |
| 80 | `0x0073DE30` | `0x33DE30` | 68 | `__thiscall` | `ReplayDirectorTrack_CanInsertShotAtTime` | Returns true iff shot_count < 128, no custom shot already exists at time, and IsTimeEditable(time) (0x0073D9D0) is true. |
| 81 | `0x0073DE80` | `0x33DE80` | 220 | `__thiscall` | `ReplayDirectorTrack_GetAvailableSpanAtTime` | Computes the maximum contiguous editable [start, end] time range around time bounded by the enclosing recorded camera segment (or clip_end) and any adjacent custom shots. |
| 82 | `0x0073DF60` | `0x33DF60` | 269 | `__thiscall` | `ReplayDirectorTrack_InsertShotForSpan` | Creates a custom dsf_DirectorShot (class 0x82) spanning the full editable window around time (0x0073DE80), captures current camera pose/FOV via FUN_00749150, and inserts sorted into shot_list. |
| 83 | `0x0073E070` | `0x33E070` | 309 | `__thiscall` | `ReplayDirectorTrack_SplitShotAtTime` | Splits the custom shot covering split_time into two shots if shot_count < 128, time is editable, and both resulting halves are >= 0.5s: clones the 14-DWORD dsf_DirectorShot (class 0x82), adjusts durations, recaptures pose for the right half (FUN_00749150), and inserts after split_time. |
| 84 | `0x0073E1B0` | `0x33E1B0` | 315 | `__thiscall` | `ReplayDirectorTrack_GetShotResizeBounds` | Computes valid [min_start, max_end] resize limits for shot constrained by [clip_start, clip_end], neighboring custom shots, and any locked scripted/cutscene camera regions (modes 8, 9, 11). |
| 85 | `0x0073E2F0` | `0x33E2F0` | 102 | `__thiscall` | `ReplayDirectorTrack_AppendNewShot` | If shot_count < 128, allocates a dsf_DirectorShot (class 0x82) and appends it to shot_list via PoolList12_PushBackPtr (0x0073F220). |
| 86 | `0x0073E360` | `0x33E360` | 116 | `__thiscall` | `ReplayDirectorTrack_Init` | Constructor for dsf_ReplayDirectorTrack (embedded at ReplaySystem+0x43D18, size 0xA644): initializes recorded-entry pool/list (+0x00/+0xA00C), custom-shot pool/list (+0xA014/+0xA620), and zeroes runtime flags (+0xA628..+0xA641). |
| 87 | `0x0073E3E0` | `0x33E3E0` | 222 | `__thiscall` | `ReplayDirectorTrack_SeedInitialRecordedEntry` | If rec_entry_count == 0, pushes an initial recorded camera entry at clip_start_time (FUN_00737930) using mode 9 (if scripted_cam_active), 8 (override==1), 11 (override==2), or recorded_base_cam_mode (+0xA628). |
| 88 | `0x0073E4C0` | `0x33E4C0` | 571 | `__thiscall` | `ReplayDirectorTrack_SanitizeAndMergeShots` | Post-deserialization cleanup using epsilon DAT_0124aa64 = 0.042f (2.1 ticks at 50Hz quantization): closes micro-gaps < 0.042f between adjacent shots, removes degenerate shots shorter than 0.042f (merging their duration into adjacent shots), and snaps first/last shots within 0.042f of clip start/end. |
| 89 | `0x0073E700` | `0x33E700` | 193 | `__thiscall` | `ReplayDirectorTrack_RecordCameraModeChange` | Updates recorded_base_cam_mode (+0xA628) and, when neither shift_or_cutscene_cam_override (+0xA63C) nor scripted_cam_active (+0xA640) is active and rec_entry_count < 2048, appends {GetCurrentTime(), cam_mode, 0} to rec_list. |
| 90 | `0x0073E7D0` | `0x33E7D0` | 115 | `__thiscall` | `ReplayDirectorTrack_SetOverrideCameraState` | Updates shift_or_cutscene_cam_override (+0xA63C: 0=base, 1=mode 8, 2=mode 11) and records the effective camera transition via 0x0073E700 unless scripted_cam_active (+0xA640) is set. |
| 91 | `0x0073E850` | `0x33E850` | 64 | `__thiscall` | `ReplaySystem_StartScriptedCamera` | Method on ReplayDirectorTrack (ReplaySystem+0x43D18): when replayMgr is recording (mode==1) and unpaused (pause_refcount==0), records camera mode 9 via 0x0073E700 and sets scripted_cam_active (+0xA640, ReplaySystem+0x4E358) = 1. |
| 92 | `0x0073E890` | `0x33E890` | 71 | `__thiscall` | `ReplaySystem_StopScriptedCamera` | Method on ReplayDirectorTrack (ReplaySystem+0x43D18): when replayMgr is recording (mode==1) and unpaused, clears scripted_cam_active (+0xA640) = 0 and restores shift_or_cutscene_cam_override (+0xA63C) via 0x0073E7D0(override, true). |
| 93 | `0x0073E980` | `0x33E980` | 166 | `__thiscall` | `ReplayDirectorTrack_RemoveShot` | Removes *shot_ptr from shot_list (+0xA624), clears active_shot/out_of_range_shot if referencing it, recycles list node into shot_node_pool, and frees the dsf_DirectorShot via ClassFactory_FreeObject / GameAllocator_Free. |
| 94 | `0x0073EA30` | `0x33EA30` | 129 | `__thiscall` | `ReplayDirectorTrack_ClearAllShots` | Frees every custom dsf_DirectorShot in shot_list, resets shot_node_pool (+0xA014..+0xA01C) and circular sentinel (+0xA620/+0xA624), and clears active/out_of_range shot pointers. |
| 95 | `0x0073EAC0` | `0x33EAC0` | 360 | `__thiscall` | `ReplayDirectorTrack_UpdatePlaybackShot` | Updates active_shot (+0xA62C) at playback_time |
| 96 | `0x0073EC30` | `0x33EC30` | 202 | `__thiscall` | `ReplayDirectorTrack_TrimShotsStart` | Clamps any custom shot spanning trim_start_time to begin at trim_start_time and frees/unlinks all earlier custom shots. |
| 97 | `0x0073ED00` | `0x33ED00` | 183 | `__thiscall` | `ReplayDirectorTrack_TrimShotsEnd` | Frees and unlinks all custom shots starting after trim_end_time. |
| 98 | `0x0073EDC0` | `0x33EDC0` | 35 | `__thiscall` | `ReplayDirectorTrack_TrimStart` | Trims both recorded timeline entries (0x0073DB80) and custom director shots (0x0073EC30) before trim_start_time. |
| 99 | `0x0073EDF0` | `0x33EDF0` | 25 | `__thiscall` | `ReplayDirectorTrack_TrimEnd` | Trims both recorded timeline entries (0x0073DC20) and custom director shots (0x0073ED00) after trim_end_time. |
| 100 | `0x0073EE10` | `0x33EE10` | 553 | `__thiscall` | `ReplayDirectorTrack_DeserializeCustomShots` | Clears all custom shots (0x0073EA30), unpacks up to min(count, 128) 40-byte serialized shot records into ClassFactory class 0x82 dsf_DirectorShot objects (zero quaternion decodes to identity + look_at_player=1), sorts via 0x0073F120, and sanitizes via 0x0073E4C0. |
| 101 | `0x0073F050` | `0x33F050` | 40 | `__thiscall` | `ReplayDirectorTrack_DeserializeFromHeader` | Deserializes both recorded camera entries (0x0073DC80) and custom director shots (0x0073EE10) from ReplayHeaderPage.metadata_payload. |
| 102 | `0x0073F080` | `0x33F080` | 81 | `__cdecl` | `ReplayMath_UnpackVec3ToVec4` | Copies 3 floats from in_vec3 to out_vec4[0..2] and sets out_vec4[3] = 0.0f |
| 103 | `0x0073F0E0` | `0x33F0E0` | 64 | `__thiscall` | `PoolList_EraseRange` | Unlinks [first, last) from a circular doubly-linked list backed by an embedded free-list pool, returns erased nodes to the pool, and writes last to *out_next. |
| 104 | `0x0073F120` | `0x33F120` | 193 | `__thiscall` | `IntrusiveList_MergeSortByKey` | In-place bottom-up iterative merge sort on circular doubly-linked list nodes ({prev, next, uint32_t key}) ordered ascending by unsigned node+8. |
| 105 | `0x0073F1F0` | `0x33F1F0` | 41 | `__thiscall` | `ReplayDirectorTrack_PushBackRecordedEntry` | Allocates a 20-byte recorded timeline node via FUN_0083b170 and links it at the tail of rec_list (this+0xA00C). |
| 106 | `0x0073F220` | `0x33F220` | 81 | `__thiscall` | `PoolList12_PushBackPtr` | Allocates a 12-byte node from the custom-shot node pool (stride 0x0C, sentinel at this+0x60C), stores *elem_ptr at node+8, and links it at the tail of the circular list. |
| 107 | `0x0073F2D0` | `0x33F2D0` | 126 | `__cdecl` | `Replay_CompressedMemorySize` | Parses the 8-byte ZLib compressed block header {block_size, uncompressed_size} |
| 108 | `0x0073F350` | `0x33F350` | 169 | `__cdecl` | `ReplayZLib_CompressBuffer` | Custom ZLib 1.2.5 compress2 wrapper: configures z_stream (0x38 B) with custom allocator callbacks LAB_0073f2b0/LAB_0073f280 backed by scratch_heap, runs deflateInit_ (0x00903980), deflate(Z_FINISH=4) (0x00903180), and deflateEnd (0x008FD830). |
| 109 | `0x0073F400` | `0x33F400` | 183 | `__cdecl` | `ReplayZLib_UncompressBuffer` | Custom ZLib 1.2.5 uncompress wrapper: configures z_stream (0x38 B) with custom allocator callbacks LAB_0073f2b0/LAB_0073f280 backed by scratch_heap, runs inflateInit_ (0x00900280), inflate(Z_FINISH=4) (0x009002A0), and inflateEnd (0x008FE350). |
| 110 | `0x0073F4C0` | `0x33F4C0` | 308 | `__cdecl` | `Replay_Compress` | Compresses src into dst with an 8-byte {block_size, uncompressed_size} header using ZLib level 7 (0x0073F350) backed by a 0x46000-byte (280 KiB) scratch heap (0x00736E10 / 0x0073F850 / 0x00736E60) |
| 111 | `0x0073F600` | `0x33F600` | 412 | `__cdecl` | `Replay_Decompress` | Validates 8-byte block header (src_size >= block_size and dst_capacity >= uncompressed_size), acquires 0x46000-byte scratch heap (0x0073F8C0), inflates payload via 0x0073F400, frees scratch heap (0x00736E60), and returns consumed block_size (or 0 on error). |
| 112 | `0x0073F7A0` | `0x33F7A0` | 163 | `__thiscall` | `ReplayZLibScratchHeap_AllocBestFit` | Best-fit linear allocator over up to 32 12-byte descriptors ({bool is_free, uint32_t ptr, uint32_t size} at this+0x00..+0x17F, count at +0x180) |
| 113 | `0x0073F850` | `0x33F850` | 101 | `__thiscall` | `ReplayZLibScratchHeap_Init` | Initializes dsf_ReplayZLibScratchHeap with base_ptr (+0x184), total_size (+0x188), block_count=1 (+0x180), and descriptor[0] = {is_free=1, base_ptr, total_size}. |
| 114 | `0x0073F8C0` | `0x33F8C0` | 66 | `__thiscall` | `ReplayZLibScratchHeap_AcquireAndInit` | Acquires the 0x46000-byte replay compression scratch buffer from Replay::MemoryManager (FUN_00736e10), caches it at this+0x18C, and calls ReplayZLibScratchHeap_Init(buf, 0x46000). |
| 115 | `0x0073F980` | `0x33F980` | 80 | `__thiscall` | `ReplayFileStream_CloseBackend` | Virtual CloseBackend for ReplayFileStream (vtable 0x00E2A088): if file_handle (+0x89A0) != -1, waits for pending async FileLayer I/O (FUN_008574e0), updates file_size_or_capacity (+0x89A4) via FUN_00857450, calls FileLayer_Close, and resets file_handle = -1. |
| 116 | `0x0073F9D0` | `0x33F9D0` | 22 | `__thiscall` | `ReplayFileStream_Dtor` | Non-deleting destructor for ReplayFileStream: restores vtable 0x00E2A088, closes backend handle (0x0073F980), and invokes base ReplayStream_Dtor (0x00745DF0). |
| 117 | `0x0073FA00` | `0x33FA00` | 174 | `__thiscall` | `ReplayFileStream_OpenBackend` | Virtual OpenBackend for ReplayFileStream: null-terminates file_path (+0x8598, len +0x899C) |
| 118 | `0x0073FAB0` | `0x33FAB0` | 103 | `__thiscall` | `ReplayFileStream_Init` | Constructor for ReplayFileStream: calls base ReplayStream_Init (0x007464D0), installs vtable 0x00E2A088, copies path into +0x8598 with length at +0x899C, initializes file_handle=-1 (+0x89A0) and file_size_or_capacity=0 (+0x89A4). |
| 119 | `0x0073FB40` | `0x33FB40` | 43 | `__thiscall` | `ReplayFileStream_ScalarDeletingDtor` | Virtual scalar deleting destructor (vtable 0x00E2A088 slot 0): calls CloseBackend (0x0073F980), base ReplayStream_Dtor (0x00745DF0), and frees this via GameAllocator_Free if (flags & 1). |
| 120 | `0x0073FB70` | `0x33FB70` | 1 | `__thiscall` | `ReplayFreeCamController_DtorStub` | Empty 1-byte ret destructor stub for dsf_ReplayFreeCamController, called by ReplayCamera_Shutdown (0x0073CC00) and FilmDirectorUI_Shutdown (0x00741200). |
| 121 | `0x0073FB80` | `0x33FB80` | 292 | `__thiscall` | `ReplayFreeCamController_Init` | Constructor for dsf_ReplayFreeCamController (embedded at ReplayCamera+0xF8 and FilmDirectorUI+0x4614): initializes identity matrix (+0x00), FOV=pi/2 (+0x58), min/max FOV=[pi/4, pi/2] (+0xA4/+0xA8), max_pitch=0.9425 rad (+0xC0), enables fine-speed/rotation/zoom/collision flags (+0xC4..+0xC7), zeroes velocities and 7 input action slots (+0x6C..+0xA3). |
| 122 | `0x0073FCB0` | `0x33FCB0` | 505 | `__cdecl` | `ReplayFreeCamController_ResolvePhysicsCollision` | Performs a physics world collision sweep against g_PhysicsWorldHandle using a 2.0f/0.8f shape (FUN_00bd42e0/00be1e10/00be1e40) and pushes pos_vec4 out along up to 5 contacts |
| 123 | `0x0073FEB0` | `0x33FEB0` | 503 | `__thiscall` | `ReplayFreeCamController_BindInputActions` | When input_disabled (+0xC9)==0, binds 7 analog camera input actions (IDs 0xA0..0xA6) from Engine->engine_slot_0x234 vtbl+0x3C into this+0x6C..+0xA0 (8-byte entries) |
| 124 | `0x007400B0` | `0x3400B0` | 3312 | `__thiscall` | `ReplayFreeCamController_Update` | Full per-frame 6-DOF / orbit free-camera controller update: reads 7 analog axes (FUN_00863130), applies profile Y-invert (active_blob+0x29), cubic curves (x^3), fine-speed modifier, damped translation/rotation, horizontal orbit radius & vertical height bounds around anchor_position (+0x5C), physics collision (0x0073FCB0), orbit look-at matrix (FUN_00ba7d00), and FOV zoom clamping |
| 125 | `0x00740DA0` | `0x340DA0` | 84 | `__thiscall` | `RepeatTimer_Init` | Initializes a QPC-backed UI repeat timer (used 6x in FilmDirectorUI_Init): lazily caches QueryPerformanceFrequency into g_QpcFreqFloat guarded by g_QpcFreqInitGuard, stores initial counter, and resets timer state via FUN_00835f30(0). |
| 126 | `0x00740E00` | `0x340E00` | 24 | `__thiscall` | `ReplaySystem_GetSavedStreamSize` | Returns this->saved_stream_sizes[storage] (+0x4E9C0 + storage*4) for storage < 5, or 0 if out of range. |
| 127 | `0x00741010` | `0x341010` | 491 | `__thiscall` | `FilmDirectorUI_Init` | Constructor for dsf_FilmDirectorUI (embedded at ReplaySystem+0x4EA10): initializes cur/next FSM states (+0x00/+0x04), 6 repeat timers (0x00740DA0), 2 analog scrubbers, HUD helpers (FUN_00747370, FUN_00748f80), allow_save=1 (+0x31C8), allow_upload=1 (+0x31C9), embedded ReplayFreeCamController (+0x4614) with FOV bounds DAT_00f28ce4/DAT_00f28cec, and modal dialog state (+0x4748..+0x4750). |
| 128 | `0x00741200` | `0x341200` | 142 | `__thiscall` | `FilmDirectorUI_Shutdown` | Destructor for dsf_FilmDirectorUI: destroys InputActionMap (+0x08), dismisses dialog slot 7 via FUN_0072b4d0(7), and tears down subobjects (FUN_00835b40, ReplayFreeCamController_DtorStub, FUN_00747640). |
| 129 | `0x007412C0` | `0x3412C0` | 83 | `__thiscall` | `FilmDirectorUI_SetHudActive` | Shows/hides Film Director HUD layer 8 via Engine->gamer_tag_manager vtbl+0x30(8, active); when activating, enables InputActionMap (+0x08 via FUN_00861800) and zeroes pending HUD command at *(hud+0x34). |
| 130 | `0x00741320` | `0x341320` | 33 | `__cdecl` | `FilmDirectorUI_RefreshReplayCamera` | Convenience wrapper calling ReplaySystem_RefreshCameraAndVehicles(false) on EngineSingleton->replayMgr. |
| 131 | `0x00741350` | `0x341350` | 215 | `__thiscall` | `FilmDirectorUI_UpdateTimelineWindowOrigin` | Updates the 40-second Film Director timeline scroll origin (window_start_time at +0x318C) to lead the playhead by 10.0s while clamped within [clip_start, max(clip_start, clip_end - 40.0f)]. |
| 132 | `0x00741430` | `0x341430` | 123 | `__thiscall` | `FilmDirectorUI_SyncPlayheadToHud` | Updates Film Director HUD elapsed time display (FUN_006da4d0(playhead_time - clip_start)) and normalized timeline scrubber position (FUN_006d9d00((playhead_time - window_start) / window_duration)). |
| 133 | `0x007414B0` | `0x3414B0` | 365 | `__cdecl` | `FilmDirectorUI_GetOrCreateShotAtPlayhead` | Returns existing custom shot at current playhead via ReplayDirectorTrack_GetShotAtTime, or if editable creates a new shot spanning the available window (0x0073DF60), inheriting recorded camera mode (converting mode 6 to 10 if within 100m or 2 otherwise) and refreshing camera. |
| 134 | `0x00741620` | `0x341620` | 61 | `__cdecl` | `FilmDirectorUI_GetShotAtPlayhead` | Queries ReplayDirectorTrack_GetShotAtTime at ReplaySystem_GetCurrentTime() and returns out_shot. |
| 135 | `0x00741660` | `0x341660` | 245 | `__thiscall` | `FilmDirectorUI_EnterState1_Preview` | State 1 entry (full-replay preview): configures HUD mode=1, play indicator=1, full duration, timeline_mode=0x20 (+0x3188), sets window_start/duration to entire clip, resets scroll offsets and locks seek bounds to clip_start. |
| 136 | `0x00741760` | `0x341760` | 393 | `__thiscall` | `FilmDirectorUI_EnterState2_MainTimeline` | State 2 entry (main Film Director timeline): resets HUD mode=0, hides trim handles, syncs allow_save (+0x31C8) / allow_upload (+0x31C9) / playing flags, sets timeline_mode=0x57 (+0x3188), window_duration=min(clip_len, 40.0f), unlocks seek limits [-FLT_MAX, +FLT_MAX], and refreshes camera. |
| 137 | `0x007418F0` | `0x3418F0` | 66 | `__thiscall` | `FilmDirectorUI_UpdateState3_ErrorExit` | State 3 update: once error modal dialog closes (dialog_active +0x4748 == 0), triggers pause_menu_flow_manager vtbl+0x10(10, '', 0) and sets next_state (+0x04) = 0. |
| 138 | `0x00741940` | `0x341940` | 120 | `__thiscall` | `FilmDirectorUI_BeginEditShotsMode` | Switches HUD to camera-shot editor (FUN_006d9cd0), pauses playback (FUN_00737090(0)), refreshes camera, and transitions next_state (+0x04) = 9. |
| 139 | `0x007419C0` | `0x3419C0` | 249 | `__thiscall` | `FilmDirectorUI_CycleShotCameraMode` | Gets or creates custom shot at playhead and cycles its camera_mode through the 6-entry table g_DirectorCameraCycleTable (DAT_00e2a21c, skipping mode 6), sets has_unsaved_edits (+0x4610)=1, updates HUD (FUN_006da5b0), and refreshes camera. |
| 140 | `0x00741AC0` | `0x341AC0` | 179 | `__thiscall` | `FilmDirectorUI_ToggleShotCameraOption` | Toggles camera_option_flag (+0x35) on the custom shot at playhead, marks has_unsaved_edits (+0x4610)=1, updates HUD (FUN_006da5b0), and refreshes camera. |
| 141 | `0x00741B80` | `0x341B80` | 115 | `__thiscall` | `FilmDirectorUI_CycleShotSpeedPreset` | Gets or creates custom shot at playhead and cycles its speed_preset (+0x0C) through the 3-entry table g_DirectorSpeedCycleTable (DAT_00e2a234), marks has_unsaved_edits (+0x4610)=1, and updates HUD (FUN_006d9810). |
| 142 | `0x00741C00` | `0x341C00` | 84 | `__thiscall` | `FilmDirectorUI_SplitShotAtPlayhead` | Gets or creates custom shot at playhead and splits it at GetCurrentTime() via ReplayDirectorTrack_SplitShotAtTime (0x0073E070), setting has_unsaved_edits (+0x4610)=1 on success. |
| 143 | `0x00741CC0` | `0x341CC0` | 305 | `__thiscall` | `FilmDirectorUI_EnterState6_TrimClip` | State 6 entry (clip trim mode): displays full untrimmed replay duration (FUN_00737990..FUN_007379b0), shows left/right trim handles (FUN_006d9d30/006d9d80), sets timeline_mode=0x5C (+0x3188), populates active trim bounds (+0x3194/+0x3198) and initial untrimmed cache (+0x31C0/+0x31C4). |
| 144 | `0x00741E00` | `0x341E00` | 195 | `__thiscall` | `FilmDirectorUI_EnterState9_EditShots` | State 9 entry (edit camera shots): hides trim handles, resets playback shot cache (0x0073D6A0), and snapshots current custom shots into embedded 128-shot undo buffer (+0x320C, count at +0x460C) via 0x0073D520 if not yet captured. |
| 145 | `0x00741FE0` | `0x341FE0` | 241 | `__thiscall` | `FilmDirectorUI_EnterState10_ResizeShot` | State 10 entry (resize shot duration): selects shot at playhead into this+0x31D0; if none, plays HUD error feedback (FUN_00ab85e0) and returns to state 9; else sets timeline_mode=0x5F (+0x3188) and caches valid resize bounds (+0x46E8/+0x46EC) via 0x0073E1B0. |
| 146 | `0x007420E0` | `0x3420E0` | 445 | `__thiscall` | `FilmDirectorUI_EnterState11_PositionCustomCam` | State 11 entry (position custom camera): fetches shot at playhead (falls back to state 9 if null), populates embedded ReplayFreeCamController (+0x4614) with shot world matrix (FUN_007493f0), clamped FOV, player anchor position (FUN_00749020), radius/height limits [5..98m, -25..4m], syncs look-at-player toggle (hud+0x6C), and pauses playback. |
| 147 | `0x007422A0` | `0x3422A0` | 96 | `__thiscall` | `FilmDirectorUI_BackupShotBeforeEdit` | Copies the 14-DWORD (56-byte) dsf_DirectorShot at playhead into this+0x31D4 as a single-shot undo backup before editing, or zeroes backup.camera_mode (+0x31DC) if no shot exists. |
| 148 | `0x00742300` | `0x342300` | 82 | `__thiscall` | `FilmDirectorUI_RestoreShotBackup` | Reverts shot from the backup at this+0x31D4 if backup.camera_mode (+0x31DC) != 0; otherwise removes the newly created shot via ReplayDirectorTrack_RemoveShot (0x0073E980). |
| 149 | `0x00742360` | `0x342360` | 76 | `__cdecl` | `FilmDirectorUI_EnterState12_PromptClipName` | State 12 entry: opens virtual keyboard / text-entry dialog via FUN_0072bdb0(0xF, 0x39AD4, 0x39AD5, StringManager_LookupById(0x3B7E4), 2, 1, 1) to prompt for a replay clip title. |
| 150 | `0x007423B0` | `0x3423B0` | 96 | `__thiscall` | `FilmDirectorUI_UpdateState12_PromptClipName` | State 12 update: polls virtual keyboard state on Engine+0x71C (+0x117B4 active, +0x117D1 cancelled) |
| 151 | `0x00742410` | `0x342410` | 136 | `__cdecl` | `FilmDirectorUI_EnterState14_CommitSavedClip` | State 14 entry: reads compressed clip byte size (replayMgr->saved_stream_sizes[1] at +0x4E9C4), obtains save_buffer_ref (FUN_00738350) and clip metadata (FUN_008359d0), submits saved clip via FUN_004b6450, notifies HUD (FUN_006d98c0), and releases ref. |
| 152 | `0x007424F0` | `0x3424F0` | 94 | `__thiscall` | `FilmDirectorUI_EnterState16_PrepareUpload` | State 16 entry: saves current active trim bounds [clip_start, clip_end] into this+0x473C/+0x4740, clears HUD playing flag, and pauses playback. |
| 153 | `0x00742550` | `0x342550` | 272 | `__thiscall` | `FilmDirectorUI_ReloadPlaybackAfterSave` | Re-enters PLAYBACK mode after an async save/export completes (FUN_00738160 + ReplaySystem_SetMode), pauses playback, restores saved trim bounds (+0x473C/+0x4740 via FUN_00737fa0/00738080), seeks back inside bounds if outside, and clears preserve_track_on_reload (+0x4E359) and saved trim slots. |
| 154 | `0x00742660` | `0x342660` | 87 | `__thiscall` | `FilmDirectorUI_DestroyInputMap` | Destroys and frees InputActionMap* at this+0x08 via ClassFactory_ClassOf / InputActionMap_Destroy / ClassFactory_FreeObject (or GameAllocator_Free for class 0x5B) and nulls this+0x08. |
| 155 | `0x007426C0` | `0x3426C0` | 545 | `__thiscall` | `FilmDirectorUI_CreateInputMap` | Lazily creates class 0x0B InputActionMap at this+0x08 initialized with preset 0x83, binds 6 repeating button actions (0x96, 0x97, 0x9A, 0x9B, 0x9C, 0x9D with 0.5s initial / 0.1s repeat) and 2 analog scrub actions (0x9E, 0x9F via FUN_00835bc0), and activates via FUN_00861800. |
| 156 | `0x007428F0` | `0x3428F0` | 38 | `__cdecl` | `FilmDirectorUI_PlayErrorSound` | Plays the Film Director UI error/reject sound effect (hash 0x53DD8780) via FUN_0072e0f0. |
| 157 | `0x00742950` | `0x342950` | 146 | `__thiscall` | `FilmDirectorUI_ShowOkDialog` | Displays a blocking single-button ('ID:219333') OK modal dialog via FUN_00744e80 using title/body tables PTR_s_ID_236235_00f28e74 / PTR_s_ID_236240_00f28ea0, stores callback at +0x474C, sets dialog_active (+0x4748)=1 and dialog_blocks_update (+0x4749)=1. |
| 158 | `0x007429F0` | `0x3429F0` | 187 | `__thiscall` | `FilmDirectorUI_ShowConfirmDialog` | Displays a blocking two-button confirmation modal dialog via FUN_00836730 ('ID:219345'/'ID:219951' + button table DAT_00f28ecc), stores callback at +0x4750, sets dialog_active (+0x4748)=1 and dialog_blocks_update (+0x4749)=1. |
| 159 | `0x00742AB0` | `0x342AB0` | 131 | `__thiscall` | `FilmDirectorUI_ShowProgressDialog` | Displays a non-blocking progress modal dialog via FUN_00744fc0: sets dialog_active (+0x4748)=1 and dialog_blocks_update (+0x4749)=0 so async saving continues ticking underneath. |
| 160 | `0x00742B40` | `0x342B40` | 184 | `__thiscall` | `FilmDirectorUI_EnterState3_ShowError` | State 3 entry: triggers black screen transition (FUN_005e0ab0), deactivates loading screen via PartyBusManager_DeactivateLoadingScreen, and shows error OK dialog index 5 via 0x00742950(5, NULL). |
| 161 | `0x00742C00` | `0x342C00` | 82 | `__cdecl` | `FilmDirectorUI_SeekToClipStart` | Requests seek to clip start (0.0f, non-forced) via ReplaySystem_RequestSeek; plays UI error SFX (0x53DD8780) if already at start / rejected. |
| 162 | `0x00742C60` | `0x342C60` | 91 | `__cdecl` | `FilmDirectorUI_SeekToClipEnd` | Requests seek to active clip end (FUN_00737960) via ReplaySystem_RequestSeek; plays UI error SFX (0x53DD8780) if rejected. |
| 163 | `0x00742CC0` | `0x342CC0` | 213 | `__thiscall` | `FilmDirectorUI_StepPrevSeekPoint` | Steps backward to previous seek point (stepping back an extra 0.01s if playing forward within 1.0s of current seek point), enforcing min_seek_limit (+0x46F0); plays error SFX if out of bounds or rejected. |
| 164 | `0x00742DA0` | `0x342DA0` | 156 | `__thiscall` | `FilmDirectorUI_StepNextSeekPoint` | Steps forward to next seek point via ReplaySystem_GetNextSeekTime(now, false), enforcing max_seek_limit (+0x46F4); plays error SFX if out of bounds or rejected. |
| 165 | `0x00742E40` | `0x342E40` | 34 | `__thiscall` | `FilmDirectorUI_RequestSaveClip` | Starts clip save flow: if allow_save (+0x31C8) == 0 displays confirm dialog 3 (callback LAB_00740e60); otherwise transitions next_state (+0x04) = 0xC (PromptClipName). |
| 166 | `0x00742E70` | `0x342E70` | 96 | `__thiscall` | `FilmDirectorUI_RequestUploadClip` | Starts clip upload/share flow: if allow_upload (+0x31C9) == 0 displays confirm dialog 4; else checks online status via engine_slot_0x370 vtbl+0x0C(-1) == 2, showing OK dialog 6 if offline or transitioning next_state (+0x04) = 0x10 (PrepareUpload). |

## 4. Newly Proven Struct Fields Summary

| Struct | Field Count |
|---|---:|
| `dsf_ReplaySystem` | 19 |
| `dsf_ReplayFileStream` | 1 |
| `dsf_ReplayCamera` | 13 |
| `dsf_ReplayFreeCamController` | 22 |
| `dsf_ReplayDirectorTrack` | 14 |
| `dsf_DirectorShot` | 9 |
| `dsf_ReplayHeaderMetadata` | 6 |
| `dsf_ReplayZLibScratchHeap` | 5 |
| `dsf_FilmDirectorUI` | 21 |

See `work/band4/b4a_findings.json` for full per-field offsets, sizes, types, and proof VAs, plus all 19 proven globals/vtables/tables.


---

# Campaign C — Band 4B Exhaustive Analysis Report
## Native Replay Engine (Middle Third): Director UI, ReplayStream/ReplayMemStream, Timeline Renderer, ReplayVehicleManager & TrafficSpooler Proxy

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`, image base `0x00400000`)  
**Scope:** 100% exhaustive closure of all **166 functions** across `work/band4/b4_3_vas.txt` (83 functions, `0x00742ED0..0x00748690`) and `work/band4/b4_4_vas.txt` (83 functions, `0x00748900..0x0074BD70`).  
**Primary Sources:** `work/band4/replay_part3.c`, `work/band4/replay_part4.c`, [ReplayAndProfile.h](../types/include/ReplayAndProfile.h), [GameVehicle.h](../types/include/GameVehicle.h), [functions.jsonl](../symbols/functions.jsonl).  
**Machine-Readable Output:** `work/band4/b4b_findings.json` (**166 functions**, **163 fields**, **26 globals**).

---

## 1. Key Architectural & Audit Discoveries

1. **Correction of Existing `dsf_ReplayStream + 0x855C` Field (`ring_buf_size`, NOT `ring_buf_end`)**:
   - Prior `symbols/fields.jsonl` listed `dsf_ReplayStream+0x855C` as `void* ring_buf_end`.
   - `ReplayStream_Init` (`0x007464D0`), `ReplayStream_RingAdvancePtr` (`0x00745EA0`), `ReplayStream_GetRingFreeBytes` (`0x00745F20`), and `ReplayStream_WriteBytesToRing` (`0x00746650`) prove **`+0x855C` is `uint32_t ring_buf_size`** and **`+0x8560` is `void *ring_buf_base`** (wrap condition: `ring_buf_base + ring_buf_size <= ptr -> ptr -= ring_buf_size`).
2. **Complete Byte-Exact `dsf_ReplayStream` (`0x8598` B) & `dsf_ReplayMemStream` (`0x95B4` B) Framing Architecture**:
   - Base class (`vtable 0x00E2A3B0`) embeds the `0x8000`-byte `dsf_ReplayHeaderPage` at `+0x0008`, a **64-entry intrusive seek-point tracker** at `+0x8008..+0x841B`, a **13-bucket (`client_id % 13`) per-client key-queue hash map** at `+0x841C..+0x854F`, a global event queue at `+0x8554/+0x8558`, circular ring buffer state at `+0x855C..+0x856F`, eviction/parse callbacks at `+0x8570..+0x857F`, and async/endian/chunked-write state at `+0x8580..+0x8595`.
   - During playback (`ReplayStream_IndexParsedKey` `0x00746400`), the 16-byte `dsf_ReplayEventEnvelope`'s `reserved` dword (`+0x0C`) is repurposed in-RAM as the intrusive `next_envelope` link inside the ring buffer! Records straddling the physical ring end are `memmove`-compacted (`0x00746940`) so every envelope+payload is contiguous.
   - `dsf_ReplayMemStream` (`vtable 0x00E2A33C`) extends `+0x8598` with a 512-entry `dsf_ReplayBlockHeader` table (`+0x8598..+0x9597`) scanned on compressed READ init (`0x00745850`) and binary/linear-located by `ReplayMemStream_FindCompressedBlock` (`0x00745640`) for on-demand 32 KiB ZLib inflation (`0x007456F0`).
3. **Complete Byte-Exact `dsf_ReplayVehicleManager` (`0x30B7C` B = 199,548 B, embedded at `dsf_ReplaySystem + 0x12D68`)**:
   - Confirmed by `ReplaySystem_GetVehicleManager` (`0x007459B0`: `return this + 0x12D68`) and `ReplayVehicleManager_Init` (`0x0074A720`).
   - Houses **four 769-bucket (`0x301`) fixed-pool hash tables** (each with 768-node capacity): `uid_to_rvid` (`+0x0004`, buckets `+0x3010`), `rvid_to_uid` (`+0x3C1C`, buckets `+0x6C28`), `active_vehicles` (`+0x7834`, buckets `+0x1BC40`, `0x6C`B nodes), and `pending_samples` (`+0x1D360`, buckets `+0x27B6C`, `0x38`B nodes for pre-spawn playback samples), plus a **64-entry intrusive vehicle effects list** (`+0x1C84C`, sentinel `+0x1D358`) and a **768-entry destroyed-vehicle sample staging array** (`+0x28778`, count `+0x30B78`).
4. **Exact 44-Byte (`0x2C`) `dsf_ReplayVehicleSample` Wire Format Proven by Endian Descriptor**:
   - `ReplayEndianFmt_GetVehicleSample` (`0x0074BD60`) returns **`"tttttttttssbbbb"`** (`9×4B + 2×2B + 4×1B = 44 bytes`), matching `ReplayVehicleRecord_CaptureSample` (`0x00749A70`) and `ReplayVehicleRecord_InterpolateAndApply` (`0x00749DD0`) bit-for-bit: packed quat+pos (`28B`), `replay_vehicle_id`, `timestamp`, `int16 engine_rpm`, `int16 steering_q15` (`× 1/32767`), `uint8 throttle_u8` (`× 1/255`), `uint8 brake_u8` (`× 1/255`), 5-bit `light_mask` (table `0x00E2A61C`), and `gear_and_flags` (`bits 0..3=gear, bit 4=sim_mode==3, bit 5=teleport_cut, bits 6..7=phys_flags`).
5. **Film Director UI (`dsf_ReplayDirectorUI`), 512×64 `dsf_ReplayTimelineRenderer`, 8-Slot `dsf_ReplayPlayerSlot` & `dsf_ReplayTrafficSpoolerProxy`**:
   - `ReplayDirectorUI_Update` (`0x00744A90`) implements an **18-state (`0..0x11`)** Film Director editor FSM (preview, main hub, clip trim, camera track edit, clip timing, custom free-camera pose with 100m player tether, save, upload) embedding `dsf_ReplayTimelineRenderer` (`vtable 0x00E2A570`, `sizeof == 0x306C`) at **`+0x0150`** (`0x0150 + 0x3038 = 0x3188` verified across all 9 timeline offsets!).
   - `dsf_ReplayPlayerSlot[8]` (`0x200` B) tracks 8 multiplayer slots and triggers `ZapAIPresence_StartTransition` (`0x007CDBA0`) on playback vehicle switches (`0x00745C20`).
   - `dsf_ReplayTrafficSpoolerProxy` (`vtable 0x00E2A708`, `sizeof == 0x270`, hooked at `TrafficSpooler+0xE68`) captures/restores `0x264`-byte spooler snapshots (up to 50 traffic IDs, 50 mission `{id, refcount}` pairs, and `TrafficSpooler+0xDB0` player model ID).

---

## 2. Module / TU Segmentation Summary

| Segment | VA Range | Count | Primary Class / Role |
|---|---|---:|---|
| 1. Director UI FSM & Dialog Helpers | `0x00742ED0..0x007450B0` | 24 | `dsf_ReplayDirectorUI` states (`0..0x11`), transport, wide dialogs, callback/timer helpers |
| 2. ReplayMemStream | `0x00745570..0x00745980` | 5 | `dsf_ReplayMemStream` (`vtable 0x00E2A33C`) ZLib block-indexed RAM stream |
| 3. Player Tracker & VehMgr Getter | `0x007459B0..0x00745CD0` | 9 | `ReplaySystem_GetVehicleManager` (`+0x12D68`) + 8-slot `dsf_ReplayPlayerSlot` registry/HUD |
| 4. ReplayStream Base | `0x00745DF0..0x007471A0` | 32 | `dsf_ReplayStream` (`vtable 0x00E2A3B0`) ring buffer, framing, 64-seek tracker, 13-bucket client queues |
| 5. Timeline Renderer & QuadBatcher | `0x007472C0..0x00748F60` | 20 | `dsf_ReplayTimelineRenderer` (`vtable 0x00E2A570`) + 128-quad `dsf_ReplayQuadBatcher` (512×64 RT) |
| 6. Camera Clip Helper | `0x00748F80..0x007493F0` | 5 | `dsf_ReplayCameraClip` (`0x38`B) capture, 100m tether, look-at/quaternion matrix builder |
| 7. ReplayVehicleManager & Samples | `0x00749550..0x0074B610` | 45 | `dsf_ReplayVehicleManager` (`0x30B7C`B), 4×769-bucket hash maps, sample capture/interpolation, `DynamicVehicleState_Init` |
| 8. TrafficSpooler Proxy | `0x0074B6E0..0x0074BBF0` | 15 | `dsf_ReplayTrafficSpoolerProxy` (`vtable 0x00E2A708`) snapshot capture/async restore |
| 9. Tail Helpers & Endian Descriptors | `0x0074BC40..0x0074BD70` | 11 | `Quat_IsFinite`, `Vec3_Copy`, `GameVehicle` flag getters, endian descriptors (`ddd vt`, `tttttttttssbbbb`, `tvtttb`) |
| **Total** | **`0x00742ED0..0x0074BD70`** | **166** | **100% Band 4B closure** |

---

## 3. Recovered Native Struct Layouts

### 3.1 `dsf_ReplayStream` (`sizeof == 0x8598`, vtable `0x00E2A3B0`) & `dsf_ReplayMemStream` (`sizeof == 0x95B4`, vtable `0x00E2A33C`)
```c
typedef struct dsf_ReplaySeekTrackNode { /* sizeof == 0x10 */
    ptr32_t  prev;          /* +0x00 (or next-free on freelist) */
    ptr32_t  next;          /* +0x04 */
    uint32_t stream_offset; /* +0x08 */
    bool8_t  is_committed;  /* +0x0C */
    uint8_t  _pad_0d[3];
} dsf_ReplaySeekTrackNode;

typedef struct dsf_ReplayClientKeyNode { /* sizeof == 0x14 */
    ptr32_t  bucket_next;    /* +0x00 */
    ptr32_t  iter_next;      /* +0x04 */
    uint32_t client_id;      /* +0x08 */
    ptr32_t  key_queue_head; /* +0x0C dsf_ReplayEventEnvelope* */
    ptr32_t  key_queue_tail; /* +0x10 dsf_ReplayEventEnvelope* */
} dsf_ReplayClientKeyNode;

typedef struct dsf_ReplayStream { /* sizeof == 0x8598 */
    ptr32_t                 vftable;                 /* +0x0000 (0x00E2A3B0 / 0x00E2A33C / 0x00E2A088) */
    int32_t                 mode;                    /* +0x0004 0=READ, 1=WRITE */
    dsf_ReplayHeaderPage    header_page;             /* +0x0008..+0x8007 (0x8000 B) */
    ptr32_t                 seek_pool_alloc_or_free; /* +0x8008 */
    uint32_t                seek_pool_free_count;    /* +0x800C */
    uint32_t                seek_pool_active_count;  /* +0x8010 max 64 */
    dsf_ReplaySeekTrackNode seek_pool_nodes[64];     /* +0x8014..+0x8413 (0x400 B) */
    ptr32_t                 seek_list_sentinel_prev; /* +0x8414 */
    ptr32_t                 seek_list_sentinel_next; /* +0x8418 */
    ptr32_t                 client_map_pool_ptr;     /* +0x841C */
    uint32_t                client_map_free_count;   /* +0x8420 */
    uint32_t                client_map_active_count; /* +0x8424 */
    dsf_ReplayClientKeyNode client_map_nodes[12];    /* +0x8428..+0x8517 (0xF0 B) */
    ptr32_t                 client_map_buckets[13];  /* +0x8518..+0x854B (client_id % 13) */
    ptr32_t                 client_map_iter_head;    /* +0x854C */
    uint32_t                _pad_8550;               /* +0x8550 */
    ptr32_t                 event_key_head;          /* +0x8554 flags!=0 envelope queue */
    ptr32_t                 event_key_tail;          /* +0x8558 */
    uint32_t                ring_buf_size;           /* +0x855C (CORRECTION: size, NOT end ptr!) */
    ptr32_t                 ring_buf_base;           /* +0x8560 */
    ptr32_t                 ring_tail_ptr;           /* +0x8564 */
    ptr32_t                 ring_head_ptr;           /* +0x8568 */
    ptr32_t                 ring_parse_ptr;          /* +0x856C */
    ptr32_t                 on_seek_evicted_cb;      /* +0x8570 */
    ptr32_t                 on_seek_evicted_ctx;     /* +0x8574 */
    ptr32_t                 on_key_parsed_cb;        /* +0x8578 */
    ptr32_t                 on_key_parsed_ctx;       /* +0x857C */
    uint32_t                stream_byte_pos;         /* +0x8580 */
    uint32_t                pending_io_bytes;        /* +0x8584 */
    uint32_t                seek_skip_bytes;         /* +0x8588 */
    bool8_t                 reached_end_of_stream;   /* +0x858C */
    uint8_t                 _pad_858d[3];
    ptr32_t                 chunked_event_size_ptr;  /* +0x8590 */
    bool8_t                 is_big_endian;           /* +0x8594 */
    bool8_t                 is_open;                 /* +0x8595 */
    uint8_t                 _pad_8596[2];
} dsf_ReplayStream;

typedef struct dsf_ReplayMemStream { /* sizeof == 0x95B4 */
    dsf_ReplayStream      base;                        /* +0x0000..+0x8597 */
    dsf_ReplayBlockHeader compressed_block_table[512]; /* +0x8598..+0x9597 */
    uint32_t              compressed_block_count;      /* +0x9598 */
    ptr32_t               backing_buffer;              /* +0x959C */
    uint32_t              backing_buffer_size;         /* +0x95A0 */
    uint32_t              current_offset;              /* +0x95A4 */
    uint32_t              max_written_offset;          /* +0x95A8 */
    uint32_t              logical_uncompressed_size;   /* +0x95AC */
    bool8_t               is_compressed;               /* +0x95B0 */
    uint8_t               _pad_95b1[3];
} dsf_ReplayMemStream;
```

### 3.2 `dsf_ReplayVehicleSample` (`0x2C` B), `dsf_ReplayVehicleRecord` (`0x60` B) & `dsf_ReplayVehicleManager` (`0x30B7C` B @ `ReplaySystem+0x12D68`)
```c
typedef struct dsf_ReplayVehicleSample { /* sizeof == 0x2C, endian fmt 'tttttttttssbbbb' */
    float    rot_quat[4];       /* +0x00 */
    float    position[3];       /* +0x10 */
    uint32_t replay_vehicle_id; /* +0x1C (-1 = invalid) */
    float    timestamp;         /* +0x20 */
    int16_t  engine_rpm;        /* +0x24 */
    int16_t  steering_q15;      /* +0x26 (* 1/32767.0f) */
    uint8_t  throttle_u8;       /* +0x28 (* 1/255.0f) */
    uint8_t  brake_u8;          /* +0x29 (* 1/255.0f) */
    uint8_t  light_mask;        /* +0x2A 5 bits -> DAT_00E2A61C[0..4] */
    uint8_t  gear_and_flags;    /* +0x2B bits0..3=gear, b4=dyn, b5=teleport, b6..7=phys */
} dsf_ReplayVehicleSample;

typedef struct dsf_ReplayVehicleRecord { /* sizeof == 0x60 (inside 0x6C hash node at +0x0C) */
    dsf_ReplayVehicleSample prev_sample;     /* +0x00..+0x2B */
    dsf_ReplayVehicleSample curr_sample;     /* +0x2C..+0x57 */
    ptr32_t                 game_vehicle;    /* +0x58 dsf_GameVehicle* */
    bool8_t                 teleported_flag; /* +0x5C */
    uint8_t                 _pad_5d[3];
} dsf_ReplayVehicleRecord;

/* dsf_ReplayVehicleManager @ ReplaySystem+0x12D68, sizeof == 0x30B7C (199,548 B): */
/* +0x00000: uint32_t next_vehicle_id                                                */
/* +0x00004: Map1 uid_to_rvid     (768 x 0x10B nodes, 769 buckets @ +0x03010, head +0x03C14) */
/* +0x03C1C: Map2 rvid_to_uid     (768 x 0x10B nodes, 769 buckets @ +0x06C28, head +0x0782C) */
/* +0x07834: Map3 active_vehicles (768 x 0x6CB nodes, 769 buckets @ +0x1BC40, head +0x1C844) */
/* +0x1C84C: List vehicle_effects ( 64 x 0x2CB nodes, sentinel @ +0x1D358, 0x24B 'tvtttb')   */
/* +0x1D360: Map4 pending_samples (768 x 0x38B nodes, 769 buckets @ +0x27B6C, head +0x28770) */
/* +0x28778: dsf_ReplayVehicleSample destroyed_samples[768] + count @ +0x30B78       */
```

### 3.3 `dsf_ReplayPlayerSlot` (`0x40` B × 8), `dsf_ReplayCameraClip` (`0x38` B), `dsf_ReplayTimelineRenderer` (`0x306C` B) & `dsf_ReplayTrafficSpoolerProxy` (`0x270` B)
```c
typedef struct dsf_ReplayPlayerSlot { /* sizeof == 0x40 (8 slots = 0x200 B) */
    int32_t replay_vehicle_id; /* +0x00 (-1 = none) */
    float   marker_color[4];   /* +0x04..+0x13 */
    bool8_t is_active;         /* +0x14 */
    char    player_name[40];   /* +0x15..+0x3C */
    uint8_t _pad_3d[3];
} dsf_ReplayPlayerSlot;

typedef struct dsf_ReplayCameraClip { /* sizeof == 0x38 */
    float     start_time;           /* +0x00 */
    float     duration;             /* +0x04 */
    int32_t   camera_type;          /* +0x08 (10 = custom free cam) */
    int32_t   filter_or_speed_type; /* +0x0C */
    dsf_vec4f position;             /* +0x10 (clamped <= 100m from player) */
    float     rotation_quat[4];     /* +0x20 */
    float     fov_radians;          /* +0x30 */
    bool8_t   look_at_player;       /* +0x34 */
    bool8_t   custom_flag_35;       /* +0x35 */
    uint8_t   _pad_36[2];
} dsf_ReplayCameraClip;

typedef struct dsf_TrafficSpoolerSnapshot { /* sizeof == 0x264 (0x99 dwords) */
    int32_t traffic_vehicle_count;     /* +0x000 (max 50) */
    int32_t traffic_vehicle_ids[50];   /* +0x004..+0x0CB */
    int32_t mission_vehicle_count;     /* +0x0CC (max 50) */
    int32_t mission_vehicle_refs[100]; /* +0x0D0..+0x25F ({model_id, ref_count}[50]) */
    int32_t player_vehicle_model_id;   /* +0x260 (TrafficSpooler+0xDB0, -1 = none) */
} dsf_TrafficSpoolerSnapshot;

typedef struct dsf_ReplayTrafficSpoolerProxy { /* sizeof == 0x270, vtable 0x00E2A708 */
    ptr32_t                    vftable;          /* +0x000 (hooked at TrafficSpooler+0xE68) */
    uint32_t                   field_0x04;       /* +0x004 */
    int32_t                    restore_state;    /* +0x008 0=idle, 1=wait_idle, 2=restoring */
    dsf_TrafficSpoolerSnapshot pending_snapshot; /* +0x00C..+0x26F */
} dsf_ReplayTrafficSpoolerProxy;
```

---

## 4. Exhaustive Function Closure Table (All 166 Functions)

| # | VA | RVA | Size | CC | Name | Subsystem | Verified Role |
|---:|---|---|---:|---|---|---|---|
| 1 | `0x00742ED0` | `0x342ED0` | 128 | `__thiscall` | `ReplayDirectorUI_UpdateStateSaveClip` | `replay/director-ui` | Director UI state 4 update (called from 0x00744A90). Polls Engine->replayMgr->mode==0 after save-to-file; snapshots save_ok (ReplaySystem+0x4E9DE) into this+0x31C... |
| 2 | `0x00742F50` | `0x342F50` | 85 | `__thiscall` | `ReplayDirectorUI_UpdateStateReloadClip` | `replay/director-ui` | Director UI state 5 update (called from 0x00744A90). Waits for ReplaySystem->mode==0 after RAM re-save, stores ReplaySystem+0x4E9DE into this+0x31C8, calls 0x0074... |
| 3 | `0x00742FB0` | `0x342FB0` | 101 | `__thiscall` | `ReplayDirectorUI_UpdateStateTrimExport1` | `replay/director-ui` | Director UI state 7 update (called from 0x00744A90). Waits for ReplaySystem->mode==0; if save_ok (+0x4E9DE)==0 and positive trim_delta_sec (+0x4E9D4 > 0.0f), sets... |
| 4 | `0x00743020` | `0x343020` | 582 | `__thiscall` | `ReplayDirectorUI_UpdateStateFreeCamEdit` | `replay/director-ui` | Director UI state 0xB update (custom free-camera pose editor). Fetches current dsf_ReplayCameraClip via 0x0073DA60 at current replay time. On UI accept (ctx+0x3C=... |
| 5 | `0x00743270` | `0x343270` | 99 | `__thiscall` | `ReplayDirectorUI_UpdateStateSaveForUpload` | `replay/director-ui` | Director UI state 0xD update (wait for named film save before upload). When ReplaySystem->mode==0: if save_ok (+0x4E9DE)!=0 passes upload size (+0x4E9C4) to HUD (... |
| 6 | `0x007432E0` | `0x3432E0` | 101 | `__thiscall` | `ReplayDirectorUI_UpdateStateUploading` | `replay/director-ui` | Director UI state 0xE update (film upload progress). Polls HUD upload-active status via 0x006D99C0(); when finished clears modal_active (+0x4748) and transitions ... |
| 7 | `0x00743350` | `0x343350` | 93 | `__thiscall` | `ReplayDirectorUI_UpdateStateUploadFinish` | `replay/director-ui` | Director UI state 0xF update (upload finalization). While modal_active (+0x4748)==0, polls three HUD completion predicates (0x006D9A00, 0x006D9A40, 0x006D9980); o... |
| 8 | `0x007433D0` | `0x3433D0` | 267 | `__thiscall` | `ReplayDirectorUI_EnterStateDiskSave` | `replay/director-ui` | Director UI state 0x11 entry (commit replay to platform save storage). Sets ReplaySystem+0x4E359=1, triggers black screen fade via 0x005E0AB0(0, {0,0,0,1.0f}, 3, ... |
| 9 | `0x007434E0` | `0x3434E0` | 262 | `__thiscall` | `ReplayDirectorUI_StartClipSave` | `replay/director-ui` | Starts ReplaySystem_SaveClip (0x0073AE00) for states 4/5/7/8/0xD and trim retry in 0x007437D0. Caches active trim start/end times (0x00737930/0x00737960) into thi... |
| 10 | `0x007435F0` | `0x3435F0` | 173 | `__thiscall` | `ReplayDirectorUI_ShowConfirmDialog` | `replay/director-ui` | Displays a Director UI modal confirmation dialog via 0x00836730(7, this+0x46F8, this, 0x00740FA0, title_table[dialog_index], body_table[dialog_index], 'ID:219966'... |
| 11 | `0x007436A0` | `0x3436A0` | 173 | `__thiscall` | `ReplayDirectorUI_TogglePlayPause` | `replay/director-ui` | Toggles replay playback speed between 0.0f and 1.0f (0x00737090). If current time (0x00738CE0) >= clip end time (0x00737960), rewinds to start via 0x00742C00 and ... |
| 12 | `0x00743750` | `0x343750` | 13 | `__thiscall` | `ReplayDirectorUI_PromptExit` | `replay/director-ui` | 13-byte thunk calling ReplayDirectorUI_ShowConfirmDialog(this, 0x00741C60, 0) to confirm exiting Film Director. |
| 13 | `0x007437D0` | `0x3437D0` | 257 | `__thiscall` | `ReplayDirectorUI_UpdateStateTrimExport2` | `replay/director-ui` | Director UI state 8 update (second phase of trim commit). When ReplaySystem->mode==0: if save_ok (+0x4E9DE)==0, calls 0x00742550(0), snaps end time to previous se... |
| 14 | `0x007438F0` | `0x3438F0` | 453 | `__thiscall` | `ReplayDirectorUI_HandleTransportControls` | `replay/director-ui` | Shared transport input handler called by states 1, 2, 6, 9, 0xA. Skips if HUD modal active (0x006D9B80). Handles play/pause button (action 0x94 -> 0x007436A0), sk... |
| 15 | `0x00743AC0` | `0x343AC0` | 174 | `__thiscall` | `ReplayDirectorUI_UpdateStatePreview` | `replay/director-ui` | Director UI state 1 update (fullscreen preview/playback). Consumes HUD command *(ui_ctx+0x34): 1=rewind (0x00742C00), 2=jump end (0x00742C60), 7=exit confirm dial... |
| 16 | `0x00743B70` | `0x343B70` | 323 | `__thiscall` | `ReplayDirectorUI_UpdateStateMainHub` | `replay/director-ui` | Director UI state 2 update (Main Editor Hub). Dispatches HUD commands *(ui_ctx+0x34): 1=rewind, 2=jump end, 3=enter Trim mode (next_state=6), 4=enter Camera Edit ... |
| 17 | `0x00743CD0` | `0x343CD0` | 838 | `__thiscall` | `ReplayDirectorUI_UpdateStateTrimClip` | `replay/director-ui` | Director UI state 6 update (Trim Clip mode). Handles immediate trim-save triggers (0x006D9840 -> dest=4 state 7; 0x006D9860 -> dest=1 state 7) and step-left/right... |
| 18 | `0x00744020` | `0x344020` | 1255 | `__thiscall` | `ReplayDirectorUI_UpdateStateCameraEdit` | `replay/director-ui` | Director UI state 9 update (Camera Track Editor). Dispatches 7 HUD commands: 1=prev/next clip (0x007419C0), 2=cycle camera type (0x00741AC0), 3=edit custom free-c... |
| 19 | `0x00744530` | `0x344530` | 1365 | `__thiscall` | `ReplayDirectorUI_UpdateStateCameraTiming` | `replay/director-ui` | Director UI state 0xA update (Camera Clip Start/Duration Adjuster). On accept sets dirty (+0x4610)=1, clears editing_camera_clip (+0x31D0), returns to state 9; on... |
| 20 | `0x00744A90` | `0x344A90` | 766 | `__thiscall` | `ReplayDirectorUI_Update` | `replay/director-ui` | Main Film Director UI state machine tick (18 states 0..0x11, called every frame by ReplaySystem_Update 0x0073A090 when memory_buffer_allocator->vt+0x10()==0). Ski... |
| 21 | `0x00744E20` | `0x344E20` | 89 | `__thiscall` | `ReplayCallbackHandle_Bind` | `replay/director-ui` | Initializes a 20-byte (5-dword) UI/save callback delegate {target, fn_ptr, 0, invoker=0x008380C0, owner_list} and registers it on owner_list via 0x00835A90 (7 cal... |
| 22 | `0x00744E80` | `0x344E80` | 305 | `__cdecl` | `ReplayUI_ShowWideDialog3` | `replay/director-ui` | ASCII-to-UTF16 widening wrapper for 3-string UI dialog 0x0072B6C0 (title max 256 wchars, body max 1024 wchars, button max 128 wchars). Binds temporary callback vi... |
| 23 | `0x00744FC0` | `0x344FC0` | 233 | `__cdecl` | `ReplayUI_ShowWideDialog2` | `replay/director-ui` | ASCII-to-UTF16 widening wrapper for 2-string UI dialog 0x0072B630 (title max 256 wchars, body max 1024 wchars). Binds temporary callback via 0x00701790 and unregi... |
| 24 | `0x007450B0` | `0x3450B0` | 32 | `__thiscall` | `ReplayTimer_HasElapsed` | `replay/director-ui` | 32-byte predicate comparing current time from 0x00863130() against *(float*)(this+0x08); returns 1 if elapsed (> threshold), else 0. |
| 25 | `0x00745570` | `0x345570` | 199 | `__thiscall` | `ReplayMemStream_Write` | `replay/stream` | Virtual Write (vtable 0x00E2A33C[+0x18]). If uncompressed (+0x95B0==0) or writing inside the 0x8000-byte header page (current_offset < 0x8000), memcpy directly in... |
| 26 | `0x00745640` | `0x345640` | 157 | `__thiscall` | `ReplayMemStream_FindCompressedBlock` | `replay/stream` | Walks compressed_block_table[0..compressed_block_count-1] (+0x8598, count at +0x9598) starting at logical/raw offset 0x8000 to locate the ZLib block covering logi... |
| 27 | `0x007456F0` | `0x3456F0` | 337 | `__thiscall` | `ReplayMemStream_Read` | `replay/stream` | Virtual Read (vtable 0x00E2A33C[+0x14]). Uncompressed (+0x95B0==0) or header-page reads (current_offset < 0x8000) memcpy directly from backing_buffer+current_offs... |
| 28 | `0x00745850` | `0x345850` | 287 | `__thiscall` | `ReplayMemStream_Init` | `replay/stream` | Constructor for dsf_ReplayMemStream (vtable 0x00E2A33C, sizeof==0x95B4). Calls ReplayStream_Init (0x007464D0), initializes backing_buffer (+0x959C), backing_buffe... |
| 29 | `0x00745980` | `0x345980` | 36 | `__thiscall` | `ReplayMemStream_ScalarDeletingDestructor` | `replay/stream` | Vtable 0x00E2A33C[+0x00]: sets vptr to 0x00E2A33C, invokes base destructor ReplayStream_Destruct (0x00745DF0), and frees via GameAllocator_Free if (flags & 1). |
| 30 | `0x007459B0` | `0x3459B0` | 7 | `__thiscall` | `ReplaySystem_GetVehicleManager` | `replay/vehicle` | 7-byte getter returning (this + 0x12D68), the embedded dsf_ReplayVehicleManager inside dsf_ReplaySystem (called by 0x0074C320 and 0x0074D680). |
| 31 | `0x007459D0` | `0x3459D0` | 27 | `__thiscall` | `ReplayPlayerTracker_ActivateSlot` | `replay/players` | Activates player tracker slot[slot_index] (stride 0x40, 8 slots total): sets is_active (+0x14)=1, vehicle_id (+0x00)=-1, clears player_name[0] (+0x15)=0 (called b... |
| 32 | `0x007459F0` | `0x3459F0` | 16 | `__thiscall` | `ReplayPlayerTracker_DeactivateSlot` | `replay/players` | Deactivates player tracker slot[slot_index] (stride 0x40): clears is_active (+0x14)=0 (called by 0x00750FA0, client_id=10 opcode 1). |
| 33 | `0x00745A70` | `0x345A70` | 32 | `__thiscall` | `ReplayPlayerTracker_ClearAll` | `replay/players` | Resets all 8 player slots (stride 0x40): sets is_active (+0x14)=0, vehicle_id (+0x00)=-1, player_name[0] (+0x15)=0. |
| 34 | `0x00745AA0` | `0x345AA0` | 165 | `__thiscall` | `ReplayPlayerTracker_SerializeSnapshot` | `replay/players` | Serializes all 8 player slots (0x200 bytes total) into out_buf for keyframe snapshot writer 0x0074C320: zero-fills 0x200 bytes, copies vehicle_id (+0x00), color_r... |
| 35 | `0x00745B50` | `0x345B50` | 37 | `__thiscall` | `ReplayPlayerTracker_Init` | `replay/players` | Constructor called from ReplaySystem ctor (0x007383D0). Initializes all 8 player slots (stride 0x40) to inactive, vehicle_id=-1, empty name. |
| 36 | `0x00745B80` | `0x345B80` | 149 | `__thiscall` | `ReplayPlayerTracker_DeserializeSnapshot` | `replay/players` | Restores all 8 player slots (0x200 bytes total) from a serialized replay keyframe snapshot, copying vehicle_id, color_rgba[4], normalized bool is_active, and 40-b... |
| 37 | `0x00745C20` | `0x345C20` | 161 | `__thiscall` | `ReplayPlayerTracker_SetSlotVehicle` | `replay/players` | Updates slot[slot_index].vehicle_id (+0x00). During playback (ReplaySystem->mode==2), resolves old and new GameVehicle* via ReplayVehicleMap_Find (0x00749980) and... |
| 38 | `0x00745CD0` | `0x345CD0` | 272 | `__thiscall` | `ReplayPlayerTracker_UpdateHUDMarkers` | `replay/players` | Updates HUD player markers (0x006C9DA0(8)) for all 8 slots: sets active flag (0x006D9DD0); when active, resolves vehicle via ReplayVehicleMap_Find (0x00749980), r... |
| 39 | `0x00745DF0` | `0x345DF0` | 7 | `__thiscall` | `ReplayStream_Destruct` | `replay/stream` | Base destructor for dsf_ReplayStream: resets vptr (*this) to base vtable 0x00E2A3B0 (called by ReplayMemStream and ReplayFileStream dtors). |
| 40 | `0x00745E00` | `0x345E00` | 7 | `__thiscall` | `ReplayStream_GetEventKeyHead` | `replay/stream` | 7-byte getter returning this->event_key_head (+0x8554), head of the parsed global event queue (envelopes with flags!=0). |
| 41 | `0x00745E10` | `0x345E10` | 23 | `__thiscall` | `ReplayStream_SetKeyParsedCallback` | `replay/stream` | Registers on_key_parsed_cb (+0x8578) and on_key_parsed_ctx (+0x857C) invoked for every event envelope indexed by 0x00746400 (called by ReplaySystem_OpenStream 0x0... |
| 42 | `0x00745E30` | `0x345E30` | 23 | `__thiscall` | `ReplayStream_SetSeekEvictedCallback` | `replay/stream` | Registers on_seek_evicted_cb (+0x8570) and on_seek_evicted_ctx (+0x8574) invoked when seek points are overwritten/evicted from the ring buffer (called by ReplaySy... |
| 43 | `0x00745E50` | `0x345E50` | 11 | `__thiscall` | `ReplayStream_EndChunkedEvent` | `replay/stream` | Clears chunked_event_size_ptr (+0x8590) = NULL to close an incremental event opened by ReplayStream_BeginChunkedEvent (0x00746830) (called by keyframe writer 0x00... |
| 44 | `0x00745EA0` | `0x345EA0` | 31 | `__thiscall` | `ReplayStream_RingAdvancePtr` | `replay/stream` | Advances circular ring buffer pointer ptr by delta bytes, wrapping by subtracting ring_buf_size (+0x855C) if ptr+delta >= ring_buf_base (+0x8560) + ring_buf_size. |
| 45 | `0x00745F20` | `0x345F20` | 45 | `__thiscall` | `ReplayStream_GetRingFreeBytes` | `replay/stream` | Returns free bytes available in circular ring buffer between ring_head_ptr (+0x8568) and ring_tail_ptr (+0x8564); returns full ring_buf_size (+0x855C) when equal. |
| 46 | `0x00745F50` | `0x345F50` | 59 | `__thiscall` | `ReplayStream_MarkSeekPointsCommitted` | `replay/stream` | Walks active seek-point tracking list (+0x8418 -> sentinel +0x8414) and sets node->is_committed (+0x0C)=1 for every node whose stream_offset (+0x08) lies in [rang... |
| 47 | `0x00745F90` | `0x345F90` | 110 | `__thiscall` | `ReplayStream_NeedsIOService` | `replay/stream` | Returns true if stream is open (+0x8595!=0) and either async IO is in flight (pending_io_bytes +0x8584 != 0), WRITE mode has >=0x8000 bytes buffered between tail ... |
| 48 | `0x00746000` | `0x346000` | 153 | `__thiscall` | `ReplayStream_SeekToOffset` | `replay/stream` | Seeks stream to target_offset. Spins on vt+0x0C (IsBusy) until idle, splits target_offset into 0x8000-aligned page stream_byte_pos (+0x8580) and intra-page seek_s... |
| 49 | `0x007460A0` | `0x3460A0` | 61 | `__thiscall` | `ReplayStream_GetClientKeyHead` | `replay/stream` | Looks up client_id in 13-bucket hash table at this+0x8518 (bucket = client_id % 13) and returns node->key_queue_head (+0x0C), or NULL if absent. |
| 50 | `0x00746200` | `0x346200` | 122 | `__thiscall` | `ReplayStream_EvictOverwrittenSeekPoints` | `replay/stream` | Walks active seek-point list (+0x8418 -> +0x8414); for any node with stream_offset in [range_start, range_end) and is_committed (+0x0C)!=0, invokes on_seek_evicte... |
| 51 | `0x00746280` | `0x346280` | 138 | `__thiscall` | `ReplayStream_RegisterSeekPoint` | `replay/stream` | Appends a tracked seek-point node {stream_offset, is_committed=(mode==0)} via 0x00747140. If seek_pool_active_count (+0x8010) == 64 (0x40), first evicts the oldes... |
| 52 | `0x00746310` | `0x346310` | 235 | `__thiscall` | `ReplayStream_ServiceWrite` | `replay/stream` | Services async WRITE I/O. If backend is idle (vt+0x0C()==0): commits previously in-flight pending_io_bytes (+0x8584) by advancing ring_tail_ptr (+0x8564). When >=... |
| 53 | `0x00746400` | `0x346400` | 204 | `__thiscall` | `ReplayStream_IndexParsedKey` | `replay/stream` | Indexes a parsed 16-byte dsf_ReplayEventEnvelope in place inside the ring buffer. Envelopes with flags==0 (state samples) are chained by client_id into the 13-buc... |
| 54 | `0x007464D0` | `0x3464D0` | 237 | `__thiscall` | `ReplayStream_Init` | `replay/stream` | Base constructor for dsf_ReplayStream (vtable 0x00E2A3B0, sizeof==0x8598). Initializes mode (+0x04), 64-entry seek-point pool/sentinel (+0x8008..+0x8418), 13-buck... |
| 55 | `0x007465C0` | `0x3465C0` | 131 | `__thiscall` | `ReplayStream_ComputeAndRegisterSeekPoint` | `replay/stream` | Computes the logical stream byte offset corresponding to the current ring write head: (stream_byte_pos - pending_io_bytes) + buffered_bytes, wrapping past vt+0x24... |
| 56 | `0x00746650` | `0x346650` | 288 | `__thiscall` | `ReplayStream_WriteBytesToRing` | `replay/stream` | Appends size bytes from data into the circular ring buffer at ring_head_ptr (+0x8568), splitting into two memcpy calls on wraparound. Logs 'ReplayStream: Not enou... |
| 57 | `0x00746770` | `0x346770` | 81 | `__cdecl` | `ReplayStream_ValidateKeyChain` | `replay/stream` | Debug integrity check walking envelope->next (+0x0C) from head until tail; logs 'ReplaySystem: Key validation failed - never reached the end key.' via 0x0073B8B0 ... |
| 58 | `0x007467D0` | `0x3467D0` | 94 | `__thiscall` | `ReplayStream_WriteEvent` | `replay/stream` | Writes a 16-byte dsf_ReplayEventEnvelope {client_id, flags=(is_event!=0), timestamp, payload_size, reserved=0} followed by payload_size bytes into the ring buffer... |
| 59 | `0x00746830` | `0x346830` | 103 | `__thiscall` | `ReplayStream_BeginChunkedEvent` | `replay/stream` | Begins a variable-length streamed event (used by keyframe writer 0x0074C320): records pointer to the envelope's payload_size field (ring_head_ptr+8 wrapped) into ... |
| 60 | `0x007468A0` | `0x3468A0` | 21 | `__thiscall` | `ReplayStream_AppendChunkedEventData` | `replay/stream` | Appends a chunk to an open chunked event: adds size to *(uint32_t*)(this->chunked_event_size_ptr) (+0x8590) and writes bytes into ring buffer via 0x00746650. |
| 61 | `0x007468C0` | `0x3468C0` | 119 | `__thiscall` | `ReplayStream_ValidateAllKeyChains` | `replay/stream` | Validates the global event_key_head..tail chain (0x00746770) and every per-client key chain reachable via client_map_iter_head (+0x854C). |
| 62 | `0x00746940` | `0x346940` | 670 | `__thiscall` | `ReplayStream_ServiceRead` | `replay/stream` | Services async READ I/O and parses 16-byte envelopes from ring buffer. When backend idle (vt+0x0C()==0): commits completed pending_io_bytes (+0x8584) by advancing... |
| 63 | `0x00746BF0` | `0x346BF0` | 163 | `__thiscall` | `ReplayStream_AdvanceRingTail` | `replay/stream` | Advances ring_tail_ptr (+0x8564) forward to the oldest still-referenced envelope across all client key queues (+0x854C), the global event queue (+0x8554), and rin... |
| 64 | `0x00746CA0` | `0x346CA0` | 83 | `__thiscall` | `ReplayStream_Update` | `replay/stream` | Per-frame IO dispatcher when is_open (+0x8595)!=0: mode==0 calls ServiceRead (0x00746940), mode==1 calls ServiceWrite (0x00746310), else logs 'ReplayStream: Unrec... |
| 65 | `0x00746D00` | `0x346D00` | 100 | `__thiscall` | `ReplayStream_PopEventKey` | `replay/stream` | Discards the front envelope from global event_key_head (+0x8554), nulls event_key_tail (+0x8558) if empty, reclaims ring space via AdvanceRingTail (0x00746BF0), a... |
| 66 | `0x00746D70` | `0x346D70` | 140 | `__thiscall` | `ReplayStream_PopClientKey` | `replay/stream` | Discards the front envelope from client_id's queue in the 13-bucket client key map (+0x8518), nulls queue tail if empty, reclaims ring space via AdvanceRingTail (... |
| 67 | `0x00746E00` | `0x346E00` | 504 | `__thiscall` | `ReplayStream_Close` | `replay/stream` | Closes an open ReplayStream. In READ mode spins on vt+0x0C until idle. In WRITE mode drains pending full 0x8000 pages via NeedsIOService/ServiceWrite, zero-pads a... |
| 68 | `0x00747000` | `0x347000` | 283 | `__thiscall` | `ReplayStream_Open` | `replay/stream` | Opens a ReplayStream. If already open (+0x8595!=0), logs 'ReplayStream: Opening a stream which is already open.' and calls Close. Calls vt+0x1C (OpenBackend); ret... |
| 69 | `0x00747140` | `0x347140` | 95 | `__thiscall` | `ReplaySeekTrackList_PushBack` | `replay/stream` | Allocates a 0x10-byte seek-point tracking node from fixed pool/freelist (stream+0x8008), copies {uint32_t stream_offset, uint32_t committed_word}, increments acti... |
| 70 | `0x007471A0` | `0x3471A0` | 172 | `__thiscall` | `ReplayClientKeyMap_Insert` | `replay/stream` | Inserts {client_id, head, tail} into the 13-bucket fixed-pool hash map at stream+0x841C (buckets at +0xFC = stream+0x8518, iter_head at +0x130 = stream+0x854C). R... |
| 71 | `0x007472C0` | `0x3472C0` | 26 | `__thiscall` | `ReplayTimelineRenderer_GetTextureHandle` | `replay/timeline-ui` | Returns the GPU texture handle of the 512x64 timeline render target via render_target (+0x04)->vt+0x0C(0, 0), or 0xFFFFFFFF if render_target==NULL (called by 0x00... |
| 72 | `0x00747370` | `0x347370` | 716 | `__thiscall` | `ReplayTimelineRenderer_Init` | `replay/timeline-ui` | Constructor for dsf_ReplayTimelineRenderer (vtable 0x00E2A570, sizeof==0x306C, embedded at ReplayDirectorUI+0x0150). Initializes embedded QuadBatcher (+0x10, ib_h... |
| 73 | `0x00747640` | `0x347640` | 101 | `__thiscall` | `ReplayTimelineRenderer_Destruct` | `replay/timeline-ui` | Destructor for dsf_ReplayTimelineRenderer (vtable 0x00E2A570): destroys render_view (+0x08 via 0x00699170), releases render_target (+0x04 via 0x00BAB850), clears ... |
| 74 | `0x007476B0` | `0x3476B0` | 241 | `__thiscall` | `ReplayTimelineRenderer_FlushQuads` | `replay/timeline-ui` | Flushes batched timeline 2D quads to render_view (+0x08). Substitutes default white texture (DAT_01244D78/DAT_01244D7C) when tex_id==0xFFFFFFFFFFFFFFFF, binds sha... |
| 75 | `0x007477B0` | `0x3477B0` | 403 | `__thiscall` | `ReplayTimelineRenderer_PushQuad` | `replay/timeline-ui` | Appends one textured/colored 2D quad (4 vertices x 6 dwords = 0x60 bytes: x, y, u, v, color, pad) into embedded QuadBatcher via 0x00748EE0. Skips fully transparen... |
| 76 | `0x00747970` | `0x347970` | 517 | `__thiscall` | `ReplayTimelineRenderer_DrawBorderedRect` | `replay/timeline-ui` | Draws a filled rectangle with optional 1..N px borders (normalized against 512x64 texture: dx=border_px/512, dy=border_px/64) controlled by edge_mask bits: 8=bott... |
| 77 | `0x00747BB0` | `0x347BB0` | 50 | `__thiscall` | `ReplayTimelineRenderer_EndPass` | `replay/timeline-ui` | Flushes any remaining queued quads (+0x3028!=0) via 0x007476B0 and resets cached texture handle (+0x3060/+0x3064) to 0xFFFFFFFFFFFFFFFF. |
| 78 | `0x00747BF0` | `0x347BF0` | 828 | `__thiscall` | `ReplayTimelineRenderer_DrawCameraCuts` | `replay/timeline-ui` | Renders ReplaySystem camera-cut segments from ReplaySystem+0x4DD24 (count +0x43D20) across the 504px active timeline bar (4px margins on 512px texture). Pass 0 dr... |
| 79 | `0x00747F30` | `0x347F30` | 855 | `__thiscall` | `ReplayTimelineRenderer_DrawCameraClips` | `replay/timeline-ui` | Renders ReplaySystem custom camera clips from ReplaySystem+0x4E338 (count +0x4DD34). Alternates bar colors via DAT_01252DDC[0..1] and pulses the selected clip (Re... |
| 80 | `0x00748290` | `0x348290` | 314 | `__thiscall` | `ReplayTimelineRenderer_DrawSeekPoints` | `replay/timeline-ui` | Renders stream seek-point tick markers along the top of the timeline bar using HUD texture slot 3, iterating ReplaySystem seek point count/times via 0x00737BD0/0x... |
| 81 | `0x007483D0` | `0x3483D0` | 237 | `__thiscall` | `ReplayTimelineRenderer_DrawHighlightRange` | `replay/timeline-ui` | Draws a solid highlight bar (color DAT_01252D9C) over [highlight_start_time (+0x3044), highlight_end_time (+0x3048)] when overlapping the visible timeline window ... |
| 82 | `0x007484C0` | `0x3484C0` | 452 | `__thiscall` | `ReplayTimelineRenderer_DrawTrimHandles` | `replay/timeline-ui` | Draws left/right trim bracket handles (HUD texture slots 1 and 2) at trim_in_time (+0x304C) and trim_out_time (+0x3050) when trim_in <= trim_out and overlapping t... |
| 83 | `0x00748690` | `0x348690` | 611 | `__thiscall` | `ReplayTimelineRenderer_DrawActiveRangeShading` | `replay/timeline-ui` | Draws up to three horizontal shading quads for [active_range_start (+0x3054), active_range_end (+0x3058)]: dimmed inactive left region (DAT_01252DA4), active inne... |
| 84 | `0x00748900` | `0x348900` | 303 | `__thiscall` | `ReplayTimelineRenderer_DrawHeaderMetaMarkers` | `replay/timeline-ui` | Draws up to 4 blue/accent tick markers (color 0xFF005AFF, HUD texture slot 3) for the 4 header_page.meta_floats[0..3] stored at active_stream+0x18..+0x24 whenever... |
| 85 | `0x00748A30` | `0x348A30` | 387 | `__thiscall` | `ReplayTimelineRenderer_OnRenderView` | `replay/timeline-ui` | Virtual render callback (vtable 0x00E2A570) invoked by the renderer. Gated on Engine->gamer_tag_manager->vt+0x2C(8)!=0, ReplaySystem->mode==2, and render_view==th... |
| 86 | `0x00748D10` | `0x348D10` | 188 | `__thiscall` | `ReplayQuadBatcher_UploadBuffers` | `replay/timeline-ui` | When vb_dirty (+0x3020)!=0, uploads inline quad vertices (+0x18, count at +0x3018) in chunks of up to 128 quads (0x200 vertices, 0x300 indices) into GPU vertex bu... |
| 87 | `0x00748DD0` | `0x348DD0` | 91 | `__thiscall` | `ReplayQuadBatcher_Reset` | `replay/timeline-ui` | Marks vb_dirty (+0x3020)=1, releases all allocated GPU vertex buffer handles (0..gpu_vb_count-1 at +0x00) via 0x00BAC3A0, and zeroes gpu_vb_count (+0x08), quad_co... |
| 88 | `0x00748E30` | `0x348E30` | 162 | `__thiscall` | `ReplayQuadBatcher_Draw` | `replay/timeline-ui` | Calls UploadBuffers (0x00748D10) and issues render_view->vt+0x0C(...) draw calls for each 128-quad chunk using its GPU VB handle (+0x00) and shared IB handle (+0x... |
| 89 | `0x00748EE0` | `0x348EE0` | 120 | `__thiscall` | `ReplayQuadBatcher_AllocQuad` | `replay/timeline-ui` | Zero-initializes and appends one 0x60-byte quad slot into the inline vertex array at this+0x18 (incrementing quad_count +0x3018 and setting vb_dirty +0x3020=1), r... |
| 90 | `0x00748F60` | `0x348F60` | 30 | `__thiscall` | `ReplayTimelineRenderer_ScalarDeletingDestructor` | `replay/timeline-ui` | Vtable 0x00E2A570[+0x00]: calls ReplayTimelineRenderer_Destruct (0x00747640) and frees via GameAllocator_Free if (flags & 1). |
| 91 | `0x00748F80` | `0x348F80` | 157 | `__thiscall` | `ReplayCameraClip_Init` | `replay/camera` | Constructor for 0x38-byte dsf_ReplayCameraClip: zeroes start_time/duration/cam_type/filter_type (+0x00..+0x0F), pos (+0x10..+0x1C), rot_quat (+0x20..+0x28), sets ... |
| 92 | `0x00749020` | `0x349020` | 186 | `__cdecl` | `ReplayCamera_GetPlayerFocusPosition` | `replay/camera` | Returns player focus world position for Director cameras: if PlayerVehicleMgr_GetPlayerVehicle returns a vehicle, copies row 3 (+0x30..+0x3C) of GameVehicle_GetCh... |
| 93 | `0x007490E0` | `0x3490E0` | 104 | `__thiscall` | `ReplayCameraClip_IsWithin100mOfPlayer` | `replay/camera` | Returns 1 if squared 3D distance from clip.pos (+0x10..+0x18) to ReplayCamera_GetPlayerFocusPosition (0x00749020) is <= 10000.0f (100 meters), else 0. |
| 94 | `0x00749150` | `0x349150` | 662 | `__thiscall` | `ReplayCameraClip_CaptureFromViewport` | `replay/camera` | Captures viewport 0 camera (0x005AAC70) into a dsf_ReplayCameraClip: stores position (+0x10..+0x1C) and quaternion (+0x20..+0x2C via 0x00420A00) from Camera_GetMa... |
| 95 | `0x007493F0` | `0x3493F0` | 295 | `__thiscall` | `ReplayCameraClip_ComputeWorldMatrix` | `replay/camera` | Builds a 4x4 camera world matrix from a dsf_ReplayCameraClip. When look_at_player (+0x34)!=0 and horizontal offset from player focus != (0,0), constructs a look-a... |
| 96 | `0x00749550` | `0x349550` | 44 | `__thiscall` | `ReplayVehicleSample_Reset` | `replay/vehicle` | Resets non-transform fields of a 0x2C-byte dsf_ReplayVehicleSample: replay_vehicle_id (+0x1C)=-1, timestamp (+0x20)=0.0f, engine_rpm (+0x24)=0, steering_q15 (+0x2... |
| 97 | `0x00749580` | `0x349580` | 48 | `__cdecl` | `ReplayTransform_ComposeMatrix` | `replay/vehicle` | Converts packed rotation + position into a 4x4 matrix by composing via 0x00564700 -> 0x00564680 (called by 0x007525A0). |
| 98 | `0x007495B0` | `0x3495B0` | 226 | `__thiscall` | `ReplayPackedTransform_ToMatrix` | `replay/vehicle` | Unpacks a 28-byte dsf_ReplayPackedTransform (4-float quaternion + 3-float position, padded w=0) into a 4x4 world matrix via 0x00564700 -> 0x00564680 (called by 0x... |
| 99 | `0x007496A0` | `0x3496A0` | 166 | `__thiscall` | `ReplayPackedTransform_PackFromQuatPos` | `replay/vehicle` | Packs a quaternion (normalized/converted via 0x006BE810) into this[0..3] and a 3-float position into this[4..6] (28 bytes total; used by dynamic vehicle sampling ... |
| 100 | `0x00749750` | `0x349750` | 165 | `__thiscall` | `ReplayPackedTransform_PackFromMatrix` | `replay/vehicle` | Extracts rotation quaternion from mat_in via 0x006BE930 into this[0..3] and translation row 3 (+0x30..+0x38) into this[4..6] (used by non-dynamic vehicle sampling... |
| 101 | `0x00749800` | `0x349800` | 79 | `__thiscall` | `ReplayVehicleManager_CopyEffectsList` | `replay/vehicle` | Copies all active 0x24-byte (9-dword) entries from the 64-entry intrusive list at this+0x1D358 into out_buf (prefixing uint32_t count at out_buf[0]) for keyframe ... |
| 102 | `0x00749850` | `0x349850` | 63 | `__thiscall` | `ReplayVehicleManager_MarkVehicleTeleported` | `replay/vehicle` | Looks up replay_vehicle_id in active_vehicles (769-bucket hash table at +0x1BC40) and sets node->teleported_flag (+0x68, record+0x5C)=1 so the next sample encodes... |
| 103 | `0x00749890` | `0x349890` | 66 | `__thiscall` | `ReplayVehicleManager_FindReplayIdByUid` | `replay/vehicle` | Maps GameVehicle::lua_registry_id (+0x5B0) -> replay_vehicle_id using Map 1 (769-bucket hash table at this+0x3010; Ghidra folds 0x3010+(k%0x301)*4 as ((4-k/0x301)... |
| 104 | `0x007498E0` | `0x3498E0` | 155 | `__thiscall` | `ReplayVehicleManager_GetCurrentSample` | `replay/vehicle` | Looks up replay_vehicle_id in active_vehicles (+0x1BC40) and copies the 0x2C-byte curr_sample (node+0x38 = puVar1+0x0E) into out_sample; writes a default empty sa... |
| 105 | `0x00749980` | `0x349980` | 78 | `__thiscall` | `ReplayVehicleMap_Find` | `replay/vehicle` | Looks up replay_vehicle_id in active_vehicles (769-bucket chained hash table at this+0x1BC40, bucket = id % 0x301) and writes node->game_vehicle (node+0x64 = puVa... |
| 106 | `0x007499D0` | `0x3499D0` | 51 | `__thiscall` | `ReplayVehicleManager_CollectActiveIds` | `replay/vehicle` | Iterates active_vehicles.iter_head (+0x1C844) and appends every active replay_vehicle_id (node+0x08) into out_id_array (fixed 768-uint32 buffer with count at out_... |
| 107 | `0x00749A10` | `0x349A10` | 83 | `__thiscall` | `ReplayVehicleManager_AllocNextId` | `replay/vehicle` | Allocates the next unused replay_vehicle_id from monotonic counter this->next_vehicle_id (+0x00), skipping 0xFFFFFFFF (wraps to 0) and any ID currently occupied i... |
| 108 | `0x00749A70` | `0x349A70` | 850 | `__thiscall` | `ReplayVehicleRecord_CaptureSample` | `replay/vehicle` | Captures a 0x2C-byte dsf_ReplayVehicleSample into record->curr_sample (+0x2C..+0x57) from record->game_vehicle (+0x58). Transfers and clears record->teleported_fl... |
| 109 | `0x00749DD0` | `0x349DD0` | 1300 | `__thiscall` | `ReplayVehicleRecord_InterpolateAndApply` | `replay/vehicle` | Interpolates between prev_sample (+0x00) and curr_sample (+0x2C) at t = clamp((playback_time - prev.timestamp) / (curr.timestamp - prev.timestamp), 0, 1) and appl... |
| 110 | `0x0074A2F0` | `0x34A2F0` | 96 | `__thiscall` | `ReplayVehicleManager_RemoveEffectEntry` | `replay/vehicle` | Finds node matching {replay_vehicle_id, tag_id} in vehicle_effects_list (+0x1D358) via 0x0074B5D0; if found, unlinks it and returns it to the 64-entry free pool (... |
| 111 | `0x0074A350` | `0x34A350` | 133 | `__thiscall` | `ReplayVehicleManager_UpdateEffectVec4` | `replay/vehicle` | Finds node matching {replay_vehicle_id, tag_id} in vehicle_effects_list (+0x1D358) via 0x0074B5D0 and updates its 16-byte vec4 payload at node+0x0C..+0x18. |
| 112 | `0x0074A3E0` | `0x34A3E0` | 71 | `__thiscall` | `ReplayVehicleManager_UpdateEffectParam` | `replay/vehicle` | Finds node matching {replay_vehicle_id, tag_id} in vehicle_effects_list (+0x1D358) via 0x0074B5D0 and updates node+0x24. |
| 113 | `0x0074A430` | `0x34A430` | 180 | `__thiscall` | `ReplayVehicleManager_CollectAllSamples` | `replay/vehicle` | Emits a complete frame sample array for recording (called by 0x007561F0 for client_id=1): first drains all queued destroyed_samples (+0x28778, count +0x30B78) and... |
| 114 | `0x0074A4F0` | `0x34A4F0` | 44 | `__thiscall` | `ReplayVehicleManager_InterpolateAll` | `replay/vehicle` | Walks active_vehicles.iter_head (+0x1C844) and invokes ReplayVehicleRecord_InterpolateAndApply (0x00749DD0) on every active vehicle for playback_time. |
| 115 | `0x0074A520` | `0x34A520` | 221 | `__thiscall` | `ReplayVehicleManager_IngestSamples` | `replay/vehicle` | Consumes an array of count 0x2C-byte dsf_ReplayVehicleSample records during playback. For each sample: if replay_vehicle_id exists in active_vehicles (+0x1BC40), ... |
| 116 | `0x0074A600` | `0x34A600` | 281 | `__thiscall` | `ReplayVehicleManager_InsertMappings` | `replay/vehicle` | Inserts a vehicle into all three primary 769-bucket hash maps: uid_to_rvid (+0x0004 via 0x0074B470), rvid_to_uid (+0x3C1C via 0x0074B470), and active_vehicles (+0... |
| 117 | `0x0074A720` | `0x34A720` | 216 | `__thiscall` | `ReplayVehicleManager_Init` | `replay/vehicle` | Constructor for 0x30B7C-byte dsf_ReplayVehicleManager (embedded at ReplaySystem+0x12D68, called by 0x007383D0). Zeroes next_vehicle_id (+0x00), initializes all fo... |
| 118 | `0x0074A800` | `0x34A800` | 131 | `__thiscall` | `ReplayVehicleManager_RegisterLiveVehicle` | `replay/vehicle` | Registers a live GameVehicle during recording. Enforces total capacity (active_vehicles.active_count + destroyed_sample_count < 768): returns 0xFFFFFFFF if active... |
| 119 | `0x0074A890` | `0x34A890` | 171 | `__thiscall` | `ReplayVehicleManager_RegisterPlaybackVehicle` | `replay/vehicle` | Registers a spawned playback vehicle under replay_vehicle_id (called by ReplayVehicleEventClient_ApplyEvent 0x00755140 opcode 0x00). Inserts into all 3 maps (0x00... |
| 120 | `0x0074A940` | `0x34A940` | 176 | `__thiscall` | `ReplayVehicleManager_AddOrReplaceEffect` | `replay/vehicle` | Removes any existing {replay_vehicle_id, tag_id} entry via 0x0074A2F0 and, if vehicle_effects_list.active_count (+0x1C854) < 64 (0x40), pushes a new 0x24-byte ent... |
| 121 | `0x0074A9F0` | `0x34A9F0` | 54 | `__thiscall` | `ReplayVehicleManager_RemoveEffectsForVehicle` | `replay/vehicle` | Erase-remove idiom on vehicle_effects_list (+0x1D358): compacts non-matching entries via 0x0074B610 and erases trailing nodes via 0x0073F0E0. |
| 122 | `0x0074AA30` | `0x34AA30` | 328 | `__thiscall` | `ReplayVehicleManager_ClearAll` | `replay/vehicle` | Resets all four 769-bucket hash maps and destroyed_sample_count (+0x30B78)=0. When ReplaySystem->mode==2 (playback), first iterates active_vehicles.iter_head (+0x... |
| 123 | `0x0074AB80` | `0x34AB80` | 251 | `__thiscall` | `ReplayVehicleManager_UnregisterByReplayId` | `replay/vehicle` | Removes replay_vehicle_id from all three primary 769-bucket maps (uid_to_rvid via 0x0074B030+0x0074AF80, rvid_to_uid via 0x0074AF80, active_vehicles via 0x0074AED... |
| 124 | `0x0074AC80` | `0x34AC80` | 75 | `__thiscall` | `ReplayVehicleManager_ShutdownCheck` | `replay/vehicle` | Called during ReplaySystem destructor (0x0073B2B0). If active_vehicles.active_count (+0x783C)!=0 or destroyed_sample_count (+0x30B78)!=0, calls ClearAll (0x0074AA... |
| 125 | `0x0074ACD0` | `0x34ACD0` | 164 | `__thiscall` | `ReplayVehicleManager_SnapshotLiveWorld` | `replay/vehicle` | Called at recording start (ReplaySystem_StartLiveRecording 0x007399E0 and 0x00739D30). Calls ClearAll (0x0074AA30), enumerates all live vehicles from Engine's Veh... |
| 126 | `0x0074AD80` | `0x34AD80` | 330 | `__thiscall` | `ReplayVehicleManager_OnVehicleDestroyed` | `replay/vehicle` | Handles vehicle destruction (called by ReplayVehicleEventClient_ApplyEvent 0x00755140 opcode 0x01). If active in active_vehicles (+0x1BC40): in recording mode (mo... |
| 127 | `0x0074AED0` | `0x34AED0` | 169 | `__thiscall` | `ReplayVehicleActiveMap_EraseNode` | `replay/vehicle` | Unlinks a 0x6C-byte node from active_vehicles (769 buckets at map+0x1440C, iter_head at map+0x15010), pushes node onto free list (map+0x00/+0x04/+0x08), and retur... |
| 128 | `0x0074AF80` | `0x34AF80` | 169 | `__thiscall` | `ReplayVehicleIdMap_EraseNode` | `replay/vehicle` | Unlinks a 0x10-byte node from uid_to_rvid or rvid_to_uid (769 buckets at map+0x300C, iter_head at map+0x3C10), pushes node onto free list (map+0x00/+0x04/+0x08), ... |
| 129 | `0x0074B030` | `0x34B030` | 59 | `__thiscall` | `ReplayVehicleIdMap_FindNode` | `replay/vehicle` | Finds a 0x10-byte node matching *key in uid_to_rvid or rvid_to_uid (769 buckets at map+0x300C, bucket = *key % 0x301) and writes node pointer (or NULL) into *out_... |
| 130 | `0x0074B070` | `0x34B070` | 169 | `__thiscall` | `ReplayVehiclePendingMap_EraseNode` | `replay/vehicle` | Unlinks a 0x38-byte node from pending_samples (769 buckets at map+0xA80C, iter_head at map+0xB410), pushes node onto free list (map+0x00/+0x04/+0x08), and returns... |
| 131 | `0x0074B120` | `0x34B120` | 73 | `__thiscall` | `ReplayVehicleActivePool_AllocNode` | `replay/vehicle` | Allocates one 0x6C-byte node from active_vehicles pool/freelist (copying 25 dwords = 0x64 bytes of key+record at node+0x08, advancing bump pointer by 0x6C when fr... |
| 132 | `0x0074B170` | `0x34B170` | 76 | `__thiscall` | `ReplayDestroyedSamples_Erase` | `replay/vehicle` | Erases one 0x2C-byte element from the fixed 768-element destroyed_samples array (count at array+0x8400 = manager+0x30B78) by shifting subsequent elements left and... |
| 133 | `0x0074B1C0` | `0x34B1C0` | 73 | `__cdecl` | `ReplayVehicleEffects_CompactCopy` | `replay/vehicle` | STL-style remove_copy helper over vehicle_effects_list nodes: copies 9-dword (0x24-byte) payloads whose replay_vehicle_id (node+0x08) != remove_vehicle_id into ds... |
| 134 | `0x0074B210` | `0x34B210` | 323 | `__thiscall` | `DynamicVehicleState_Init` | `vehicle/physics` | Default constructor for 0x84-byte DynamicVehicleState physics snapshot (13 callers: DynamicVehicleActor_Initialize 0x008DE1F0, 0x008DCxxx, ReplayVehicleRecord_Cap... |
| 135 | `0x0074B360` | `0x34B360` | 175 | `__thiscall` | `ReplayVehicleActiveMap_Insert` | `replay/vehicle` | Inserts {replay_vehicle_id, dsf_ReplayVehicleRecord} into active_vehicles (769 buckets at map+0x1440C, iter_head at map+0x15010), allocating via 0x0074B120 if abs... |
| 136 | `0x0074B410` | `0x34B410` | 87 | `__thiscall` | `ReplayVehicleEffectsList_PushBack` | `replay/vehicle` | Allocates one 0x2C-byte node from the 64-entry vehicle_effects_list pool/freelist (manager+0x1C84C), copies 9 dwords (0x24 bytes) to node+0x08, increments active_... |
| 137 | `0x0074B470` | `0x34B470` | 175 | `__thiscall` | `ReplayVehicleIdMap_Insert` | `replay/vehicle` | Inserts {uint32_t key, uint32_t value} into uid_to_rvid or rvid_to_uid (769 buckets at map+0x300C, iter_head at map+0x3C10), allocating via 0x0073B4A0 if absent. ... |
| 138 | `0x0074B520` | `0x34B520` | 175 | `__thiscall` | `ReplayVehiclePendingMap_Insert` | `replay/vehicle` | Inserts {replay_vehicle_id, dsf_ReplayVehicleSample} into pending_samples (769 buckets at map+0xA80C, iter_head at map+0xB410), allocating via 0x00BBEB90 if absen... |
| 139 | `0x0074B5D0` | `0x34B5D0` | 64 | `__thiscall` | `ReplayVehicleEffectsList_FindByKey` | `replay/vehicle` | Linear search over vehicle_effects_list (+0x1D35C -> sentinel +0x1D358) matching node->replay_vehicle_id (+0x08)==key_pair[0] and node->tag_id (+0x1C)==key_pair[1... |
| 140 | `0x0074B610` | `0x34B610` | 68 | `__cdecl` | `ReplayVehicleEffectsList_RemoveByVehicle` | `replay/vehicle` | Finds first node in [first, last) matching replay_vehicle_id (+0x08) and compacts remaining elements via ReplayVehicleEffects_CompactCopy (0x0074B1C0). |
| 141 | `0x0074B6E0` | `0x34B6E0` | 52 | `__thiscall` | `ReplayTrafficSpoolerProxy_Init` | `replay/spooler` | Constructor for dsf_ReplayTrafficSpoolerProxy (vtable 0x00E2A708, sizeof==0x270, called by ReplaySystem ctor 0x007383D0). Clears field_0x04 and restore_state (+0x... |
| 142 | `0x0074B720` | `0x34B720` | 60 | `__thiscall` | `ReplayTrafficSpoolerProxy_Destruct` | `replay/spooler` | Destructor for dsf_ReplayTrafficSpoolerProxy (called by ReplaySystem dtor 0x0073B2B0). Unhooks Engine->trafficSpooler+0xE68 if it points to this and resets vptr t... |
| 143 | `0x0074B760` | `0x34B760` | 49 | `__thiscall` | `ReplayTrafficSpoolerProxy_IsBusy` | `replay/spooler` | Returns 0 (ready) only when restore_state (+0x08)==0 and TrafficSpooler_AllTrafficVehiclesLoaded (0x005A63B0)!=0; else returns 1 (busy) (called by 0x007379D0/0x00... |
| 144 | `0x0074B7A0` | `0x34B7A0` | 354 | `__thiscall` | `TrafficSpooler_CaptureRefs` | `replay/spooler` | Captures a 0x264-byte (0x99-dword) snapshot of TrafficSpooler state for replay keyframes (called by 0x0074C320). If restore_state (+0x08)!=0 copies pending_snapsh... |
| 145 | `0x0074B910` | `0x34B910` | 30 | `__cdecl` | `ReplayTrafficSpoolerProxy_IsRequestedOrLoaded` | `replay/spooler` | 30-byte forwarding wrapper calling TrafficSpooler::IsRequestedOrLoaded (0x005A6F20) on Engine->trafficSpooler (called by ReplayVehicleEventClient_ApplyEvent 0x007... |
| 146 | `0x0074B930` | `0x34B930` | 30 | `__cdecl` | `ReplayTrafficSpoolerProxy_IsMissionVehicleLoaded` | `replay/spooler` | 30-byte forwarding wrapper calling TrafficSpooler_IsMissionVehicleLoaded (0x005A6EA0) on Engine->trafficSpooler (called by ReplayVehicleEventClient_ApplyEvent 0x0... |
| 147 | `0x0074B950` | `0x34B950` | 30 | `__cdecl` | `ReplayTrafficSpoolerProxy_RequestTrafficVehicles` | `replay/spooler` | 30-byte forwarding wrapper calling TrafficSpooler_RequestTrafficVehicles (0x005A79F0) on Engine->trafficSpooler. |
| 148 | `0x0074B970` | `0x34B970` | 30 | `__cdecl` | `ReplayTrafficSpoolerProxy_RequestMissionVehicle` | `replay/spooler` | 30-byte forwarding wrapper calling TrafficSpooler_request_hook (0x005A7860) on Engine->trafficSpooler. |
| 149 | `0x0074B990` | `0x34B990` | 30 | `__cdecl` | `ReplayTrafficSpoolerProxy_ReleaseMissionVehicle` | `replay/spooler` | 30-byte forwarding wrapper calling TrafficSpooler_release_hook (0x005A78D0) on Engine->trafficSpooler. |
| 150 | `0x0074B9B0` | `0x34B9B0` | 30 | `__cdecl` | `ReplayTrafficSpoolerProxy_SetAsPlayerVehicle` | `replay/spooler` | 30-byte forwarding wrapper calling TrafficSpooler_SetAsPlayerVehicle (0x005A6250) on Engine->trafficSpooler. |
| 151 | `0x0074B9D0` | `0x34B9D0` | 75 | `__cdecl` | `ReplayTrafficSpoolerProxy_IsSpoolerIdle` | `replay/spooler` | Returns 1 when TrafficSpooler_AllTrafficVehiclesLoaded()!=0 and all three TrafficSpooler pending queues (+0xDAC, +0x9A8, +0x0C8) are 0; else returns 0. |
| 152 | `0x0074BA20` | `0x34BA20` | 284 | `__thiscall` | `TrafficSpooler_restore` | `replay/spooler` | Applies pending_snapshot (+0x0C) to Engine->trafficSpooler: re-requests traffic vehicles (+0x10, count +0x0C via 0x005A79F0), releases all currently held mission ... |
| 153 | `0x0074BB40` | `0x34BB40` | 51 | `__thiscall` | `ReplayTrafficSpoolerProxy_Update` | `replay/spooler` | Restore state machine tick: in state 1 waits for IsSpoolerIdle (0x0074B9D0) then executes TrafficSpooler_restore (0x0074BA20 -> state 2); in state 2 waits for IsS... |
| 154 | `0x0074BB80` | `0x34BB80` | 108 | `__thiscall` | `ReplayTrafficSpoolerProxy_BeginRestore` | `replay/spooler` | Copies 0x264-byte (0x99-dword) snapshot into pending_snapshot (+0x0C). If TrafficSpooler is currently idle (AllLoaded && queues +0xDAC/+0x9A8/+0x0C8 == 0), execut... |
| 155 | `0x0074BBF0` | `0x34BBF0` | 80 | `__thiscall` | `ReplayTrafficSpoolerProxy_ScalarDeletingDestructor` | `replay/spooler` | Vtable 0x00E2A708[+0x00]: unhooks Engine->trafficSpooler+0xE68 if pointing to this, resets vptr to 0x00EA5C30, and frees via GameAllocator_Free if (flags & 1). |
| 156 | `0x0074BC40` | `0x34BC40` | 109 | `__thiscall` | `Quat_IsFinite` | `replay/math` | Computes squared norm x^2+y^2+z^2+w^2, checks !NAN and CRT _finite(double) (0x00C2D1A2); returns 1 if finite else 0 (called by 0x008458A0). |
| 157 | `0x0074BCB0` | `0x34BCB0` | 25 | `__cdecl` | `Vec3_Copy` | `replay/math` | Copies 3 dwords (12 bytes) from src to dst. |
| 158 | `0x0074BCD0` | `0x34BCD0` | 4 | `__thiscall` | `ReplayHelper_GetOffset0x24` | `replay/snapshot` | 4-byte accessor returning (this + 0x24) (24 callers across 0x00AFxxxx and keyframe writer 0x0074C320; ICF-merged trivial member getter). |
| 159 | `0x0074BCE0` | `0x34BCE0` | 21 | `__thiscall` | `ReplayHelper_Copy0x204ToOffset0x24` | `replay/snapshot` | Copies 0x81 dwords (0x204 bytes) from src into (this + 0x24). |
| 160 | `0x0074BD00` | `0x34BD00` | 21 | `__thiscall` | `ReplaySnapshot_PackPair02` | `replay/snapshot` | Copies src[0] -> dst[0] and src[2] -> dst[1] (called by keyframe writer 0x0074C320 on result of 0x0059F270). |
| 161 | `0x0074BD20` | `0x34BD20` | 6 | `__cdecl` | `ReplayEndianFmt_GetDddVt` | `replay/serialization` | Returns endian-swap struct descriptor string 'ddd vt' (0x00E2A76C) for 0x00859640 (called by 0x0074F810). |
| 162 | `0x0074BD30` | `0x34BD30` | 8 | `__thiscall` | `GameVehicle_GetHideReasonMask` | `vehicle/core` | 8-byte getter returning this->hide_reason_mask (+0x5D8) (called by keyframe writer 0x0074C320). |
| 163 | `0x0074BD40` | `0x34BD40` | 7 | `__thiscall` | `GameVehicle_GetVariant5D9` | `vehicle/core` | 7-byte getter returning this->variant_5d9 (+0x5D9) (called by keyframe writer 0x0074C320). |
| 164 | `0x0074BD50` | `0x34BD50` | 7 | `__thiscall` | `GameVehicle_GetFlag5E9` | `vehicle/core` | 7-byte getter returning this->flag_5e9 (+0x5E9) (called by keyframe writer 0x0074C320). |
| 165 | `0x0074BD60` | `0x34BD60` | 6 | `__cdecl` | `ReplayEndianFmt_GetVehicleSample` | `replay/serialization` | Returns endian-swap struct descriptor string 'tttttttttssbbbb' (0x00E2A774) describing exact 44-byte (0x2C) dsf_ReplayVehicleSample layout (9x4B + 2x2B + 4x1B) fo... |
| 166 | `0x0074BD70` | `0x34BD70` | 6 | `__cdecl` | `ReplayEndianFmt_GetTvtttb` | `replay/serialization` | Returns endian-swap struct descriptor string 'tvtttb' (0x00E2A784) describing the 0x24-byte vehicle_effects_list node payload (uint32 + vec4 + 3xuint32 + uint8) f... |

---

## 5. Verification Checklist

- **166 / 166 functions** from `b4_3_vas.txt` (83) + `b4_4_vas.txt` (83) accounted for with zero gaps or duplicates.
- **Exact RVA arithmetic** (`rva == va - 0x00400000`) verified programmatically for all 166 functions, 163 fields, and 26 globals.
- **Zero canonical files modified**; outputs written exclusively under `work/band4/`.
- **No Ghidra invoked**; all findings derived directly from `replay_part3.c`, `replay_part4.c`, cross-checked against `replay_part1/2/5/6.c`, `ReplayAndProfile.h`, `GameVehicle.h`, and `symbols/functions.jsonl`.


---

# Campaign C — Band 4C Report: Native Replay Event Clients, World Keyframe Serializer & Opcode Tables (`0x0074BD80–0x00757B80`)

- **Build**: `Driver.exe` PC 1.04 (`image_base = 0x00400000`)
- **Source slices**: `work/band4/replay_part5.c` (83 functions, `b4_5_vas.txt`), `work/band4/replay_part6.c` (83 functions, `b4_6_vas.txt`)
- **Findings JSON**: `work/band4/b4c_findings.json`
- **Coverage**: **166 / 166 functions** closed (`confirmed-static`, all `rva == va - 0x00400000` verified), **52 fields** across `dsf_Engine`, `dsf_ReplaySystem`, `dsf_PropSystem`, `dsf_CharacterManagerSubobj`, `dsf_ReplayVehicleEventClient`, `dsf_ReplayFreeCameraClient`, `dsf_ReplayPlayerClient`, `dsf_ReplayGameStateFooter`, and `dsf_ReplayPropMap`, **24 globals** (18 replay vftables + 6 runtime globals).

---

## 1. Key Discoveries & Prior-Wave Corrections

1. **100% Closure of All 28 Active `ReplayVehicleEventClient` Opcodes (`0x00..0x1C` minus absent `0x06`)**:
   - **Opcode `0x02`** (previously `DSF_RVO_GATED_FX_02`): **`GameVehicle_SetTrail`** (`0x008D5A90`, Lua `setTrail`, gated by `this+0x35`).
   - **Opcode `0x05`** (previously `DSF_RVO_GATED_EVENT_05`): **`GameVehicle_SetTrailColour`** (`0x008CF000`, Lua `setTrailColour` @ `0x00651FD0`, gated by `this+0x35`, payload `{op, veh_id, trail_id, Vec4 rgba}` = `0x1C` B). All **4** `this+0x35`-gated opcodes (`0x02..0x05`) form the complete vehicle light-trail API (`SetTrail`, `ClearTrail`, `ClearAllTrails`, `SetTrailColour`).
   - **Opcode `0x09`** (previously `DSF_RVO_STATE_PARAMS_09`) vs **Opcode `0x15`** (`DSF_RVO_FORCE_OPEN_PANELS`): Clarified the Band 2A/2C naming overlap! Opcode `0x09` (`vt+0x20`, `0x15` B, format `"tttttb"`) dispatches 5-argument per-panel open/detach state via `0x008D5580` (`PhysicsVehicle 0x00880420` / fallback `0x008D2C00`, Lua `0x006529E0`), whereas Opcode `0x15` (`vt+0x4C`, `0x09` B min / `0x0C` B wire) dispatches the boolean vehicle-wide animated panel toggle `GameVehicle+0x5E9` via `0x008D2740` (`PhysicsVehicle_SetAnimatedPanelState` `0x00877260`).
   - **Opcode `0x0B`** (previously `DSF_RVO_VEC_AND_MASKS_0B`): **`GameVehicle_ZapFlash`** (`0x008D75C0`, `vt+0x28`, Lua `zapFlash`, format `"ttvssss"` = `0x20` B wire / `0x1E` B min).
   - **Opcode `0x13`** (`DSF_RVO_MODEL_SWAP`): Calls `0x008D8F30` (wrapper around `GameVehicle_SwapModel` `0x008D88E0`).
   - **Opcode `0x19`** (CRITICAL CORRECTION to `DSF_RVO_VEHICLE_VISIBILITY`): Calls `0x008C5030` (if `flag != 0`) + **`GameVehicle_DowngradeOccupants`** (`0x008D54D0`, `vt+0x5C`, Lua `downgradeOccupants`), pairing directly with Opcode `0x18` (`GameVehicle_UpgradeOccupants` `0x008D28B0` + `0x008C4FA0`). It is **not** vehicle visibility!
2. **Complete 12-Opcode `ReplayPropEventClient` Table (`0x00..0x0B`)**:
   - Fully resolved all 12 opcodes in `0x007525A0` (`ApplyEvent`) and `0x00752400` (`ByteSwapEvent`) plus Opcode `0x05` recorder `0x00753130` (`AttachRuntimeProp`, `0x5C` B) and the 71-bucket (`0x47`) bidirectional `ReplayPropMap` (`0x0074F520..0x0074FDA0`, `0x007534B0..0x007536A0`).
3. **Complete Architecture of All 11 Embedded Replay Event Clients (Client IDs `0..10` + Sync Marker `0x0B`)**:
   - Every single client constructed by `0x007383D0` and destroyed by `ReplaySystem_Dtor` (`0x0073B2B0`) is closed in Band 4C:
     - **ID `0`**: `ReplayGameStateClient` (`0x00E2A818`, 5.0 s periodic full-world keyframe `0x0074C320` with 13 sections + `0x44` B `dsf_ReplayGameStateFooter`)
     - **ID `1`**: `ReplayVehicleEventClient` (`0x00E2B0CC`, 10 Hz `0x2C`-byte kinematics frames + 28 vehicle opcodes + `0x340`-byte collision recorder `0x00757610`)
     - **ID `2`**: `ReplayPlayerClient` (`0x00E2AB20`, 20 Hz `0x30`-byte player camera + Zap state samples `0x00751A40` & Zap transition playback `0x00751DB0`)
     - **ID `3`**: `ReplaySpoolCentreClient` (`0x00E2ADAC`, 4 Hz `0x18`-byte dual spool-centre `(x,z)` tracker `0x007548E0`/`0x00754680`)
     - **ID `4`**: `ReplayPropEventClient` (`0x00E2AC64` / `0x00E2AC30`, 12 runtime prop opcodes)
     - **ID `5`**: `ReplayTrafficSpoolerClient` (`0x00E2AE2C` / `0x00E2AE18`, 4 opcodes `0..3` bound to `ReplaySystem+0x438E8`)
     - **ID `6`**: `ReplayMoodEventClient` (`0x00E2A93C`, 5 opcodes `0..4`: AddMood, BlendMood, RemoveMood, ClearMoods, SetSkyDome)
     - **ID `7`**: `ReplayFreeCameraClient` (`0x00E2A8D0`, 20 Hz `0x1C`-byte Behaviour-Type-8 camera with hard-cut detection `0x0074FF30`)
     - **ID `8`**: `ReplayPedestrianClient` (`0x00E2AA78`, 5 opcodes `0..4`: density multiplier + 4 boolean flags)
     - **ID `9`**: `ReplaySFXClient` (`0x00E2AD18`, 10 opcodes `0..9`: ExplosionPos, `transitions.fadeto`, BlastCloud CRUD `2..7` with `0x50`B pack/unpack `0x00753D40/E40/FC0`, `Sound.Replace`/`ResetReplace`)
     - **ID `10`**: `ReplayMultiplayerClient` (`0x00E2A9DC`, 4 opcodes `0..3`: PlayerJoined, PlayerLeft, op 2, PlayerVehicleChange with `ZapAIPresence_StartTransition`)
4. **Two Authentic PC 1.04 Cross-Endian (`BE->LE`) Bugs in Reflections' Native Replay Code**:
   - **`0x00755E50` (`ReplayVehicleEventClient_ByteSwapEvent`)**: Case **`0x13` (`VehicleModelSwap`) is omitted** from the byte-swap switch and falls into `default:` logging `"ReplayVehicleEventClient::NewKeyframe: Unknown event type."`.
   - **`0x0074BFD0` (`ReplayGameStateClient_ByteSwapKeyframe`)**: Advances pointer `iVar3 = iVar2 + puVar1[0xC] * 8` (`disabled_prop_type_count * 8`) but loops `local_24 < puVar1[8]` (`mood_layer_count`) instead of `puVar1[0xC]` when 64-bit byte-swapping disabled prop types.
5. **Collision Event Recorder & Playback Gate (`0x00757610`)**:
   - Filters vehicle impacts by `||v||^2 >= 25.0f` (`||v|| >= 5.0`), **suppresses live collision response during playback** (`mode == 2` returns `0` so only recorded Opcode `0x11` events drive impacts), and during recording (`mode == 1`) writes a `0x340`-byte local-space payload (`0x2F4` B packed contact body from `0x00757CD0` + local impulse/normal/point vectors + `other_veh_id`).
6. **9 `dsf_Engine` Slots Newly Identified / Refined**: `+0x0EC` (`cutscene_override_camera_mgr`), `+0x240` (`city_destructible_prop_mgr`), `+0x248` (`prop_fragment_manager`), `+0x2C8` (`sky_dome_manager`), `+0x2F8` (`vehicle_sfx_skidmark_mgr`), `+0x304` (`blastcloud_particle_mgr`), `+0x320` (`sfx_transition_manager`), `+0x3C8` (`mood_manager`), `+0x660` (`multiplayer_zap_sync_mgr`).

---

## 2. Complete `ReplayVehicleEventClient` Opcode Table (Client ID `1`, `0x00..0x1C`)

All 28 active opcodes (`0x06` explicitly absent) reconciled across **Player** (`0x00755140`), **Byte-Swapper** (`0x00755E50`), **Recorder Vtable** (`VehicleManager+0x89B0` -> `0x00E2B050`, 27 slots `vt+0x00..+0x68`), and **Shared/Dedicated Recorders** (`0x007562A0`, `0x00756330`, `0x00757610`).

| Op | Name | Gate `+0x35` | Recorder Slot / Hook | Min / Wire Size | Byte-Swap Format (`0x00755E50`) | Player Target (`0x00755140`) & Notes |
|---:|---|:---:|---|---:|---|---|
| `0x00` | `VehicleSpawn` | No | Spawn listener `+0x08` (`0x00E2B0C4`) | `0x3E` / `0x3E` | `0x00757B00` (3x u32) + `0x0074F7F0` (`"tttttttttssbbbb"`) | Spool check (`0x0074B910`/`B930`, defers w/ `+0x34=1`), spawn (`0x008C5C80`), role 8 (`0x008D4FA0`), prio 4 (`0x008CFA30`), map (`0x0074A890`). |
| `0x01` | `VehicleDestroy` | No | Destroy listener `+0x0C` (`0x00E2B0BC`) | `0x08` / `0x08` | `&DAT_00e298b4` (2x u32) | Detaches player cam if active (`0x0073CE90`/`0x007A7B70`); unregisters via `0x0074AD80(id, evt_ts)`. |
| `0x02` | **`VehicleSetTrail`** | **Yes** | Recorder `vt+0x08` | `0x25` / `0x28` | `0x00757A60` (`"ttvtttb"`) | **`GameVehicle_SetTrail`** (`0x008D5A90`, Lua `setTrail`). |
| `0x03` | `VehicleClearTrail` | **Yes** | Recorder `vt+0x0C` | `0x0C` / `0x0C` | `0x00757B00` (`&DAT_00e2a78c`, 3x u32) | `GameVehicle_ClearTrail` (`0x008D39E0`, Lua `clearTrail`). |
| `0x04` | `VehicleClearAllTrails` | **Yes** | Recorder `vt+0x10` (`0x007562A0`) | `0x08` / `0x08` | `&DAT_00e298b4` (2x u32) | `GameVehicle_ClearAllTrails` (`0x008D3AB0`, Lua `clearAllTrails`). |
| `0x05` | **`VehicleSetTrailColour`** | **Yes** | Recorder `vt+0x14` | `0x1C` / `0x1C` | `0x00757A80` (`&DAT_00e2af10`, 3x u32 + Vec4) | **`GameVehicle_SetTrailColour`** (`0x008CF000`, Lua `setTrailColour` @ `0x00651FD0`). |
| `0x06` | *(ABSENT)* | — | — | — | `default:` error log | Explicitly absent from both `0x00755140` and `0x00755E50`. |
| `0x07` | `VehicleApplyDamage` | No | Recorder `vt+0x18` | `0x18` / `0x18` | `0x00757AA0` (`"tttttt"`) | `GameVehicle_ApplyDamage` (`0x008D70E0`, float dmg + Vec3). |
| `0x08` | `VehicleResetDamage` | No | Recorder `vt+0x1C` (`0x007562A0`) | `0x08` / `0x08` | `&DAT_00e298b4` (2x u32) | `GameVehicle_ResetDamage` (`0x008D7020`). |
| `0x09` | **`VehicleSetPanelState`** | No | Recorder `vt+0x20` | `0x15` / `0x18` | `0x00757AC0` (`"tttttb"`) | **`0x008D5580`** (5-arg per-panel force/open state -> `0x00880420` / `0x008D2C00`, Lua `0x006529E0`). |
| `0x0A` | `VehicleSetIsGhost` | No | Recorder `vt+0x24` (`0x00756330`) | `0x09` / `0x0C` | `&PTR_LAB_00e2a9d8` (2x u32 + u8) | `GameVehicle_SetIsGhost` (`0x008D6990` -> `0x008D4160`). |
| `0x0B` | **`VehicleZapFlash`** | No | Recorder `vt+0x28` | `0x1E` / `0x20` | `0x00757AE0` (`"ttvssss"`) | **`GameVehicle_ZapFlash`** (`0x008D75C0`, Lua `zapFlash`; Vec4 + 3x u16). |
| `0x0C` | `VehicleSetBurntOut` | No | Recorder `vt+0x2C` (`0x00756330`) | `0x09` / `0x0C` | `&PTR_LAB_00e2a9d8` (2x u32 + u8) | `GameVehicle_SetBurntOut` (`0x008D27C0`). |
| `0x0D` | `VehicleSetDirtValue` | No | Recorder `vt+0x30` | `0x0C` / `0x0C` | `0x00757B00` (3x u32/f32) | `GameVehicle_SetDirtValue` (`0x008D2830`, float32). |
| `0x0E` | `VehicleSetFlashColour` | No | Recorder `vt+0x34` | `0x1C` / `0x1C` | `0x00757B20` (`&DAT_00e2af30`) | `GameVehicle_SetFlashColour` (`0x008D2CC0`) / `ResetFlashColour` (`0x008D2D70`). |
| `0x0F` | `VehicleSetRenderVisFlags` | No | Recorder `vt+0x38` | `0x0C` / `0x0C` | `0x00757B00` (3x u32) | `GameVehicle_SetRenderVisibilityFlags` (`0x008D3C50`). |
| `0x10` | `VehicleSoftnessOverride` | No | Recorder `vt+0x3C` | `0x10` / `0x10` | `0x00757B40` (`&DAT_00e2af38`) | `GameVehicle_SetSoftness` (`0x008D2680`) / `ResetSoftness` (`0x008D26E0`). |
| `0x11` | `VehicleCollisionEvent` | No | `g_OnVehicleCollisionHook` (`0x00757610`) | `0x33D` / `0x340` | `0x00757B80` (`"vvvvvv ... vvvttbb"`) + tail Vec4/Vec3/u32 | Unpacks `0x2F4` B via `0x00758110`, fires `0x0055FF70` & `PhysicsVehicle_OnCollisionResponse` (`0x00886370`). |
| `0x12` | `VehicleDeformAndPanels` | No | Deform listener `+0x14` (`0x00E2B044`) / `vt+0x40` | `0xA8` / `0xA8` | 2x u32 + `0x0074F810` (`"ddd vt"`) | `0x008D3020` -> `0x008E6180`, 8 detachables `0x008CEB40`, `PhysicsVehicle_SyncDeformationAndDetachables`. |
| `0x13` | `VehicleModelSwap` | No | Recorder `vt+0x44` | `0x0C` / `0x0C` | **MISSING (PC 1.04 bug -> default log!)** | `0x008D8F30` -> `GameVehicle_SwapModel` (`0x008D88E0`). |
| `0x14` | `VehicleSetSiren` | No | Recorder `vt+0x48` (`0x00756330`) | `0x09` / `0x0C` | `&PTR_LAB_00e2a9d8` (2x u32 + u8) | `GameVehicle_SetSiren` (`0x008D2F50`). |
| `0x15` | `VehicleForceOpenPanelsFlag` | No | Recorder `vt+0x4C` (`0x00756330`) | `0x09` / `0x0C` | `&PTR_LAB_00e2a9d8` (2x u32 + u8) | `0x008D2740` (bool `GameVehicle+0x5E9` + `PhysicsVehicle_SetAnimatedPanelState` `0x00877260`). |
| `0x16` | `VehicleSetOccupantModel` | No | Recorder `vt+0x50` | `0x0F` / `0x10` | `0x00757B60` (`"tttsb"`) | `GameVehicle_SetOccupantModel` (`0x008D3540`). |
| `0x17` | `VehicleRestoreSavedOccupant` | No | Recorder `vt+0x54` | `0x0C` / `0x0C` | `0x00757B00` (3x u32) | `GameVehicle_RestoreSavedOccupantModel` (`0x008D3650`). |
| `0x18` | `VehicleUpgradeOccupants` | No | Recorder `vt+0x58` (`0x007562A0`) | `0x08` / `0x08` | `&DAT_00e298b4` (2x u32) | `GameVehicle_UpgradeOccupants` (`0x008D28B0`) + `0x008C4FA0`. |
| `0x19` | **`VehicleDowngradeOccupants`** | No | Recorder `vt+0x5C` (`0x00756330`) | `0x09` / `0x0C` | `&PTR_LAB_00e2a9d8` (2x u32 + u8) | Optional `0x008C5030` + **`GameVehicle_DowngradeOccupants`** (`0x008D54D0`). **Corrects `DSF_RVO_VEHICLE_VISIBILITY`!** |
| `0x1A` | `VehicleSpoolOccupants` | No | Recorder `vt+0x60` (`0x007562A0`) | `0x08` / `0x08` | `&DAT_00e298b4` (2x u32) | `GameVehicle_SpoolOccupants` (`0x008D2900`). |
| `0x1B` | `VehicleUnspoolOccupants` | No | Recorder `vt+0x64` (`0x007562A0`) | `0x08` / `0x08` | `&DAT_00e298b4` (2x u32) | `GameVehicle_UnspoolOccupants` (`0x008D29C0`). |
| `0x1C` | `VehicleSetGunTarget` | No | Recorder `vt+0x68` | `0x1C` / `0x1C` | `0x00757A80` (`&DAT_00e2af10`, 3x u32 + Vec4) | `GameVehicle_SetGunTarget` (`0x008D41E0`, target veh ID + Vec4 aim offset). |

---

## 3. Complete `ReplayPropEventClient` Opcode Table (Client ID `4`, `0x00..0x0B`)

Reconciled across `ReplayPropEventClient_ApplyEvent` (`0x007525A0`), `ReplayPropEventClient_ByteSwapEvent` (`0x00752400`), and `ReplayPropEventClient_RecordAttachRuntimeProp` (`0x00753130`, bound via `PropSystem+0x7B28` -> `0x00E2AC30`).

| Op | Name | Byte-Swap Format (`0x00752400`) | Payload Highlights (relative to `pay = evt+0x10`) | Player Callees (`0x007525A0`) |
|---:|---|---|---|---|
| `0x00` | `PropCreateRuntimeProp` | `"ttvvvtttdssttttbbbbb"` | `+0x04 prop_id`, Vec4s/transform/params `+0x08..+0x68`, bool `+0x68` | `0x0058B710` (`CreateRuntimeProps`), `ReplayPropMap_Register` (`0x0074FDA0`), `PropSystem_SetPropIndestructible(1)`. |
| `0x01` | `PropSmashRuntimeProp` | `&DAT_00e298b4` (default: 2x u32) | `+0x04 prop_id` | `0x007536A0` lookup, clears indestructible (`0`), `0x0058D6B0` (`PropSystem_SmashRuntimeProp`). |
| `0x02` | `PropDeleteRuntimeProp` | `&DAT_00e298b4` (default: 2x u32) | `+0x04 prop_id` | `0x007536A0` lookup, `0x0058E9A0` (`DeleteRuntimeProp`). |
| `0x03` | `PropApplyParticleEffect` | `"ttvtt"` | `+0x04 prop_id`, `+0x08` Vec4, `+0x18 u32`, `+0x1C u32` | `PropSystem_ApplyParticleEffectToProp` (`0x00589600`). |
| `0x04` | `PropUpdateRuntimeProp` | `"ttmvv"` | `+0x04 prop_id`, `+0x08` mat44, linear/angular Vec4s | `0x00588860` (`PropSystem.UpdateRuntimeProp`). |
| `0x05` | `PropAttachRuntimeProp` | `"tttmv"` (`0x5C` B via `0x00753130`) | `+0x04 prop_id`, `+0x08 veh_id`, `+0x0C` mat44, `+0x4C` Vec4 | `ReplayVehicleMap_Find`, `0x0058A140` (`PropSystem.AttachRuntimeProp`). |
| `0x06` | `PropDetachRuntimeProp` | `&DAT_00e2a7c4` (2x u32 + Vec4) | `+0x04 prop_id`, `+0x08` impulse Vec4 | `PropSystem_DetachRuntimeProp_or_DetachRuntimePropWithImpulse` (`0x0058A270`). |
| `0x07` | `PropSetIndestructible_07` | `&DAT_00e2a78c` (3x u32) | `+0x04 prop_id`, `+0x08 bool_u32` | `PropSystem_SetPropIndestructible` (`0x00588A60`). |
| `0x08` | `PropSetIndestructible_08` | `&DAT_00e2a78c` (3x u32) | `+0x04 prop_id`, `+0x08 bool_u32` | `PropSystem_SetPropIndestructible` (`0x00588A60`; shared case with `0x07`). |
| `0x09` | `PropSetBreakThreshold` | `&DAT_00e2a78c` (3x u32) | `+0x04 prop_id`, `+0x08 float/u32 threshold` | `PropSystem_SetPropBreakThreshold` (`0x00588B70`). |
| `0x0A` | `PropDisablePropTypes` | `&DAT_00e2abf8` | `+0x08 u32 arg1`, `+0x0C u32 arg2` | `PropSystem_DisablePropTypes` (`0x0058BB20`). |
| `0x0B` | `PropClearDisablePropTypes` | `&DAT_00e298b4` (default) | *(none)* | `PropSystem_ClearDisablePropTypes` (`0x0058BBA0`). |

---

## 4. Other Replay Event Client Opcode Tables (Clients `6`, `8`, `9`, `10`, `5`)

| Client | ID | Op | Recorder VA | Size | Payload & Trigger |
|---|---:|---:|---|---:|---|
| `ReplayMoodEventClient` | `6` | `0` | `0x00750960` | `0x288` | AddMood (`0x248`B + `0x3C`B; gated `meta+0x1D`, caller `0x004A0400`) |
| `ReplayMoodEventClient` | `6` | `1` | `0x00750A20` | `0x288` | BlendMood (`0x248`B + `0x3C`B; caller `0x004A07F0`) |
| `ReplayMoodEventClient` | `6` | `2` | `0x00750AE0` | `0x24` | RemoveMood (`{op=2, blend_time, char name[25]}`; caller `0x0049F970`) |
| `ReplayMoodEventClient` | `6` | `3` | `0x00750B80` | `0x04` | ClearMoods (`{op=3}`; caller `0x0049F6E0`) |
| `ReplayMoodEventClient` | `6` | `4` | `0x00750BE0` | `0x08` | SetSkyDome (`{op=4, sky_dome_id}`; caller `0x00595A60` `sky.requestSkyDome`) |
| `ReplayPedestrianClient` | `8` | `0` | `0x00751340` | `0x08` | SetDensityMultiplier (`{op=0, float}`; caller `0x0055E1E0`) |
| `ReplayPedestrianClient` | `8` | `1..4` | `0x007513B0..1500` | `0x08` | 4 boolean pedestrian state flags (`{op=1..4, u8}`; callers `0x0055E100/270/0A0/0D0/130`) |
| `ReplaySFXClient` | `9` | `0` | `0x007538F0` | `0x14` | ExplosionPos (`{op=0, Vec4 pos}`; caller `0x00514610` ← `GameVehicle_ExplodeSingle`) |
| `ReplaySFXClient` | `9` | `1` | `0x007539A0` | `0x24` | ScreenFadeTo (`{op=1, Vec4 rgba, p2, p5, p3, p4}`; caller `0x0066AAB0` `transitions.fadeto`) |
| `ReplaySFXClient` | `9` | `2` | `0x00754480` | `0x58` | CreateBlastCloud (`{op=2, id, 0x50B packed 0x00753D40}`; caller `0x0051D170`) |
| `ReplaySFXClient` | `9` | `3` | `0x00753A80` | `0x08` | DestroyBlastCloud (`{op=3, id}`; caller `0x0051D290`) |
| `ReplaySFXClient` | `9` | `4` | `0x00753AF0` | `0x0C` | AttachBlastCloudToVehicle (`{op=4, id, replay_veh_id}`; caller `0x0051D310`) |
| `ReplaySFXClient` | `9` | `5` | `0x00753B80` | `0x08` | StopBlastCloud (`{op=5, id}`; caller `0x0051D3E0`) |
| `ReplaySFXClient` | `9` | `6` | `0x00754510` | `0x58` | UpdateBlastCloud (`{op=6, id, 0x50B packed 0x00753D40}`; caller `0x0051D4B0`) |
| `ReplaySFXClient` | `9` | `7` | `0x00753BF0` | `0x04` | ClearAllBlastClouds (`{op=7}`; caller `0x0051D540`) |
| `ReplaySFXClient` | `9` | `8` | `0x00753C50` | `0x10` | SoundReplace (`{op=8, u32[3]}`; caller `0x00540230` `Sound.Replace`) |
| `ReplaySFXClient` | `9` | `9` | `0x00753CD0` | `0x08` | SoundResetReplace (`{op=9, u32 slot}`; caller `0x00540290` `Sound.ResetReplace`) |
| `ReplayMultiplayerClient` | `10` | `0` | `0x00750F20` | `0x08` | PlayerJoined (`{op=0, u8 slot}` + `0x007459D0`) |
| `ReplayMultiplayerClient` | `10` | `1` | `0x00750FA0` | `0x08` | PlayerLeft (`{op=1, u8 slot}` + `0x007459F0`; caller `0x007873B0`) |
| `ReplayMultiplayerClient` | `10` | `2` | *(swap `0x00750E50`)* | `0x04` | Single-DWORD event swapped with `&DAT_00e298b8` |
| `ReplayMultiplayerClient` | `10` | `3` | `0x00751020` | `0x0C` | PlayerVehicleChange (`{op=3, i32 replay_veh_id, u8 slot}` + `0x00745C20`; callers `0x00493460/4F0`) |
| `ReplayTrafficSpoolerClient` | `5` | `0..3` | *(swap `0x00754BB0`)* | var / `0x08` | Op `0`: `{op=0, count, u32 ids[count]}`; Ops `1..3`: `{op, u32 arg}`. |

---

## 5. Exhaustive 166-Function Summary (`0x0074BD80–0x00757B80`)

| # | VA | RVA | Size | Proposed Name | Client / Module | In/Out | Summary |
|---:|---|---|---:|---|---|---:|---|
| 1 | `0x0074BD80` | `0x34BD80` | 6 | `ReplayFmt_GetSoundReplaceFormat` | GameStateClient (ID 0) | 1/0 | Returns &DAT_00e2a78c (3-DWORD swap format for 0x0CB SoundReplace entry). |
| 2 | `0x0074BD90` | `0x34BD90` | 8 | `PropSystem_GetDisabledPropTypeCount` | GameStateClient (ID 0) | 1/0 | Reads uint8 disabled_prop_type_count at PropSystem+0x148. |
| 3 | `0x0074BDA0` | `0x34BDA0` | 21 | `PropSystem_GetDisabledPropTypeEntry` | GameStateClient (ID 0) | 1/0 | Returns 64-bit disabled prop type entry at PropSystem+0x120 + idx*8. |
| 4 | `0x0074BDC0` | `0x34BDC0` | 21 | `PropSystem_GetPropLinearVelocityThunk` | GameStateClient (ID 0) | 1/1 | Forwards to 0x0058EE00 and returns out_vel (called by 0x0074D9D0). |
| 5 | `0x0074BDE0` | `0x34BDE0` | 6 | `ReplayFmt_GetMoodTailFormat` | GameStateClient (ID 0) | 1/0 | Returns "tttttttss" (0x00E2A790) for Mood layer tail (+0x248). |
| 6 | `0x0074BDF0` | `0x34BDF0` | 74 | `ReplayGameStateFooter_Init` | GameStateClient (ID 0) | 1/0 | Initializes 0x44B ReplayGameStateFooter (-1 sentinels, ped_density=1.0f). |
| 7 | `0x0074BE40` | `0x34BE40` | 6 | `ReplayFmt_GetGameStateFooterFormat` | GameStateClient (ID 0) | 1/0 | Returns "ttttttttttttttttbbbb" (0x00E2A79C) for 0x44B footer. |
| 8 | `0x0074BE50` | `0x34BE50` | 6 | `ReplayFmt_GetVehicleSnapshotHeadFormat` | GameStateClient (ID 0) | 1/0 | Returns "vtttssssssssss" (0x00E2A7B4) for 0x44B vehicle keyframe header. |
| 9 | `0x0074BE60` | `0x34BE60` | 6 | `ReplayFmt_GetVehicleGunTargetFormat` | GameStateClient (ID 0) | 1/0 | Returns &DAT_00e2a7c4 for 0x18B gun-target entry. |
| 10 | `0x0074BE70` | `0x34BE70` | 6 | `ReplayFmt_GetRuntimePropSnapshotFormat` | GameStateClient (ID 0) | 1/0 | Returns "tttcttttttttttttdtss" (0x00E2A7C8) for 0x50B runtime prop snapshot. |
| 11 | `0x0074BE80` | `0x34BE80` | 6 | `ReplayFmt_GetCityPropSnapshotFormat` | GameStateClient (ID 0) | 1/0 | Returns "ss vvv...v" (32 Vec4s, 0x00E2A7E0) for 0x208B city prop snapshot. |
| 12 | `0x0074BE90` | `0x34BE90` | 6 | `ReplayFmt_GetBlastCloudSnapshotFormat` | GameStateClient (ID 0) | 1/0 | Returns "tvvvtttttttbbb" (0x00E2A804) for 0x54B BlastCloud snapshot. |
| 13 | `0x0074BEA0` | `0x34BEA0` | 6 | `ReplayFmt_GetMultiplayerSlotFormat` | GameStateClient (ID 0) | 1/0 | Returns &DAT_00e2a814 for 0x40B multiplayer slot entry. |
| 14 | `0x0074BEB0` | `0x34BEB0` | 34 | `ReplayVehicleSnapshot_InitDeformHead` | GameStateClient (ID 0) | 1/1 | Zeroes 6 DWORDs and calls 0x0089B0B0 for vehicle keyframe snapshot. |
| 15 | `0x0074BEE0` | `0x34BEE0` | 7 | `ReplaySystem_GetMultiplayerState` | GameStateClient (ID 0) | 1/0 | Returns &ReplaySystem+0x12B68 (8-slot multiplayer presence state). |
| 16 | `0x0074BEF0` | `0x34BEF0` | 7 | `ReplaySystem_GetTrafficSpoolerTracker` | GameStateClient (ID 0) | 1/0 | Returns &ReplaySystem+0x438E4 (TrafficSpooler tracker subobject). |
| 17 | `0x0074BF00` | `0x34BF00` | 7 | `ReplaySystem_GetActiveStream` | GameStateClient (ID 0) | 2/0 | Returns ReplaySystem->active_stream (+0x4E58C). |
| 18 | `0x0074BF10` | `0x34BF10` | 7 | `CharacterManagerSubobj_GetPedDensityMultiplier` | GameStateClient (ID 0) | 1/0 | Returns float pedestrian_density_multiplier at +0x22340. |
| 19 | `0x0074BF20` | `0x34BF20` | 7 | `CharacterManagerSubobj_GetPedFlag_22420` | GameStateClient (ID 0) | 1/0 | Returns bool8 pedestrian flag at +0x22420. |
| 20 | `0x0074BF30` | `0x34BF30` | 12 | `SkyManager_GetCurrentSkyDomeId` | GameStateClient (ID 0) | 1/0 | Reads current sky dome ID at SkyManager+0x34 (Engine+0x2C8). |
| 21 | `0x0074BF40` | `0x34BF40` | 71 | `ReplayGameStateClient_Ctor` | GameStateClient (ID 0) | 1/2 | Constructs ReplayGameStateClient (vtable 0x00E2A818, 5.0s timer). |
| 22 | `0x0074BF90` | `0x34BF90` | 28 | `ReplayGameStateClient_Dtor` | GameStateClient (ID 0) | 2/1 | Non-deleting dtor for ReplayGameStateClient (vtable 0x00E2A818). |
| 23 | `0x0074BFB0` | `0x34BFB0` | 24 | `ReplayGameStateClient_ResetKeyframeTimer` | GameStateClient (ID 0) | 0/1 | Arms the 5.0s world keyframe interval timer via 0x00835F30(1). |
| 24 | `0x0074BFD0` | `0x34BFD0` | 808 | `ReplayGameStateClient_ByteSwapKeyframe` | GameStateClient (ID 0) | 0/16 | BE->LE byte-swapper for composite world keyframe (12 sections + footer; bug on disabled-prop count). |
| 25 | `0x0074C300` | `0x34C300` | 19 | `ReplayGameStateClient_IsEndMarkerEvent` | GameStateClient (ID 0) | 1/0 | Returns *(int32_t*)(evt+0x10) == 1 (recording end marker). |
| 26 | `0x0074C320` | `0x34C320` | 4825 | `ReplayGameStateClient_CaptureWorldKeyframe` | GameStateClient (ID 0) | 5/48 | 4,825B master world-state keyframe serializer (13 sections + 0x44B footer). |
| 27 | `0x0074D600` | `0x34D600` | 127 | `ReplayGameStateClient_WriteEndMarker` | GameStateClient (ID 0) | 1/5 | Writes 4-byte Client ID 0 keyframe end marker {type=1}. |
| 28 | `0x0074D680` | `0x34D680` | 845 | `ReplayGameStateClient_ResetWorldForPlayback` | GameStateClient (ID 0) | 0/20 | 845B world reset before playback keyframe (camera, vehicles, props, FX, audio, peds). |
| 29 | `0x0074D9D0` | `0x34D9D0` | 942 | `ReplayPropKeyframeVisitor_OnProp` | GameStateClient (ID 0) | 0/17 | 942B runtime prop visitor: packs 0x50B snapshot (cap 70 / 0x46 props). |
| 30 | `0x0074DD80` | `0x34DD80` | 107 | `ReplayGameStateClient_StepRecord` | GameStateClient (ID 0) | 0/5 | 5.0s timer poll -> CaptureWorldKeyframe + Client 0x0B sync marker. |
| 31 | `0x0074F520` | `0x34F520` | 33 | `ReplayPropMapIter_NullInit` | ReplayPropMap | 1/0 | Initializes end/null iterator (*out_iter = NULL). |
| 32 | `0x0074F550` | `0x34F550` | 19 | `ReplayPropMapIter_Deref` | ReplayPropMap | 1/0 | Returns node+8 (key/value payload) from iterator. |
| 33 | `0x0074F570` | `0x34F570` | 224 | `ReplayPropIdToHandleMap_AllocNode` | ReplayPropMap | 1/1 | Pool-allocates 20B (0x14) forward-map node {next, prev, prop_id, handle64}. |
| 34 | `0x0074F650` | `0x34F650` | 212 | `ReplayPropHandleToIdMap_AllocNode` | ReplayPropMap | 1/1 | Pool-allocates 16B (0x10) reverse-map node {next, prev, handle_lo, prop_id}. |
| 35 | `0x0074F730` | `0x34F730` | 44 | `CopyU32Triple` | ReplayPropMap | 1/0 | Copies 3 DWORDs (12B) into this. |
| 36 | `0x0074F760` | `0x34F760` | 38 | `CopyU32Pair` | ReplayPropMap | 14/0 | Shared 2-DWORD (8B) pair copy helper (14 callers). |
| 37 | `0x0074F790` | `0x34F790` | 18 | `ReplayPropMapIter_NotEqual` | ReplayPropMap | 1/0 | Returns a != b for map iterators. |
| 38 | `0x0074F7B0` | `0x34F7B0` | 31 | `ReplaySwap_GameStateFooter` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x0074BE40 (0x44B footer). |
| 39 | `0x0074F7D0` | `0x34F7D0` | 31 | `ReplaySwap_VehicleSnapshotHead` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x0074BE50 (0x44B vehicle keyframe header). |
| 40 | `0x0074F7F0` | `0x34F7F0` | 31 | `ReplaySwap_VehicleKinematicsSample` | GameStateClient (ID 0) | 2/2 | Swap trampoline -> 0x0074BD60 (0x2CB vehicle kinematics; shared with 0x00755E50). |
| 41 | `0x0074F810` | `0x34F810` | 31 | `ReplaySwap_VehicleDeformationGrid` | GameStateClient (ID 0) | 2/2 | Swap trampoline -> 0x0074BD20 (vehicle deformation grid; shared with 0x00755E50). |
| 42 | `0x0074F830` | `0x34F830` | 31 | `ReplaySwap_VehicleGunTargetEntry` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x0074BE60 (0x18B gun-target entry). |
| 43 | `0x0074F850` | `0x34F850` | 31 | `ReplaySwap_VehicleMapExtraEntry` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x0074BD70 (0x24B vehicle map extra entry). |
| 44 | `0x0074F870` | `0x34F870` | 31 | `ReplaySwap_SoundReplaceEntry` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x0074BD80 (0x0CB SoundReplace entry). |
| 45 | `0x0074F890` | `0x34F890` | 31 | `ReplaySwap_RuntimePropSnapshot` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x0074BE70 (0x50B runtime prop snapshot). |
| 46 | `0x0074F8B0` | `0x34F8B0` | 31 | `ReplaySwap_CityPropSnapshot` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x0074BE80 (0x208B city prop snapshot). |
| 47 | `0x0074F8D0` | `0x34F8D0` | 31 | `ReplaySwap_MoodLayerPrimary` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x004A0FE0 (0x248B primary Mood layer payload). |
| 48 | `0x0074F8F0` | `0x34F8F0` | 31 | `ReplaySwap_MoodLayerTail` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x0074BDE0 (0x3CB Mood layer tail). |
| 49 | `0x0074F910` | `0x34F910` | 31 | `ReplaySwap_MultiplayerSlot` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x0074BEA0 (0x40B multiplayer slot x 8). |
| 50 | `0x0074F930` | `0x34F930` | 31 | `ReplaySwap_BlastCloudSnapshot` | GameStateClient (ID 0) | 1/2 | Swap trampoline -> 0x0074BE90 (0x54B BlastCloud snapshot). |
| 51 | `0x0074F950` | `0x34F950` | 25 | `ReplayPropKeyframeVisitor_Ctor` | GameStateClient (ID 0) | 1/0 | Initializes stack prop visitor (vtable 0x00E2A844, count=0, stream). |
| 52 | `0x0074F970` | `0x34F970` | 44 | `ReplayGameStateClient_ScalarDeletingDtor` | GameStateClient (ID 0) | 0/2 | Scalar deleting dtor for ReplayGameStateClient. |
| 53 | `0x0074F9A0` | `0x34F9A0` | 106 | `ReplayPropHandleToIdMap_Find` | ReplayPropMap | 1/0 | 71-bucket (% 0x47) lookup at +0x46C matching node[2] == handle_lo. |
| 54 | `0x0074FA10` | `0x34FA10` | 31 | `MakeU32Triple` | ReplayPropMap | 1/0 | Packs 3 uint32 values into out[0..2]. |
| 55 | `0x0074FA30` | `0x34FA30` | 25 | `MakeU32Pair` | ReplayPropMap | 1/0 | Packs 2 uint32 values into out[0..1]. |
| 56 | `0x0074FA50` | `0x34FA50` | 76 | `ReplayVec3_TransformHelper` | ReplayPropMap | 0/2 | Copies Vec3 and invokes 0x0040A480 + 0x00420490. |
| 57 | `0x0074FAA0` | `0x34FAA0` | 85 | `ReplayPropMap_FindIdByHandle` | ReplayPropMap | 2/4 | Maps runtime prop handle -> uint32 replay_prop_id (0 on miss). |
| 58 | `0x0074FB00` | `0x34FB00` | 40 | `ReplayCityPropSnapshot_Pack` | GameStateClient (ID 0) | 1/1 | Packs 0x208B destructible city prop snapshot (id + 0x81 DWORDs). |
| 59 | `0x0074FB30` | `0x34FB30` | 306 | `ReplayPropIdToHandleMap_Insert` | ReplayPropMap | 1/3 | Inserts {prop_id, handle64} into 71-bucket forward table (+0x584). |
| 60 | `0x0074FC70` | `0x34FC70` | 297 | `ReplayPropHandleToIdMap_Insert` | ReplayPropMap | 1/2 | Inserts {handle_lo, prop_id} into 71-bucket reverse table (+0x46C). |
| 61 | `0x0074FDA0` | `0x34FDA0` | 128 | `ReplayPropMap_Register` | ReplayPropMap | 1/6 | Registers bidirectional prop handle <-> replay_prop_id mapping. |
| 62 | `0x0074FE20` | `0x34FE20` | 57 | `ReplayFreeCameraClient_Ctor` | FreeCameraClient (ID 7) | 1/2 | Constructs ReplayFreeCameraClient (vtable 0x00E2A8D0, 20 Hz, FOV=pi/2). |
| 63 | `0x0074FE60` | `0x34FE60` | 11 | `ReplayFreeCameraClient_Dtor` | FreeCameraClient (ID 7) | 1/1 | Non-deleting dtor for ReplayFreeCameraClient. |
| 64 | `0x0074FE90` | `0x34FE90` | 154 | `ReplayCameraSample_Unpack` | FreeCameraClient (ID 7) | 1/1 | Unpacks 28B {euler[3], pos[3], fov} -> 40B {pos[3], 0, quat[4], fov, ts}. |
| 65 | `0x0074FF30` | `0x34FF30` | 297 | `ReplayFreeCameraClient_StepPlayback` | FreeCameraClient (ID 7) | 0/5 | Advances Client ID 7 sample list, submits pose pair (0x0073BAE0) + cut flag (0x0073BB10). |
| 66 | `0x007500D0` | `0x3500D0` | 370 | `ReplayFreeCameraClient_RecordSample` | FreeCameraClient (ID 7) | 2/7 | Captures CameraType 8 matrix/FOV -> writes 28B Client ID 7 event. |
| 67 | `0x00750530` | `0x350530` | 43 | `ReplayFreeCameraClient_StepRecord` | FreeCameraClient (ID 7) | 0/2 | 20 Hz poll -> RecordSample when override (+0x3C) == 0.0f. |
| 68 | `0x00750560` | `0x350560` | 109 | `ReplayFreeCameraClient_OnStartOrKeyframe` | FreeCameraClient (ID 7) | 0/5 | Emits live or buffered (+0x20) 28B Client ID 7 sample & resets timer. |
| 69 | `0x00750620` | `0x350620` | 36 | `ReplayFreeCameraClient_ScalarDeletingDtor` | FreeCameraClient (ID 7) | 0/2 | Scalar deleting dtor for ReplayFreeCameraClient. |
| 70 | `0x00750710` | `0x350710` | 77 | `ReplayMoodEventClient_Ctor` | MoodEventClient (ID 6) | 1/2 | Constructs ReplayMoodEventClient; binds MoodMgr+0x57CC & SkyMgr+0x44. |
| 71 | `0x00750760` | `0x350760` | 84 | `ReplayMoodEventClient_Dtor` | MoodEventClient (ID 6) | 2/2 | Unbinds MoodMgr+0x57CC & SkyMgr+0x44; calls base dtor. |
| 72 | `0x00750960` | `0x350960` | 191 | `ReplayMoodEventClient_RecordAddMood` | MoodEventClient (ID 6) | 1/5 | Records Client 6 Opcode 0 (0x288B AddMood, gated on meta+0x1D). |
| 73 | `0x00750A20` | `0x350A20` | 178 | `ReplayMoodEventClient_RecordBlendMood` | MoodEventClient (ID 6) | 1/5 | Records Client 6 Opcode 1 (0x288B BlendMood). |
| 74 | `0x00750AE0` | `0x350AE0` | 147 | `ReplayMoodEventClient_RecordRemoveMood` | MoodEventClient (ID 6) | 1/4 | Records Client 6 Opcode 2 (0x24B RemoveMood by 25-char name). |
| 75 | `0x00750B80` | `0x350B80` | 89 | `ReplayMoodEventClient_RecordClearMoods` | MoodEventClient (ID 6) | 1/3 | Records Client 6 Opcode 3 (0x04B ClearMoods). |
| 76 | `0x00750BE0` | `0x350BE0` | 105 | `ReplayMoodEventClient_RecordSetSkyDome` | MoodEventClient (ID 6) | 1/3 | Records Client 6 Opcode 4 (0x08B SetSkyDome; caller sky.requestSkyDome). |
| 77 | `0x00750C50` | `0x350C50` | 30 | `ReplayMoodEventClient_ScalarDeletingDtor` | MoodEventClient (ID 6) | 0/2 | Scalar deleting dtor for ReplayMoodEventClient. |
| 78 | `0x00750C70` | `0x350C70` | 77 | `ReplayMultiplayerClient_Ctor` | MultiplayerClient (ID 10) | 1/2 | Constructs ReplayMultiplayerClient; binds net_ctrl+0xD8 & slot_0x660+0x20. |
| 79 | `0x00750CC0` | `0x350CC0` | 97 | `ReplayMultiplayerClient_Dtor` | MultiplayerClient (ID 10) | 2/2 | Unbinds net_ctrl+0xD8 & slot_0x660+0x20; calls base dtor. |
| 80 | `0x00750E50` | `0x350E50` | 178 | `ReplayMultiplayerClient_ByteSwapEvent` | MultiplayerClient (ID 10) | 0/4 | BE->LE byte-swapper for Client 10 opcodes 0..3. |
| 81 | `0x00750F20` | `0x350F20` | 121 | `ReplayMultiplayerClient_RecordPlayerJoined` | MultiplayerClient (ID 10) | 0/4 | Marks slot active (0x007459D0) & records Client 10 Opcode 0 (0x08B). |
| 82 | `0x00750FA0` | `0x350FA0` | 121 | `ReplayMultiplayerClient_RecordPlayerLeft` | MultiplayerClient (ID 10) | 1/4 | Clears slot active (0x007459F0) & records Client 10 Opcode 1 (0x08B). |
| 83 | `0x00751020` | `0x351020` | 163 | `ReplayMultiplayerClient_RecordPlayerVehicleChange` | MultiplayerClient (ID 10) | 2/5 | Updates slot vehicle (0x00745C20) & records Client 10 Opcode 3 (0x0CB). |
| 84 | `0x007510D0` | `0x3510D0` | 30 | `ReplayMultiplayerClient_ScalarDeletingDtor` | MultiplayerClient (ID 10) | 0/2 | Scalar deleting dtor for ReplayMultiplayerClient. |
| 85 | `0x007510F0` | `0x3510F0` | 54 | `ReplayPedestrianClient_Ctor` | PedestrianClient (ID 8) | 1/3 | Constructs ReplayPedestrianClient; binds CharMgrSubobj+0x22424. |
| 86 | `0x00751130` | `0x351130` | 95 | `ReplayPedestrianClient_Dtor` | PedestrianClient (ID 8) | 2/3 | Unbinds CharMgrSubobj+0x22424; calls base dtor. |
| 87 | `0x00751340` | `0x351340` | 107 | `ReplayPedestrianClient_RecordSetDensityMultiplier` | PedestrianClient (ID 8) | 1/3 | Records Client 8 Opcode 0 (0x08B float density multiplier). |
| 88 | `0x007513B0` | `0x3513B0` | 107 | `ReplayPedestrianClient_RecordSetBoolFlag1` | PedestrianClient (ID 8) | 1/3 | Records Client 8 Opcode 1 (0x08B bool flag from 0x0055E100). |
| 89 | `0x00751420` | `0x351420` | 107 | `ReplayPedestrianClient_RecordSetBoolFlag2` | PedestrianClient (ID 8) | 1/3 | Records Client 8 Opcode 2 (0x08B bool flag from 0x0055E270). |
| 90 | `0x00751490` | `0x351490` | 107 | `ReplayPedestrianClient_RecordSetBoolFlag3` | PedestrianClient (ID 8) | 2/3 | Records Client 8 Opcode 3 (0x08B bool flag from 0x0055E0A0/D0). |
| 91 | `0x00751500` | `0x351500` | 107 | `ReplayPedestrianClient_RecordSetBoolFlag4` | PedestrianClient (ID 8) | 1/3 | Records Client 8 Opcode 4 (0x08B bool flag from 0x0055E130). |
| 92 | `0x00751570` | `0x351570` | 30 | `ReplayPedestrianClient_ScalarDeletingDtor` | PedestrianClient (ID 8) | 0/2 | Scalar deleting dtor for ReplayPedestrianClient. |
| 93 | `0x00751590` | `0x351590` | 51 | `ReplayPlayerClient_Ctor` | PlayerClient (ID 2) | 1/2 | Constructs ReplayPlayerClient (vtable 0x00E2AB20, 20 Hz, veh=-1, Zap=0). |
| 94 | `0x007515D0` | `0x3515D0` | 11 | `ReplayPlayerClient_Dtor` | PlayerClient (ID 2) | 1/1 | Non-deleting dtor for ReplayPlayerClient. |
| 95 | `0x007515E0` | `0x3515E0` | 22 | `ReplayPlayerClient_Reset` | PlayerClient (ID 2) | 0/1 | Resets 20 Hz timer and sets tracked_player_vehicle_id = -1. |
| 96 | `0x00751640` | `0x351640` | 154 | `ReplayPlayerCameraSample_Unpack` | PlayerClient (ID 2) | 1/1 | Unpacks 28B camera head of 48B player sample -> 40B pose (Euler->quat). |
| 97 | `0x00751870` | `0x351870` | 240 | `ReplayPlayerClient_IsZapActive` | PlayerClient (ID 2) | 1/2 | Returns 1 if nearest player sample has cur/req ZapLevel != ZapLevel_Zero. |
| 98 | `0x00751960` | `0x351960` | 209 | `ReplayPlayerClient_GetSampleCameraScale` | PlayerClient (ID 2) | 1/2 | Returns float at nearest_sample+0x30 (default 1.0f). |
| 99 | `0x00751A40` | `0x351A40` | 865 | `ReplayPlayerClient_RecordSample` | PlayerClient (ID 2) | 1/13 | 865B: captures 48B (0x30) Client ID 2 player camera + Zap state sample. |
| 100 | `0x00751DB0` | `0x351DB0` | 401 | `ReplayPlayerClient_ApplyZapLevelTransition` | PlayerClient (ID 2) | 1/9 | 401B: applies Zap level mood, post-FX, audio ambience & HUD state on playback. |
| 101 | `0x00751FF0` | `0x351FF0` | 20 | `ReplayPlayerClient_OnStartOrKeyframe` | PlayerClient (ID 2) | 0/2 | Calls RecordSample (0x00751A40) and resets 20 Hz timer. |
| 102 | `0x00752010` | `0x352010` | 598 | `ReplayPlayerClient_StepPlayback` | PlayerClient (ID 2) | 0/6 | 598B: advances Client 2 sample cursor, applies Zap transitions & camera pair. |
| 103 | `0x007523B0` | `0x3523B0` | 9 | `ReplayPlayerClient_HasNoSamples` | PlayerClient (ID 2) | 1/0 | Returns current_sample_node (+0x04) == NULL. |
| 104 | `0x007523C0` | `0x3523C0` | 36 | `ReplayPlayerClient_ScalarDeletingDtor` | PlayerClient (ID 2) | 0/2 | Scalar deleting dtor for ReplayPlayerClient. |
| 105 | `0x00752400` | `0x352400` | 212 | `ReplayPropEventClient_ByteSwapEvent` | PropEventClient (ID 4) | 0/2 | BE->LE byte-swapper for all 12 ReplayPropEventClient opcodes (0x00..0x0B). |
| 106 | `0x00752500` | `0x352500` | 66 | `ReplayPropEventClient_Ctor` | PropEventClient (ID 4) | 1/2 | Constructs ReplayPropEventClient; binds sub-vtable 0x00E2AC30 to PropSystem+0x7B28. |
| 107 | `0x00752550` | `0x352550` | 77 | `ReplayPropEventClient_Dtor` | PropEventClient (ID 4) | 2/2 | Unbinds PropSystem+0x7B28; calls base dtor. |
| 108 | `0x007525A0` | `0x3525A0` | 1347 | `ReplayPropEventClient_ApplyEvent` | PropEventClient (ID 4) | 0/23 | 1,347B complete 12-opcode (0x00..0x0B) ReplayPropEventClient player. |
| 109 | `0x00752B20` | `0x352B20` | 64 | `ReplayPropEventClient_WriteEvent` | PropEventClient (ID 4) | 1/3 | Writes Client ID 4 keyframe=1 event via ReplayStream_WriteEvent. |
| 110 | `0x00753130` | `0x353130` | 256 | `ReplayPropEventClient_RecordAttachRuntimeProp` | PropEventClient (ID 4) | 0/4 | Records Client 4 Opcode 5 (0x5CB AttachRuntimeProp: op, prop_id, veh_id, mat44, vec4). |
| 111 | `0x007534B0` | `0x3534B0` | 168 | `ReplayPropIdToHandleMap_EraseNode` | ReplayPropMap | 1/0 | Unlinks 20B node from 71-bucket forward table & returns to pool free list. |
| 112 | `0x00753560` | `0x353560` | 168 | `ReplayPropHandleToIdMap_EraseNode` | ReplayPropMap | 1/0 | Unlinks 16B node from 71-bucket reverse table & returns to pool free list. |
| 113 | `0x00753610` | `0x353610` | 138 | `ReplayPropMap_UnregisterById` | ReplayPropMap | 0/2 | Erases replay_prop_id from both forward and reverse ReplayPropMap tables. |
| 114 | `0x007536A0` | `0x3536A0` | 93 | `ReplayPropMap_FindHandleById` | ReplayPropMap | 1/0 | Resolves replay_prop_id -> 64-bit prop handle ({DAT_01224064, DAT_01224068} on miss). |
| 115 | `0x00753710` | `0x353710` | 30 | `ReplayPropEventClient_ScalarDeletingDtor` | PropEventClient (ID 4) | 0/2 | Scalar deleting dtor for ReplayPropEventClient. |
| 116 | `0x00753730` | `0x353730` | 49 | `ReplaySFXClient_Ctor` | SFXClient (ID 9) | 1/2 | Constructs ReplaySFXClient; binds Engine+0x320 + 0xA0. |
| 117 | `0x00753770` | `0x353770` | 60 | `ReplaySFXClient_Dtor` | SFXClient (ID 9) | 1/2 | Unbinds Engine+0x320 + 0xA0; calls base dtor. |
| 118 | `0x007538F0` | `0x3538F0` | 176 | `ReplaySFXClient_RecordExplosionPos` | SFXClient (ID 9) | 1/3 | Records Client 9 Opcode 0 (0x14B ExplosionPos; caller 0x00514610). |
| 119 | `0x007539A0` | `0x3539A0` | 220 | `ReplaySFXClient_RecordScreenFadeTo` | SFXClient (ID 9) | 1/3 | Records Client 9 Opcode 1 (0x24B transitions.fadeto; caller 0x0066AAB0). |
| 120 | `0x00753A80` | `0x353A80` | 103 | `ReplaySFXClient_RecordDestroyBlastCloud` | SFXClient (ID 9) | 1/3 | Records Client 9 Opcode 3 (0x08B DestroyBlastCloud; caller 0x0051D290). |
| 121 | `0x00753AF0` | `0x353AF0` | 133 | `ReplaySFXClient_RecordAttachBlastCloudToVehicle` | SFXClient (ID 9) | 1/4 | Records Client 9 Opcode 4 (0x0CB AttachBlastCloudToVehicle; caller 0x0051D310). |
| 122 | `0x00753B80` | `0x353B80` | 103 | `ReplaySFXClient_RecordStopBlastCloud` | SFXClient (ID 9) | 1/3 | Records Client 9 Opcode 5 (0x08B StopBlastCloud; caller 0x0051D3E0). |
| 123 | `0x00753BF0` | `0x353BF0` | 89 | `ReplaySFXClient_RecordClearAllBlastClouds` | SFXClient (ID 9) | 1/3 | Records Client 9 Opcode 7 (0x04B ClearAllBlastClouds; caller 0x0051D540). |
| 124 | `0x00753C50` | `0x353C50` | 119 | `ReplaySFXClient_RecordSoundReplace` | SFXClient (ID 9) | 1/3 | Records Client 9 Opcode 8 (0x10B Sound.Replace; caller 0x00540230). |
| 125 | `0x00753CD0` | `0x353CD0` | 103 | `ReplaySFXClient_RecordSoundResetReplace` | SFXClient (ID 9) | 1/3 | Records Client 9 Opcode 9 (0x08B Sound.ResetReplace; caller 0x00540290). |
| 126 | `0x00753D40` | `0x353D40` | 251 | `ReplayBlastCloudDesc_Pack` | SFXClient (ID 9) | 3/2 | Packs live BlastCloud descriptor -> 0x50B wire format (GameVehicle* -> replay_id). |
| 127 | `0x00753E40` | `0x353E40` | 370 | `ReplayBlastCloudDesc_UnpackFull` | SFXClient (ID 9) | 0/2 | Unpacks 0x50B BlastCloud descriptor -> live runtime struct (replay_id -> GameVehicle*). |
| 128 | `0x00753FC0` | `0x353FC0` | 411 | `ReplayBlastCloudDesc_UnpackWithDirtyMask` | SFXClient (ID 9) | 0/2 | Unpacks 0x50B BlastCloud descriptor -> update struct with 13 dirty flags (+0x4F..+0x5B=1). |
| 129 | `0x00754480` | `0x354480` | 144 | `ReplaySFXClient_RecordCreateBlastCloud` | SFXClient (ID 9) | 1/4 | Records Client 9 Opcode 2 (0x58B CreateBlastCloud; caller 0x0051D170). |
| 130 | `0x00754510` | `0x354510` | 144 | `ReplaySFXClient_RecordUpdateBlastCloud` | SFXClient (ID 9) | 1/4 | Records Client 9 Opcode 6 (0x58B UpdateBlastCloud; caller 0x0051D4B0). |
| 131 | `0x007545A0` | `0x3545A0` | 81 | `ReplaySFXClient_ScalarDeletingDtor` | SFXClient (ID 9) | 0/3 | Scalar deleting dtor for ReplaySFXClient. |
| 132 | `0x00754600` | `0x354600` | 36 | `ReplaySpoolCentreClient_Ctor` | SpoolCentreClient (ID 3) | 1/2 | Constructs ReplaySpoolCentreClient (vtable 0x00E2ADAC, 4 Hz timer). |
| 133 | `0x00754630` | `0x354630` | 11 | `ReplaySpoolCentreClient_Dtor` | SpoolCentreClient (ID 3) | 1/1 | Non-deleting dtor for ReplaySpoolCentreClient. |
| 134 | `0x00754650` | `0x354650` | 41 | `ReplaySpoolCentreClient_ByteSwapSample` | SpoolCentreClient (ID 3) | 0/2 | BE->LE swaps count (+0x20) and count x 8B (x,z) spool centre pairs. |
| 135 | `0x00754680` | `0x354680` | 588 | `ReplaySpoolCentreClient_StepPlayback` | SpoolCentreClient (ID 3) | 0/8 | 588B: linearly interpolates up to 2 spool centres & syncs spoolsystem. |
| 136 | `0x007548E0` | `0x3548E0` | 169 | `ReplaySpoolCentreClient_RecordSample` | SpoolCentreClient (ID 3) | 2/5 | Captures up to 2 spool centre (x,z) pairs -> writes 0x18B Client 3 sample. |
| 137 | `0x00754990` | `0x354990` | 25 | `ReplaySpoolCentreClient_StepRecord` | SpoolCentreClient (ID 3) | 0/2 | 4 Hz timer poll -> RecordSample (0x007548E0). |
| 138 | `0x007549B0` | `0x3549B0` | 20 | `ReplaySpoolCentreClient_OnStartOrKeyframe` | SpoolCentreClient (ID 3) | 0/2 | Emits immediate spool centre sample & resets 4 Hz timer. |
| 139 | `0x007549F0` | `0x3549F0` | 36 | `ReplaySpoolCentreClient_ScalarDeletingDtor` | SpoolCentreClient (ID 3) | 0/2 | Scalar deleting dtor for ReplaySpoolCentreClient. |
| 140 | `0x00754A20` | `0x354A20` | 32 | `ReplayTrafficSpoolerClient_Ctor` | TrafficSpoolerClient (ID 5) | 1/1 | Constructs ReplayTrafficSpoolerClient (vtables 0x00E2AE2C / 0x00E2AE18). |
| 141 | `0x00754A40` | `0x354A40` | 77 | `ReplayTrafficSpoolerClient_Dtor` | TrafficSpoolerClient (ID 5) | 2/2 | Unbinds ReplaySystem+0x438E8; calls base dtor. |
| 142 | `0x00754A90` | `0x354A90` | 45 | `ReplayTrafficSpoolerClient_BindToReplaySystem` | TrafficSpoolerClient (ID 5) | 1/1 | Stores this+0x08 into ReplaySystem+0x438E8 (called by 0x007385C0). |
| 143 | `0x00754BB0` | `0x354BB0` | 179 | `ReplayTrafficSpoolerClient_ByteSwapEvent` | TrafficSpoolerClient (ID 5) | 0/4 | BE->LE byte-swapper for Client 5 opcodes 0 (var-len) and 1..3. |
| 144 | `0x00754E70` | `0x354E70` | 30 | `ReplayTrafficSpoolerClient_ScalarDeletingDtor` | TrafficSpoolerClient (ID 5) | 0/2 | Scalar deleting dtor for ReplayTrafficSpoolerClient. |
| 145 | `0x00754E90` | `0x354E90` | 223 | `ReplayCollisionSubstruct_Copy48B` | Utility | 1/0 | Copies 12 DWORDs (48B = 3 Vec4s) for collision packer 0x00757CD0. |
| 146 | `0x00754F70` | `0x354F70` | 73 | `PerfTimer_SecondsToQpcTicks` | Utility | 1/2 | Lazy-inits g_QpcFreqFloat (QPF) & converts float seconds to int64 QPC ticks. |
| 147 | `0x00755140` | `0x355140` | 3122 | `ReplayVehicleEventClient_ApplyEvent` | VehicleEventClient (ID 1) | 0/48 | 3,122B master 28-active-opcode player (0x00..0x1C minus 0x06); resolves 0x02/0x05/0x09/0x0B/0x19! |
| 148 | `0x00755E50` | `0x355E50` | 722 | `ReplayVehicleEventClient_ByteSwapEvent` | VehicleEventClient (ID 1) | 0/16 | 722B BE->LE swapper for kinematics (0x2CB) & 27 opcodes (authentic PC 1.04 bug: omits case 0x13!). |
| 149 | `0x007561F0` | `0x3561F0` | 165 | `ReplayVehicleEventClient_RecordKinematicsFrame` | VehicleEventClient (ID 1) | 1/5 | Snapshots up to 768 x 0x2CB vehicle kinematics via 0x0074A430 -> Client 1 non-keyframe. |
| 150 | `0x007562A0` | `0x3562A0` | 137 | `ReplayVehicleEventClient_WriteSimpleVehicleEvent` | VehicleEventClient (ID 1) | 0/4 | Shared 0-arg recorder writing 8B {opcode, veh_id} (Client 1 keyframe). |
| 151 | `0x00756330` | `0x356330` | 145 | `ReplayVehicleEventClient_WriteBoolVehicleEvent` | VehicleEventClient (ID 1) | 0/4 | Shared 1-bool recorder writing 12B {opcode, veh_id, u8 flag} (Client 1 keyframe). |
| 152 | `0x007563D0` | `0x3563D0` | 64 | `ReplayVehicleEventClient_WriteRawEvent` | VehicleEventClient (ID 1) | 1/3 | Writes Client ID 1 keyframe=1 event via ReplayStream_WriteEvent. |
| 153 | `0x007565C0` | `0x3565C0` | 263 | `ReplayVehicleEventClient_Ctor` | VehicleEventClient (ID 1) | 1/6 | Installs 5 vtables, registers 4 listeners, binds VehicleMgr+0x89B0 & g_OnVehicleCollisionHook. |
| 154 | `0x007566D0` | `0x3566D0` | 251 | `ReplayVehicleEventClient_Dtor` | VehicleEventClient (ID 1) | 2/5 | Unregisters all 4 listeners, clears VehicleMgr+0x89B0 & collision hook. |
| 155 | `0x00756840` | `0x356840` | 20 | `ReplayVehicleEventClient_OnStartOrKeyframe` | VehicleEventClient (ID 1) | 0/2 | Emits immediate kinematics frame (0x007561F0) & resets 10 Hz timer. |
| 156 | `0x00757610` | `0x357610` | 1103 | `ReplayVehicleEventClient_RecordCollisionEvent` | VehicleEventClient (ID 1) | 0/8 | 1,103B Opcode 0x11 recorder & playback gate (||v||^2>=25.0f -> 0x340B payload). |
| 157 | `0x00757A60` | `0x357A60` | 29 | `ReplaySwap_VehOpcode02_SetTrail` | VehicleEventClient (ID 1) | 1/1 | Swaps Opcode 0x02 SetTrail ("ttvtttb", 0x00E2AF08). |
| 158 | `0x00757A80` | `0x357A80` | 29 | `ReplaySwap_VehOpcode05_1C_U32Vec4` | VehicleEventClient (ID 1) | 1/1 | Swaps Opcodes 0x05 SetTrailColour & 0x1C SetGunTarget (&DAT_00e2af10, 0x1CB). |
| 159 | `0x00757AA0` | `0x357AA0` | 29 | `ReplaySwap_VehOpcode07_ApplyDamage` | VehicleEventClient (ID 1) | 1/1 | Swaps Opcode 0x07 ApplyDamage ("tttttt", 0x18B). |
| 160 | `0x00757AC0` | `0x357AC0` | 29 | `ReplaySwap_VehOpcode09_ForceOpenPanels` | VehicleEventClient (ID 1) | 1/1 | Swaps Opcode 0x09 ForceOpenPanels/SetPanelState ("tttttb", 0x15B). |
| 161 | `0x00757AE0` | `0x357AE0` | 29 | `ReplaySwap_VehOpcode0B_ZapFlash` | VehicleEventClient (ID 1) | 1/1 | Swaps Opcode 0x0B ZapFlash ("ttvssss", 0x20B). |
| 162 | `0x00757B00` | `0x357B00` | 29 | `ReplaySwap_VehOpcode_3Dwords` | VehicleEventClient (ID 1) | 1/1 | Swaps 3-DWORD opcodes 0x00 head, 0x03, 0x0D, 0x0F, 0x17 (&DAT_00e2a78c). |
| 163 | `0x00757B20` | `0x357B20` | 29 | `ReplaySwap_VehOpcode0E_FlashColour` | VehicleEventClient (ID 1) | 1/1 | Swaps Opcode 0x0E SetFlashColour (&DAT_00e2af30, 0x1CB). |
| 164 | `0x00757B40` | `0x357B40` | 29 | `ReplaySwap_VehOpcode10_Softness` | VehicleEventClient (ID 1) | 1/1 | Swaps Opcode 0x10 SetSoftness (&DAT_00e2af38, 0x10B). |
| 165 | `0x00757B60` | `0x357B60` | 29 | `ReplaySwap_VehOpcode16_SetOccupantModel` | VehicleEventClient (ID 1) | 1/1 | Swaps Opcode 0x16 SetOccupantModel ("tttsb", 0x0FB). |
| 166 | `0x00757B80` | `0x357B80` | 29 | `ReplaySwap_VehOpcode11_CollisionBody` | VehicleEventClient (ID 1) | 1/1 | Swaps Opcode 0x11 collision body ("vvvvvv v...ttt v...ttt vvvttbb", 0x2F4B). |

