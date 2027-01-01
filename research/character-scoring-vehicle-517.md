# Pass 517 character scheduling, stunt scoring and vehicle pools

All 36 additions are in PC 1.04 Reflections engine bands. The full dsf-build VC9 run reproduced 6,673 of 6,673 annotated functions. The new functions contribute 2,820 bytes, bringing the total to 513,451 of 4,117,174 bytes. The separate relocation audit verified every new function.

| Area | Added functions | Bytes |
| --- | ---: | ---: |
| Character update pools and slice selection | 10 | 1,007 |
| Stunt distance callbacks and vehicle state | 9 | 586 |
| Vehicle actor, component and trailer buffer allocation | 9 | 685 |
| Vehicle deletion listeners | 3 | 218 |
| Vehicle damage masks, deformation array and simulation anchor | 4 | 251 |
| Vehicle specification loading | 1 | 73 |

## Matching evidence

The first trial compiled the two callback arrays as fields separate from their counts. VC9 kept the end pointer in a register and omitted the placement construction check. Grouping the 15 thresholds and count in a 64-byte container restored the original loads and append path. The field ledger records the aggregate and retains the individual count offsets at +0x58 and +0x60. Layout tests check the container and both enclosing records.

Counting vehicle listeners requires comparing the result of Find with the map sentinel even on an empty range. The deformation array constructor loops over 32 parts, clears each rigid body pointer and calls Reset. Keeping it in a separate translation unit prevents VC9 from inlining Reset or carrying ECX through the call.

The five slice initializers construct slots in place. Each slot calls the corresponding typed Init function from the symbol ledger. Slice selection uses inclusive comparisons, so a tie chooses the last minimum. The camera and world headers now share CameraSceneOutput. Animated prop headers share a bounds box with three contiguous axis vectors. Other render bounds definitions still differ.

## Independent verification

Moving the existing VehicleSpecIndex::EqualRange body beside its callers removed the second implementation in VehicleSpecIndexOps. The four calls to 0x0086BDC0 now agree on the same symbol. This resolved the two previously unproven functions at 0x0086BCF0 and 0x0086BE90. No previously verified function lost verification.

| Check | Pass 516 | Pass 517 |
| --- | ---: | ---: |
| Verified relocation functions | 6,251 | 6,289 |
| Unproven relocation functions | 386 | 384 |
| Failed relocations and binding conflicts | 0 | 0 |
| Headers compiled | 589 | 595 |
| Translation units compiled | 180 | 185 |
| Compiler warnings | 11 | 11 |
| Confirmed ABI conflicts, duplicates and matched address mismatches | 0 | 0 |
| Type registry errors | 1,091 | 1,084 |
| Type registry warnings | 2,646 | 2,638 |
| Medium UB findings | 63 | 63 |
| Unresolved external names | 1,721 | 1,730 |

The diagnostic link remains incomplete. Thirteen additional native names need implementations, including nine character slot methods, three scoring methods and the listener removal method. Four previous references now resolve through the two component allocators and the native and Lua listener unregister methods. No new import or synthetic names were needed.

The quality audit checked all 1,013 explicit size boundaries and all 184 marked translation units. The layout suite passed 35 tests. The live relocation suites passed 12 bypass tests and 93 verifier tests. The isolated and live runs agreed on relocation, ABI, type and UB results.
