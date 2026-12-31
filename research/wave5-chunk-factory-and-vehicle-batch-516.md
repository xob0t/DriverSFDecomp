# Pass 516 — Track B Wave 5 ODR/UB Hardening + 65 Native Chunk/ObjectPool/Input/Vehicle Matches

## Summary

Pass 516 lands two coupled tracks verified together on MSVC 2008 SP1 (`dsf-build`) with zero regressions:

1. **Track B Wave 5 (Header/ODR/UB/Reloc Hardening, 99 files):**
   - Unified canonical headers across `zap/`, `replay/`, `ai/`, `common/`, `vehicle/`, `core/`, `cutscene/`, and `world/` (`ZapLevel.h`, `PlayerZapState.h`, `ZapTimeController.h`, `ZapVehicleListMgr.h`, `ZapCameraTargetController.h`, `PlayerZapTransitionMgr.h`, `ZapVehicleDeletionListener.h`, `ReplayStream.h`, `ReplayDirectorTrack.h`, `AIRouteManagers.h`, `FixedPoolContainer.h`, `VehicleSpatialGrid.h`, `FrameScheduler.h`, `IReplayClient.h`, `InputControlSetManager.h`, `GameplayTracking.h`, `LineSegmentQuery.h`, `CutsceneKeyframeStream.h`).
   - Slashed `type_registry.py` errors by **`-108` (`1,199 -> 1,091`)** and warnings by **`-76` (`2,722 -> 2,646`)** with **`0` parse errors** and **`0` unchecked headers**.
   - Slashed `audit_ub_false_positives.py` `MEDIUM` findings by **`-20` (`83 -> 63`)** while keeping **`CRITICAL: 0`**, **`HIGH: 0`**, and **`parse_errors: {}`**.
   - Unified `ObjectPool_Destroy(int32_t)`, `ClassFactory_CreateService` (`ClassFactoryHandle`), `ChunkReader::ReadEntry`, and `DynamicVehicleActor::RestoreNormalPhysics() -> bool` across all callers to maintain **`0` confirmed ABI conflicts** and **`0` `matched_va_mismatch`**.
   - Updated `symbols/fields.jsonl` (`dsf_InputControlMap.slots`, `5120 -> 5124 B` `dsf_InputControlSlotArray`) to reflect the exact 128-slot array + trailing 4-byte count layout.

2. **Track A (+65 Native PC 1.04 Reflections-Engine Functions, +4,607 Bytes):**
   - **`decomp/src/world/chunk_spool_pool.cpp` + `decomp/include/world/ChunkSpoolPool.h` (+22 functions):**
     - `ChunkReader` (`ChainRead`, `ChainWait`, `ChainBusy`, `Seek`, `ReadPayload`, `BeginStream`, `ReadSubChunk`, `ReadFixedArray`, `ReadPtrArray`, `ReadRawEntries`), `SpoolSystem` (`Update`, `IsStalled`), `ObjectPool` (`GetFreeCount`, `Alloc`, `Free`), `VehicleSpecManager` (`LoadResource`), and `CriticalSection` / `ObjectPool.h` / `VehicleSpecManager.h` canonical headers.
   - **`decomp/src/common/input_factory_leaves.cpp` + `decomp/include/common/InputFactoryLeaves.h` (+22 functions):**
     - `InputActionMap` (`Init`, `BindDigitalAction`, `BindAnalogAction`, `BindCompositeAction`, `FindOrInsertSlot`, `RegisterAction`, `Clear`), `ControlRemapper` (`BeginRemap`), `ClassFactory` (`CreateService`, `FreeObject`, `MakeObject`, `ClassOf`), and `VehicleProviderEF` (`FindBySpid`).
   - **`decomp/src/vehicle/vehicle_manager_batch3.cpp` + `decomp/include/vehicle/VehicleManagerBatch3.h` (+21 functions):**
     - `VehicleDeletionCallbackNode::ReleaseLuaRef`, `GameVehicleManager` (`AddDefaultVehicleSimAnchor`, `DispatchDynamicVehicleAsyncUpdate`, `GetActiveVehicleCount`, `ShutdownDeletionCallbacks`, stagger/async update helpers), `VehicleRenderDamageComponent::SetPartPresent`, and `DynamicVehicleActor` / `GameVehicle` control & callback methods.

## Live Verification Results (MSVC 2008 SP1 / `dsf-build`)

| Gate | Pass 515 | Pass 516 | Delta |
| --- | ---: | ---: | ---: |
| Tracked native matches (`landing_gate.py`) | `6,572 / 18,242` (`36.03%`) | **`6,637 / 18,242` (`36.38%`)** | **`+65`** |
| Matched native bytes (`landing_gate.py`) | `506,024 B` (`12.2906%`) | **`510,631 B` (`12.4025%`)** | **`+4,607 B`** |
| `verify_relocs.py` verified / unproven / failed / conflicts | `6,194 / 378 / 0 / 0` | **`6,251 / 386 / 0 / 0`** | **`+57` verified, `0` failed** |
| `ci_compile_link_diag.py` headers / TUs / duplicates / `/W3` | `563/563`, `177/177`, `0`, `11` | **`589/589`, `180/180`, `0`, `11`** | **`+26` hdrs, `+3` TUs, `0` new warns** |
| `ci_compile_link_diag.py` resolved / unresolved / `matched_va_mismatch` | `1,713 / 1,678 / 0` | **`1,738 / 1,721 / 0`** | **`+25` resolved, `0` mismatch** |
| `audit_abi_signatures.py` confirmed conflicts | `0` | **`0`** | **`0`** |
| `type_registry.py` errors / warnings / unchecked headers | `1,199 / 2,722 / 0` | **`1,091 / 2,646 / 0`** | **`-108` errors, `-76` warnings** |
| `audit_ub_false_positives.py` `CRITICAL` / `HIGH` / `MEDIUM` / parse errors | `0 / 0 / 83 / 0` | **`0 / 0 / 63 / 0`** | **`-20` MEDIUM** |
| `audit_decomp_quality.py --check` | `0` errors (`1,012/1,012` SIZE) | **`0` errors (`1,012/1,012` SIZE)** | **`0` errors** |
| `tests/test_shared_layouts.py` | `31/31 OK` | **`32/32 OK`** | **`+1` test** |
| `tests/test_reloc_bypass_proof.py --live` | `12/12 OK` | **`12/12 OK`** | **`OK`** |
| `DSF_RELOC_LIVE=1 tests/test_verify_relocs.py` | `93/93 OK` | **`93/93 OK`** | **`OK`** |
