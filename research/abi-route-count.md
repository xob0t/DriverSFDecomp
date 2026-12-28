# HighLevelAIRouteManager count on PC 1.04

The saved queue operations and the reconstruction at `2e99a55` put the count at **manager `+0x68`, or `AIManager + 0x5B8`**. The [field ledger](../symbols/fields.jsonl#L3599) puts it at manager `+0x64`, or `AIManager + 0x5B4`. The evidence supports correcting that ledger offset in a separate source review. The usable request limit remains unknown.

## Which object supplies the offset?

[RequestPtrArray25](../decomp/include/ai/AIPathManagerStuck.h#L202) places its count after 25 four-byte pointers. The [route manager](../decomp/include/ai/AIPathManagerStuck.h#L328) embeds that array at `+0x04`, so `+0x64` **from the array** means `+0x68` from the manager. Manager `+0x64` is `m_items[24]`. The 104-byte member includes the count. The ledger's 96-byte array plus separate count covers 100 bytes.

| Embedded manager | [Base in AIManager](../symbols/fields.jsonl#L702) | Count from manager | Count from AIManager |
|---|---:|---:|---:|
| [High-level route](../decomp/include/ai/AIPathManagerStuck.h#L373) | `+0x550` | `+0x68` | `+0x5B8` |
| [Low-level path](../symbols/fields.jsonl#L4125) | `+0x10750` | `+0x64` | `+0x107B4` |
| [Low-level dynamic](../symbols/fields.jsonl#L4083) | `+0x72030` | `+0x64` | `+0x72094` |
| [Vehicle prediction](../symbols/fields.jsonl#L934) (ledger) | `+0x720A4` | `+0x64` | `+0x72108` |

The [pathfinder](../decomp/include/ai/AIVehiclePathfinder.h#L640) reserves an opaque `0x10200` bytes up to the path manager. [Zap](../decomp/include/zap/ZapTransitionEnterL0.h#L291) uses a one-byte stub. Both locate the route manager at `+0x550`. Neither exposes the count.

## Direct queue evidence

In the private saved decompilation `work/band6/aibt_part3.c`, take offsets from the receiver of each function.

| Function | Saved lines | Observation |
|---|---|---|
| [Constructor](../symbols/functions.jsonl#L1057) | 2602–2618 | Installs `0x00DD78B8` and clears 32-bit words at indices `0x1A`, `0x1B` and `0x1C`, corresponding to `+0x68`, `+0x6C` and `+0x70`. |
| [Peek](../symbols/functions.jsonl#L1076) | 3433–3448 | Starts at `+0x04`, computes the end from the count at `+0x68` and skips the current request at `+0x70`. |
| [Clear](../symbols/functions.jsonl#L1077) | 3462–3479 | Clears the current request at `+0x70`, computes the same end and clears `+0x68`. |
| [Insert](band6-profile-and-ai-behaviour-trees.md#L974) | 3607–3636 | Updates the ID at `+0x6C`, appends at `+0x04 + 4 * count`, increments the word at `+0x68` and uses the new count to delimit the sort. |

Together these operations identify the count independently of the C++ member name. There is room for 25 pointers before that word. The insertion routine provides no evidence that all 25 can be active simultaneously. Establish the admission policy before treating the storage span as a request limit.

## Cross-checks

- [TU-02](../symbols/functions.jsonl#L507) describes cancellation at `0x004160B0` scanning from `+0x04` with count `+0x68`, checking current request `+0x70` and calling erase helper `0x008F8CB0`. [TU-28](../symbols/functions.jsonl#L17642) separately lists that caller. Its [arbiter helper](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L728) decrements the [array count](../decomp/include/vehicle/VehicleSimArbiter.h#L576) at `+0x64` (`0xC24 - 0xBC0` in the [anchor ledger](../symbols/fields.jsonl#L8703)). This supports the offset if cancellation passes the embedded array. It does not identify a shared C++ type.
- The [other three cancellations](../symbols/functions.jsonl#L496) name `0x00415780`. Its [24-slot erase](../decomp/src/ai/ai_path_manager_stuck.cpp#L135) accesses array `+0x60`. Both [low-level managers](../decomp/include/ai/AIPathManagerStuck.h#L342) embed that layout at `+0x04`.
- Band6's [overview](band6-profile-and-ai-behaviour-trees.md#L390) and [field table](band6-profile-and-ai-behaviour-trees.md#L596) say `+0x64`. Its [constructor](band6-profile-and-ai-behaviour-trees.md#L950), [peek, clear](band6-profile-and-ai-behaviour-trees.md#L969) and [insert](band6-profile-and-ai-behaviour-trees.md#L974) describe count, next ID and cursor at `+0x68/+0x6C/+0x70`. These repeat the same band6 source as the function ledger. The field and [vtable](../symbols/vtables.jsonl#L20) references `0x00459160` and `0x00459210` each fall `0x80` bytes into [other listed functions](band6-profile-and-ai-behaviour-trees.md#L957) of 163 and 588 bytes. Neither is a recorded constructor entry.

## Reproduce from the saved text

Run `rg -n 'm_highLevelRouteManager|m_activeRequests|RequestPtrArray25' decomp/src`. All four uses call external methods. None accesses the count. Filter `relocs/v4_local_slots_5.json` sites by `symbol` containing `@HighLevelAIRouteManager@@`. All four names appear under `unresolved` in `ci_v4_integrity23/report.json`.

The [agent](../decomp/src/ai/ai_vehicle_pathfinder.cpp#L508) and [Zap](../decomp/src/zap/zap_transition_enter_l0.cpp#L197) cancellation relocations `0x004151D9` and `0x007C87A9` both target `0x004160B0`. That body is absent from v4 `functions`. Only the two arbiter callers target `0x008F8CB0`, so the route-to-erase call is ledger evidence only.

Under `build/relocs/archive_07eb825/decomp/src`, the saved VC9 listings show the reconstructed receivers at `[eax+1360]` in `ai/ai_vehicle_pathfinder.cpp.cod` lines 3526/3574/3995 and `zap/zap_transition_enter_l0.cpp.cod` line 3010. Compare the count loads and decrements in `vehicle/vehicle_sim_arbiter.cpp.cod` lines 3425/3457 (`[ecx+100]`) and `ai/ai_path_manager_stuck.cpp.cod` lines 1185/1213 (`[ecx+96]`). These listings cannot establish the original route layout.
