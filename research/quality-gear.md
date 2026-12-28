# GearHashDevice pointer debt

**Keep both reads as debt.** The [ledger](../docs/REMATCH.md#L233) groups [two operations](../docs/QUALITY_AUDIT.md#L284-L285) under one reason.

## Assessment

> The unannotated `GearHashDevice_DtorInternal` calling-convention stub passes two raw words to `Gear_OpaqueExternal`. At +0 the x86 class model implies a virtual table pointer. At +4 the declaration provides no storage. Neither read establishes a field used by the original destructor.

## Evidence

The [static noinline helper](../decomp/src/core/gear_core.cpp#L6-L25) casts `self` to `uint32_t *` once at line 22. Each read supplies the second `void *` argument of a separate [opaque call](../decomp/include/core/GearCore.h#L20-L27). The [alias audit](../docs/UB_FALSE_POSITIVE_AUDIT.md#L225) flags the shared cast once.

| Read | Evidence and limit |
|---|---|
| [`p[0]`, +0](../decomp/src/core/gear_core.cpp#L23) | [`GearHashDevice`](../decomp/include/core/GearCore.h#L115-L119) declares a virtual destructor, no bases and no data members. The expected compiler-generated pointer gives no evidence for a declared integer array or a particular vtable. |
| [`p[1]`, +4](../decomp/src/core/gear_core.cpp#L24) | This is beyond the modeled four-byte object. The [device fields](../symbols/fields.jsonl#L3366-L3368) describe a separate type at +0xA0, +0xA4 and +0xAC. The [hash-map cleanup hypothesis](../symbols/functions.jsonl#L6) identifies neither the subclass nor a member at +4. |

The [sole caller](../decomp/src/core/gear_core.cpp#L201-L208), `GearHashDevice::ScalarDeletingDtor` at `0x00401100`, passes `this`, conditionally deletes it and returns it. Its [33 bytes with zero recorded differences](../progress/matches.json#L62-L71) use [masked relocations](../progress/PROGRESS.md#L16). The stub has no separate match record.

The caller [failed relocation verification](../progress/dashboard.json#L6230-L6236). In `build/relocs/v4_local_slots_5.json:1`, `sites[1653]` leaves the helper target `0x00CFB5A0` unproven. The separate `operator delete` binding fails at `sites[1654]` because it has two targets. In `build/ci_v4_integrity23/report.json:474584-474590,377847-377888`, all six opaque references in helper section 52 lack target observations.
