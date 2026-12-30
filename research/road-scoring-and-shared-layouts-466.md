# Pass 466 ? Road scoring, network state and shared layouts

The PC 1.04 gate matched all 283 focused functions and all 4,729 functions in the full run. The 31 additions account for 450 bytes. None has relocation sites. Verification now covers 4,013 functions and 333,933 bytes. The raw verifier still exits 1 on existing debt.

## Evidence

* The ascending and descending predicates at 0x008F7040 and 0x008F7060 compare the floating point scores at +4. Each function has a 28-byte boundary verified on dsf-build. Both unresolved predicate names disappeared from the paired link report.
* Five road scorer variants use the same eight-byte base followed by the vehicle and distance. Only the ten setters are included. The constructors and destructors still require independently established vtables.
* The three turn resets and the burnout flag setter use the established scoring records. The spin reset leaves the previous spin angle and sliding state untouched. The attachment getter reads the local player's state at +0x688.
* The stream byte count rounds up from the low three bits. The local channel contributes one to the messenger count when present. The lighting getters return addresses within the active mood at +0x498. The stack predicate compares the free-list head with the end marker.
* The simulation bridge and network replay code now use the shared AudioEmitter layout. The evidence board destructor and both scoring headers use the same 24-byte record. These changes remove two registry layout conflicts.

## Deferred work

Changing the traffic vehicle declaration shifted an unresolved reference to the lane lookup. The evidence board constructor added a reference to an unproven global, and the Lua callback helper introduced a new unresolved call site. A one-byte physics fragment destructor left the other fragment type with a new landed address mismatch. All four experiments remain in scratch. No aliases or comparison exceptions were added.

Private evidence is in `build/spike/integration466/trial05/` and `build/spike/integration466/`.
