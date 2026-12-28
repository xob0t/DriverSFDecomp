# TU-18 — Minimap, 3D WorldMap, Movie/PIP & Civilian Traffic (`0x0075A000–0x00780000`)

**Campaign D Wave D1 Exhaustive Closure:** `350 / 350` functions (`100%` of TU-18 exported functions across 2 shards: `tu18_part1..2`).

## Architectural Overview

1. **Minimap, 3D Pause Map & Procedural Road Mesh (`0x0075A190..0x007689C0`)**
   - `MspaceTable` (`0x0075A190..0x0075A300`): 7-slot `dlmalloc` `mspace` arena pool table (`LuaHeap_InitArena`, `DeleteLuaState`, `BinkPlayer` pool).
   - `dsf_MinimapManager` (`Engine+0x760`): dual-viewport (`2 × 0x1A120` B) minimap renderer with 3 render targets (`1024×720` shared + two `432×304`), 32×32 San Francisco district table (`0x00F29958` -> `L_iCurrent_City_Zone`/`iRoad_Sign`), circular rim-clamping (`0x0075DC30`), `dsf_MinimapUnderTrailerArrows` (`+0x10C24`), and `dsf_MinimapPlayerMarker` (`+0x19F24`).
   - `dsf_WorldMap3DRenderer` (`Engine+0x0F0`, vtable `0x00E2B474`): interactive 3D pause/city world map (`3100..5200m` altitude bounds, 10 input bindings, zoom SFX, 3D markers).
   - `dsf_MinimapRoadMesh` (`0x6800C` B procedural road-ribbon + mitered junction-fan tessellator `0x00766270`) and `dsf_MinimapRoadTileGrid` (29×29 = 841 San Francisco road tiles, vtable `0x00E2B608`).

2. **MoviePlayer & Picture-in-Picture (`0x0076BF20..0x0076EE50`)**
   - `dsf_MoviePlayer` (`Engine+0x748`, vtable `0x00E2B6B4`, correcting prior `replay_or_cutscene_timer_748`): wraps `dsf_BinkPlayer*` (`+0x90`), `Engine+0x1E8` CRC32 synced tracks, and `MovieDraw` (`0x0076C5D0`) YUVA compositing.
   - `dsf_PIPManager` (`Engine+0x74C`): `832×288` top-left RT (`playfmv `/`preview `/occupant-anim modes, `pip_camera_01..15` -> slots `0x1D..0x2B`, velocity sway) plus companion `256×256` top-right `dsf_PIPMirror` (vtable `0x00E2B8A4`).

3. **Civilian Traffic Simulation & Analytical Lane Flow (`0x00768AD0..0x0077FD60`)**
   - `dsf_CivilianTrafficManager` (`Engine+0x758`, vtable `0x00E2B8F8`, exact **`0x5CA9F4`** bytes):
     - `active_road_pool`: 512 × `0x280C` B
     - `dsf_TrafficRoadSelector` (`+0x50182C`, `0x1E0C` B)
     - `dsf_TrafficSlotPool` (`+0x503648`, 12,000 × `0x24` B)
     - `dsf_TrafficVehiclePool` (`+0x56CDDC`, 500 × `0x2FC` B + 25-class dirt/damage table)
     - `carrier_callback_map` (`+0x5CA300`, 16-entry sorted map), `reservation_map` (`+0x5CA418`, 37-bucket hash map), `unstopped_lane_chains` (`+0x5CA858`)
   - `setTrafficStoppedOnOff` (`0x0076FD30`) vs `setTrafficAbandonedOnOff` (`0x0076FDD0`): toggles `traffic_stopped` (`+0x5CA84D`) / snapshots `traffic_stop_time` (`+0x5CA850`) vs `traffic_abandoned` (`+0x5CA854`), gating abandoned-car yaw skew (`0x00776670`), 40% open doors (`0x0077ADA0`), and light suppression (`0x00779960`).
   - Closed-loop `dsf_TrafficLaneTrack` (`0x7FC` B, 400-slot pool `0x01390A18`), cosine red-light/junction slowdown waves (`0x0077B3D0`/`0x0077B580`/`0x0077B790`), 12.7 KB `TrafficVehicle_PlanAndStepTrajectory` (`0x00776670`), elevated bridge camera culling (`0x0077EE60`), and `AIRoadHandle_QueryTrafficOverlay` (`0x0076EEA0`).

*Detailed per-shard tables archived in `work/campaign_d/tu18_part{1..2}_report.md` and canonicalized in `symbols/{functions,globals,fields,vtables}.jsonl`.*
