# Pass 462 | Input pools, traffic lookup and rendering

## Input action maps

The digital lookup at 0x00861760 and the shared analog and composite lookup at 0x008617B0 compare signed action IDs. Both return a pair of links. The sentinel consists of two pointers, so traversal checks it before reading any node payload. Both 73-byte extents include the three-byte return omitted by the AOT size. The boundary audit verified both on dsf-build.

The constructor at 0x00861C90 initializes all three pool heads and sentinels. The allocators at 0x0083B170 and 0x007D7270 advance by 20 and 16 bytes respectively. Each pool has space for 128 nodes. The update loop at 0x00861800 caches the pressed byte before updating a digital evaluator. It then updates the analog and composite lists. The latter share their geometry, although the composite fallback at 0x00861AC0 requires a digital evaluator. The base interface models destruction, value and update. Only the digital interface declares the fourth slot. Slot signatures are inferred from call sites and evaluator entries, without runtime validation.

## Vehicle and rendering

At 0x008F9EF0 the vehicle lookup calls 0x008FAE80 and returns a null handle on a miss. The vehicle and online maps share their definitions with the two range helpers. Their checked offsets are 0 and 0xC8. The manager view stops at 0x17C. It does not establish the allocation size. Both 0x008D1F80 and 0x008D20C0 changed when VC9 inlined the lookup. Keeping the lookup out of line restored both callers. The lane array and count now match the distinct fields at 0x14 and 0xC44.

Three lighting consumers share the mask and flag layout. The predicate at 0x008A7800 preserves the callers' bool declaration. The symbol ledger describes a word result, so the return type remains uncertain. At 0x00BB8BA0 the surface destructor releases a non-null COM pointer through slot +8 and clears it.

## Verification

All 360 focused and 4,602 full relocation-masked matches passed. The six additions contribute 420 bytes. All six have verified relocation status, including the one direct call. Four external names and six file and name pairs resolved. The raw verifier still exits 1 with 546 existing failed sites. Registry errors fell by five and warnings rose by two. Four additional uncertain signatures and one resolved layout discrepancy bring uncertain ABI findings to 993. No confirmed conflicts or medium or higher UB findings were added. The texture getter remains outside the pass pending wrapper and return-type reconciliation. Private evidence is in `build/spike/integration462/trial05/` and `build/spike/integration462/`.
