# TU-24 — CutsceneDirector, PartyBus, ProfileTaskManager, EvidenceBoard & SplitScreen (`0x00820000–0x00848000`)

**Campaign D Wave D3 Exhaustive Closure:** `704 / 704` functions (`100%` across `tu24_part1..4`: 176 × 4).

## Architectural Overview
1. **Complete `CutsceneDirector` (`Engine+0x754`, `0xB48` B) & 21 Track Subclasses (`0x00820160..0x00831170`):**
   - Full layout from `+0x000..+0xB46`: 4-state FSM, `0xBC`-byte saved player vehicle snapshot (`+0x78`), 32-slot hidden gameplay vehicles (`+0x1E4`), two 64-node `KeyedMap16` maps, `"Media/CutscenesPreloaded.bin"`, 22 cutscene object pools (`0x2F..0x44`), `dsf_CutsceneTrackBase` (`0x84` B), `dsf_CutsceneTransformTrackBase` (`0xC8` B), `dsf_CutsceneClock` (`0x20` B), and all 21 concrete track classes (Camera, ActiveCamera, Trigger, Mood, Movie, VehicleOccupant, CharacterPreload, Character, Audio, Effect, Event, Particle, Pedestrian, Prop, World, TimeScale, Attachment, TrafficBlock, Vehicle, VehicleSpool, Corona) + Shoemake SQUAD quaternion math.
2. **`PartyBusManager` (`Engine+0x3AC`), `ProfileTaskManager` (`Engine+0x374`), `StringManager` & 4 GUI Spoolers (`0x00831260..0x0083C350`):**
   - `dsf_PartyBusManager` (`Engine+0x3AC`, vtable `0x00E354F8`): 32-slot LAN session pool, 6 private-match options (`opcode 0x24`), 11 MP modes, 64 coop slots, 8 × `0x38` B playlist entries.
   - `dsf_ProfileTaskManager` (`Engine+0x374`, `0x894` B): 4 × `0x140` B task pool + 6 × `0x98` B priority queues for 8 async save/load/delete/sign-in/replay task classes.
   - `StringManager` (`'SLRR'`/`TEXT:global.fchunk`), Pause/Online modal prompts (`Engine+0x380`), and all 4 GUI sub-spoolers resolved on `Engine+0x384..+0x390` (`OnlineVehicleSmallImageSpooler`, `OnlineVehicleLargeImageSpooler`, `CompetitiveImageSpooler`, `OnlineIconSpooler`).
3. **`Credits`, `EvidenceBoard` (`Engine+0x0F8`), `InteractiveIconsManager` (`Engine+0x2EC`), `SplitScreenManager` & Wwise Locale I/O (`0x0083C3B0..0x00847FF0`):**
   - 5-component `EvidenceBoard` (`Engine+0x0F8`: `Scene` 7 parallax layers + 120 Hz animator, `2DContext`, `Prompts`, `Input`, `Renderer`).
   - `dsf_InteractiveIconsManager` (`Engine+0x2EC`, `0x3238` B): 60×60 spatial grid, 310 sorted + 50 buffered icons, 5 types × 3 Lua callbacks.
   - Resolved `Engine+0x3B0` = `dsf_SplitScreenManager` (refining `unique_session_id_manager`), `Engine+0x044`/`+0x048` = `AnimSkeletonBankPoolManager` / `AnimClipBankPoolManager`, and Wwise `AudioLocalePackageManager` (`AudioManager+0x0944`, `"AKPK"`, `AK::{Alloc,Free,VirtualAlloc,VirtualFree}Hook`).

*Detailed shard reports archived in `work/campaign_d/tu24_part{1..4}_report.md` and canonicalized in `symbols/*.jsonl`.*
