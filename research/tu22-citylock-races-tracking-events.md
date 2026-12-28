# TU-22 — CityLock, RouteArrows, Races, GameplayTracking, HeliCam & TrafficEvents (`0x007D0000–0x007F0000`)

**Campaign D Wave D3 Exhaustive Closure:** `505 / 505` functions (`100%` across `tu22_part1..3`: 169 + 169 + 167).

## Architectural Overview
1. **`CityLockManager` (`Engine+0x68C`) & `RouteArrowsManager` (`Engine+0x6A4`) (`0x007D01B0..0x007D61D0`):**
   - Boundary polygon queries, `"ForceInsideProgressionBoundaries"` pushback, world/minimap mask shaders (`0x00F4017C..0x00F4018C`), 2-stage spool sync for `Engine+0x1D0`/`+0x1D4`, 12-slot `"progression_wall"` physics barriers, and 200-entry `CityLockBarrierBuilder`.
   - `RouteArrowsManager`: 2-player (`0x23A0` stride) 10-marker world-arrow renderer (nearest-10, race-route, checkpoint-tracker modes).
2. **`GameplayTracking` (`Engine+0x6B4` / `Engine+0x6B8`, `0x007D6400..0x007DD000`):**
   - 120 Hz -> 15 Hz telemetry/stats hub (`GameplayDrivingTracker` incl. Lombard Streak achievement `0x31`, `GameplayZapTracker`, `GameplayPositionTracker`, `GameplayMissionTracker`, 16 confirmed `dsf_ProfileBlob` stat offsets) and Ubisoft telemetry dispatcher (`0x3D0` B at `Engine+0x6B8`).
3. **Race Managers, `RaceRoute` & `RadiusCallback` (`0x007DD100..0x007E8560`):**
   - `dsf_RaceManager` (`Engine+0x6A8`, `0x108` B, `ObjectPool 0x28`, `ClassId 0xBB`), `dsf_OnlineRaceManager` (`Engine+0x6AC`, `0x2990` B, 8-slot player map), `dsf_RaceInstance` (`0x2988` B, 8 Hz update `0x007E7820`), shared `0x1C0C`-byte 256-segment `dsf_RaceRoute`, and `dsf_RadiusCallback` (`Engine+0x6BC`, `ObjectPool 0x29`, 4 Hz proximity sphere callbacks).
4. **Gameplay Controllers & Dynamic World Event Managers (`0x007E3000..0x007EFEE0`):**
   - Newly resolved `Engine` slots: `Engine+0x6C4` (`dsf_FollowVehicleController`, `0x5C4` B), `Engine+0x6C8` (`dsf_HeliCam`, 13-state scan/zap FSM + 600 m reticle picker `0x007E5010`), `Engine+0x6CC` (`dsf_VehicleLauncher`, `0x870` B, ballistic homing solver `g = -17.0 m/s^2`), `Engine+0x6D4` (`dsf_NetworkTrafficNoMansLand`, `0x8BC` B), `Engine+0x6D8` (`dsf_InterestingVehicleManager`, `0x29B4` B, 17 spatial zones), and `Engine+0x6DC` (`dsf_TrafficEventsManager`, `0x64C` B, `ObjectPools 0x2B/0x2C`, `dsf_TrafficEvent` `0x1B8` B).

*Detailed shard reports archived in `work/campaign_d/tu22_part{1..3}_report.md` and canonicalized in `symbols/*.jsonl`.*
