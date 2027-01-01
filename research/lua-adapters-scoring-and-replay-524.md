# Pass 524 Lua adapters, scoring and replay

The PC 1.04 Reflections engine now has 7,180 exact functions and 560,565 matched bytes. This pass adds 130 functions and verifies all 592 of their relocation sites. All 6,711 previously verified functions kept their status. A further 339 remain unproven, with no failed relocations.

## Lua modules and settings

The 64 unbind methods occupy slot +8 of their respective tables. In each case the constructor installs the table and clears a distinct four-byte pointer. The 447-byte binder at slot +4 reads and assigns that pointer. The unbind method clears the primary global first, then reads the pointer for the optional second global. The existing Zap controller declaration provides its method and static member. The ledger records 48 new locations and preserves the existing names for the other 16.

The 13 handling-assist settings run from 0x00F0BF88 through 0x00F0BFB8. Each getter and setter addresses the same float. The checks compared the raw COFF initializers with the original image values and checked the 64 module pointers for distinct external definitions in zero-filled storage. The spelling asissImpulseFactor follows the registered property.

The 30 scoring wrappers use the overtaking service at +0x2D8 and stunt service at +0x2DC. The overtaking fields run from +0x0C through +0x1C. Four numeric getters use a const volatile view to preserve the load order. The flash getter at 0x00634620 and burnout setter at 0x006347D0 remain outside the match set because their register and stack sequences differ.

## Replay calling conventions

The five pedestrian writers use client 8 and the five sound and effect writers use client 9. The pedestrian callers load ECX from +0x22424, including tail jumps at 0x0055E120, 0x0055E150 and 0x0055E290. The effects callers move the result of FindClientById(9) into ECX. All nine writers taking an argument end with RET 4. The corrected member signatures removed ten convention findings and three signature findings without introducing new ones.

The diagnostic link resolves the Zap controller unbind method and the destroy, stop and clear blast-cloud writers. The Shift changes below resolve another three names, leaving 1,687 unresolved. All 610 headers and 229 translation units compiled with 11 warnings and no duplicate definitions or conflicting bindings.

The UI layout corrections remove 16 registry errors. There are still 1,058 errors and 2,632 warnings. The UB audit remains at 63 medium and 325 low findings, with no high or critical findings. The ABI audit reports 1,501 uncertain findings and no confirmed conflicts.

## Shift level storage

The inline validation code and the level request, initialization and minimap paths now use the scalar level storage already defined in zap_lists_settings.cpp. The level request compares the address of its destination with the address of the chosen scalar, then reuses the loaded value. A reference parameter preserves that check. The separate out-of-line AssignValidated method still takes a ZapLevel reference for cutscene calls.

Across six translation units, 81 verified sites switched to the existing scalar symbols for levels three through eight. All 19,212 relocation sites retained the same target and verification status. The level six, seven and eight class members have no remaining users. The diagnostic link now reports 2,453 unresolved references, down from 2,467 at Pass 523.
