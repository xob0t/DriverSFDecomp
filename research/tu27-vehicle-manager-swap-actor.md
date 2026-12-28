# TU-27 Complete Closure — GameVehicleManager, GameVehicle, VehicleSwapMgr & DynamicVehicleActor (`0x008C0000–0x008F0000`)

**Coverage:** **770 / 770 functions (`100.0%`)** across Campaign C Band 2 and Campaign E Wave E1 (`TU-27_p01`..`TU-27_p04`).

## Key Architectural Recoveries (Wave E1 Closure)
- **`dsf_GameVehicleManager` / `ShiftSecondaryFrameOwner` (`Engine+0x794`, `0x008C0750–0x008CCE80`):** Disambiguated cleanly from physics `VehicleManager` (`Engine+0x56C`) and `ShiftPrimaryFrameOuter` (`Engine+0x78C`); owns 8 child Engine sub-services (`Engine+0x798..+0x7C0`), the 700-vehicle pool (`ObjectPool 0x46`), `gameVehicleResourcesMetatable` (`0x00F0DC40`), 175-slot dynamic lights arbiter, 3-tier Havok rigid-body reclamation cascade (`0x008C7BF0`), 1 Hz ambient civilian traffic selector (`0x008C7D40`), and secondary Shift render frame entries (`+0xCC10`).
- **`dsf_VehiclePowertrain` (`0xCC` B) & `dsf_VehicleSpatialGrid` (`0x6DA8` B):** Full gear/RPM/torque curve evaluation and spatial cell queries.
- **`dsf_GameVehicle` & `dsf_VehicleSwapMgr` (`0x008CCE90–0x008DDF40`):** Completed every remaining method across `GameVehicle`, `VehicleSwapMgr` (`0x008DA2F0`), and upgraded 11 Band 2A `hypothesis` functions to `confirmed-static`.
- **`dsf_VehicleComponentMgr` (`0x8B4` B, `g_VehicleComponentMgr` @ `0x014551F0`, `ObjectPools 0x4F..0x55`) & `dsf_DynamicVehicleActor` (`0x008DDF50–0x008EF730`):**
  - Embedded async trajectory follower (`0x008E1F40`), `dsf_CarrierBlendController` (`0xAC` B), `dsf_VehicleManualControlProxy` / `dsf_VehicleCarrierControlProxy` (`ObjectPool 0x4A`, `CF 0x100`/`0x101`).
  - `dsf_VehicleRenderDamageComponent` (`0x9C` B), `dsf_VehicleLightsComponent` (`0x2C0` B, `.rdata` light mask LUTs `0x00E3A998/0x00E3AA18/0x00E3AA98`), `dsf_VehicleTrailComponent`, and visual FX components (`PulseOverlay`/`ZapFlash`/`AlertFx`).
  - `dsf_TrailerPathPoolMgr` (`Engine+0x7B8`, `CF 0x1EE`), `dsf_TowingLink` (`0x78` B), cubic Bezier `dsf_TrailerPathBuffer96`/`20` (`CF 0x105`/`0x104`), `dsf_VehicleSpatialRoadProxy` (`0xBC` B, `CF 0x10E`), and `dsf_VehicleTrafficLaneOccupancy` (`0xC4C` B, 26-entry BFS lane projection table).
