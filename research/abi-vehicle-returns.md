# Vehicle return types at `2e99a55`

The [five GameVehicle findings](../docs/ABI_SIGNATURE_AUDIT.md#L132) and [one PlayerVehicleMgr finding](../docs/ABI_SIGNATURE_AUDIT.md#L147) confirm conflicting source declarations. **The two locks and the matrix getter have landed definitions. The other three targets have no provider in this CI report.** A verified call target alone cannot settle a return type. The compiler names below come from the reconstructed VC9 x86 objects.

## Compiler identities and call sites

Call sites are v4 relocation addresses in hex. A dash means no call uses that spelling here. CI reports four `matched_va_mismatch` names (decoration) and six `unmatched_native` names (no provider). V4 marks the four record-return calls `unproven` and the other 14 `verified`. In these names `QAE` denotes a non-const member and `QBE` a const member. The audit grades both receiver disputes `method-cv` uncertain.

| Target | Exact COFF name | CI role | Call sites |
|---|---|---|---|
| [008D0CF0](../symbols/functions.jsonl#L17110) | `?SetCutscenePhysicsLock@GameVehicle@@QAE_NXZ` | provider | — |
| 008D0CF0 | `?SetCutscenePhysicsLock@GameVehicle@@QAEIXZ` | mismatch | 00823ECD |
| [008D0D20](../symbols/functions.jsonl#L17111) | `?ClearCutscenePhysicsLock@GameVehicle@@QAE_NXZ` | provider | — |
| 008D0D20 | `?ClearCutscenePhysicsLock@GameVehicle@@QAEXXZ` | mismatch | 00824AD0, 00824AF3 |
| [008D5100](../symbols/functions.jsonl#L17186) | `?GetWorldMatrix@GameVehicle@@QAEPBUMat44f@@XZ` | provider, resolved | 007D4502, 008D52FC |
| 008D5100 | `?GetWorldMatrix@GameVehicle@@QAEPBUMat44fEx@@XZ` | mismatch | 0051D457 |
| 008D5100 | `?GetWorldMatrix@GameVehicle@@QBEPBUMat44f@@XZ` | mismatch | 007F078E |
| [008CD230](../symbols/functions.jsonl#L16947) | `?IsActive@GameVehicle@@QAE_NXZ` | no provider | 00567445 |
| 008CD230 | `?IsActive@GameVehicle@@QAEEXZ` | no provider | 00824A97 |
| 008CD230 | `?IsActive@GameVehicle@@QBE_NXZ` | no provider | 007A55DC, 007B4717, 007CE523, 007CE59E, 008F7185 |
| [008CE490](../symbols/functions.jsonl#L17011) | `?GetSpatialRoadProxy@GameVehicle@@QBE?AU?$PtrHandleArg@USpatialRoadProxy@@@@XZ` | no provider | 004106A7 |
| 008CE490 | `?GetSpatialRoadProxy@GameVehicle@@QBE?AV?$WeakHandle@USpatialRoadProxy@@@@XZ` | no provider | 007B0801, 007B0816 |
| [007A7650](../symbols/functions.jsonl#L12648) | `?GetPlayerVehicle@PlayerVehicleMgr@@QAE?AU?$PtrHandle@VGameVehicle@@@@H@Z` | no provider | 00824922 |

## What the callers establish

- **Set / Clear.** [Set](../decomp/src/vehicle/game_vehicle_ext.cpp#L49) propagates a `bool` and short-circuits on tractor failure. [Clear](../decomp/src/vehicle/game_vehicle_ext.cpp#L60) returns the [helper’s constant true](../decomp/include/vehicle/GameVehicleExt.h#L546). Cutscene [declares](../decomp/include/cutscene/CutsceneDirectorAudio.h#L361) `uint32_t` / `void` and discards [Set](../decomp/src/cutscene/cutscene_director_audio.cpp#L213) and [both Clear results](../decomp/src/cutscene/cutscene_director_audio.cpp#L321). The database instead records `bool8_t` / `uint32_t`. Both landed `bool` signatures are the linkage candidates. Original result width needs a consuming caller or independent prototype.
- **GetWorldMatrix.** The [non-const method](../decomp/src/vehicle/game_vehicle_kinematics.cpp#L216) updates the cache timestamp and returns `const Mat44f*`. [Route](../decomp/src/citylock/route_arrows_tracking.cpp#L22) copies rows for projection and [GetHeading](../decomp/src/vehicle/game_vehicle_kinematics.cpp#L242) reads row 2. [FX](../decomp/src/fx/particle_explosions.cpp#L496) copies a [derived Mat44fEx](../decomp/include/fx/ParticleExplosions.h#L80) to call `TransformVec4`. The extension adds methods only. Check how to preserve that operation on a base matrix before changing FX. [Felony](../decomp/src/vehicle/felony_events_lists.cpp#L23) reads row 3 through a [const method](../decomp/include/vehicle/FelonyEventsLists.h#L210). That separate `QBE` spelling changes receiver qualification, leaving the pointee unchanged.
- **IsActive.** [Cockpit](../decomp/src/cockpit/cockpit_occupant.cpp#L503) expects [bool](../decomp/include/cockpit/CockpitOccupant.h#L65) and [cutscene](../decomp/src/cutscene/cutscene_director_audio.cpp#L316) expects [bool8_t](../decomp/include/cutscene/CutsceneDirectorAudio.h#L358) ([unsigned char](../decomp/include/common/dsf_integer_types.h#L5)). Both use `QAE`. The five `QBE` calls expect `bool` in [network](../decomp/src/network/sno_snv_managers.cpp#L445), [zap](../decomp/src/zap/zap_core_extended.cpp#L154), [presence and its manager](../decomp/src/zap/citylock_autopilot.cpp#L170) and [simulation](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L276). All test truth. The database describes a const receiver and a [byte at +0x5E7](../types/include/GameVehicle.h#L178). Neither storage width nor truth tests select the original C++ type. Obtain a definition or independent typed symbol for both result and receiver.

## Record returns

The [audit model](../tools/audit_abi_signatures.py#L143) adds a four-byte hidden result pointer for a member returning a record, even for a one-pointer wrapper. It predicts **4 bytes** of stack cleanup for the proxy and **8 bytes** for the player getter including the index. Neither has a `stack_checks` entry.

- **GetSpatialRoadProxy.** [AI](../decomp/src/ai/ai_vehicle_pathfinder.cpp#L24) extracts `.ptr` from [SpatialRoadProxyHandle](../decomp/include/ai/AIVehiclePathfinder.h#L245), a [PtrHandleArg with a user-defined copy constructor](../decomp/include/ai/AIVehiclePathfinder.h#L40). [Autopilot](../decomp/src/zap/citylock_autopilot.cpp#L62) tests one result for null then dereferences another. Its [class WeakHandle](../decomp/include/zap/CityLockAutoPilot.h#L67) has an implicit copy constructor. [ZapCoreExtended](../decomp/include/zap/ZapCoreExtended.h#L90) uses a struct with a user-defined copy constructor and supplies no getter call here. Both callers read the road segment at +0x78. The database describes a write of [the +0x578 pointer](../types/include/GameVehicle.h#L145) through `void **out_proxy`, consistent with either hidden storage or an explicit output argument.
- **GetPlayerVehicle(int).** [Cutscene](../decomp/src/cutscene/cutscene_director_audio.cpp#L305) passes zero, checks `.m_ptr` and tests towing through [GameVehiclePtr](../decomp/include/cutscene/CutsceneDirectorAudio.h#L114), a [PtrHandle](../decomp/include/cutscene/CutsceneDirectorAudio.h#L90). The [VehicleHandle declaration](../decomp/include/vehicle/GameVehicleExt.h#L342) has no emitted reference here. Its [wrapper](../decomp/include/vehicle/GameVehicleExt.h#L57) adds a user-defined copy constructor. The imported database prototype returns `void*` directly, predicting only four bytes for the index. The [phase 3 prototype](../tools/integrate_phase3.py#L72) places `GameVehicle **out` before the index. The [attachment test](../tests/test_headers.c#L42) models vehicle selection only.

For both getters, seek independent evidence of caller-provided storage, argument order, callee cleanup and the returned address. Even matching stack usage cannot identify the wrapper or distinguish explicit output from an implicit result buffer. That requires a typed provider or original declaration and evidence for copy semantics.

## Reproduce offline

Under `build/`, filter `abi_2e99a55.json` → `findings` for `level == "confirmed"`, `code == "return"` and the six qualified names above. Check `method-cv` and `stack_checks` separately. In `ci_v4_integrity23/report.json` select `units[].coff.definitions[].name` and `units[].coff.undefined` keys starting with the exact `?method@class@@` prefix. Look up each full string in `resolved` and `unresolved`.

Check CI `relocation_evidence.input_digest` equals `relocs/v4_local_slots_5.json` → `input_digest`. Select v4 `sites` with `kind == "call"` and the six targets. Join CI undefined references to v4 by path, exact symbol, caller, offset and target against `file`, `symbol`, `function`, `va - function` and `target` (hex addresses). All 17 references join. The 18th site is the same-unit `GetHeading` call.
