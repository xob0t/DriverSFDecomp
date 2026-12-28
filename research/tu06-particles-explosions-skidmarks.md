# TU-06 Complete Closure — ParticleSystem, Solvers, Explosions, Skidmarks & Terrain Markers (`0x00514000–0x00534000`)

**Coverage:** **246 / 246 functions (`100.0%`)** across Campaign E Wave E1 (`TU-06_p01`, `TU-06_p02`).

## Key Architectural Recoveries
- **`dsf_ParticleSystemManager` (`Engine+0x2FC`, vtable `0x00DE2F04`, `0x005140F0–0x00529840`):** Loads `SFXT`/`SFXV` (`Media\Sfxparticles.fchunk`) and `'SFXP'` (`+0xA0290`), manages 16,384-particle (`0x1E0000` B, `0x78`-byte records) pool allocation/compaction/reclamation, 16-slot `0x4C0`-byte pending spawn queue (`+0x148`), GPU float4 upload, 2-plane terrain bounce, all **8 `IParticleSystem` solvers** (`0=Generic`, `1=Rain`, `2=DustResting`, `3=DustVortex`, `4=Smoke`, `5=Sand`, `6=Fluid`, `7=Wire`), **27** unique `EParticleEvent_*` handlers across the 44-slot table `0x00529520`, and the **122**-entry `dsf_ParticleSystemDesc` field-offset reflection map (`0x00529840`).
- **Embedded Particle Ribbons (`0x00DE24E8`):** 256-slot (`0x90`-byte) trail pool + procedural GPU ribbon mesh generator.
- **`dsf_VehicleExplosionManager` (`Engine+0x320`):** Explosion particle/flash/light coordinator (`0x00514420`, hooked by `ReplaySFXClient_Ctor` `0x00753730`; distinct from `Engine+0x300` `particle_event_router` and `Engine+0x35C` `dsf_Explosion` / `Explosion_Init` / `Explosion_Stop`).
- **`dsf_BlastCloudManager` (`Engine+0x304`, `0x00DE2960`):** 10×`0x58`-byte slots, 120 Hz periodic / camera-relative / vehicle-attached emission with `ReplaySFXClient` hooks.
- **`dsf_LitterManager` (`Engine+0x30C`, `0x00DE2560`):** 8 road segments × 52 items (416 total), triple-buffered `0x6820` transforms, 15 Hz vehicle-wake aerodynamics, and batched Havok ground raycasts.
- **`dsf_TerrainMarkerManager` (`Engine+0x324`, `0x00DE2F90`, `0x0052A4C0–0x0052BBD0`):** 12 `0x1068`-byte `dsf_TerrainMarkerSlot`s + `marker_ids[12]` (`+0xC4F0`); resolves `WorldFxSlotMgr_Tick120Hz` (`0x0052B860`) as `TerrainMarkerManager::Tick120Hz`.
- **`dsf_VehicleEffectsRenderManager` (`Engine+0x2F0`), `dsf_SkidmarkManager` (`Engine+0x2F8`), & `dsf_VehicleShadowManager` (`Engine+0x328`):** Closed projected quad pools, skidmark strips, and dynamic contact shadow submission through `0x00533C70`.
