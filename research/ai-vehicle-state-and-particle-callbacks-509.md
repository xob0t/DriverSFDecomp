# AI controllers, vehicle state and particle callbacks ? pass 509

The isolated trial reproduced 31 functions and 1,490 native bytes. The focused gate covered 874 functions in 15 translation units. All 6,297 tracked functions passed the full gate. This covers 34.5192% of the 18,242-function inventory and 495,680 of 4,117,174 native bytes (12.0393%).

## Callers and storage

- The tracked-target comparison is the callback bound at `0x00410982`. Lane queries use the existing 14-bit segment index with the native valid-handle precondition. Calls at `0x0043CB06` and `0x0044E029` consume lane counts in AL. The total sums both sides in EAX.
- The role setter at `0x0046FC00` passes the member pointer on the stack to both follow callbacks. The member removal and addition paths repeat this pattern at `0x0046FD43` and `0x0046FED0`. The parameter accessor addresses are controller +4. The partial takedown copy at `0x004724B0` covers the 32-byte parameter record. A full copy includes the two timers and three slot flags in the remaining 12 bytes. The field ledger retains the previous per-word observations.
- The sidewalk constructor initializes the segment geometry and four 16-bit fields. Its caller at `0x0055F82B` writes the two pool links afterward. The chain unlinker assumes membership in the supplied grid. It resets a neighbor only when the reciprocal index matches.
- The skinning getter returns a slot only for an unsigned count below 128. The grid task constructor retains initializer order. The helicopter timer increments even while paused. Race checkpoints occupy the span from +0x1C0C to the racer map at +0x2794.
- The particle stop callback at `0x0072F820` takes three cdecl arguments. The dispatcher at `0x0084C920` passes a type, a pointer to a two-word payload and the cookie. Sharing the payload type removes the function-pointer cast and the spurious void-pointer overload. The callback address at `0x0072FC16` and the call at `0x0072FC1C` both verify against the typed providers.

## Linkage and holds

The target comparison, dynamic vehicle damage getter, particle callback and emitter call resolve four external names. The full link still fails with 1,750 unresolved names across 2,460 file/name pairs, including 21 matched-address mismatches. All 15 relocation sites in the new functions verify. The previously unproven callback pointer also verifies.

The replay recorders and their callers matched in isolation, but they would introduce ten unresolved calls to the engine singleton and stream writer. The two viewport forwarders lack independent size evidence for their external tails. The resource queue has storage for 16,384 entries, but no proven bound on the pending count. The spool-centre append has a similar issue with its two entries. These changes stay outside production. The sidewalk chain search still differs in branch and register selection.
