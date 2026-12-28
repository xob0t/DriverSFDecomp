# Phase 3 (P4) — Persistence, Replay & Resource Ownership Deep Dive

**Target:** `Driver.exe` PC 1.04 (`pc-1.04`)  
**Typed Header:** [ReplayAndProfile.h](../types/include/ReplayAndProfile.h)  
**Primary Evidence:** Bounded Ghidra decompilation slice (`work/slices/p4_replay_persist.c`, 24 functions) + `bindings/lua.jsonl` (`ReplaySystem`, `ProfileSettings`, `spoolsystem`).  
*(Visual post-process film effects in `driver-sf-mods/research/replay-film.md` and spool caps in `driversf-forza/research/spool-limits.md` are linked rather than duplicated.)*

---

## 1. Native Replay Engine (`Replay::System` @ `Engine + 0x22C`)

Beyond the Film Director post-process shaders, Driver: San Francisco runs a full event-sourced deterministic replay stream engine hosted at **`Engine + 0x22C`** (size `>= 0x4EA18` bytes):

### 1.1 Replay Mode State Machine (`ReplaySystem_SetMode` @ `0x0073AA90`)
Field `ReplaySystem + 0x4E588` holds `dsf_ReplayMode`:
- `0` — `DSF_REPLAY_IDLE`
- `1` — `DSF_REPLAY_RECORDING`: opens live ring/file stream `HDD:<profile>/replays/dng.replay` (`0x007399E0`) with an `0x80000` (512 KB) write buffer, stamps format version **`0x25` (37)** at `stream+0x10`, notifies every registered `ReplayEventClient` in the intrusive list at `+0x4E580` (`vtable+0x18`, `vtable+0x0C`), and supports nested pause refcounting at `+0x4E9E0` (`PauseRecording`/`UnPauseRecording` @ `0x0073A720`).
- `2` — `DSF_REPLAY_PLAYBACK`: opens an input stream via `ReplaySystem_OpenStream` (`0x007393E0`), validates `header->version == 0x25` and `header->seek_point_count != 0`, suppresses live simulation recording in `Simulation_Tick120Hz` (`0x00538270`), and replays timestamped events to all `ReplayEventClient` listeners.
- `3` — `DSF_REPLAY_SAVING`: **cannot be entered directly** (`"ReplaySystem: Cannot set Mode_Saving directly."`); entered exclusively via `ReplaySystem_Save` (`0x0073AE00`), which freezes simulation (`Sim_SetSpeed(0.0f)`), trims between seek points `+0x4EA08` and `+0x4EA0C`, and re-encodes into either RAM save buffer (`kSaveBufferSize = 0x280000` = 2.5 MB, refcounted at `+0x4E9B8`) or `HDD:<profile>/replays/saved.replay`.

### 1.2 Storage Backends (`OpenStream` @ `0x007393E0`)
| `storage` enum | Path / Buffer | Notes |
|---:|---|---|
| `0` / `1` | In-memory buffer (`+0x4E9B8 + 4`, `0x280000` B) | Half/full streaming buffer (`0x80000` B) |
| `2` | `HDD:<profile>/replays/dng.replay` | Continuous live gameplay recording |
| `3` | Custom file loaded into RAM buffer (`<= 0x280000` B) | Validated against `kSaveBufferSize` |
| `4` | `HDD:<profile>/replays/loaded.replay` (save: `saved.replay`) | Film Director saved clip |

### 1.3 Vehicle Event Playback (`ReplayVehicleEventClient::ApplyEvent` @ `0x00755140`)
Dispatches ~29 event opcodes (`0x00..0x1C`) resolving replay vehicle IDs to live `dsf_GameVehicle*` via `0x00749980`:
- `0x11`: Vehicle-to-vehicle/world collision impulse + particle/audio trigger (`0x00871C30`, `0x0055FF70`, `0x00886370`)
- `0x12`: Mesh deformation & detachable panels (`0x008E6180`, 8-part loop `0x008CE9C0`/`0x008CEB40`, `0x0087D1F0`)
- `0x13`: Vehicle model swap (`0x008D8F30`)
- `0x14`: Emergency lights/siren toggle (`0x008D2F50`)
- `0x15`..`0x1B`: Horn, occupant/part state, damage/wheel state, visibility
- `0x1C`: Tractor/trailer coupling (`0x008D41E0`)

---

## 2. Profile & Save Persistence (`ProfileManager` @ `Engine + 0x36C`)

