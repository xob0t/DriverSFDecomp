# OrbitString evidence at `dad7517`

Keep the [two layout operations](../docs/REMATCH.md#L229) and [one getter read as debt](../docs/REMATCH.md#L236) from the [pointer review](quality-orbit.md#L3-L9). The archive supports one call destination and one shared data address. Original method identity, signedness and sentinel storage remain open.

## Count each field once

Both raw SHA-256 hashes match the [reviewed pair](verification-v4.md#L87-L88) from the [earlier build](verification-v4.md#L3). In `build/ci_v4_integrity23/report.json`, select `units[].coff.undefined[key][]` and `relocation_evidence.unresolved[key]`. Join to `build/relocs/v4_local_slots_5.json` → `sites[]` by unit path, exact symbol, `function = caller` and `int(va, 16) = int(caller, 16) + offset`. CI embeds those v4 observations (`relocation_evidence.report_sha256`). The 26 distinct COFF fields by file, section and section offset yield **20 distinct image fields**, all with zero addend, CI `agree` and v4 `unproven`.

| CI key | Image fields / COFF fields | v4 base | CI `target_support.state` |
|---|---:|---|---|
| `?GetCapacity@OrbitString@@QBEHXZ` | 1/1 | `0x004A3420` | `address_only` |
| `?g_OrbitStringEmptyBuf@@3PADA` | 18/24 | `0x00FD1610` | `partial` |
| `?g_OrbitStringEmptyBuf@@3PBDB` | 1/1 | `0x00FD1610` | `address_only` |

The six Orbit gaps have no caller, target or observation. Join `section` to `coff.sections[].index` for the helper names. Decimal section/offset pairs are `12/4` GetCapacityInline, `14/4` SetCapacity, `16/4` ClearToEmpty and `18/7,23,36` DestroyInline.

## What would change the verdict

**Identity.** Filtering all v4 `sites[].base` for `0x004A3420` gives only [GetCharPtr](../decomp/src/network/orbit_string_online_access.cpp#L7-L16) at `0x004A3440 + 0x18` (field `0x004A3458`). CI `unresolved[key].targets[0].landed_symbol` gives `?GetCapacity@OrbitString@@QBEIXZ` (`matched_va_mismatch`). The signed request has no definition in `units[].coff.definitions[].name`.

The [12 OrbitString functions](../symbols/functions.jsonl#L2230-L2245) and [slot](../symbols/globals.jsonl#L1082) are 13 hypotheses from one TU-04_p01 pass with empty runtime evidence. Their labels and the [relocation-masked](../progress/dashboard.json#L12) [17/46-byte records](../progress/matches.json#L3492-L3511) are [CI inputs](../progress/baselines/ci-baseline.json#L102-L106). The suggested TU-34 caller `0x00B98180` is absent from v4 `functions` and would call GetCharPtr, one step removed. Establish the getter's receiver and provider independently through original symbols or a separately identified caller.

**Signedness.** The [unsigned Mood definition](../decomp/src/network/mood_loading_online_error.cpp#L701-L707) (section 168) and [signed Orbit inline helper](../decomp/include/network/OrbitStringOnlineAccess.h#L56-L66) (12) both have size 17, checksum `2639588447` and one relocation at +4, against different sentinel names. Those section summaries cannot distinguish the two 32-bit returns. For index 1 and capacity `0x80000000`, the reconstructed signed bound rejects the index and an unsigned bound accepts it. Check the original comparison and reachable capacity range. Only type evidence can rule out a conversion at the call.

**Storage.** The 19 references span ten Orbit functions plus Mood's getter at field `0x004A3424`. V4 `aliases["0x00FD1610"]` repeats the two names. [Orbit](../decomp/include/network/OrbitStringOnlineAccess.h#L25) declares `char *` and [Mood](../decomp/include/network/MoodLoadingOnlineError.h#L31-L32) declares `const char *`. Both pointers are mutable. Neither name has a COFF definition. The `.data` base identifies the candidate slot only. No observation supplies its initializer or connects it to [the separate empty array](../symbols/globals.jsonl#L328). Index zero can expose the pointer without a capacity check. Establish the stored pointer and its lifetime, then verify the bytes and evidence of writes through that pointer before inferring a writable sentinel.
