# Pass 499 ? Radius callbacks, character jobs and input dispatch

The private PC 1.04 build gained 30 exact functions and 898 bytes. The focused gate matched 613 functions in 13 translation units. The full gate matched 5,965 functions covering 489,532 bytes. Eleven additions are indexed and nineteen have measured SIZE boundaries. Indexed coverage is 5,637 functions and 473,563 bytes.

## Native evidence

- The six radius methods use a fixed array of ten 16-byte targets and a signed count. At 0x007E1B20 the receiver advances four bytes, then reads the count at +0xA0 within this subobject. The erase routine uses the same relative offset. At 0x007E20FD and 0x007E2117 the caller consumes EAX as the address of the returned vehicle pointer and callback specification. Flattening the array and count caused a different base register in the load.
- Five character-update callback addresses are pushed at 0x005726B1, 0x005722E1, 0x0057242A, 0x005727E3 and 0x00572573. Each callback passes packet +0x0C as the scheduler receiver and calls its existing batch provider. The pedestrian packet has an extra context pointer.
- The keyboard and mouse wrappers initialize the output to 0x8000 before calling the device. The axis wrappers inspect four device slots and test the low return byte. Two vehicle loading predicates take model IDs and test the corresponding readiness flag in either slot.
- Garage table 0x00E189F0 supplies four menu and HUD methods. The byte at HUD +0xD30 is written through controller 2. Its meaning remains unknown. The two prop-track queries use +0xDC and +0xE0. Other additions cover four scene camera setters, the character chunk record count, the scene physics bitset and the terrain tag classifier. The latter reads packed nibbles after the caller at 0x005870F0 checks the index.

## Storage

The vehicle path formatter at 0x0088D020 uses three zero-initialized words. Guard bits 0 and 1 control the stores of the 17-byte prefix length at 0x014508D4 and 0x014508D0. The guard at 0x014508D8 and both lengths now bind to dedicated translation-unit-local BSS definitions. All seven references verify.

The axis placeholder at 0x00F0499C is a one-element array pointing to 0x00DE0104. Its next word begins a separate table. The road tile draw reads a word at 0x00F40C30 into EAX and pushes it at 0x00762E56. Both storage definitions resolve their external names and the original references verify.

## Held candidates

Seven garage methods combine direct external tails and separate returns, and three active-camera methods jump through a register. Their measured bodies matched but the boundary policy cannot certify these paths. The interpolated channel override verified two table slots in isolation. Declaring the base pure virtual introduced an unresolved purecall site. Retaining its previous declaration left five dependent functions unproven after their conflicting slots changed classification. Neither variant was installed.

## Verification

All 30 new functions, fourteen new call sites and one string reference verify. Of 15,566 sites, 14,306 verify, 961 are unproven and 299 fail. Linking remains incomplete with 1,810 unresolved names, 2,524 file/name pairs and 22 matched-address mismatches. All 536 headers and 176 translation units compile with nine warnings and no duplicate definitions. The type registry reports 1,237 errors and 2,682 warnings. The UB audit reports 83 medium and 292 low findings with none higher. ABI findings remain at 28 confirmed and 1,138 uncertain.

Local evidence is in `build/spike/integration499/`. Remote captures include `anchors.json`, `calls.json`, `lod.json`, `prefix.json`, `map.json` and `axis.json`. The accepted isolated build is `trial07/paired/`.
