# Pass 460 | Racer queries and wheel contact

## Racer map

The constructor in TU-22_p03.c lines 2470?2485 initializes the pool at race offset 0x2794 and the two sentinel links at 0x2960 and 0x2964. The eight live slots begin at 0x27A0. Each 0x38-byte slot has two links, the key and an eleven-word state. The state copy is visible at lines 1741?1751. The four bytes starting at 0x2968 remain unidentified. The field ledger preserves the original absolute offsets in the notes alongside the map-relative offsets.

The equal-range search at 0x007E8510 compares unsigned vehicle addresses and stops before reading a key from the sentinel. Its 73 bytes include the final ret 8. The const and mutable searches take a pointer by const reference. The callers check for the sentinel before reading position at node offset 0x28 or writing the freeze and finish flags at 0x34 and 0x35. The membership test uses explicit Boolean returns. The four caller relocations resolve to the same search.

The ABI audit still questions the explicit range result and the Boolean freeze parameter. The ledger describes a void result with an output pair and an unsigned byte flag. Matching the code does not resolve those source-level distinctions. Sharing the race definition removes one alignment finding.

## Vehicle specification and wheel count

The game vehicle uses its specification outside simulation mode 3. In mode 3 it asks the dynamic actor, which falls back to the physics vehicle's specification when dynamics is absent. Otherwise the actor calls the thunk at 0x008AD990, which jumps to the counter at 0x008BBE20. The three call targets verified individually.

The imported name VehicleSpec at PhysicsVehicle +0xAA4 denotes the same object that the initializer passes to CVehicleSpecification::FindDeformableSlotByPartType (TU-26_p03.c lines 1096?1098). The actor reads its wheel count at +0x48F4 (TU-27_p03.c line 8064). The shared type also checks the center of mass at +0x35F0. The damage reader now uses the existing configuration accessor at relative offset 0x3134. The layout assertion checks its absolute offset of 0x3444. The original runtime observation is retained.

## Verification

Three Direct3D wrappers now have a single declaration each. All 439 focused and 4,591 full relocation-masked matches passed. Nine new functions add 428 bytes and resolve six names. CI compiled 428 headers and 175 units with nine warnings and zero duplicate symbols. Registry errors fell from 1,332 to 1,326. The raw relocation audit still exits 1 with 546 existing failed sites. The ABI audit records 39 confirmed conflicts and 993 uncertain findings. The UB audit reports 83 medium and 268 low findings with none high or critical.

The renderer destructor remains excluded because the inner cleanup call and vtable targets are unresolved. The removal and online player insertion candidates did not match in this pass. Private evidence is in `build/spike/integration460/trial03/` and `build/spike/integration460/`.
