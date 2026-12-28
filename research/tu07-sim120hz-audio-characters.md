# TU-07 — Simulation 120 Hz Bootstrap, Audio Bridge & Character Core (`0x00534000–0x00560000`)

**Campaign D Wave D1 Exhaustive Closure:** `758 / 758` functions (`100%` of TU-07 exported functions across 4 shards: `tu07_part1..4`).

## Architectural Overview

1. **Simulation World Session & Engine Bootstrap (`0x00536E30..0x0053A3D0`, vtable `0x00DE3254`)**
   - `Engine_BootstrapSubsystems` (`0x00536E80`) constructs and wires ~96 `Engine` service slots and installs the global Havok physics contact callback (`0x0053A600`), while `Engine_ShutdownSubsystems` (`0x00538B00`) invokes Lua `"stopScriptController"` and executes symmetric reverse teardown through 38 typed/generic slot destructors (`0x00539190..0x0053A330`).
   - `PropSystem_FindStaticPropById` (`0x0053A460`, correcting Wave 1 mislabeling) queries `Engine+0x240` (`MRU +0x34810` + intrusive list `+0x347F0`) and feeds the 10-way Havok rigid-body classifier (`0x0053A4A0`).
   - `dsf_ProjectedQuadPool` (`Engine+0x2F0`, `>= 0x28F0` B, `0x00535640`/`0x00535730`) manages the 64-slot priority quad pool, distinct from `dsf_VehicleShadowManager` (`0x328` B via `0x00536530`, vtable `0x00DE31F8`, Audit E0 `D1-08`).

2. **Top-Level Game Sound Hierarchy & Wwise Bridge (`Engine+0x25C..+0x29C`)**
   - `dsf_GameSoundManager` (`Engine+0x25C`, `0x13C` B) orchestrates the audio sub-services (`0x005453A0` creates `+0x264`, `+0x274`, `+0x278`, `+0x27C`, `+0x280`, `+0x284`, `+0x288`, `+0x28C`, `+0x290`, `+0x294`, `+0x298`, `+0x29C`, `+0x7CC`; Audit E0 `D1-09`):
     - `Engine+0x260`: `dsf_GameMusicManager` (80-track Light/Dark FreeDrive radio playlist, challenge music, stingers, Zap/loading ducking).
     - `Engine+0x264`: `dsf_VehicleAudioManager` (`7 × 0x2CC` `EngineSound` slots, 32-entry challenger list `+0x13A0`, 3-node priority override pool `+0x1430`, 64-nearest spatial vehicle query `0x00556AA0`).
     - `Engine+0x268`: `dsf_WorldAudioZoneService` (world collision, scrape & prop impact audio/haptics, `2 × 0x1C` scrape emitters, `3+2 × 0x54` impact emitters with 30 Hz age tick, RTPC `"Impulse"` `0xDD846A12`).
     - `Engine+0x26C`: `dsf_SoundAmbienceOverrideService` (RTPC `"CameraHeight"` `0x0BEE1009`, `"IntelligentCamera"` `0xB9A42179`, 50 m tunnel fade `0x5201E4BD`).
     - `Engine+0x270`: `dsf_SoundEnvironmentOverride` (`~0x6A8` B, 128-entry 2D XZ AABB reverb zones, tunnel RTPC `0x798F9FB1`).
     - `Engine+0x278`: `dsf_VehicleSirenAudio` (12-slot distance-sorted siren/alarm/horn manager with voice caps at `0x00DE3708[6]`).
     - `Engine+0x284`: `dsf_SoundTransitionAmbience` (`0x84` B, `"PlayerManager"` Wwise object, Shift/Zap ambience, 15 source / 1 target scripted vehicle bindings).
     - `Engine+0x288`: `dsf_SoundAbilityAudioService` (2-player ability states, interior/exterior hot-swap on `"DriverEye"` `0x7E4A168E`).
     - `Engine+0x28C`: `dsf_WorldAudioEmitterService` (ATRD type 4/9 point/area emitters + type `0x0B` OBB reverb volumes).
     - `Engine+0x290`: `dsf_VehiclePassByAudioService` (`0x68` B, 8-slot near-miss/overtake emitter pool).
     - `Engine+0x294`: `dsf_SoundEngineRevService` (5 × `0x105C8` + cockpit `+0x51CE8` granular engine synth supporting 10 cylinder configs `V8/H4/H6/IL4/IL5/IL6/V10/V12/V6/VR6` + IMA-ADPCM decoder feeding Wwise custom source callback `0x0054A850`).
     - `Engine+0x298`: `dsf_SoundPreviewService` (12 `"Uid%05d_Preview"` slots + `"Uid%05d_Mission"` swap FSM).
     - `Engine+0x29C`: `dsf_SoundAudioStateService` (`0x0053D120` generic callback-based state enter).

3. **Character, Occupant & Pedestrian Core (`0x00558CB0..0x0055FF70`)**
   - `dsf_CharacterManager` (`Engine+0x2A8`, `0x123624` B ≈ 1.19 MB): 2 in-car arms slots, 4 fixed intrusive pools (600 pedestrians, 144 vehicle occupants, 192 outdoor chars, 48 cutscene chars), embedded `PedestrianManager` (`+0xDE5A0`, returned by `0x0055A220`), embedded `OutdoorCharacterManager` (`+0x1009D0`), companion 6-slice scheduler (`Engine+0x2A4`), `PDMD` provider (`Engine+0x2B0`), `OutdoorAtrdSpawner` (`Engine+0x2B8`), 32×32 city pedestrian density heatmap (`0x00F07B30`), Replay Client 8 opcodes `0..4`, and GPU skinned mesh submission (`0x0055FAE0`, `<= 62` bones).

*Detailed per-shard tables archived in `work/campaign_d/tu07_part{1..4}_report.md` and canonicalized in `symbols/{functions,globals,fields,vtables}.jsonl`.*
