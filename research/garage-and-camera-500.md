# Pass 500 ? Garage records, camera limits and vehicle snapshots

The focused gate verified all 325 tracked functions across six translation units. The full gate matched 5,996 functions covering 490,022 bytes. Thirteen of the 31 new functions are indexed and eighteen have independently measured boundaries. Indexed coverage is 5,650 functions and 473,615 bytes.

## Native evidence

- Ten vehicle snapshot reads at 0x0086B120 through 0x0086B1B0 use the offsets of the existing setters. The nine calls from 0x008AE43D through 0x008AE5D9 and the horn query at 0x00879719 confirm the entries. Three return a byte in AL.
- Camera tables 0x00DE50B8, 0x00DE5340 and 0x00DE5588 select the angle queries at slots 9 and 10. The base values come from +0x43C and +0x440. The intelligent camera reads the normal-mode limits at 0x00F091AC and 0x00F091B0. Their initial float encodings are 0x3E32B8C3 and 0x3FC90FDB. Slot 11 returns -1. Its precise role is still unknown. Other camera additions read target activity, target kind and the ram effect completion flag. The call at 0x00674BEC reaches the mode 5 signal, which writes flags at +0x403C, +0x40A5 and +0x40A3.
- GarageManager installs 0x00E189F0 at 0x006C7A69. Eight slots access 305 state words and three collections. Each collection has a trailing count. The constructor clears the counts without constructing every element. Plain records preserve this behavior and the full-width copy operations. The existing owning classes still perform their string copies. The challenge lookup retains a begin pointer for its end calculation. The indexed copy methods check capacity and a nonzero count. The native code does not compare the supplied index to that count.
- The page callback table at 0x00F117DC selects OPEN and PREPREOPEN at 0x006CA0E0 and 0x006CA100. Each forwards four stack arguments to 0x006CA060 and supplies an event kind. CLOSE remains on hold because its third argument doubles as a page pointer.

## Storage and verification

The mapped zero-fill tail of .data spans 0x00FE7400 through 0x01D760D7. The pool stacks start at 0x016EC808 and 0x016EC830. The next stack starts at 0x016EC858. Push and pop use four-byte elements. The byte stacks at 0x016EC86C and 0x016EC878 end at the next stack and the first depth word respectively. The transition pool uses the word at 0x01437DBC for acquisition and release. All twelve existing references still verify with these five definitions.

All 31 additions and seven new references verify. The linker reports 1,805 missing names, 2,519 file/name pairs and 22 matched-address mismatches. No duplicate definitions or new unresolved pairs were introduced. The registry reports 1,235 errors and 2,678 warnings. ABI and UB counts are unchanged.

## Held trials

The control-set loader clears AL on failure and sets it with SETG on success. Sharing the Boolean declaration removed one ABI finding but introduced an unresolved caller and symbol pair. The flow-state wrappers had unsupported external tails and three duplicate definitions. The profile counters matched only after removing explicit shift masking and widening the argument, which added five shift-range findings. All three changes remain in scratch.

Remote evidence is in `build/spike/integration500/anchors.json` and `storage.json`. The final isolated build is `trial04/paired/`. The short alignment gap after 0x005BB17D and the adjacent garage bodies at 0x006C55C0 and 0x006C55E0 were resolved from the returns and independent entry references. The boundary audit verified all 697 measured bodies.
