# Pass 427 — Wave 5 ODR Size-Drift Fixes, Batch 2 COMDAT Consolidation (`000F07A4`), & Dead-Code `MEDIUM` UB Squeeze (`000F07A8`)

Combined two Wave 5 non-PV consolidation and UB-elimination audits across 54 modified files and 14 new global-namespace headers (net `-516` lines of duplicate code):

1. **`000F07A4` — 6 Cross-TU ODR Size-Drift Fixes & 60 Duplicate COMDAT Consolidations:**
   - Fixed 6 genuine cross-TU ODR size-drift bugs: `VehicleHandle` (`CommentaryVehicleHandle` 8 B vs shared 4 B `vehicle/VehicleHandle.h`), `FloatInVec` (`ScalarFloatInVec` 4 B vs 16 B SIMD), `RuntimePropHandle` (unified zero-init ctor in `world/RuntimePropHandle.h`), `ZeroVec4` (`AIZeroVec4` in `AIVehicleAgentState.h`), and `CommonInterfaceBase`/`FrameSchedulerTaskBase` (unified in `audio/FrameSchedulerTaskBase.h`).
   - Consolidated 60 duplicate non-PV COMDAT definitions into 14 new global-namespace headers (`lua/LuaReflectionModuleBase.h`, `common/SimClock120Hz.h`, `vehicle/GameVehicleHandle.h`, `vehicle/VehicleHandle.h`, `vehicle/PhysicsVehicleHandle.h`, `common/ServiceHandle.h`, `common/FixedString68.h`, `world/RuntimePropHandle.h`, `audio/FrameSchedulerTaskBase.h`, `network/INetBase.h`, `zap/IZapTransitionTaskBase.h`, `common/IPropSystemListener.h`, `zap/IntrusiveCallbackNode.h`, `common/ClassFactoryPtr.h`) plus existing `common/IActiveLifeBehaviour.h`, preserving exact VC9 COMDAT mangling (`268 -> 282` headers, all `/W3` clean).
   - Unifying `LuaReflectionModuleBase` across the 5 Lua module headers eliminated **`-30` failed `vtable_slot` observations (`354 -> 324`)**, **`-32` `vtable_slot` review notes (`795 -> 763`)**, and **`-2` unproven `vtable_slot`s (`519 -> 517`)** (`0` dashboard regressions).
2. **`000F07A8` — Final Non-PV `MEDIUM` UB Dead-Code Squeeze (`92 -> 89`, `-3`):**
   - Removed unused `ViewportLayerFlagList::PushBack` (`GraphicsResourceMgr.h:318`), unused `DeferredFreeArray::PushBack` (`LaneTrackDataService.h:146`), and unused `AnchorHandlePod`/`MakeAnchorHandlePod`/`ScoreActiveDynamicVehiclesForAnchor` (`VehicleSimArbiter.h`), reducing `MEDIUM` UB **`92 -> 89`** (`count-index` `33 -> 31`, `wrapper` `22 -> 21`; total UB **`512 -> 509`**).

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B).
- `python tools/verify_relocs.py --jobs 4`: failed relocation observations drop **`636 -> 606` (`-30` `vtable_slot`: `354 -> 324`)**, unproven fields drop **`-2`** (`vtable_slot` `519 -> 517`), review notes drop **`-32`** (`795 -> 763`); dashboard coverage holds `2,773` verified (`227,854` B), `337` unproven, `397` failed (`0` regressions).
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`, `--baseline integration426/paired-ci/report.json`): **`282/282` headers (+14)**, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `985` resolved, `2,569` unresolved, **`Gate findings: 0`**.
- `python tools/audit_ub_false_positives.py`: **`MEDIUM` UB drops `92 -> 89` (`-3`)**, total UB drops **`512 -> 509`** (`0` added).
- `python tools/audit_abi_signatures.py`: `45` confirmed, `0` safe, `382` uncertain, `1,743` stack checks (`0` added/removed).
- `python tools/audit_decomp_quality.py --check` (`0` errors, `0` PV changes, 3 steering registry rows refreshed), `generate_dashboard.py --prev-dashboard` (`regressions.changes == []`), and `tests/run_all.ps1`: PASS.