1. **Save Directory Resolution (`ProfileManager_ResolveSaveDir` @ `0x00505020`)**:
   - On Windows Vista+ (`dwMajorVersion > 5`), dynamically resolves `SHGetKnownFolderIDList` from `shell32.dll` (falling back to `SHGetSpecialFolderPathA(..., CSIDL_PERSONAL=5)` or `Engine+0x1C` vtable `+0x2C`).
   - Ensures directory hierarchy `<Documents>\Ubisoft\Driver San Francisco\` exists via `CreateDirectoryA`.
2. **Binary Profile Blob Layout (`size = 0x4CF8` = 19,704 bytes)**:
   - **Active in-memory profile data**: `ProfileManager + 0x00A4` (`0x4CF8` bytes)
   - **Staging load buffer**: `ProfileManager + 0x4D9C` (`0x4CF8` bytes)
   - **Format version header**: `ProfileManager + 0x9A8C` (must equal **`1`**, else displays `MessageBoxA("Invalid Profile version %d. Version %d required.")` in `0x00505A10`)
   - **Flags**: `+0x00A0` (`is_initialized`), `+0x9BEE` (`is_loaded_from_disk`), `+0x9BF0` (`dirty_or_pending`)
   - **Freedrive stats updated by native Felony**: `+0x2628` (total wrecks/events passed to `0x00509720`), `+0x2630` (chases escaped), `+0x2634` (chase wrecks), `+0x2640` (getaway wrecks).
3. **Lifecycle Callbacks**:
   - **New profile (`0x00504C60`)**: copies default `0x4CF8`-byte template from `0x00507500` → `+0xA4`, invokes Lua `initialiseProfileData`, flushes via `0x005048C0`.
   - **Load profile (`0x00505A10`)**: validates version `== 1`, `memcpy(+0xA4, +0x4D9C, 0x4CF8)`, sets `+0x9BEE = 1`, invokes Lua `profileLoadedCallback`, applies input/user settings (`0x00851620`).
   - **ClearProgression (`0x00508760`)** & **ClearStatistics (`0x0050A790`)**: directly exposed as `ProfileSettings.ClearProgression` (`0x00679F20`) and `ProfileSettings.ClearStatistics` (`0x00679F70`), initializing fixed-capacity `{uint32_t id = 0xFFFFFFFF, uint32_t value = 0}` progression lookup tables (304 + 10 + 30 + 180 + 80 + 100 + 130 entries) and 500-entry statistics maps!

---

## 3. Resource Ownership & Spooler Integration

- **`Engine + 0x778` (`VehicleSpecManager*`)**: Owns immutable `VehicleSpec` templates keyed by `model_id`; queried by `GameVehicle::SwapModel` (`0x008D88E0`) via vtable `+0x14`.
- **`TrafficSpooler` (`0x005A7860` request / `0x005A78D0` release)**: Reference-counts loaded vehicle model packages; `GameVehicle::Deactivate` (`0x008D4B50`) guarantees every deactivated vehicle releases its `model_id` (`+0x5AC`) token.
- **`spoolsystem` (`0x0059C620..0x0059F4A0`)**: Manages per-player spool centers (`0` and `1`), attachment handles, and streaming radius (`0x0059F2A0`), dynamically expanded by Shift (`0x007C4480` writes per-level radius from `PlayerZapController + level*0x54 + 0xB88`) and snapshotted/restored across cutscenes (`0x00825320`).
---

<!-- WAVE2_ADDENDUM -->
# Wave 2c (P4) Deep Addendum — Replay Stream v0x25 Codec & `0x4CF8`-Byte Profile Blob Specification

**Target:** `Driver.exe` (Driver: San Francisco PC 1.04)  
**Primary Evidence:** `work/wave2/p4_deep.c` (22 functions), cross-referenced with `work/slices/p4_replay_persist.c`, [ReplayAndProfile.h](../types/include/ReplayAndProfile.h), [GameVehicle.h](../types/include/GameVehicle.h), and [p4-persistence-replay-resources.md](p4-persistence-replay-resources.md).  
**Structured Output:** `work/wave2/p4_findings.json`

---

## 0. Critical Corrections to Prior Function Attributions

Analysis of all 22 functions in `work/wave2/p4_deep.c` revealed **4 misattributed addresses** in the initial P4 shortlist:

| VA | Prior Tentative Name | Verified Role & Name | Key Proof |
|---|---|---|---|
| `0x00503B50` | `Profile_ReadFile` | **`ProfileBlob_ValidateSentinels`** | Pure in-memory validator (0 callees): checks that all **10 sentinel DWORDs** in the `0x4CF8`-byte profile blob equal **`0x278A106F`**. No file I/O, no CRC/XOR/hash. |
| `0x005047F0` | `Profile_ChecksumOrVersion` | **`ProfileManager_ResolveInputDeviceType`** | Validates saved controller type (`1`/`2`) against live connected device counters `Engine->inputMgr+0x656` (type 1) and `+0x654` (type 2), falling back `1 -> 2 -> 0`. |
| `0x005048C0` | `Profile_PostLoad` / `controller_disableRumble` | **`ProfileManager_ApplySettingsToEngine`** | Applies active `ProfileBlob` (`+0xA4`) video (`+0x04/+0x08`), 4 audio volumes (`+0x14..+0x17`, `*0.01f`), and 2x `0x40`-byte controller/rumble slots (`+0x24/+0x64`) to engine subsystems. Called on init, load, and `controller.disableRumble`. |
| `0x0050BE10` | `ProfileSerializer` | **`VehicleLightFlareRenderer_SubmitBillboard`** | **Unrelated to Profile.** Called by `0x008E68E0` (vehicle lights, adjacent to `0x0050B200 DumpDRLFlareData`). Does SIMD facing/frustum culling, depth-quantized 128-entry sorting at `this+0x5158..0x5256`, and emits `0xA0`-byte billboard quads via `0x00866A10`. |

---

## 1. Replay Stream v0x25 Wire Format & ZLib Codec

### 1.1 High-Level Container Layout
Every Driver: San Francisco replay file (`dng.replay`, `loaded.replay`, `saved.replay`, or in-RAM `0x280000`-byte save buffer) consists of:
1. **Bytes `0x0000..0x7FFF` (`0x8000` = 32,768 bytes) — Always-Uncompressed Header Page**
   - Even when a stream is ZLib-compressed (`ReplayMemStream` with `is_compressed = 1`, used for `storage == 1` and `storage == 3`), the first `0x8000` bytes are stored **uncompressed** (`ReplayMemStream_Init` @ `0x00745850` starts scanning compressed block headers at `uVar3 = 0x8000` and initializes `logical_uncompressed_size = 0x8000`).
2. **Bytes `0x8000..EOF` — Event Stream Data**
   - **Uncompressed streams** (`dng.replay`, `loaded.replay`, `saved.replay`, `storage == 0`): Raw `0x8000`-byte pages containing packed **Event Records** (`0x10`-byte envelope + payload) up to `header.valid_stream_end_offset`. On close (`0x00746E00`), any trailing bytes of the final `0x8000` page past `valid_stream_end_offset` are zero-padded. Live `dng.replay` streams can wrap back to offset `0x8000` once backend capacity is reached.
   - **Compressed streams** (`storage == 1`, `storage == 3`): Sequential **ZLib-compressed blocks** starting at offset `0x8000`, each prefixed by an **8-byte block header**.

### 1.2 Header Page Layout (`file + 0x0000 .. 0x7FFF`, embedded at `ReplayStream + 0x0008`)
Verified across `ReplayStream_Open` (`0x00747000`), `ReplayStream_Close` (`0x00746E00`), `ReplaySystem_OpenStream` (`0x007393E0`), `ReplaySystem_StartLiveRecording` (`0x007399E0`), `ReplaySystem_SetMode` (`0x0073AA90`), and `ReplaySystem_SaveClip` (`0x0073AE00`):

```c
#define DSF_REPLAY_HEADER_PAGE_SIZE  0x8000u  /* 32,768 bytes */
#define DSF_REPLAY_STREAM_VERSION    0x25u    /* 37 */
#define DSF_REPLAY_MAX_SEEK_POINTS   64u

