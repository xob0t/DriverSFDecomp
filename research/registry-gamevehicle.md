# GameVehicle registry evidence at `3fb451e`

[Offline triage](../tools/triage_registry.py#L267) of `build/type_registry_methods17.json` selected `issue.get('canonical', issue['type']) == 'GameVehicle'`. Counts are issues / groups. No group mixes spellings.

| Reported spelling | Errors | Warnings | Total |
|---|---:|---:|---:|
| `GameVehicle` | 67 / 41 | 129 / 72 | 196 / 113 |
| `dsf_GameVehicle` | 9 / 9 | 37 / 37 | 46 / 46 |
| **Total** | **76 / 50** | **166 / 109** | **242 / 159** |

Errors comprise `field.type` 61/39, `field.size` 13/9, `layout.align` 1/1 and `odr.layout` 1/1. Warnings comprise `field.name` 105/62, `field.unmapped` 45/35, `field.refinement` 9/6, `layout.prefix` 5/5 and `assert.missing` 2/1.

## Independent definitions

**134 issues in 51 groups span files.** All 49 repeated field groups (42 errors in 16 groups, 89 warnings in 33) have a distinct recorded owner layout at every site. Two more groups cover missing assertions and the single ODR error. The remaining 108 groups each contain one local issue.

The ODR error spans 27 C++ definitions differing in kind, size, alignment, methods and fields. The [C record](../types/include/GameVehicle.h#L89) and [typedef](../types/include/GameVehicle.h#L191) are separate from those sites.

* Eighteen method-only views occupy one byte. [PlayerAnalysisFelony](../decomp/include/vehicle/PlayerAnalysisFelony.h#L346) has virtual methods and four bytes with no explicit fields.
* Five prefixes end at [0x540](../decomp/include/cutscene/CutsceneTrackTypes.h#L690), [0x5B8](../decomp/include/world/OrphanageAssist.h#L218), [0x5BC](../decomp/include/cutscene/CutsceneDirectorAudio.h#L351), [0x5D8](../decomp/include/vehicle/VehicleSimArbiter.h#L229) and [0x5D9](../decomp/include/minimap/TrafficRoadSelector.h#L181). The last declares only bytes, explaining alignment 1 versus 4. Its missing assertion groups by spelling with [Core](../decomp/include/vehicle/GameVehicleCore.h#L143).
* Core, [Ext](../decomp/include/vehicle/GameVehicleExt.h#L473) and [Kinematics](../decomp/include/vehicle/GameVehicleKinematics.h#L487) all occupy 0x5F4 with 34, 62 and 83 explicit fields respectively. Core and Ext declare a table pointer. Kinematics declares a virtual method.

## Repeated comparisons and conflicting claims

* **+0x554** generates five type errors and five name warnings across [Audio](../decomp/include/cutscene/CutsceneDirectorAudio.h#L354), [Core](../decomp/include/vehicle/GameVehicleCore.h#L164), [Ext](../decomp/include/vehicle/GameVehicleExt.h#L504), [Kinematics](../decomp/include/vehicle/GameVehicleKinematics.h#L517) and [Orphanage](../decomp/include/world/OrphanageAssist.h#L223). All use unsigned `m_controlMode`. The [signed C body_type](../types/include/GameVehicle.h#L137) itself draws two reciprocal diagnostics. [Runtime evidence](../symbols/fields.jsonl#L3115) explicitly reconciles both names and supports unsigned `controlMode`.
* **+0x53C** produces five name and five unmapped warnings. [Track](../decomp/include/cutscene/CutsceneTrackTypes.h#L693), [Core](../decomp/include/vehicle/GameVehicleCore.h#L158), [Ext](../decomp/include/vehicle/GameVehicleExt.h#L498) and [Orphanage](../decomp/include/world/OrphanageAssist.h#L221) use raw actor pointers for [dynamic_actor_handle](../types/include/GameVehicle.h#L131). Only [Kinematics](../decomp/include/vehicle/GameVehicleKinematics.h#L511) uses a [pointer wrapper](../decomp/include/vehicle/GameVehicleKinematics.h#L63) and draws a type error. The [symbol rows](../symbols/fields.jsonl#L3110) skip this offset, leaving the C spelling unmapped too.
* **+0x544** compares `int32_t m_simMode` in [Core](../decomp/include/vehicle/GameVehicleCore.h#L160), [Ext](../decomp/include/vehicle/GameVehicleExt.h#L500), [Kinematics](../decomp/include/vehicle/GameVehicleKinematics.h#L513) and [Arbiter](../decomp/include/vehicle/VehicleSimArbiter.h#L232), and separately [C sim_mode](../types/include/GameVehicle.h#L133), against the [enum](../symbols/fields.jsonl#L3111). At **+0x548**, [visual_lod_hint](../symbols/fields.jsonl#L3112) refines `dynamic_flags_548` but claims signed storage where Core, Ext, Kinematics and C use unsigned.
* **+0xB0** yields 18 issues in six groups. Three 0x40-byte tuning blocks each compare by name, size and type against a single float in [symbols](../symbols/fields.jsonl#L3076) and [C](../types/include/GameVehicle.h#L98). Softness is the first float in [Core](../decomp/include/vehicle/GameVehicleCore.h#L112), [Ext](../decomp/include/vehicle/GameVehicleExt.h#L452) and [Kinematics](../decomp/include/vehicle/GameVehicleKinematics.h#L365). The C arrays at +0xB4, +0xC4 and +0xDC similarly span individually named floats. Likewise [render state](../decomp/include/vehicle/GameVehicleKinematics.h#L415) starts with a matrix and [pending damage](../decomp/include/vehicle/GameVehicleKinematics.h#L434) includes [entries plus count](../types/include/GameVehicle.h#L123).
* **+0x55C** has three identical name warnings against [runtime-backed `Lights*`](../symbols/fields.jsonl#L3116). [Core](../decomp/include/vehicle/GameVehicleCore.h#L166) uses `void*`, [Ext](../decomp/include/vehicle/GameVehicleExt.h#L506) uses `VehicleLightsComponent*` and [Kinematics](../decomp/include/vehicle/GameVehicleKinematics.h#L519) wraps that pointer. The evidence establishes a lights pointer but leaves the class alias unproven.
* **+0x5C4/+0x5CC** identify [saved and current occupant IDs](../symbols/fields.jsonl#L3138). [Ext](../decomp/include/vehicle/GameVehicleExt.h#L517) uses signed shorts, [Kinematics](../decomp/include/vehicle/GameVehicleKinematics.h#L543) unsigned. The [0xFFFF test](../decomp/src/vehicle/game_vehicle_kinematics.cpp#L283) agrees with sentinel −1 but cannot settle signedness.

## Method identity

The 236 method entries contain 202 distinct signature strings. [Ext](../decomp/include/vehicle/GameVehicleExt.h#L585) and [Kinematics](../decomp/include/vehicle/GameVehicleKinematics.h#L580) repeat `SetBurntOut(bool)`. Two `ForceOpenPanels` bodies have different arities and addresses, [0x008D2740](../decomp/src/vehicle/game_vehicle_ext.cpp#L240) and [0x008D5580](../decomp/src/vehicle/game_vehicle_kinematics.cpp#L300). Conversely, [Audio](../decomp/include/cutscene/CutsceneDirectorAudio.h#L361) declares zero-argument `SetCutscenePhysicsLock` and `ClearCutscenePhysicsLock` returning `uint32_t` and `void`. [Both implementations](../decomp/src/vehicle/game_vehicle_ext.cpp#L48) return `bool`. Return type alone cannot distinguish C++ overloads.
