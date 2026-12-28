# GraphicsManager backbuffer at +0x937C8

**The release path accounts for the disputed 0x50 bytes.** The [0x1A8 core view](registry-storage.md#L21) ends just before the first color handle. If the recorded release offsets apply to the embedded receiver, the target needs at least `0x1F8` bytes, through manager offset `+0x939C0` exclusive. No following member, manager allocation size or array stride in these records fixes the upper bound. Both layout disputes remain open.

## Where the views diverge

Ranges are half-open hexadecimal byte offsets on PC 1.04. Of nine manager and five target definitions, only the two pairs below have data fields. Both managers align to 8 and end at their final member. Both targets align to 4.

| View | Manager interval occupied by the target | Target-relative layout |
|---|---|---|
| [Core](../decomp/include/render/GraphicsManagerCore.h#L371-L391) | `[937C8,93970)` | [Virtual destructor](../decomp/include/render/GraphicsManagerCore.h#L321-L328) with implicit vfptr at 0, opaque `[4,1A0)`, two key words at `1A0/1A4` |
| [Resource](../decomp/include/render/GraphicsResourceMgr.h#L476-L505) | `[937C8,939C0)` | [IRenderTargetBase and IRenderTargetTask](../decomp/include/render/GraphicsResourceMgr.h#L373-L388) at 0 and 4, each inheriting its own four-byte `ICommonPureBase` at 0, opaque `[8,1F8)` |

The manager's explicit vftable word and inherited base both occupy `[0,4)`. The target's second base fits inside core's opaque bytes. It causes no key displacement. Core pads from `+0xDEA8`. Resource places the [mesh map](../decomp/src/render/graphics_resource_mgr.cpp#L246) in `[8C790,937C0)`, then leaves eight bytes. The [map ledger](../symbols/fields.jsonl#L8199-L8200) supports its last word at map +0x702C. The [manager ledger](../symbols/fields.jsonl#L3458-L3460) jumps from quality level at +0xDED4 directly to the target.

## What reaches the tail

The [four-byte ledger row](../symbols/fields.jsonl#L3460) covers only `[937C8,937CC)`. Its own TU-35_p01 evidence cites [construction](../symbols/functions.jsonl#L18252) installing [0x00E98244 and 0x00E98238](../symbols/vtables.jsonl#L1602-L1603) at +0x937C8 and +0x937CC. The [getter](../decomp/src/render/graphics_manager_core.cpp#L564-L565) returns the address. The [2D bind](../decomp/src/render/graphics_manager_core.cpp#L536-L544) compares that address and reads the key pair. The [separate heap allocation](../decomp/src/render/graphics_resource_mgr.cpp#L201-L205) has the [same vtables and a recorded 0x1F8 request](../symbols/functions.jsonl#L18233).

[Shutdown](../decomp/src/render/graphics_resource_mgr.cpp#L105-L107) calls `ReleaseSet` on the embedded target. [Target destruction](../decomp/src/render/graphics_manager_core.cpp#L558-L560) calls it on the supplied pointer. The [shutdown ledger](../symbols/functions.jsonl#L18226) identifies `0x00BBCA20`. Its [TU-35_p03 description](../symbols/functions.jsonl#L18650) and the [eight-byte handle argument](../decomp/src/render/graphics_resource_mgr.cpp#L685) give this projection.

| Handle pairs | Target | Manager |
|---|---|---|
| One `_RDT` key | `[1A0,1A8)` | `[93968,93970)` |
| Four color | `[1A8,1C8)` | `[93970,93990)` |
| Four resolve | `[1C8,1E8)` | `[93990,939B0)` |
| Depth and depth resolve | `[1E8,1F0)`, `[1F0,1F8)` | `[939B0,939B8)`, `[939B8,939C0)` |

Keep the [four dsf_RenderTarget fields](../symbols/fields.jsonl#L6278-L6281) separate. TU-35_p04 describes a [0x30-byte resource](../symbols/functions.jsonl#L18813-L18814) with [vtable 0x00E986BC](../symbols/vtables.jsonl#L1611). The [viewport](../symbols/functions.jsonl#L18316) resolves the key to that resource. Its handle and pixel dimensions at +0x20/24/28 supply no boundary for the inline set.

## Reproduce from saved reports

Source and ledgers at `dad7517`. Select under `build/` with zero-based indices.

- In the [saved registry](registry-reconciliation.md#L7-L12) `type_registry_current24.json`, inspect `types[name].definitions[]` by header path and `base_layout.offsets` where present. Join `issues[i]` to `registry_review_current24.json` → `rows[i]`. Manager layout 2016 and size errors 2020/2029 share one disputed member. Target layout 2917, unmapped keys 2919/2920 and base layout 3477 remain separate.
- The [historical audit](../docs/UB_FALSE_POSITIVE_AUDIT.md#L345-L347) and `ub_checked_v8.json` → `findings[160]`, `[162]` repeat the same ledger comparison. The core line moved from 373 to 391.
- The [reviewed pair](../progress/link-reconciliation.md#L76-L81) agrees with the checkout's [normalized input digest](../tools/verify_relocs.py#L52-L68). In `relocs/v4_local_slots_5.json`, `sites[7797]` and `sites[7851]` point from `0x00BAB850` and `0x00BABC10` to `0x00BBCA20`. Both are **unproven**. Select `?ReleaseSet@RenderTarget@@QAEXXZ` under `ci_v4_integrity23/report.json` → `unresolved` or `link_reconciliation27.json` → `names`. The reports agree on the destination. The release body is absent from the audit's `functions`, so the tail offsets remain ledger evidence.
- For [heap creation](../progress/baselines/reloc-baseline.json#L8115), site 7923 verifies the allocator destination. Vtable sites 7926 and 7928 remain unproven. These relocations cannot establish an allocation size.
