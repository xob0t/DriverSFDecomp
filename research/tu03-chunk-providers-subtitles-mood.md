# TU-03 Complete Closure — Resource/Spool Chunk Providers, Subtitles, Orphanage & Mood (`0x00480000–0x004A0000`)

**Coverage:** **576 / 576 functions (`100.0%`)** across Campaign E Wave E2 (`TU-03_p01..p03`).

## Key Architectural Recoveries
- **Dual Orphanage Managers & Assists (`0x004800D0–0x004880D0`):**
  - `dsf_OnlineOrphanage` (`>=0x1704` B, 32-entry pool, 2-viewport camera cache, opcode `0x67` release) & single-player `dsf_Orphanage` (`0x724` B, `ClassFactory 0x52`, `Engine+0x148`, 5-slot active + 16-slot wrecked pools, CivilianTraffic reentry).
  - `dsf_TrafficSpawnPattern` (`0x660` B) & `dsf_AssistManager` (`Engine+0x6E0`, `ClassFactory 0x1B8`, 20-vehicle tactical boost pool).
- **Spatial ATRD/ASRD & Chunk Providers (`0x00488150–0x004958C0`):**
  - `dsf_ShiftAsrdAtrdOwner` (`Engine+0x154`) & `dsf_DynamicAtrdSpatialGrid` (`+0xA0`, `0x9154` B, 1,000-node 16×16 64 m torus fallback grid, 19 ATRD handlers, packed ATRD/ASRD codecs).
  - `dsf_AsyncFChunkLoader` (`Engine+0x1F4`, 3 fixed-8 queues + `dsf_ChunkReader` `+0x70`), `LevelChunkLoader_DestroyCoreServices` (`0x0048AF80`), `dsf_PropLuaWatchManager` (`Engine+0x1C8`, `ClassFactory 0x72`), plus `JNR!/GEPM/BILL/GEBI/GRTD/PROP/ANOD/SCND/AMBV/CPRT/SFAR/VSVH/GLUT/WORM/PVSR/ADVT/MODL/UIDL/CTSN/SPOL/SLRR` chunk providers (`Engine+0x160..+0x224`, `+0x3BC..+0x3C4`, `+0x510`, `+0x75C`, with `VehicleSoundBankProvider` at `Engine+0x1A4` and `SpolProvider` at `Engine+0x1D8`).
  - `dsf_NetVehicleHistoryMgr` (`Engine+0x66C`, 300 ms lag-compensated remote station history) & `dsf_PlayerVehicleRegistry` (`Engine+0x660`).
- **Subtitles, World Render Coordinator & Mood (`0x00495A10–0x0049FF10`):**
  - `dsf_SubtitleManager` (`Engine+0x1E8`, `SUB:subtitles.astd` async TOC + UTF-16 pagination), `dsf_SfxMiscChunkService` (`Engine+0x378`), `dsf_CityInitData` (`Engine+0x238`, `0x490` B 18-path table), `dsf_GameWorldCoordinator` (`Engine+0x3B4`), `dsf_WorldRenderController` (`Engine+0x3B8`), `dsf_PlayerViewportRenderer` (`0x2488` B), `dsf_EnvironmentLightingState` (`0x6FC` B), `dsf_TextFileReader` (`Local_OnlineConfig.ini`), and 14-group splitscreen `dsf_MoodManager`.
