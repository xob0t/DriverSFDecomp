# Pass 455 | Vehicle state and eviction queries

Six providers add 161 bytes and resolve three external names. All six are relocation-verified. The package and vehicle accessors use the same argument and return representations as their linked callers.

## Package eviction

The garage passes package 12 of 14 at 0x006C34BC. The dispatcher at 0x0059C560 forwards the entity ID at 0x0059C577 to 0x005A0F60. The lookup compares 16-bit IDs for equality and returns a byte. Signedness does not affect that comparison. As in the original, a valid package index and a well-formed live list are caller preconditions. The one linked caller uses a constant index. This check does not establish the validity of every external request.

The constructor at 0x005A1B40 sets up a 0x318-byte map at package offset 0x69A4. TU-09_p04.c lines 642?648 and TU-09_p03.c lines 4135?4161 show the pool and its links. The replacement for the first trial accounts for all 64 nodes, starting at 0x69B0. The link at 0x6CB0 has no payload. Traversal excludes it before converting a link to a live node and reading its victim ID at offset 10.

## Vehicle state

The arbiter at 0x008F677C calls 0x008CE160, which returns zero outside mode 3. In mode 3 its tail jump at 0x008CE173 reaches 0x008DAFC0. The actor reads its byte at 0x2C4. Using bool8_t throughout preserves this byte and avoids an extra normalization.

The network caller at 0x007A55EC uses the existing ObjPtrHandle<const PhysicsVehicle> return convention. At 0x008CE300 the caller-provided result slot receives null outside mode 3. Otherwise the call at 0x008CE323 reaches 0x008DB290 and returns the actor's physics pointer. These paths assume an initialized dynamic actor in mode 3. TU-27_p02.c lines 1365 and 1505 and TU-27_p03.c lines 7496 and 7781 identify the four bodies.

## Checks and exclusions

The ABI audit records 992 uncertain signatures. Two additional findings concern the eviction byte and ID types. Another two concern hidden result slots represented as explicit output arguments in the ledger. The 39 confirmed conflicts and nine safe findings remain unchanged. The registry has 1,352 errors and 2,615 warnings. UB counts remain zero high or critical, 83 medium and 268 low. The full relocation verifier exits 1 for the existing 546 failed sites.

The UI reset was excluded because the recorded four-byte cache size conflicts with the embedded object. The package presence search still differs in register allocation and lacks a verified buffer lifetime. The audio destructor candidates would emit incomplete virtual tables. Private verification evidence for the final layout is in `build/spike/integration455r/`.
