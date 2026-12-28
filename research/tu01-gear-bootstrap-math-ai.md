# TU-01 — Ubisoft Gear 3.16.00 Runtime, CoreMath, Bootstrap & AIManager (`0x00401000–0x00410000`)

**Campaign D Wave D3 Exhaustive Closure:** `412 / 412` functions (`100%` across `tu01_part1` [206] and `tu01_part2` [206]).

## Architectural Overview
1. **Ubisoft Gear 3.16.00 Core Runtime (`0x00401000..0x0040829F`, 273 funcs):**
   - `tu01_part1` (`0x00401000..0x00406F90`, 206 funcs) + first 67 funcs of `tu01_part2` are **Ubisoft Gear 3.16.00** (`"3.16.00"`, `"GearStartUp-End"`, `"Gear Fixed-Size Allocator"`): `Gear::Array<T>`, `Gear::HashMap<String,void*>`, 8-byte COW narrow/UTF-16 strings, `g_GearMemoryManager` (`0x01D726EC`) with 2-level 4 KiB page-table allocator (`0x01D726F0`), 5 file devices (`DebugDevice`, `DiskDevice`, `MemDevice`, `StdioDevice`, `TcpClientDevice`) + alias mounts (`game:=`/`dvd:=`/`host:=`), tokenizer, Win32 threads/recursive mutexes (`Os::CoreTaskResolveHostName`), and sockets.
2. **Reflections Native Bootstrap & CoreMath (`0x004082B0..0x0040F2A0`, 76 funcs):**
   - Reflections' own native code begins at `Array_Construct` (`0x004082B0`), LIFO `_atexit` singleton destructor chain (`0x00408390`), `Engine_GetSingleton` (`0x0040A690`), `ClassFactory_DestroyObjectPtr` (`0x0040F2A0`), and PC 1.04 version strings (`0x0040A750`/`0x0040A760`).
   - Fast trig & SIMD math (`0x00408470..0x0040A600`, 63 funcs) — correcting Wave 1 `0x00408470` (`zapcontroller_ZapCameraGetTargetHeading`) as generic **`Math_FastAtan2`** (24+ callers across AI, Vehicle, Camera, Particles).
3. **`RoadAtlasLoader`, Physics/Particle Bridges & `dsf_AIManager` (`0x0040A7C0..0x0040FF30`, 63 funcs):**
   - `RoadAtlasLoader` (`0x0040A7C0..0x0040ADD0`): 37-pointer chunk relocator, 61-bucket ID hash map (`0x00F0113C`), `mt_shortcut_02a/02b` spawn exclusion filter (`0x0040ACF0`), and Road Atlas Lua modules at `Engine+0x4A4`/`+0x4A8`.
   - Confirmed **`Engine+0x138`** = **`dsf_AIManager`** (vtable `0x00DD6814`, `>= 0x75174` B; full lifecycle + `g_AIDrivingParamsPresets @ 0x00FE7F60`, stride `0xD4`) and **`Engine+0x144`** = **`dsf_AIRoadNetwork`**.

*Detailed shard reports archived in `work/campaign_d/tu01_part{1..2}_report.md` and canonicalized in `symbols/*.jsonl`.*
