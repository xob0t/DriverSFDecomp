# Pass 458 | Intercepted trail color and shared layouts

The manager at 0x008A1CA0 walks 16 trails, tests each against the vehicle pointer and copies the four color lanes on a hit. Its relocation at 0x008A1CC8 targets the verified predicate at 0x008A0E70. The AOT span of 81 bytes ends at the loop branch. The checked 88-byte span includes the seven-byte epilogue and ends before eight bytes of padding.

The component at 0x008E92D0 remains outside the corpus. Trial 03 reproduced its 43 bytes and verified all of its target addresses. The link comparison still found three new unresolved references in that function, two to g_Engine and one to Engine_GetSingleton. Trial 04 keeps only the manager method and has zero new unresolved sites.

## Pointer identity and index widths

The target record builder at 0x008E8C90 calls GameVehicle methods on each registry entry. TU-27_p04.c lines 6625?6661 store that same pointer in the final word of each 0x68-byte record. TU-26_p04.c line 13501 copies the word at 0x64 to the trail at 0x860. Both the game vehicle count caller and the color forwarding path supply a vehicle. The shared field now holds a GameVehicle pointer and the test compares pointers directly. Returning bool produced the 18-byte predicate. The bool8_t experiment produced 16 bytes and lost the zeroing of EAX.

The lookup at 0x0048FEC0 reads a full stack word at 0x0048FECE. Only the 16-bit table ID is zero-extended at 0x0048FED2. The comparison at 0x0048FED5 therefore rejects indices with nonzero upper bits. The loaded provider at 0x0048FF50 tail-jumps without narrowing the argument. Both function records now describe the 32-bit parameter. The table still stores 16-bit IDs.

## Shared types

The online allocator now includes the same MspaceTable declaration as Lua and the minimap. The typed input slot replaces five opaque words, with checks on all seven fields. The active-vehicle list node keeps the key at offset 8. The trail component shares one checked layout across the caller, kinematics, active-count query and attach stub. The known fields are eight slot indices, a count at 8 and the update byte at 12. The final three bytes are padding in this 16-byte model. The Orbit string header operations remain unchanged and their review moved by one line after the shared include.

## Verification

All 411 focused functions and 4,579 full functions matched. The type registry reports 1,339 errors and 2,604 warnings, down five and three respectively. Four conflicting definitions and one field mismatch were removed. The ABI audit counts 39 confirmed, nine safe and 991 uncertain findings. The UB audit remains at 83 medium and 268 low with none high or critical. The relocation verifier still exits 1 with 546 existing failed sites. Evidence is in `build/spike/integration458/trial04/` and `build/spike/integration458/`.
