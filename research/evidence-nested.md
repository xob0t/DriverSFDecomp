# Nested field widths in the PC 1.04 ABI audit

The [backlog](../docs/VERIFICATION_BACKLOG.md#L10) and [v4 checkpoint](verification-v4.md#L59) count **findings**. Of [4,266 field comparisons](../docs/ABI_SIGNATURE_AUDIT.md#L24), 61 disagree on width and none on starting offset. The [22 nested findings](../docs/ABI_SIGNATURE_AUDIT.md#L26) cover **21 distinct ledger pairs across 19 owners**. The [two array comparisons](../docs/ABI_SIGNATURE_AUDIT.md#array-storage-and-trailing-counts) concern two other owners. The remaining 37 have neither annotation. [All 61 remain uncertain](../docs/ABI_SIGNATURE_AUDIT.md#L189). None resolves a declaration conflict or identifies a [menu return type](verification-v4.md#menu-controller-return-types).

## Exact nested boundaries

The [comparison](../tools/audit_abi_signatures.py#L395) measures a whole header member against the first ledger row. In each of these findings, [two nested fields](../tools/audit_abi_signatures.py#L592) cover two contiguous `confirmed-static` rows exactly. The first row holds the storage below. The next four bytes hold a count or size in 21 findings and a [string length](../decomp/include/cutscene/CutsceneTrackTypes.h#L195) in one. Offsets are relative to the named owner.

| Header member | Findings | Start | Storage bytes | Trailing word | Ledger lines |
|---|---:|---:|---:|---:|---:|
| [`AIVehicleController.m_trackedTargets`](../decomp/include/ai/AIVehiclePathfinder.h#L600) | 1 | `+0xBC0` | 200 | `+0xC88` | [848–849](../symbols/fields.jsonl#L848) |
| [`AudioEmitter.m_activeEvents` (manager)](../decomp/include/audio/AudioManager.h#L201), [subsystems](../decomp/include/audio/AudioSubsystems.h#L445) | 2 | `+0x2C` | 320 | `+0x16C` | [1151–1152](../symbols/fields.jsonl#L1151) |
| [`CutsceneMoodTrack.m_moodInstanceName`](../decomp/include/cutscene/CutsceneTrackTypes.h#L662) | 1 | `+0x88` | 28 | `+0xA4` | [2006–2007](../symbols/fields.jsonl#L2006) |
| [`FontManager.m_fonts`](../decomp/include/ui/UiFontDialog.h#L336) | 1 | `+0x8` | 40 | `+0x30` | [2936–2937](../symbols/fields.jsonl#L2936) |
| [`LaneTrackData.m_entries`](../decomp/include/vehicle/LaneTrackTrajectory.h#L301) | 1 | `+0x14` | 3,120 | `+0xC44` | [3966–3967](../symbols/fields.jsonl#L3966) |
| [`LowLevelAIDynamicManager.m_activeRequests`](../decomp/include/ai/AIPathManagerStuck.h#L362) | 1 | `+0x4` | 96 | `+0x64` | [4083–4084](../symbols/fields.jsonl#L4083) |
| [`LowLevelAIPathManager.m_pendingTasks`](../decomp/include/ai/AIPathManagerStuck.h#L345) | 1 | `+0x4` | 96 | `+0x64` | [4125–4126](../symbols/fields.jsonl#L4125) |
| [`MinimapManager.m_deletionListenerVehicles`](../decomp/include/minimap/MinimapMspace.h#L477) | 1 | `+0x34274` | 256 | `+0x34374` | [4305–4306](../symbols/fields.jsonl#L4305) |
| [`MinimapViewport.m_highlightedVehicleModels`](../decomp/include/minimap/MinimapMspace.h#L411) | 1 | `+0x1091C` | 512 | `+0x10B1C` | [4347–4348](../symbols/fields.jsonl#L4347) |
| [`MoodManager.m_pendingLuaCallbacks`](../decomp/include/network/MoodLoadingOnlineError.h#L604) | 1 | `+0x4` | 64 | `+0x44` | [4435–4436](../symbols/fields.jsonl#L4435) |
| [`PlayerAnalysisChannel.m_ignoredVehicleRoles`](../decomp/include/vehicle/PlayerAnalysisFelony.h#L596) | 1 | `+0xE0` | 12 | `+0xEC` | [5683–5684](../symbols/fields.jsonl#L5683) |
| [`ReplayVehicleManager.m_destroyedSamples`](../decomp/include/replay/ReplayVehicle.h#L332) | 1 | `+0x28778` | 33,792 | `+0x30B78` | [6617–6618](../symbols/fields.jsonl#L6617) |
| [`ResourceManager.release_list`](../decomp/include/render/GraphicsResourceMgr.h#L126) | 1 | `+0x15E090` | 131,072 | `+0x17E090` | [6652–6653](../symbols/fields.jsonl#L6652) |
| [`ShiftAsrdAtrdOwner.m_asrdWrappers`](../decomp/include/world/ChunkProvidersAsync.h#L339) | 1 | `+0x0` | 76 | `+0x4C` | [7181–7182](../symbols/fields.jsonl#L7181) |
| [`ShiftAsrdAtrdOwner.m_atrdWrappers`](../decomp/include/world/ChunkProvidersAsync.h#L340) | 1 | `+0x50` | 76 | `+0x9C` | [7183–7184](../symbols/fields.jsonl#L7183) |
| [`ShiftSceneTracking.m_grtdTiles`](../decomp/include/world/WorldStreaming.h#L595) | 1 | `+0x4` | 76 | `+0x50` | [7322–7323](../symbols/fields.jsonl#L7322) |
| [`SoundAmbienceOverrideService.m_spatialZones`](../decomp/include/audio/Sim120HzAudioBridge.h#L432) | 1 | `+0x30` | 512 | `+0x230` | [7519–7520](../symbols/fields.jsonl#L7519) |
| [`TrafficRoadSelector.m_wantedRoads`](../decomp/include/minimap/TrafficRoadSelector.h#L617) | 1 | `+0x0` | 4,096 | `+0x1000` | [8055–8056](../symbols/fields.jsonl#L8055) |
| [`VehicleShadowManager.m_instances`](../decomp/include/core/VehicleShadowEngineSlots.h#L263) | 1 | `+0x18` | 256 | `+0x118` | [8683–8684](../symbols/fields.jsonl#L8683) |
| [`VehicleShadowManager.m_renderTargets`](../decomp/include/core/VehicleShadowEngineSlots.h#L264) | 1 | `+0x11C` | 512 | `+0x31C` | [8685–8686](../symbols/fields.jsonl#L8685) |
| [`VehicleSimulationArbiter.m_anchors`](../decomp/include/vehicle/VehicleSimArbiter.h#L629) | 1 | `+0xBC0` | 100 | `+0xC24` | [8703–8704](../symbols/fields.jsonl#L8703) |

`AudioEmitter` contributes two sites for one pair. One header uses [16 typed events](../decomp/include/audio/AudioManager.h#L177), the other [raw bytes](../decomp/include/audio/AudioSubsystems.h#L390). `ShiftAsrdAtrdOwner` and `VehicleShadowManager` each contribute two distinct pairs. Equal boundaries alone establish neither type nor ownership. Both low-level AI managers use [24 untyped pointers](../decomp/include/ai/AIPathManagerStuck.h#L175) where the ledger names different pointees.

The [backlog example](../docs/VERIFICATION_BACKLOG.md#L57) covers [tracked targets](../decomp/include/ai/AIVehiclePathfinder.h#L164) from `+0xBC0` through `+0xC8B` (200 + 4 bytes). The [next member](../decomp/include/ai/AIVehiclePathfinder.h#L601) at `+0xC8C` compares 28 bytes with [one four-byte word](../symbols/fields.jsonl#L850) and belongs to the 37. Separate [receiver evidence](abi-controller-behaviour.md#evidence-for-the-receiver-and-extent) favors an embedded object. Both mapped destructor bindings remain unproven.

## Two different array discrepancies

The [array check](../tools/audit_abi_signatures.py#L623) considers only [two named ledger pairs](../tools/audit_abi_signatures.py#L39) after [exact coverage fails](../tools/audit_abi_signatures.py#L381). Each header width includes its four-byte count. The ledger array width excludes it.

- **Camera, `capacity-mismatch`.** [`CameraSceneManager.m_splineNodes`](../decomp/include/camera/CameraControllerScene.h#L509) starts at `+0x254`. [Raw storage](../decomp/include/camera/CameraControllerScene.h#L464) fits 100 × 80 bytes. The [99 ledger slots](../symbols/fields.jsonl#L1460) end just before `+0x2144`, leaving 80 bytes before the shared count at `+0x2194`. The [append path](../decomp/src/camera/camera_controller_scene.cpp#L338) and its [function record](../symbols/functions.jsonl#L6714) require `count < 99`. Neither assigns a purpose to the last 80 bytes.
- **Route, `count-offset-mismatch`.** [`HighLevelAIRouteManager.m_activeRequests`](../decomp/include/ai/AIPathManagerStuck.h#L331) starts at `+0x04`. [25 pointers](../decomp/include/ai/AIPathManagerStuck.h#L202) put the count at array `+0x64`, hence manager `+0x68`. The [ledger](../symbols/fields.jsonl#L3599) lists 24 pointers and a count at manager `+0x64`, where the header places element 24 (zero-based). [Queue operations](abi-route-count.md#direct-queue-evidence) support manager `+0x68`. They leave the admission limit open.

## Reproduce from saved JSON

The ignored `build/abi_2e99a55.json` and `build/abi_bounds_cv.json` are byte-identical and match the [published SHA-256](abi-conflicts.md#audit-identity-and-classifier-tests). The [input digest](../tools/abi_inputs.py#L145) recomputed from the 217 text inputs at `dad7517` matches both reports (`78faa1490d6db1121454cd9df03ee21a650bf032d8fc1a7309634285eeb74106`).

In the same directory, `abi_parts.json` and `abi_block.json` reproduce the same 61 rows if only `field_array` is omitted from the reviewed findings. Both lack an input digest. `abi_arrays_final.json` has all 61 rows including both annotations, but its input digest differs. These files document the distinction between the two checks without establishing identical inputs.

1. Select `findings[]` with `code == "field-layout"`. Keep duplicate names. Check `level == "uncertain"` and compare both offset/size pairs in `detail`. Group by presence of `field_parts` and `field_array` (22 only parts, 2 only array, 0 both, 37 neither).
2. Group `field_parts` findings by `name` before the dot for owners and by the ordered pair of `field_parts[].site` for spans. Resolve each one-based line in the [field ledger](../symbols/fields.jsonl). Check the same `struct_name`, names, status, offsets and sizes. The second offset equals the first plus its size, and the sizes sum to the header width. The 44 citations use 42 distinct rows.
3. For `field_array`, follow `array_site` and `count_site`. Divide the ledger array size by its declared bound to recover `stride`. Divide header width minus four by that stride for `source_slots`. Add those storage bytes to the start and compare with the ledger count offset.

## Offline consistency check

```powershell
python tools/compare_abi_audits.py build/abi_2e99a55.json build/abi_bounds_cv.json --check --verify-fields .
```

The [checker](../tools/abi_field_evidence.py) checks ordered spans and slot arithmetic. With `--verify-fields`, the [comparison](../tools/compare_abi_audits.py) also checks each input fingerprint against the current tree and resolves each citation by one-based ledger line, build, owner, member, offset, size, confirmation status and provenance. This option is for reports from the same source inputs. Ordinary comparison remains available to inspect different inputs.

The 24 annotated findings cite 46 distinct ledger rows under 18 provenance labels. Every finding's rows share a label. Repeated citations, shared labels and byte-identical JSON files cannot establish independent confirmation. Different labels alone also do not prove independence. These checks validate internal consistency and citation identity. They do not reconstruct compiler measurements or settle any original type.
