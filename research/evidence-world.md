# World chunk bounds and prop list capacity at `dad7517`

Keep the [six operations](quality-world.md#L7-L14) classified as `layout`. Separate consumers support 19 ATRD type IDs and 70 runtime prop objects. The [bounds review](../docs/VERIFICATION_BACKLOG.md#L24) remains open. I found no independent ASRD or ATRD payload specification, writer or sample with known length, and no proof that either list always has room before insertion.

## What the archive records establish

The [CHNK directory](../symbols/fields.jsonl#L1645-L1651) distinguishes the unaligned `payload_size` from alignment and the trailing name. The [archive writer](../symbols/functions.jsonl#L17704-L17705) copies a supplied payload and appends name data. Its 16-byte directory entries belong to the outer archive. Neither those entries nor padding establish a terminal ASRD record or a complete ATRD table.

Use the payload length as the limit for the calculations below, with offsets evaluated without wraparound. The catalog identifies a separate [entry size accessor](../symbols/functions.jsonl#L17693). The [ATRD](../decomp/src/world/chunk_providers_audio.cpp#L99-L113) and [ASRD](../decomp/src/world/chunk_providers_audio.cpp#L142-L150) loads fetch a pointer on entry version 4 and check a non-null header for `0x29` at +0x18 and +0 respectively. Neither load requests the length or checks the internal ranges.

## ASRD final hit

- **Required storage.** For a hit at index `n - 1` among `n > 0` [entries](../decomp/include/world/ChunkProvidersAudio.h#L413-L425), the [lookup](../decomp/src/world/chunk_providers_audio.cpp#L152-L164) reads four bytes at payload offset `0x1C + 0x10*n`. That requires at least `0x20 + 0x10*n` bytes, even for an empty result. Of the successor's fields, the lookup reads only the offset. Its UID and the existence of a dedicated sentinel remain unknown. For adjacent offsets `a` and `b`, the byte span is `0x10 + b - a` because their bases differ. The lookup does not establish that the resulting addresses are ordered and within the payload.
- **Distinct consumer evidence.** The TU-09 [collision handler](../symbols/functions.jsonl#L5892) links the provider query to [impact effects](../symbols/functions.jsonl#L5890), whose catalog note explicitly describes `[asrd_begin, asrd_end)`. The [break effects signature](../symbols/functions.jsonl#L5980) also takes both endpoints. The [stride helper's caller list](../symbols/functions.jsonl#L1657) names both effects routines. This supports an exclusive end, but neither consumer body is present to verify iteration or final-hit storage.
- **Binding remains open.** The [async call](../decomp/src/world/chunk_providers_async.cpp#L7-L18) passes two UID words. The saved [unresolved category](../progress/baselines/ci-baseline.json#L1205-L1206) `matched_va_mismatch` contains its [two-word symbol](../progress/baselines/ci-baseline.json#L1279), while the [lookup ledger](../progress/matches.json#L2702-L2705) records a different 64-bit decoration. The [TU-03 note](../symbols/functions.jsonl#L1781) describes that same lookup. It supplies no independent format guarantee.

## ATRD table validity

The [two subtype switches](../decomp/src/world/chunk_providers_async.cpp#L132-L182) and the [stride switch](../decomp/src/world/orphanage_assist.cpp#L516-L540) all cover types 0 through 18. The [lightmap listener](../symbols/functions.jsonl#L9407) reportedly calls the wrapper for type 15. The [parked vehicle query](../symbols/functions.jsonl#L14180) requests type 18 through a [dispatcher](../symbols/functions.jsonl#L1662) with both static and dynamic paths. A request for 18 alone cannot establish a static chunk's type count.

Under the [header model](../decomp/include/world/ChunkProvidersAudio.h#L350-L377), effective type 18 needs words at +0x64 and +0x68, hence at least `0x6C` readable bytes and a span divisible by `0x0E` for whole records. Count zero still selects offsets 0 and 1 and requires `0x24` bytes. Count 20 with request 19 would select index 20 for the end and return zero stride. These are hypothetical inputs to the helpers. The search found no caller of either getter and only a [catalog description of the wrapper query](../symbols/functions.jsonl#L1777) at `0x0048DE70`. The actual type count, ordered in-bounds endpoints, alignment and stride divisibility remain unverified.

## Prop objects and the two node pools

**Distinct evidence for 70 objects.** The [Lua handle decoder](../decomp/src/lua/lua_markers_props.cpp#L751-L762) extracts generation and slot by division and remainder modulo 70. The [audio pointer test](../decomp/src/audio/sim120hz_audio_bridge.cpp#L85-L92) checks range and stride using [its own array declaration](../decomp/include/audio/Sim120HzAudioBridge.h#L146-L162). Its [catalog record](../symbols/functions.jsonl#L4809) gives `0x7620 / 0x1B0 = 70`. These sites concern the [object pool](../symbols/fields.jsonl#L6078-L6081). Eviction described for [object allocation](../symbols/functions.jsonl#L5987) gives no policy for list insertion.

| List | Evidence and remaining condition |
|---|---|
| [Persistent attachments](../decomp/include/world/RuntimePropFragments.h#L332-L350) | The [x86 layout](../decomp/include/dsf_decomp.h#L20-L39) fits `(0x7B1C - 0x77C8 - 0x0C) / 0x0C = 70` pointer nodes. [PushBack](../decomp/src/world/runtime_prop_fragments.cpp#L154-L173) has no full or duplicate check. [Remove](../decomp/src/world/runtime_prop_fragments.cpp#L105-L124) continues after a hit and recycles each match. This does not establish uniqueness. |
| [Hinf temporary list](../decomp/include/world/HinfPropSystem.h#L614-L634) | The [collector declaration](../decomp/include/world/HinfPropSystem.h#L783) accepts an output list. Its [catalog note](../symbols/functions.jsonl#L5995) names [simulation changes and shattering](../symbols/functions.jsonl#L6008-L6009) at `0x0058BCD0` and `0x0058BE30`. No body ties the collector to the inline push, establishes an empty destination or limits additions to remaining slots. |

The [push catalog](../symbols/functions.jsonl#L6027) calls the operation `PushFront` and lists **two** callers, [attach existing](../symbols/functions.jsonl#L5988) and [spawn and attach](../symbols/functions.jsonl#L6004). The [source ledger](../progress/matches.json#L8712-L8715) names it `PushBack`. [Replay opcode 5](../symbols/functions.jsonl#L11573) also identifies the existing-object path. The [Lua attachment binding](../bindings/lua.jsonl#L1800) lists that target among six candidates. Neither caller body is present.

[CountAttachableChildren](../decomp/src/world/hinf_prop_system.cpp#L363-L378) counts flagged leaves in a prop definition. The [Lua effective-count binding](../bindings/lua.jsonl#L1812) and [its derived symbol](../symbols/functions.jsonl#L6005) identify a query. None shows a check before insertion. Using the 70-object bound would require at most one node per live prop and removal before reuse, or a separate limit on insertions. The temporary list also needs a bound on existing contents plus additions.

## Reproducible text search

Run in PowerShell from the supplied project root. The search uses ignore rules and the checkout's text extensions, excluding nested work and new evidence notes. The revision is the supplied baseline. I did not query the index. The 479 files yielded 41 tag, 17 chunk and 30 prop file hits, with overlap. Of 137 symbol rows mentioning ASRD or ATRD, zero carried runtime evidence. The address search in source and the ledger returned only a [work-in-progress comment](../decomp/src/world/chunk_providers_audio.cpp#L79).

```powershell
# Use the dad7517 tree for the recorded counts.
$scan = @('--no-config','-g','*.{h,md,py,cpp,c,json,java,jsonl,ps1,html,svg,yml}','-g','!work/**','-g','!research/evidence-*.md')
$tags = 'asrd|atrd|drsa|drta|44525[34]41|415[34]5244|1146245953|1146246209|1095979588|1096045124|41[ _-]5[34][ _-]52[ _-]44|44[ _-]52[ _-]5[34][ _-]41'
$chunks = 'm_typeOffsets|GetType(Begin|End)|FindRangeByUid|ChunkReader_(Size|BuildHeader|SerializeEntryPayload)|dsf_ChunkEntry|0048(8AD0|8B90|DE70|DF20|E1D0)|0058(31C0|3480|97B0|CFE0)'
$props = 'RuntimePropPoolList|AttachedProp|AttachRuntimeProp|CountAttachableChildren|m_runtimePropPool|IsDynamicPropPtr|0x(77C8|7B1C)|0058(9F50|A140|A560|B8E0|BCD0|BE30|E6E0)|007525A0|70.{0,16}prop|prop.{0,16}\b70\b'
$missing = '0048(8AD0|DE70|DF20)|0058(31C0|3480|97B0|9F50|A140|A560|B8E0|BCD0|BE30|CFE0|DBA0)|007525A0'
(rg @scan --files | Measure-Object).Count
foreach ($pattern in @($tags,$chunks,$props)) {
    (rg @scan -il $pattern . | Measure-Object).Count
    rg @scan -in $pattern . -M 200 --max-columns-preview
}
rg @scan -in 'file format|chunk format|format spec|format doc|payload_size|m_typeCount|terminal entry|sentinel entry' . -g '!*.jsonl' -g '!*.html' -g '!*.json' -M 150 --max-columns-preview
rg @scan -in $missing decomp/src progress/matches.json
rg @scan -in 'GetType(Begin|End)\(|m_typeOffsets|CollectAttachedPropsForVehicle|AttachedPropList::PushBack|RuntimePropPoolList|m_attachedPropList\.' decomp
$rows = @(rg @scan -i --no-filename 'asrd|atrd' symbols | ForEach-Object { ConvertFrom-Json -InputObject $_ })
$rows.Count
@($rows | Where-Object { $_.evidence.runtime }).Count
```

Count repeated statements once. The [review ledger](../docs/REMATCH.md#L240-L241) and [quality report](../docs/QUALITY_AUDIT.md#L292-L294) repeat the same rationales. The [lightmap crossmatch](../crossmatch/pc104-to-x360.jsonl#L392) is a PC-derived seed with no Xbox address. The [replay table](band4-native-replay-engine.md#L770) repeats the opcode description. None supplies a second observation of the data or the admission checks.
