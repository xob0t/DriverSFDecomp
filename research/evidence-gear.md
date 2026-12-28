# Gear receiver evidence at `0x00401100`

**Both reads remain open.** The FileDevice base has storage at +4. No independent record ties that base to this receiver or shows the proposed helper reading either word.

## What the records distinguish

- **Receiver and size.** The [FileDevice constructor and destructor](../symbols/functions.jsonl#L213-L214) install `0x00EE1DC0`. The constructor clears +4 and +8. A [four-byte field at +0xAC](../symbols/fields.jsonl#L3368) puts the minimum extent of `dsf_GearDevice` at `0xB0` bytes. Applying that bound here requires a receiver link. The [bundle](../symbols/functions.jsonl#L215) has five device starts spaced by `0xD0` except for the `0xB4` gap after MemDevice. These are distances between objects. The [global](../symbols/globals.jsonl#L1957) summarizes the same [lifecycle](../symbols/functions.jsonl#L219) and supplies no size.
- **Strongest counterexample.** [MemDevice uses string-map insertion](../symbols/functions.jsonl#L48) and [calls `0x00CEF4E0`](../symbols/functions.jsonl#L4), yet its recorded deleting destructor is `0x00401090`. The [five FileDevice table references](../progress/baselines/reloc-baseline.json#L1774-L1784) belong to [Debug](../symbols/functions.jsonl#L2), Mem, [Stdio, TcpClient](../symbols/functions.jsonl#L9-L10) and [Disk](../symbols/functions.jsonl#L13). None belongs to `0x00401100`.
- **Helper.** Outside the [single hypothesis](../symbols/functions.jsonl#L6), `0x00CEF4E0` occurs in those five destructors and the caller lists for [unlink](../symbols/functions.jsonl#L28) and [event dispatch](../symbols/functions.jsonl#L36). [Erase](../symbols/functions.jsonl#L49) and [hash](../symbols/functions.jsonl#L144) list `0x00CFA750` as a caller, the only two other hits. These observations from the same campaign corroborate downstream calls. Neither path reaches back to `0x00CFB5A0`. Unlink reads +4 relative to a node. Its offset within this receiver is unknown.
- **RTTI.** Across 1,653 vtables (850 RTTI), 7,889 slot entries and 2,230 writer entries, neither target appears. Both [Gear hits](../symbols/vtables.jsonl#L1415-L1416) describe one `Os::CoreTaskResolveHostName` with thread and storage bases. The [four Gear descriptors](rtti-hierarchy.md#L47-L59) have zero Gear tables. Missing records cannot exclude an unrecorded subclass.

## Repeated evidence

The first query finds **20 lines in 12 files**. Among the [symbol ledgers](../progress/PROGRESS.md#L426), only [function row 6](../symbols/functions.jsonl#L6) matches, with three mentions of `0x00CFB5A0`. Only the [prior report](quality-gear.md#L20) repeats that address elsewhere. [TU-39](../builds/tu-atlas.jsonl#L39) names just 1 of 508 functions, so missing entries carry little weight.

[ABI](../docs/ABI_SIGNATURE_AUDIT.md#L197), [alias](../docs/UB_FALSE_POSITIVE_AUDIT.md#L225), [quality](../docs/QUALITY_AUDIT.md#L284-L285), [rematch](../docs/REMATCH.md#L233) and [match](../progress/matches.json#L62-L65) entries reuse the reconstruction.

The [dashboard](../progress/dashboard.json#L58-L60), [CI baseline](../progress/baselines/ci-baseline.json#L4099) and [relocation baseline](../progress/baselines/reloc-baseline.json#L12747) share one report digest.

[Eight wrappers](../progress/baselines/reloc-baseline.json#L5441-L5462) share the [same relocation counts and empty table list](../progress/baselines/reloc-baseline.json#L3856-L3865). The [seven unconfirmed Gear imports](link-unconfirmed-imports.md#L28) in TU-39 name [other classes](../progress/baselines/ci-baseline.json#L3676-L3682). The [synthetic name](../progress/baselines/ci-baseline.json#L4075) has [zero joins across 33 sites](link-synthetic.md#L29). The [14 unproven incoming references](link-synthetic.md#L45) recur in [verification](verification-v4.md#L44).

## Minimum evidence to change each verdict

Both require an independently resolved wrapper call with the receiver and any `this` adjustment traced into the original helper.

| Read | Additional evidence needed |
|---|---|
| +0 | A constructor or dispatch slot tying that receiver to a particular table, plus the helper's actual load and use of the first word. |
| +4 | At least eight accessible bytes from that receiver, plus a same-object write and helper load establishing the second word's width and role. |

## Reproduce from the repository root at `dad7517`

```powershell
rg -ino 'HashDevice|401100|001100|cfb5a0|8fb5a0|4198656|13612448|00 11 40 00|a0 b5 cf 00|Gear_OpaqueExternal' -g '*.json*' -g '*.md' -g '!evidence-*.md' symbols builds crossmatch bindings progress docs research
rg -ino 'cef4e0|cfa750|ee1dc0|cf86d0|g_GearFileDevices' symbols
rg -in '\?\?1Gear|0x00EE1DC0|\[33, 0, 1, 1, 0, 0, 0, \[\]\]' progress/baselines
rg -ino 'gear' symbols/vtables.jsonl | Sort-Object -Unique
python -c "import json; v=list(map(json.loads,open('symbols/vtables.jsonl',encoding='utf-8-sig'))); print(len(v),sum('rtti_td_rva' in t for t in v),*[sum(len(t.get(k,[])) for t in v) for k in ('slots','vptr_writers')])"
```
