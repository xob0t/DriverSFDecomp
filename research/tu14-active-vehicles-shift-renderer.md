# TU-14 Complete Closure — ActiveVehicles, SNV Sync, Shadows, Decals, Imposters & Shift Renderer (`0x00680000–0x006C0000`)

**Coverage:** **612 / 612 functions (`100.0%`)** across Campaign E Wave E2 (`TU-14_p01..p04`).

## Key Architectural Recoveries
- **Lua AI/Felony Settings & `dsf_ActiveVehicles` (`0x00680160–0x0068E820`):** 15 reflected `dsf_LuaReflectionModule` adapters + `EBoard` C library, complete Lua parsers for `dsf_AIDrivingParams` (60 keys), `dsf_FelonyChaseSettings` (37+ keys), `dsf_FelonyGetawaySettings` (45+ keys), `dsf_AIGroupTakedownParams` (16 keys), and `dsf_ActiveVehicles` (`Engine+0x150`, `0xAC` B, msgs `0x25`/`0x26`).
- **SNV Multiplayer Replication Components (`0x0068C000–0x00697BC0`):**
  - `dsf_SNVEventSyncComponentMgr` (`Engine+0x7C8`) & `dsf_SNVDamageEventComponent` (`0x28` B, vtable `0x00E17C4C`, type `2`, msgs `0x1B`/`0x49`).
  - `dsf_SNVPhysicsSyncComponentMgr` (`Engine+0x7C4`, 64-slot pool + 20 async jobs) & `dsf_SNVPhysicsSyncComponent` (vtable `0x00E17D4C`, type `1`, 5-waypoint spline delta serializer, dead-reckoning extrapolator, 33.3 Hz trajectory solver).
- **Shift Render Core, Culling & LOD (`0x00697C50–0x006A6400`, `0x006B6140–0x006BFE90`):**
  - `dsf_ShiftRenderOwner` (`Engine+0x014`, vtable `0x00E17EB0`), `dsf_RenderViewport`, culling primitives (`dsf_AABB`, `dsf_OBB`, `dsf_BoundingSphere`, `dsf_Frustum`, `dsf_ShadowExtrusionFrustum`), `10×5×20`-byte `dsf_LodThresholdTable` (`0x00F104E8`), `dsf_ShiftScreenAreaProjector`, lock-free CAS `FrameArena_AllocAlignedAtomic` (`0x006BA550`), `dsf_LightmapVolumeManager` (`Engine+0x1F8`, `CF 0x7E`, 29×29 `"%d_TRR_lightmap"`/`"%d_BLD_lightmap"` + ATRD dark volumes), and `dsf_ZapShiftTargetVisual` (`CF 0xB4`).
- **Shadows, Decals & Cylindrical Imposters (`0x006A5AC0–0x006B5BF0`):**
  - `dsf_PedImpostorRenderer` (8 power-of-two VTF sprite VB buckets).
  - `dsf_ShadowManager` (`0x1488` B, PSSM `0.75/0.25` split, 20×20 heightmap extrusion, TSM/LiSPSM warp, RGBA channel-atlas cascades, separable Gaussian/Box blur).
  - `dsf_DecalCompositeProvider` (`Engine+0x1BC`, `DECC/DECH/DECL/DELH/DECI/DECS` chunks, 8 GPU compositor slots).
  - `dsf_ImposterManager` (`Engine+0x018`, `0x87E0` B = `2×0x43F0` splitscreen viewports, 16 `dsf_ImposterCard`s + 180-sector `dsf_ImposterRing` with rolling 128-frame budget).
