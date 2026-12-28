# Prop user data on PC 1.04

**The cutscene path supports a float at `RuntimeProp +0x1A4`. The animated callback consumes a pointer from a different argument.** No reviewed operation establishes mixed use of either word.

This extends the [registry review](registry-additional.md#L33) using `dad7517` sources. Indices are zero-based. The saved [registry](registry-reconciliation.md#L12) and [v4 and CI files](link-agreement.md#L47-L48) agree with their published [report hashes](verification-v4.md#L87-L88).

## Per-prop value

`issues[1601]` and `issues[1618]` compare the [Hinf](../decomp/include/world/HinfPropSystem.h#L670) and [fragment](../decomp/include/world/RuntimePropFragments.h#L250) floats to [one ledger field](../symbols/fields.jsonl#L6876). Its `uint32_t` and the [setter signature](../symbols/functions.jsonl#L5971) both derive from TU-09 part 1 at `0x00588C10`. The [setter](../decomp/src/world/hinf_prop_system.cpp#L356-L361) validates the handle and copies the word unchanged into the prop.

Two other static observations favor a float. [TU-24 at `0x0082C850`](../symbols/functions.jsonl#L14691) describes passing `1.0 - *val` from [fade channel 4](../symbols/globals.jsonl#L249). [TU-09 part 2 at `0x0058F040`](../symbols/functions.jsonl#L6043) records a `1.0f` default and calls it scale. Neither body appears in v4 `functions`. The setter has zero `code_sites` and no `sites[].target` equals `0x00588C10`. CI `units[184].coff.definitions[54]` repeats the [reconstructed float signature](../progress/matches.json#L8495).

[Render submission](../decomp/src/world/runtime_prop_fragments.cpp#L401-L421) passes the prop onward and clears **+0x1A8**. A consuming read at +0x1A4 is still missing. The evidence leaves the precise visual effect open and shows no dereference, integer operation or base-relative addressing of that value.

## Destruction callback

`issues[1614]` flags [the unmapped +0x13C word](../decomp/include/world/RuntimePropFragments.h#L236-L238), [padding in Hinf](../decomp/include/world/HinfPropSystem.h#L656-L658). [Destroy](../decomp/src/world/runtime_prop_fragments.cpp#L349-L357) forwards it after the handle through +0x138, slot +0x0C. `issues[5170]` covers differing interfaces, including [`uint32_t`](../decomp/include/world/RuntimePropFragments.h#L218-L224) versus [`AnimatedPropInstance *`](../decomp/include/world/SkyDomeAnimatedProp.h#L527-L533).

V4 `sites[12709]` maps [manager table](../symbols/vtables.jsonl#L265) slot `0x00DE46D0` to `0x00596020`. [The handler](../decomp/src/world/skydome_animated_prop.cpp#L350-L361) uses the argument directly as the release receiver and [relinks its node](../decomp/include/world/SkyDomeAnimatedProp.h#L502-L510) into the [manager's free list](../decomp/include/world/SkyDomeAnimatedProp.h#L535-L539), without adding a base. Both the ordinary release path and callback target `0x005967A0` (v4 `sites[12702]` and `sites[12703]`). CI lists `unresolved["?Release@AnimatedPropInstance@@QAEXXZ"]`. The [ledger's ownership flag](../symbols/functions.jsonl#L6153) governs deletion of the bound prop.

V4 has no destination for the indirect call in `0x0058EF40` and no [spawn initializer](../symbols/functions.jsonl#L6052) body. The write to +0x13C remains untraced. [Attached props](../symbols/fields.jsonl#L6082) have another callback receiver. The animated handler alone cannot establish a universal pointer type or ownership transfer.

## Per-listener value

The [33 pairs](../symbols/fields.jsonl#L6073-L6074) hold user data at `PropSystem + 0x0C + 8*i`. [Registration](../decomp/include/world/ChunkProvidersPropBill.h#L545-L553) supplies a [null wrapper](../decomp/include/world/ChunkProvidersPropBill.h#L491-L495) for the [Lua watch](../decomp/src/world/chunk_providers_prop_bill.cpp#L394-L396) (v4 `sites[12242]`). [Notification](../decomp/src/world/runtime_prop_fragments.cpp#L96-L103) only forwards it. No non-null pointee or lifetime follows.
