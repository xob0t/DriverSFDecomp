# TU-28 Complete Closure — Vehicle Trajectory/Avoidance, Chunk Streamer, ZLib & Road Atlas (`0x008F0000–0x00920000`)

**Coverage:** **531 / 531 functions (`100.0%`)** across Campaign E Wave E2 (`TU-28_p01..p03`).

## Key Architectural Recoveries
- **Vehicle Trajectory, Arbiter & Traffic Avoidance (`0x008F07B0–0x008FAF90`):**
  - `dsf_LaneTrackDataService` (`Engine+0x7A8`, pools `0x57`/`0x58`), `dsf_VehicleTrajectoryPoolMgr` (`Engine+0x7A0`, pools `0x4B`×700 / `0x4C`×76, SIMD cubic Bezier handle solver & 4-substep ground snapping), `dsf_VehicleCarrierCallbackMgr` (`Engine+0x7AC`), 10-slot 120 Hz `dsf_DemoVehiclePathFollower`, 48-vehicle dynamic physics arbiter (25 anchors), and `dsf_TrafficAvoidanceManager` (`Engine+0x7B4`, 163-bucket SP/MP lane obstacle hash tables).
- **`'CHNK'` v3 Streamer, 2.5 MiB Spool Buffer & ZLib 1.2.5 (`0x008FB080–0x00903F60`):**
  - Full `0x5618`-byte `dsf_ChunkReader`/Writer (`0x3E3E3E3E` padding), `dsf_ThreadAffinityGuard`, shared `0x280000`-byte spool buffer, complete statically linked **zlib 1.2.5** (`adler32`, slicing-by-4 `crc32`, `deflate`/`inflate`, `compress2`/`uncompress`), and bounded string utils (correcting Wave-1 false positive `0x00903BB0` `movie_Open` → `Str_CopyNSafe`).
- **Road Atlas Geometry, Signal Shader & Spatial KD-Tree (`0x00904030–0x0091F770`):**
  - Two-pass binary Road Atlas relocation binding all 10 global road tables (`0x016DA804–0x016DA828`), `dsf_RoadSegment` (`0x34` B, incl. Lombard Street hairpin flag `0x800`), `dsf_RoadOffsetCurve` (`0x0C` B base of `dsf_RoadLane` `0x24` B & `dsf_RoadPavement` `0x1C` B), `dsf_TrafficLaneConnector` / `dsf_JunctionLaneBezier` (cm-quantized Bezier + crown profiles `0x00E3E790`), `dsf_RoadSplineSpan` (`0x50` B), `dsf_TrafficLightRenderHelper` (`0x1F0` B, 20 lights → `g_ShaderConstId_TrafficLightColor` `0x00F40174`), `dsf_CubicBezierCurve`, `Traffic_PickWeightedModel` (`0x00916870`), and the 350 m `dsf_RoadSpatialGrid` + 8-byte-node boundary KD-tree SIMD query engine.
