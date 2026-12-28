# TU-25 — Audio/Wwise, Bink, Input/FFB, Filesystem, LZSS & MainLoop (`0x00848000–0x00860000`)

**Campaign D Wave D2 Exhaustive Closure:** `544 / 544` functions (`100%` across `tu25_part1..3`: 182 + 182 + 180).

## Architectural Overview
1. **Wwise Audio Core, SoundBankManager & MusicManager (`0x00848030..0x0084EA70`)**
   - `dsf_AudioManager` (`Engine+0x050`): `+0x34 active_listener_mask` (`1` SP vs `0xF` 2P split-screen with `-96.3 dB`/`-6.0 dB` panning in `0x00849030`), 3 embedded intrusive pools (deferred emitter `+0xA4C`, 90-slot emitter `+0xE98`, 50-slot streamed bank `+0x92DC`), `dsf_AudioEmitter` (`0x170` B, physical Doppler `c = 330 m/s` RTPCs `0xC0DFB1CD`/`0xD4E9EA67`, distance `0x83449B11`), Wwise FNV-1 hashes (`StopAll`, `Motion_Pause`, `Motion_Resume`), and Wwise Low-Level I/O (`CAkFilePackage`, Win32 semaphore `FileLayer` bridge).
   - Identified `Engine+0x05C` = `dsf_SoundBankManager` (category-based Wwise bank loader) and `dsf_MusicManager` (`0x90` B).
2. **Bink Video, Force Feedback & DirectInput/XInput (`0x0084EB00..0x00857860`)**
   - Resolved `Engine+0x060` = `dsf_BinkManager` (`dsf_BinkPlayer`: corrected `+0x4C0 localized_speech_track_id` and `+0x4E8 open_frame_counter64`; resolved `_BinkOpen` flags `0x01304440` / `0x04304440 BINKFROMMEMORY`).
   - Resolved `Engine+0x070` = `dsf_ForceFeedbackMgr`: maps all 26 `uint16_t` `ForceFeedback.ini` parameters (`ProfileBlob+0x2E..+0x61`) to 6 DirectInput FFB effects (SelfCentering Spring, Nitro, Ram, Collision, GroundDirty, GroundCobbles).
   - Closed `dsf_InputMgr` (`Engine+0x068`, `0x660` B, all 4 backends: `DIKeyboard +0x10`, `DIMouse +0x318`, `DIJoystick +0x348`, `XInputPad +0x4B4`; fixed `PhysicsAndInput.h` `+0x008 hwnd` & swapped `+0x654 di_device_count` / `+0x656 xi_device_count`), PC 5-slot `ReplaySlotStorage`, and 32-slot lazy `FileLayer`.
3. **SceneModel Streaming, Endian/LZSS Codecs, Async VFS, FlowFSM, MainLoop & AnimControl (`0x00857870..0x0085F8C0`)**
   - `SceneModelType1`/`SceneModelType2` (`'MDXN'`/`'NONR'`), `ByteSwap_StructByFormat` (`'b/c/s/t/d/v/m'`), Reflections 12-bit 256×16 hash-dictionary LZSS codec (`0x00859810..0x0085A190`, `0xFD00` ping-pong staging), `dsf_Win32AsyncFile` + `dsf_FilesystemIOService` (`Engine+0x000`, `text:/audio:/sub:/com:/hdd:/temp:` router `0x0085B070`), `dsf_DebugFontManager` (`Engine+0x024`, `0x41F4` B), `dsf_FlowStateMachine` (`0x158` B), `Win32Application` / `MainLoop_Run` / `FrameScheduler` (`Engine+0x028/+0x02C`), and full `dsf_AnimControlInstance` (`0x24C` B).

*Detailed shard reports archived in `work/campaign_d/tu25_part{1..3}_report.md` and canonicalized in `symbols/*.jsonl`.*
