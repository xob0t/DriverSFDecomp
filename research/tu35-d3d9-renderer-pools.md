# TU-35 Complete Closure — Low-Level D3D9 Renderer, Resource Pools, DRSP Loader & Async Task System (`0x00BA0000–0x00BC8800`)

**Coverage:** **755 / 755 functions (`100.0%`)** across Campaign E Wave E3a (`TU-35_p01..p04`).

## Key Architectural Recoveries
- **Geometry Bounds, Culling & Compression Codecs (`0x00BA08A0–0x00BA8F60`):** PCA + iterative Jacobi 3×3 eigensolver OBB fitter (`RenderBoundsBox_FitOBBFromPoints`), 4-wide SoA SAT frustum culler (`ShiftHierarchy_BuildLeafMask`), table-driven pre-inverted IEEE CRC32 (`0x00BA6DE0` / 16-bit XOR-folded `0x00BA6E10` with `0x00E97C20`), smallest-three 32-bit quaternion / 10:10:10 vec3 / 16-bit octahedral normal codecs, and software CPU `DXT1` (BC1) & `DXT5` (BC3) UV texture sampler (`0x00BBF030–0x00BBF9D0`).
- **`dsf_GraphicsManager` (`Engine+0x00C`), `dsf_ResourceManager` (`0x01732BF0`) & 21 Dual-Lane Range Pools (`0x00BA9560–0x00BB6940`):**
  - `graphics.ini` loader/saver, High/Medium/Low quality presets, `DrawListThread` semaphore sync, 13,024-slot transient resource ID allocator, 32,768-bucket/45,000-node resource hash table, and double-buffered 4 MiB dual-ended frame scratch arena (`0x019B0C9C`).
  - `dsf_ResourceObjectPoolOwner` (`0x019B3BE0`): 21 dual-lane (SYS/GPU) coalescing range-pool sets configured by `0x00FD25D0`/`0x00FD2678` with live peak MiB telemetry.
  - Managed GPU resource FourCC hierarchy under `vftable_GraphicsResource` (`0x00E980A8`): `_TEX` (`0x28` B), `_IDX` (`0x40` B), `_VRT` (`0x48` B), `_SML` (`0x50` B), `_GPU` (`0x1B0` B), `_MAT`, `_RDT` (reserved backbuffer IDs `0x55555555_55555556`/`57`).
- **`g_D3D9Device` (`0x019B0CD0`, `0x2C38` B), `DRSP` 7-Pass Streamer & Render Queue (`0x00BAF250–0x00BC7AD0`):**
  - Full D3D9 device wrapper (mode enumeration, 16:9 letterbox clamp & `StretchRect` present blit, state caches, 2,047 occlusion queries, full lost-device reset, paired 3-frame LRU texture/buffer recycle caches).
  - 10-state `'MDXN'` v3 + 7-pass time-sliced `'DRSP'` asset loader (`TEXC → GPCH → MACO → SBMC → VXCK → IXCK → MDID`) with automatic vertex repacking and `D3DXGetShaderConstantTable` direct sampler reflection (`0xA115C0DE` sentinel).
  - `dsf_RenderQueueManager` (`0x130158` B, 64-bit sort-key introsort), custom COM `dsf_D3D9EffectStateManager` (`0x00E986C8`), and SPU-style `dsf_RenderQueueFilter` (`128`-bit `movmskps` redundant-state diffing across 256 shader constants, 34 render states, 220 sampler states).
- **Lock-Free Work-Stealing `AsyncTaskSystem` (`0x00BC7D00–0x00BC8780`):** `LOCK CMPXCHG8B` generation-tagged MPMC ring queue (`dsf_LockFreeRingQueue`), 4 inline `0x38`-byte `dsf_AsyncTaskGroup`s with dynamic 8-element range chunk splitting, and `"BackgroundThread"` workers.
