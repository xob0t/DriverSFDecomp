# Pass 475 ? Traffic and imposter rendering

On PC 1.04 the 702 focused functions and all 5,031 tracked functions matched. The 31 additions account for 1,414 bytes and nine floating-point references. All additions passed relocation verification. Matched coverage is now 414,086 of 4,117,174 bytes (10.0575%).

## Shared types

The Lua, replay, civilian traffic and traffic spooler units use a single TrafficSpooler definition. The first count belongs to the queue of 50 model IDs at +0xC8 and the second to the operation pool at +0x9A8. Both offsets have explicit checks. The renderer and the scene view now agree on the 0x3E8-byte LOD table. Its ten categories contain five 20-byte entries apiece. These changes remove three registry errors.

The two terrain callers share the spool-centre view. The engine service destructor and outdoor audio initialization use the same manager declaration. The three emitter slots and sixteen source records have verified extents. Their internal fields remain opaque.

## Matching details

The imposter viewport stride is 0x43F0. Its two slice containers use a shared 8-byte link with a 12-byte derived node. This keeps the sentinel separate from the payload. The fixed byte vector needs its start pointer computed before the end pointer. Reversing those declarations moved an address calculation and changed five bytes in the first trial.

The package eviction test at 0x005A0F90 is a separate instance of the scan at 0x005A0F60. The free slot count is at +0x5834 with a 0x104 stride. The handler is stored at +0x72EC within the package.

The batch also includes debug font state, party mission order, storage status, pointer lookup, text conversion, render layer selection and power easing. The registry has five more warnings overall. Two uncertain ABI findings concern the storage status predicate and the typed traffic node lookup. No new confirmed ABI, UB or unresolved reference findings appeared.

## Held candidates

The traffic model getter and pending request increment need return-width evidence. The terrain and deferred queue insertions still need bounds evidence. Sharing SpoolSystem with the sky dome changed two unresolved reference sites in the service accessor, so the separate sky dome interface remains in place.

Private evidence is in `build/spike/integration475/trial04/` and `build/spike/integration475/`.
