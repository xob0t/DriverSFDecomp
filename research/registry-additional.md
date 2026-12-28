# Four additional registry owners

These were the four largest remaining owners by distinct checks after the eight [family reviews](registry-reconciliation.md). All row and cause counts agree between the original and current snapshots. No finding was downgraded.

| Owner | Errors | Warnings | Groups | Causes | With errors |
|---|---:|---:|---:|---:|---:|
| ZapVehicleListMgr | 31 | 13 | 31 | 43 | 31 |
| ServiceSlotRef | 1 | 32 | 2 | 33 | 1 |
| RuntimeProp | 27 | 12 | 29 | 32 | 23 |
| CutsceneDirector | 5 | 24 | 29 | 29 | 5 |

## ZapVehicleListMgr

All four C++ views occupy 0x4E4 bytes. The [transition view](../decomp/include/zap/ZapTransitionEnterL0.h#L907) leaves the region from +0x14 opaque. The [core view](../decomp/include/zap/ZapCore.h#L42) spells out a listener word. The [extended](../decomp/include/zap/ZapCoreExtended.h#L880) and [settings](../decomp/include/zap/ZapListsSettings.h#L121) declarations use inheritance. The ODR error covers fields, methods and bases.

The [ledger](../symbols/fields.jsonl#L9509) and [portable record](../types/include/ZapController.h#L119) identify the same four pool intervals. Two 404-byte challenge lists start at +0x18 and +0x1AC, then a 200-byte locked list at +0x340 and a 212-byte unlocked list at +0x408. The [clear and removal paths](../decomp/src/zap/zap_lists_settings.cpp#L10) treat these as separate lists. Their exact boundaries alone cannot verify node semantics.

The 30 type errors comprise 24 pool comparisons from three C++ declarations against two references, four portable arrays against ledger list types, and two representations of the listener at +0x14. Ten name warnings cover the listener and the last two fields. The portable base has no ledger match and two headers lack assertions. Keep the listener convention and the pool templates separate until each has independent evidence.

## ServiceSlotRef

One ODR issue spans 32 dependent templates. Their 32 missing assertions formed one spelling group. No specialization measurements are present, so the review index retains 32 local checks. Grouping by ordered member names, types and recorded methods gives four interfaces.

| Count | Representative declaration |
|---:|---|
| 14 | [Pointer only](../decomp/include/audio/Sim120HzAudioBridge.h#L57), `T *ptr` |
| 13 | [Arrow operator](../decomp/include/audio/DialogsLeaderboardOneShot.h#L197) with `ptr` |
| 4 | [Arrow and pointer conversion](../decomp/include/ai/AIPathManagerStuck.h#L44) with `ptr` |
| 1 | [Two constructors and both operators](../decomp/include/vehicle/VehicleSimArbiter.h#L142) with `m_ptr` |

The last definition explicitly zeroes its member in the default constructor. The pointer-only definition supplies no such constructor. Do not infer equivalent initialization from a shared pointer type.

## RuntimeProp

Two method-only definitions and five 0x1B0-byte views participate in one ODR error. The [audio block](../decomp/include/audio/Sim120HzAudioBridge.h#L146) overlays the whole object on the [first eight bytes](../symbols/fields.jsonl#L6855). Both [world](../decomp/include/world/HinfPropSystem.h#L646) and [fragment](../decomp/include/world/RuntimePropFragments.h#L226) views split that pair into next and previous pointers. These three comparisons explain all size and name findings. The two previous pointers at +4 and callback data at +0x13C account for all three unmapped warnings.

Of 23 type errors, three concern that leading storage, fourteen compare matrix or vector wrappers with arrays, two concern the supporting handle, two compare float and integer user data at +0x1A4, and two concern generation signedness. The [Lua marker](../decomp/include/lua/LuaMarkersProps.h#L425) and [spool](../decomp/include/lua/LuaSpoolPropsModules.h#L348) views use an unsigned generation. The [fragment code](../decomp/src/world/runtime_prop_fragments.cpp#L354) writes -1, consistent with the [signed ledger row](../symbols/fields.jsonl#L6873). A sentinel of all ones cannot settle signed ordering or the meaning of [user data](../symbols/fields.jsonl#L6876). Three missing checks and three pointer refinements account for the remaining warnings.

## CutsceneDirector

The [0x1E0 portable view](../types/include/UiAudioNetwork.h#L184) leaves the three Lua references at +8, +0xC and +0x10 inside padding. The other 18 unmapped fields start beyond its end in the [0xB48 declaration](../decomp/include/cutscene/CutsceneDirectorAudio.h#L846). The ledger [names the three callbacks](../symbols/fields.jsonl#L1937). This accounts for all 21 unmapped warnings. The [four-byte view](../decomp/include/scoring/FlowStatesTail.h#L459) contributes a prefix and an assertion warning. A spelling difference at [the secondary vehicle flag](../symbols/fields.jsonl#L1998) accounts for the last warning.

The five errors cover one ODR group, the larger extent, two keyed maps and the portable pair of 32-byte spool centres. Preserve the distinction between [integer Lua references](../decomp/src/cutscene/cutscene_director_audio.cpp#L250) at +0x2EC and [scene pointers](../decomp/src/cutscene/cutscene_director_audio.cpp#L280) at +0x704. Their equal map extents do not establish equal value types.
