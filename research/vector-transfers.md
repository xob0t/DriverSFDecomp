# Vector transfers and traffic pool lookup

Pass 271 follows the shared type integration. The private dsf-build checks are in 000F0092, 000F0108, 000F0239, 000F0353, 000F0363 and 000F0366 under `build/spike`. Replay with `python tools/check_ledger_delta.py build/spike/integration269 build/spike/integration271`.

* 006012F0 checks the vector registry entry and copies four lanes into argument three. All 45 recorded direct calls have 16 bytes of storage. The six mapped calls now share a LuaVec4f output type. Keep the output-first wrapper at 005E9110 separate. Its callers can consume EAX. No such return is required of the reader.
* 006013C0 reads the vector through argument two. All 30 independent wrapper sites initialize offsets 0, 4, 8 and 12. The host and spool uses now agree on const LuaVec4f input.
* The six-byte traffic pool getter at 00769DA0 returns 01390A18. ResetAll clears the count at +238C0h and GetTrack independently references the pool. The separate caller spelling preserves VC9 optimization behavior.

All eight vector fields retain multiple-symbol reviews. The traffic call retains its differing-definition review. The extra argument-type finding from pass 261 does not recur. The spool position getter requires separate evidence. No external was defined or resolved. Nine mapped fields complete seven functions totaling 824 bytes.
