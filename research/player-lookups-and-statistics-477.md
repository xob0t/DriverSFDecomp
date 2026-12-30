# Pass 477 ? Player lookups, statistics and traffic lane reset

The PC 1.04 build matched all 384 functions in the nine focused units and all 5,096 functions in the full tree. The 30 additions cover 1,514 bytes. They have no relocation sites. Total matched coverage is 416,772 bytes (10.1228%). Relocation verification covers 4,381 functions and 344,355 bytes.

## Player directory

The constructor at 0x00787650 initializes eight player slots and a replay client pointer. The directory at Engine+0x738 uses the active flags at +0x06 inherited from OnlinePlayerManagerBase. The 18 catalog signatures for these methods now identify the directory, while their historical function names remain intact. The replication controller occupies Engine+0x588.

Both lookup loops skip inactive players. One compares the station ID at slot+0x0C and the other compares the identifier at slot+0x04. The precise meaning of the second identifier remains uncertain. Both return the first matching index or 0xFF. For 0x00787470 and 0x007874A0, the remote boundary probe counted 40 reachable bytes and seven bytes of internal alignment. Matching the contiguous 47 bytes excludes the final padding byte in each case.

## Traffic lane reset

Moving 0x00769220 into a separate translation unit preserves both immediate zero stores when calling the existing pool getter at 0x00769DA0. The previous external declaration used a different name to prevent VC9 from reusing ECX. The new unit defines the lane metadata count. Its original address 0x01390A14 lies in the zero-filled portion of .data at section offset 0x48FA14, beyond the 0xE6400 raw bytes. Both reset relocations verified. The getter and the counter now resolve, leaving 2,082 unresolved names, 2,856 unit and symbol pairs and 24 mismatches for already matched addresses.

## Statistics and graphics

The 14 StatVariant methods use an eight-byte tagged value. Tag 1 selects a signed integer and tag 2 selects a float. Comparisons use the receiver's tag. The caller must supply compatible operands and valid output storage. Integer subtraction and division require representable results and division requires a nonzero divisor. Integer division truncates before conversion to float. The absolute difference compares first, then dispatches on the selected operand's tag. The two scalar setters remain on hold because the catalog declares void results and the tested bodies fail to preserve the receiver in EAX.

The other additions cover two plane copies, five matrix and vector operations, three display updates, two active vehicle methods and two trail queries. The display layout extends through the saved texture UID at +0x81E0. The active vehicle reset stops before the manager state at +0xA0.

The ABI audit added eleven uncertain signatures. These concern copy and assignment conventions, Boolean results and two vector returns. Exact bytes do not establish the original C++ declarations. The no-op StatVariant destructor adds one low-severity small-function finding. The registry added four warnings. Confirmed ABI conflicts, registry errors and medium or higher UB findings did not increase.

Private verification evidence is in `build/spike/integration477/trial02/` and `build/spike/integration477/`.