typedef struct dsf_ReplaySeekPoint {
    float    time_key;       /* +0x00 timestamp / key passed to 0x0073D8D0 */
    uint32_t stream_offset;  /* +0x04 logical stream byte offset passed to 0x00746000 */
} dsf_ReplaySeekPoint;

typedef struct dsf_ReplayHeaderPage {
    uint32_t            endian_flag;             /* file +0x0000 (stream+0x0008): 0=LE PC; !=0 triggers BE byte-swap (0x00859640) */
    uint32_t            valid_stream_end_offset; /* file +0x0004 (stream+0x000C): valid logical byte end (clamped to backend size) */
    uint32_t            format_version;          /* file +0x0008 (stream+0x0010): MUST equal 0x25 (37) */
    uint32_t            seek_point_count;        /* file +0x000C (stream+0x0014): MUST be > 0 for playback */
    float               meta_floats[4];          /* file +0x0010..0x001F (stream+0x0018): initialized to -1.0f (0xBF800000) */
    dsf_ReplaySeekPoint seek_points[64];         /* file +0x0020..0x021F (stream+0x0028): 64 * 8 = 0x200 bytes */
    uint8_t             metadata_payload[0x7DE0];/* file +0x0220..0x7FFF (stream+0x0228): written by 0x0073D8D0 */
} dsf_ReplayHeaderPage;
```

**Endianness rule:** When `endian_flag != 0` (Xbox 360 / PS3 big-endian replay opened on PC), `ReplayStream_Open` sets `stream->is_big_endian = 1` (`+0x8594`) and byte-swaps the header via `FUN_00859640(header, 0, &DAT_00e298b4, 1)`; `ReplayMemStream_Init` passes `(*mem_buf != 0)` to `FUN_0073f2d0` to byte-swap compressed block headers.

### 1.3 ZLib Compressed Block Format (`Replay_Compress` `0x0073F4C0` / `Replay_Decompress` `0x0073F600`)
- **Compression engine:** Standard RFC 1950 ZLib (`compress2` wrapper `0x0073F350` at **compression level `7`**, `uncompress` wrapper `0x0073F400`), backed by a `0x46000`-byte (280 KiB) custom scratch allocator (`0x00736E10` / `0x0073F850` / `0x0073F8C0` / `0x00736E60`).
- **Wire format** (concatenated sequentially starting at offset `0x8000`; `ReplayMemStream` indexes up to **512 blocks** in its `0x1000`-byte `{comp_size, uncomp_size}` table at `this + 0x8598`):

```c
typedef struct dsf_ReplayCompressedBlock {
    uint32_t block_size;        /* +0x00 Total block size in bytes INCLUDING this 8-byte header */
    uint32_t uncompressed_size; /* +0x04 Uncompressed size in bytes (typically 0x8000 per page) */
    /* uint8_t zlib_data[block_size - 8];  // +0x08 Standard zlib stream (level 7) */
} dsf_ReplayCompressedBlock;
```
- **Return values:**
  - `Replay_Compress` returns `compressed_payload_len + 8` (`block_size`), or `0` on ZLib error.
  - `Replay_Decompress` validates `src_size >= src->block_size` and `dst_capacity >= src->uncompressed_size`, inflates `src->block_size - 8` bytes, and returns **`src->block_size`** (consumed compressed bytes, *not* uncompressed length), or `0` on error.

### 1.4 Event Record Envelope (`ReplayStream_WriteEvent` @ `0x007467D0`)
Every event record in the logical (decompressed) stream after offset `0x8000` starts with an exact **16-byte (`0x10`) envelope** followed immediately by `payload_size` bytes:

```c
typedef struct dsf_ReplayEventHeader {
    uint16_t client_id;    /* +0x00 Target ReplayEventClient ID (e.g. 0x000B marker on start) */
    uint16_t flags;        /* +0x02 Bit 0: keyframe/sync flag ((param_2 != 0) ? 1 : 0) */
    float    timestamp;    /* +0x04 Replay time in seconds (sim_tick/120.0f - record_origin) */
    uint32_t payload_size; /* +0x08 Byte length of payload immediately following */
    uint32_t reserved;     /* +0x0C Always written as 0 */
    /* uint8_t payload[payload_size]; // +0x10 */
} dsf_ReplayEventHeader;
```
*Cross-verification:* Both `ReplayVehicleEventClient_ApplyEvent` (`0x00755140`) and `ReplayPropEventClient_ApplyEvent` (`0x007525A0`) receive a pointer to the full event record `evt`:
- `evt + 0x04` = `float timestamp` (used in `0x00755140` case `0x01` -> `FUN_0074ad80(veh_id, timestamp)`).
- `evt + 0x10` (`payload + 0x00`) = `uint32_t opcode`.
- `evt + 0x14` (`payload + 0x04`) = `uint32_t replay_entity_id` (vehicle ID or prop ID).

### 1.5 Replay Stream Class Layouts (`ReplayStream` / `ReplayMemStream` / `ReplayFileStream`)
- **Base `ReplayStream` (`size = 0x8598` bytes):**
  - `+0x0000`: `vftable*` (`+0x00` dtor, `+0x0C` `IsIOBusy`, `+0x10` `Seek`, `+0x14` `ReadAsync`, `+0x18` `WriteAsync`, `+0x1C` `OpenBackend`, `+0x20` `CloseBackend`, `+0x24` `GetLogicalCapacity`)
  - `+0x0004`: `int32_t mode` (`0` = READ, `1` = WRITE)
  - `+0x0008..+0x8007`: `dsf_ReplayHeaderPage header_page` (`0x8000` B)
  - `+0x855C`: `ring_buf_end`; `+0x8564`: `ring_flush_ptr`; `+0x8568`: `ring_write_ptr`
  - `+0x8580`: `uint32_t stream_byte_pos` (initialized to `0x8000`)
  - `+0x8594`: `bool is_big_endian`; `+0x8595`: `bool is_open`
- **`ReplayMemStream` (vtable `0x00E2A33C`, `0x00745850`):** `+0x8598` `block_table[512]` (`0x1000` B), `+0x9598` `block_count`, `+0x959C` `backing_buf`, `+0x95A0` `backing_size`, `+0x95AC` `logical_uncomp_size`, `+0x95B0` `bool is_compressed`.
- **`ReplayFileStream` (vtable `0x00E2A088`, `0x0073FAB0`):** `+0x8598` `char file_path[0x404]`, `+0x899C` `file_path_len`, `+0x89A0` `int32_t file_handle` (`-1`), `+0x89A4` `io_state`.
- **`ReplayVehicleMap_Find` (`0x00749980`):** 769-bucket (`0x301`) chained hash table at `(ReplaySystem + 0x12D68) + 0x1BC40`; bucket nodes store `next` at `+0x00`, `uint32_t replay_vehicle_id` at `+0x08`, and `dsf_GameVehicle*` at `+0x64`.

### 1.6 Complete Vehicle Event Opcode Table (`0x00..0x1C` in `0x00755140`)
All offsets are shown relative to **payload start (`pay = evt - 0x10`)**. Every active opcode has `uint32_t opcode` at `pay+0x00` and `uint32_t replay_vehicle_id` at `pay+0x04`.

| Opcode | Name | Gate (`+0x35`) | Min Payload | Payload Fields (after `pay+0x00=opcode`, `pay+0x04=veh_id`) | Key Callees & Behavior |
|---:|---|:---:|---:|---|---|
| `0x00` | `VehicleSpawn` | No | `0x3E` B | `+0x08 u32 model_id`; `+0x0C..0x37` initial transform/state (`0x2C` B); `+0x38..0x3A u8[3]` variant bytes; `+0x3B u8 count`; `+0x3C u8 param_4c`; `+0x3D u8 param_4d` | Checks spool (`0x0074B910`/`0x0074B930`; defers returning `0` & sets `this+0x34=1` if unready). Spawns via `0x008C5C80`, sets owner `8` (`0x008D4FA0`) & priority `4` (`0x008CFA30`), registers (`0x0074A890`). |
| `0x01` | `VehicleDestroy` | No | `0x08` B | *(uses `evt+0x04` timestamp)* | If player's current vehicle, resets replay camera (`0x0073CE90(1,0)`) & detaches (`0x007A7B70`); unregisters via `0x0074AD80(id, ts)`. |
| `0x02` | `VehicleGatedFxEvent_02` | **Yes** | `0x25` B | `+0x08` packed vec (`0x004A0E50`); `+0x18 u32`; `+0x1C u32`; `+0x20 u32`; `+0x24 u8` | Calls `0x008D5A90(p28, p30, vec, p2c, flag34)`. |
| `0x03` | `VehicleGatedEvent_03` | **Yes** | `0x0C` B | `+0x08 u32/f32 param_18` | Calls `0x008D39E0(param_18)`. |
| `0x04` | `VehicleGatedEvent_04` | **Yes** | `0x08` B | *(none)* | Calls `0x008D3AB0()` (counterpart to `0x03`). |
| `0x05` | `VehicleGatedEvent_05` | **Yes** | `0x18` B | `+0x08 u32 param_18`; `+0x0C` packed vec (`0x004A0E50`) | Calls `0x008CF000(param_18, vec)`. |
| `0x06` | *(UNUSED / DEFAULT)* | No | — | — | Not in switch; hits `default:` logging unknown event (`0x00E2B004`). |
| `0x07` | `VehicleApplyDamageAtPoint` | No | `0x18` B | `+0x08 u32/f32 damage_param`; `+0x0C float[3] pos_or_normal` (`0x0073F080`) | Calls `0x008D70E0(damage_param, vec4, 1, 0)`. |
| `0x08` | `VehicleResetDamage` | No | `0x08` B | *(none)* | Confirmed `VEdit.ResetVehicleDamage` (`0x008D7020`). |
| `0x09` | `VehicleStateParams_09` | No | `0x15` B | `+0x08 u32`; `+0x0C u32`; `+0x10 u32`; `+0x14 u8` | Calls `0x008D5580(p18, p1c, p20, flag24, 0)`. |
| `0x0A` | `VehicleBoolState_0A` | No | `0x09` B | `+0x08 u8 flag_18` | Calls `0x008D6990(flag_18)`. |
| `0x0B` | `VehicleVecAndMasks_0B` | No | `0x1E` B | `+0x08` packed vec (`0x004A0E50`); `+0x18 u16`; `+0x1A u16`; `+0x1C u16` | Calls `0x008D75C0(0, vec, u16_28, u16_2a, u16_2c, 0)`. |
| `0x0C` | `VehicleBoolState_0C` | No | `0x09` B | `+0x08 u8 flag_18` | Calls `0x008D27C0(flag_18)`. |
| `0x0D` | `VehicleUint32State_0D` | No | `0x0C` B | `+0x08 u32/f32 param_18` | Calls `0x008D2830(param_18)`. |
| `0x0E` | `VehicleZapAttackGlow` | No | `0x1C` B | `+0x08` glow color vec (`0x004A0E50`); `+0x18 u32 enabled` | Confirmed `zapcontroller.SetZapAttackGlow` (`0x008D2CC0`) / `ClearZapAttackGlow` (`0x008D2D70`). |
| `0x0F` | `VehicleUint32State_0F` | No | `0x0C` B | `+0x08 u32/f32 param_18` | Calls `0x008D3C50(param_18)`. |
| `0x10` | `VehicleSoftnessOverride` | No | `0x10` B | `+0x08 float softness`; `+0x0C u32 has_override` | Confirmed `GameVehicleResource.softness` (`0x008D2680` set / `0x008D26E0` clear). |
| `0x11` | `VehicleCollisionEvent` | No | `0x33D` B | `+0x08..0x31B` contact/material data (`0x314` B, unpacked via `0x00758110` into `0xC4` DWORDs); `+0x31C float[3] vec_a`; `+0x328 float[3] vec_b`; `+0x334 i32 other_veh_id` (`-1`=world); `+0x338 u32 p348`; `+0x33C u8 flag34c` | Requires `sim_mode == 3` (`FULL_DYNAMIC`). Fires impact audio/FX (`0x0055FF70`) and full physics collision dispatch (`0x00886370`). |
| `0x12` | `VehicleDeformationAndDetachables` | No | `0xA8` B | `+0x08..0x9F u8[0x98]` (152 B) deformation grid; `+0xA0..0xA7 u8[8]` detachable panel flags | Applies deformation (`0x008E6180`), detaches panels `0..7` (`0x008CE9C0`/`0x008CEB40`), refreshes dynamic parts (`0x0087D1F0(1,0,0)`). |
| `0x13` | `VehicleModelSwap` | No | `0x0C` B | `+0x08 u32 model_or_variant_id` | Calls `0x008D8F30(id)`. |
| `0x14` | `VehicleEmergencyLightsOrSiren` | No | `0x09` B | `+0x08 u8 enabled` | Calls `0x008D2F50(enabled)`. |
| `0x15` | `VehiclePriorityOrHornToggle_15` | No | `0x09` B | `+0x08 u8 flag_18` | Calls `0x008D2740(flag_18, 0)` (caller of `setIsPlayerCar`). |
| `0x16` | `VehiclePartOrOccupantState_16` | No | `0x0F` B | `+0x08 u32 p18`; `+0x0C u16 p1c`; `+0x0E u8 bool1e` | Calls `0x008D3540(p18, p1c, bool1e != 0)`. |
| `0x17` | `VehicleStateUpdate_17` | No | `0x0C` B | `+0x08 u32 param_18` | Null-checked `0x008D3650(param_18)`. |
| `0x18` | `VehicleHideFromPool_18` | No | `0x08` B | *(none)* | Calls `0x008D28B0()` + `0x008C4FA0(veh, 1)`. Pairs with `0x19`. |
| `0x19` | `VehicleSetVisibilityOrActive_19` | No | `0x09` B | `+0x08 u8 active_flag` | If `!=0` calls `0x008C5030(veh, 1)`; then `0x008D54D0(active_flag)`. |
| `0x1A` | `VehicleTriggerState_1A` | No | `0x08` B | *(none)* | Calls `0x008D2900()`. |
| `0x1B` | `VehicleTriggerState_1B` | No | `0x08` B | *(none)* | Calls `0x008D29C0()`. |
| `0x1C` | `VehicleTrailerCoupling` | No | `0x18` B | `+0x08 i32 trailer_veh_id` (`-1`=uncouple); `+0x0C` hitch vec (`0x004A0E50`) | Calls `0x008D41E0(trailer_or_null, vec)`. |

---

## 2. Profile Blob (`0x4CF8` = 19,704 Bytes) Layout & Validation Specification

### 2.1 Validation Algorithm (`0x00503B50` + `0x00505A10`)
**There is NO CRC32, hash, or XOR obfuscation in `ProfileManager`'s blob validator.** Validation on load (`ProfileManager_LoadProfile` @ `0x00505A10`) performs exactly two checks on the `0x4CF8`-byte staging blob (`ProfileManager + 0x4D9C`):
1. **10-Sentinel Magic Check (`ProfileBlob_ValidateSentinels` @ `0x00503B50`):**
   Every one of the 10 sentinel DWORDs below **MUST equal `0x278A106F`** (little-endian bytes `6F 10 8A 27`):
   ```c
   #define DSF_PROFILE_BLOB_SIZE   0x4CF8u  /* 19,704 bytes = 0x133E DWORDs */
   #define DSF_PROFILE_MAGIC       0x278A106Fu
   #define DSF_PROFILE_VERSION     1u

   static const uint32_t kProfileSentinelDwords[10] = {
       0x0000, /* blob +0x0000 */
       0x0004, /* blob +0x0010 */
       0x0006, /* blob +0x0018 */
       0x0008, /* blob +0x0020 */
       0x0029, /* blob +0x00A4 */
       0x06C0, /* blob +0x1B00 */
       0x11D9, /* blob +0x4764 */
       0x12DB, /* blob +0x4B6C */
       0x1328, /* blob +0x4CA0 */
       0x133B  /* blob +0x4CEC */
   };
   ```
2. **Version Check (`0x00505A10`):**
   `*(uint32_t *)(blob + 0x4CF0) == 1` (`staging_blob + 0x4CF0` = `ProfileManager + 0x9A8C`; fails with `MessageBoxA("Invalid Profile version %d. Version %d required.")`).

### 2.2 Complete Byte-Exact Map of the `0x4CF8`-Byte Profile Blob
Verified byte-for-byte against `ProfileDefaults_Init` (`0x00507500`) and `ProfileBlob_ValidateSentinels` (`0x00503B50`) — **0 unaccounted bytes across all 19,704 bytes**:

| Blob Offset | `ProfileManager` Active Offset | Size | Content / Section | Initializer / Consumer |
|---|---:|---:|---|---|
| `0x0000` | `0x00A4` | `0x0004` | **Sentinel S0** = `0x278A106F` | `0x00507500` / `0x00503B50` |
| `0x0004..0x000F` | `0x00A8` | `0x000C` | **Section 0: Display & General Settings** (3 DWORDs: `+0x04` -> `vtbl+0x58`, `+0x08` -> `vtbl+0x68/+0x48`) | `0x0050B070` / `0x005048C0` |
| `0x0010` | `0x00B4` | `0x0004` | **Sentinel S1** = `0x278A106F` | `0x00507500` / `0x00503B50` |
| `0x0014..0x0017` | `0x00B8` | `0x0004` | **Section 1: Audio Volumes** (`u8[4]` 0..100 scaled `*0.01f` -> `0x00849E10`: `+0x14`=ch0, `+0x15`=ch2, `+0x16`=ch1, `+0x17`=ch3) | `0x00506C80` / `0x005048C0` |
| `0x0018` | `0x00BC` | `0x0004` | **Sentinel S2** = `0x278A106F` | `0x00507500` / `0x00503B50` |
| `0x001C..0x001F` | `0x00C0` | `0x0004` | **Section 2: Misc Flag** (`u8` at `+0x1C` + 3 B pad) | `0x00507000` |
| `0x0020` | `0x00C4` | `0x0004` | **Sentinel S3** = `0x278A106F` | `0x00507500` / `0x00503B50` |
| `0x0024..0x00A3` | `0x00C8` | `0x0080` | **Section 3: Per-Player Controller Configs (`2 x 0x40` B)** (`+0x00 u32 device_type`, `+0x04 u8 rumble_enabled`, `+0x05 u8 runtime_flag`) | `0x00506C90` / `0x005048C0` / `0x005047F0` |
| `0x00A4` | `0x0148` | `0x0004` | **Sentinel S4** = `0x278A106F` | `0x00507500` / `0x00503B50` |
| `0x00A8..0x1AFF` | `0x014C` | `0x1A58` | **Section 4: Progression Sub-Blob** (6,744 B — see §2.3) | `0x00508760` / `0x00507D30..0x00508510` |
| `0x1B00` | `0x1BA4` | `0x0004` | **Sentinel S5** = `0x278A106F` | `0x00507500` / `0x00503B50` |
| `0x1B04..0x4763` | `0x1BA8` | `0x2C60` | **Section 5: Statistics Sub-Blob** (11,360 B — see §2.4) | `0x0050A790` / `0x005096C0` / `0x00509D60` |
| `0x4764` | `0x4808` | `0x0004` | **Sentinel S6** = `0x278A106F` | `0x00507500` / `0x00503B50` |
| `0x4768..0x4B6B` | `0x480C` | `0x0404` | **Section 6: Sub-Block `0x0050B040`** (`0x101` = 257 DWORDs) | `0x0050B040` |
| `0x4B6C` | `0x4C10` | `0x0004` | **Sentinel S7** = `0x278A106F` | `0x00507500` / `0x00503B50` |
| `0x4B70..0x4C9F` | `0x4C14` | `0x0130` | **Section 7: Sub-Block `0x005073A0`** (`0x4B` DWORDs + `u16` = 302 B + 2 B pad) | `0x005073A0` |
| `0x4CA0` | `0x4D44` | `0x0004` | **Sentinel S8** = `0x278A106F` | `0x00507500` / `0x00503B50` |
| `0x4CA4..0x4CEB` | `0x4D48` | `0x0048` | **Section 8: Sub-Block `0x0050AF60`** (`0x12` = 18 DWORDs; contains `owned_vehicle_counter` byte at `blob+0x4CCB` = `mgr+0x4D6F`) | `0x0050AF60` |
| `0x4CEC` | `0x4D90` | `0x0004` | **Sentinel S9** = `0x278A106F` | `0x00507500` / `0x00503B50` |
| `0x4CF0..0x4CF3` | `0x4D94` | `0x0004` | **`uint32_t version = 1`** (staging: `mgr+0x9A8C`) | `0x00507500` / `0x00505A10` |
| `0x4CF4..0x4CF7` | `0x4D98` | `0x0004` | **`float trailing_param = 0.5f`** (`0x3F000000`) | `0x00507500` |

### 2.3 Section 4: Progression Sub-Blob (`blob + 0x00A8`, size `0x1A58` = 6,744 Bytes)
Every lookup table stores fixed-capacity `{ int32_t id; uint32_t flags; }` pairs (`id == -1` = empty slot, `flags == 0`). All getters test `(entry.flags & (1u << (bit & 31))) != 0`:

```c
typedef struct dsf_ProfileFlagEntry {
    int32_t  id;    /* -1 (0xFFFFFFFF) = unused slot */
    uint32_t flags; /* bitmask tested by Profile_Test*Flag */
} dsf_ProfileFlagEntry;
```

| Prog Offset | Blob Offset | `Mgr` Offset | Capacity | Size | Getter VA | Key & Lua Bindings |
|---:|---:|---:|---:|---:|---|---|
| `+0x0000` | `0x00A8` | `0x014C` | 14 DWORDs | `0x0038` | `0x00508760` | Header scalars (willpower, story progress, shift/takedown flags; defaults `u32[5]=-1, u32[6]=1, u32[9]=-1`) |
| `+0x0038` | `0x00E0` | `0x0184` | **304** (`0x130`) | `0x0980` | `0x00507D30` | `vehicle_uid` — `GetVehicleUnlocked/Owned/New` |
| `+0x09B8` | `0x0A60` | `0x0B04` | **10** (`0x0A`) | `0x0050` | `0x00507E40` | `garage_id` — `GetGarageUnlocked/Owned/New` |
| `+0x0A08` | `0x0AB0` | `0x0B54` | **30** (`0x1E`) | `0x00F0` | `0x00507FE0` | **`ability_id * 3 + ability_level`** — `GetAbilityUnlocked/Owned/New` |
| `+0x0AF8` | `0x0BA0` | `0x0C44` | **180** (`0xB4`) | `0x05A0` | `0x00508100` | `mission_id` — `GetMissionUnlocked/Owned/New/Attempted/Completed` |
| `+0x1098` | `0x1140` | `0x11E4` | **80** (`0x50`) | `0x0280` | `0x00508250` | `dare_id` — `GetDareUnlocked/New/Completed` |
| `+0x1318` | `0x13C0` | `0x1464` | **100** (`0x64`) | `0x0320` | `0x005083B0` | `challenge_id` — `GetChallengeUnlocked/Owned/New/Attempted/Completed` |
| `+0x1638` | `0x16E0` | `0x1784` | **130** (`0x82`) | `0x0410` | `0x00508510` | `collectable_id` — `GetCollectableOwned/Unlocked` |
| `+0x1A48` | `0x1AF0` | `0x1B94` | 16 B | `0x0010` | `0x00508760` | Tail scalars (`u32[0]=0, u32[1]=0, u32[2]=-1, u8[12..14]=0`, 1 B pad) |

### 2.4 Section 5: Statistics Sub-Blob (`blob + 0x1B04`, size `0x2C60` = 11,360 Bytes)
Reconstructed from `ProfileSettings_ClearStatistics` (`0x0050A790`), `0x005096C0`, `0x00509D60`, and `ReplayAndProfile.h`:

| Stat Offset | Blob Offset | `Mgr` Offset | Size | Content / Layout |
|---:|---:|---:|---:|---|
| `+0x0000` | `0x1B04` | `0x1BA8` | `0x000C` | 3 header DWORDs (zeroed) |
| `+0x000C` | `0x1B10` | `0x1BB4` | `0x0A34` | `0x28D` DWORDs (`0x0050A580`): includes vehicle unlocked-ever (`+0x4E0`), driven (`+0x508`), take-a-ride (`+0x558`) bitsets |
| `+0x0A40` | `0x2544` | `0x25E8` | `0x005C` | 23 Freedrive/Felony scalar DWORDs: **`+0x0A80`** (`mgr+0x2628`) `total_wrecks`, **`+0x0A88`** (`mgr+0x2630`) `chases_escaped`, **`+0x0A8C`** (`mgr+0x2634`) `chase_wrecks`, **`+0x0A98`** (`mgr+0x2640`) `getaway_wrecks` |
| `+0x0A9C` | `0x25A0` | `0x2644` | `0x0600` | `0x180` DWORDs (`0x00509160`) |
| `+0x109C` | `0x2BA0` | `0x2C44` | `0x004C` | 19 scalar DWORDs (`u32[0x427..0x439]`) |
| `+0x10E8` | `0x2BEC` | `0x2C90` | `0x01B0` | `0x6C` (108) zeroed DWORDs |
| `+0x1298` | `0x2D9C` | `0x2E40` | `0x00FC` | `0x3F` (63) DWORDs (`0x00509270`) |
| `+0x1394` | `0x2E98` | `0x2F3C` | `0x0094` | Prefix of `0x005093A0` (`37` DWORDs) |
| **`+0x1428`** | **`0x2F2C`** | **`0x2FD0`** | **`0x0150`** | **`int32_t completed_mission_ids[84]`** (`0x54` entries, `-1`-terminated; counted by `Profile_GetTotalMissionsCompleted` @ `0x00509D60`) |
| `+0x1578` | `0x307C` | `0x3120` | `0x0040` | 64 zeroed bytes |
| **`+0x15B8`** | **`0x30BC`** | **`0x3160`** | **`0x0FA0`** | **`struct { int32_t stat_id; float seconds; } challenge_times[500]`** (`stat_id == -1` empty; queried by `Profile_GetChallengeTimeStat` @ `0x005096C0` for `GetChallengeSplitTime` / `GetChallengeTotalTime`) |
| `+0x2558` | `0x405C` | `0x4100` | `0x01E0` | `0x78` (120) DWORDs (`0x00509440`) |
| `+0x2738` | `0x423C` | `0x42E0` | `0x0258` | `0x96` (150) DWORDs (`0x005094A0`) |
| `+0x2990` | `0x4494` | `0x4538` | `0x0190` | 50 pairs `{ int32_t a = -1; int32_t b = -1; }` |
| `+0x2B20` | `0x4624` | `0x46C8` | `0x0140` | 80 `int32_t` IDs initialized to `-1` |

---

## 3. Standalone C11 Parser Readiness Checklist

- **Replay Stream Parser:**
  1. Read first `0x8000` bytes; check `endian_flag` at `+0x0000` (if non-zero, byte-swap header & block headers).
  2. Validate `format_version == 0x25` (`+0x0008`), read `valid_stream_end_offset` (`+0x0004`), `seek_point_count` (`+0x000C`), `meta_floats[4]` (`+0x0010`), and `seek_points[0..min(count,64)-1]` (`+0x0020`).
  3. From offset `0x8000`: if compressed (`storage == 1/3`), loop reading `{uint32_t block_size, uint32_t uncomp_size}` and `zlib::uncompress(block_size - 8)` until EOF; if uncompressed, read raw bytes up to `valid_stream_end_offset`.
  4. Walk decompressed/raw stream reading 16-byte `dsf_ReplayEventHeader` + `payload_size` bytes; dispatch vehicle client events by `payload[0..3]` (`0x00..0x1C`, skipping `0x06`).
- **Profile Blob Validator & Parser:**
  1. Verify file/blob length `== 0x4CF8` (19,704 bytes).
  2. Verify all 10 DWORDs at `kProfileSentinelDwords` equal `0x278A106F`.
  3. Verify `*(uint32_t*)(blob + 0x4CF0) == 1`.
  4. Directly index settings (`+0x0004..+0x00A3`), all 7 Progression flag tables (`+0x00E0..+0x1AEF`), Felony scalars (`+0x2584..+0x259F`), Completed Mission IDs (`+0x2F2C`), and Challenge Time Map (`+0x30BC`).
