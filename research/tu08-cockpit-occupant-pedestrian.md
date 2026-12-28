# TU-08 Complete Closure — Character Update Scheduler, Cockpit Arms, Occupants & Pedestrians (`0x00560000–0x00580000`)

**Coverage:** **334 / 334 functions (`100.0%`)** across Campaign E Wave E2 (`TU-08_p01`, `TU-08_p02`).

## Key Architectural Recoveries
- **`dsf_CharacterUpdateScheduler` (`Engine+0x2A4`, `0xC53D4` B, `ClassFactory 0xA9`):** Complete 6-slice async update scheduler driving 7 typed channels across `primary_task_group` (InCarArms `+0x10`, Pedestrians P0/P1 `+0x450`/`+0x45710`, VehicleOccupants `+0x8A9D0`, CutsceneChars `+0xC0910`) and `secondary_task_group` (OutdoorChars `+0x9AD10`, CirclingRavens `+0xAD690`), with shared `0x120`-byte `dsf_CharacterUpdateResult` command buffers and 6×6 cyclic slice-lag table (`0x00DE3F60`).
- **`dsf_PedestrianPropManager` (`Engine+0x2AC`, vtable `0x00DE3C98`):** 256-slot held-accessory pool (`0x88` B with damped pendulum physics & ballistic/Havok detachment) + 64-slot dropped-accessory pool (`0xD8` B).
- **Character Hierarchy (`dsf_CharacterBase` `0x32C` B):** Full lifecycles for `dsf_InCarArms` (`0x3A4` B, 120 Hz Perlin wheel jitter, 8-state steering/horn/gearshift/crash FSM), `dsf_VehicleOccupant` (`0x39C` B, 20 Hz G-force lean, 4-band hysteresis wheel lock `45°/230°/90°/60°`, 4×4 crash reactions, procedural head look-at), `dsf_Pedestrian` (`0x3B4` B, 20 Hz sidewalk/crossing/low-LOD worker, 8-octant dive/dodge, 3-layer vehicle OBB push-out, parabolic road-crown camber), `dsf_OutdoorCharacter` (`0x358` B) + `dsf_CirclingBirdTask` (`0x68` B), and `dsf_CutsceneCharacter`.
- **`dsf_PedestrianZoneGrid` (`0x10140` B):** 48-slot LRU sidewalk chain cache, 1,024-slot polyline pool, 8-segment cubic Bezier corners, 110 m horizon spawning, and 16-slot vehicle/flying-prop hazard tables.
