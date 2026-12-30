# Pass 459 | Vehicle deletion listeners and shared route and camera types

## Vehicle lookup

The two vehicle callers at 0x008D3880 and 0x008D3930 call GameVehicleManager::HasDeletionListeners at 0x008C5140. Both relocations, at 0x008D38D3 and 0x008D3983, now resolve to that definition. The manager forwards the vehicle to the map at 0x008C4C40, which queries the equal range at 0x008C4E30. The two internal calls at 0x008C514C and 0x008C4C53 also verified.

The map begins at manager offset 0x95E8 and occupies 0x2BDC bytes. The next field is the free vehicle list at 0xC1C4. TU-27_p01.c lines 8444?8447 show the construction order. The pool starts at offset 12. The insertion check at 0x008C4A90 limits it to 700 nodes of 16 bytes. Removal at 0x008C4C80 links the returned node through its first word, increments the recycled count and decrements the active count.

The sentinel at 0x2BCC has two links. The constructor initializes both to the sentinel address. The search checks each cursor against that address before reading a node key. It compares the unsigned x86 representation of vehicle pointers and returns the lower and upper bounds. The hole at 0x2BD4 stays opaque. The dispatch guard occupies the byte at 0x2BD8.

The AOT boundary omits the final ret 8. The size check establishes 73 bytes of code followed by seven padding bytes. Keeping the manager query out of line restores the caller at 0x008D3930. The exact match uses an explicit output range and returns its address. Whether the source expressed this as a hidden return buffer remains uncertain. The two Boolean signatures and the one-word VehicleHandle argument also retain differences from the function ledger. The audit records three new uncertain signatures and no new confirmed conflicts.

## Shared definitions and exclusions

The vehicle, map and zap callers now share the route segment and 256-segment route definitions. Two route alignment findings disappeared. Replay leaves now use the checked camera and free-camera declarations. One cached-matrix ledger mismatch remains. The registry reports 1,332 errors and 2,602 warnings, down seven and two respectively.

Trial 01 reproduced the callback registration and four-slot insertion bytes. A separate integer-list caller at 0x008F655F still names another provider for 0x00635560. Replacing it with the pointer-list implementation would assume linker folding that the evidence does not establish. Both candidates remain outside this pass.

## Verification

The three new functions add 149 bytes and resolve one external name across two source files. All 112 focused and 4,582 full relocation-masked matches passed. The paired link comparison found zero new unresolved sites. The raw relocation verifier still exits 1 with 546 existing failed sites. The ABI audit reports 39 confirmed, nine safe and 992 uncertain findings. The UB audit reports 83 medium and 268 low findings, with none high or critical. Private evidence is in `build/spike/integration459/trial03/` and `build/spike/integration459/`.
