# TU-26 — ClassFactory, InputActionMap & Native Vehicle Physics/Collision Core (`0x00860000–0x008C0000`)

**Campaign D Wave D3 Exhaustive Closure:** `950 / 950` functions (`100%` across `tu26_part1..5`: 190 × 5). *(Focuses strictly on Reflections' native C++ engine code without duplicating `VO3D`/`VEHC`/`MODL` file format docs covered by `driversf-forza`.)*

## Architectural Overview
1. **`ClassFactory`, `ObjectPool`, 3-Layer Input & Core Engine Utilities (`0x00860080..0x0086A9D0`):**
   - `ClassFactory` & `ObjectPool` (`0x00869990..0x0086A4F0`): 91-slot `g_ObjectPoolTable` (`0x01447764`, sentinel `0x5B`), 192-entry sorted `g_ObjectPoolSpecTable` (`0x01447FF4`), 274-slot `g_ClassCreatorTable` (`0x01448C08`), 507-slot `g_ServiceCreatorTable` (`0x0144905C`).
   - 3-Layer Input (`0x00861760..0x008635C0` + `DrivingActionProfile` `0x00899580..0x00899A30`): `dsf_InputActionMap`, `dsf_ControlRemapper` (`0x20` B), `dsf_InputControlMap` (256 × `0x14` B bytecode slots), slew-limited steering (`0.09` turn-in / `0.18` return).
   - `PhysicsWorld_Initialize` (`-10.0f` gravity, `120 Hz`, full 15×15 collision layer matrix), `framework.random` 17-state `LFG(17,5,+)` PRNG (`0x00866260..0x00866510`), `dsf_PlatformConfigPC` (`GAME.INI`, 26 languages), `dsf_AsyncSpoolTaskQueue` (`Engine+0x20`), `dsf_ErrorService` (`0x0086A560`).
2. **`dsf_VehicleManager` (`Engine+0x78C`), `dsf_PhysicsVehicle` & `dsf_VehicleCollisionConfigMgr` (`Engine+0x7B0`) (`0x0086AA50..0x008A1FE0`):**
   - Closed `dsf_VehicleManager` (`Engine+0x78C`, `+0x00..+0x2264C`: 4 staggered update buckets, 3 bounded deform/bone/collision-shape pools, 5/15 Havok constraint budget, embedded `0x21CE4`-byte `dsf_ShiftFrameBatch`, `dsf_DashGaugeState[2]`).
   - Corrected `PhysicsAndInput.h` (`dsf_PhysicsVehicle+0x11C8 normalized_damage`, `+0x11CC last_deform_damage` 1% delta gate, `+0x1390/+0x1394` Landing Dust FX state; cleared FLIRT `0x0086B0A0` -> `VehicleDynamicsSnapshot_GetPosition`).
   - Havok vehicle contact modifiers (`0x008954B0`/`0x008920F0`/`0x00894600`), 3D OBB Sutherland-Hodgman clipper (`0x00896510..0x008989D0`), `0x69`-byte compressed deform snapshot (`0x0089B980`/`0x0089BA50`), `dsf_VehicleCollisionConfigMgr` (`Engine+0x7B0`: 32 × `0x384` B events, dual `24×24` role matrices, 30 MPH linear-to-quadratic damage curve `0x0089E9B0`/`0x0089EA40`), and `dsf_VehicleTrailManager` (`Engine+0x308`).
3. **`dsf_VehicleDynamics` (`>= 0x13D4` B), 25 Hz Async Pipeline & `dsf_VehicleWheel` Tire/Suspension Solver (`0x008A2040..0x008BF7B0`):**
   - Dual-path vehicle render snapshot submission, 32+8 bone hierarchy, 7-needle cockpit gauge rig (`0x008A2610`).
   - 120 Hz -> 25 Hz (`0.04 s`) async dynamics pipeline (`0x008B2B40 -> 0x008B1DA0 -> 0x008C4840 -> 0x008B1E20`), all 15 worker-thread stages (`0x008BBE30..0x008BF7B0`), speed-sensitive steering/counter-steer (`0x008AF860`), 3-phase barrel-roll assist (`0x008B1620`), post-collision yaw stabilization (`0x008B17B0`).
   - `dsf_VehicleWheel` (`0x164` B × 8 slots at `VehicleDynamics+0x1AC`): 5.7 KB 3D combined-slip tire model (`0x008B8110`), progressive spring/damper/anti-roll suspension (`0x008BA900`), tire heat (`0x008B7010`), `g_SurfaceGripTable` (`0x00E37560`, 128 × `0x20` B), 12.8 KB SIMD planar AI rollout integrator (`0x008B3340`), and 1D/2D/3D Perlin noise (`0x008BB2B0..0x008BBAD0`).

*Detailed shard reports archived in `work/campaign_d/tu26_part{1..5}_report.md` and canonicalized in `symbols/*.jsonl`.*
