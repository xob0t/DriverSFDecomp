# TU-09 — World Streaming, PropSystem & Spooler (`0x00580000–0x005AA000`)

**Campaign D Wave D1 Exhaustive Closure:** `732 / 732` functions (`100%` of TU-09 exported functions across 4 shards: `tu09_part1..4`). *(Skips duplicating `VO3D`/`VEHC`/`MODL` file format docs already covered by `driversf-forza`.)*

## Architectural Overview

1. **World Sector Pool, Terrain Height & Shift Visibility (`0x00580B00..0x00588400`)**
   - `dsf_ShiftSectorVisibility` (`0x00580B00..0x00581490`): nibble-RLE mask bank decoder, 2-view-slot expanded mask cache (`0x0121E040`), and SF sector `(0xD..0xE)/(0xE,0xC)` visibility union workaround.
   - `dsf_WorldSectorPool` (`Engine+0x240`, Service `0x90`, `0x34814` B): 6-channel sector assembler (`GEBI`/`JNR`/`SCND`/`ANOD`/`PVSR`/`ADVT`), quadtree flattener, `0x204`-byte static prop bitmask, and static-prop ASRD impact FX.
   - `dsf_ShiftSceneTracking` (`Engine+0x250`, Service `0x94`): 19-tile `GRTD` terrain height/surface query engine (`ScanA`/`ScanB`/`ScanC`, Lua `performance.GetTerrainHeight`) + hardcoded `"TerrainPatchWall"` boxes for sector `0x24F`.
   - `dsf_HinfHeightGrid` (`Engine+0x254`/`Engine+0x258`, `'HINF'`): 29×29 coarse heightfield grid with bilinear sampling and 10-step raymarching + 4-bit nibble 2D-BSP terrain sampler (`0x00587190..0x005876A0`).
   - `dsf_CollisionSeverityTracker` (`0x00587980..0x00588220`): 6-entry `0.25s` body-pair collision severity classifier (`0.375`/`0.875` tier cutoffs, weights `{5,3,1,2}/11`) and `dsf_MotionRumbleService` (`Engine+0x2A0`, 2-player WwiseMotion rumble synced from `ProfileBlob+0x28`).

2. **Runtime PropSystem, Fragments, Animated Props & SkyDome (`0x00588430..0x00598590`)**
   - `dsf_PropSystem` (`Engine+0x244`, Service `0x91`): 70-slot `0x1B0` B runtime prop pool, vehicle-attached props, physics contact breakage (`0x0058DF70`), Replay Client 4 hooks (`+0x7B28`), spawning fragments into `dsf_PropFragmentManager` (`Engine+0x248` — 4 staggered pools: 32 FragPhys, 60 ballistic, 20 static, 5 detached vehicle parts).
   - `dsf_SkyDomeManager` (`Engine+0x2C8`), `dsf_AnimatedPropManager` (`Engine+0x24C`, `0x19E0` B, 30-slot `ANOD` pool), `dsf_AmbientPathObjectManager` (`Engine+0x2CC`, `0x340` B, 10 cyclic spline objects), and `dsf_RotatingWorldObjectPool` (`Engine+0x2E8`, `0x2218` B, 64 × `0x88` B yaw-rotating objects ticked at 120 Hz by `0x005979B0`).

3. **Unified SpoolSystem, ShiftTerrainManager & Dedicated Spoolers (`0x00598BF0..0x005A87D0`)**
   - `dsf_SpoolSystem` (`0x74DC4` B, `Engine+0x200` state, Lua `Engine+0x3DC`) orchestrating 14 `dsf_SpoolPackage` (`0x734C` B `SSLP`/`SSIC`, default handler `Engine+0x1EC`), `dsf_SpoolCentre` (`0x2C` B), `dsf_ShiftGridCell` (`0x50` B), `dsf_ShiftTerrainManager` (29×29 grid cells, deadline-budgeted backing modes `3/2/1`), and `AsyncSpoolJobManager` (`DAT_01447498`, 16-slot queue).
   - Dedicated sub-spoolers resolved on `Engine`: `Engine+0x20C` (`DngcRegionLoader` `0x5638` B `'GEGR'` for `Install\san_francisco.dngc`), `Engine+0x214` (`TrafficSpooler`, swap FSM `+0xDAC` states `0..5`, notes vanilla sentinel bug at `0x005A6F9C`), `Engine+0x218` (`VehicleLodSpooler`, 2 × `0x20` B LRU slots `id+1000`/`id+2000`), `Engine+0x21C` (`CommentarySpooler`, SpoolPackage 5 mission/chapter banks), `Engine+0x224` (`SpolPackageSpooler` `'SPOL'`), `Engine+0x228` (`PauseMapSpooler`, SpoolPackage `0x0D`), and `Engine+0x384..+0x390` (4 GUI texture sub-spoolers).

4. **Viewport, Overlay Render Layers & GameCamera Base (`0x005A8820..0x005A9B90`)**
   - `dsf_SceneViewportLayer` (vtable `0x00DE4FA8`, distinct from `Engine+0x334` `cityState` — Audit E0 `D1-19`), `dsf_OverlayRenderLayer` (`Engine+0x330`, vtable `0x00DE4FF8`, `Media\SfxSprite.fchunk` spinner via newly discovered `Engine+0x1F4` `async_fchunk_loader` + `0x88` B `QuadBatcher` — Audit E0 `D1-07`), and `dsf_GameCamera` (`0x00DE5028`) with road-boundary camera clamping (`0x005A9B90`).

*Detailed per-shard tables archived in `work/campaign_d/tu09_part{1..4}_report.md` and canonicalized in `symbols/{functions,globals,fields,vtables}.jsonl`.*
