# Pass 468 ? Stunt scoring, minimap settings and audio layouts

All 378 focused functions and all 4,841 functions in the full PC 1.04 run matched with relocation bytes masked. The 63 new functions add 1,427 bytes. All 63 passed relocation verification, including the 16 calls from player-specific scoring methods. Existing failures still make the raw verifier exit with status 1.

## Matching evidence

* The two-player stunt system contains jump-over, jump, drift and maneuver arrays at +0x10, +0x2F0, +0x3E0 and +0x530. Keeping the jump-over and drift methods out of line preserves four jump-over calls and twelve drift calls. The 25 scoring additions also cover jump setup, reset and shutdown, feedback and player vehicle assignment.
* The 24 minimap methods address a 0x1A120-byte viewport. The new checks cover 20 fields in previously opaque ranges. The names follow the corresponding Lua functions. Those records describe script arguments and leave native parameter types uncertain. The 24 size annotations were checked on dsf-build.
* Six junction methods read a packed road end, a four-component position and four signal durations. Two surface predicates preserve the explicit return branches and individual material IDs.
* Six collision methods cover callback state, a vehicle output argument and hit-zone selection. At 0x0062C9B0 callers must supply a bit index in the range 0 through 31. The collision system registers five zone names. An explicit low-five-bit mask inserted an extra AND and grew the routine from 22 to 25 bytes. The unmasked shift remains a low-severity audit finding.

## Shared declarations and remaining work

The common locale manager keeps the 0x9C extent and the two accesses at +0x5C and +0x7C. Their names come from the existing language-change method. Their roles within the worker thread remain uncertain. The commentary pool now uses one eight-byte request with a four-byte bank and mission key. These changes remove two layout conflicts and one interface conflict.

The registry gained 50 warnings. ABI uncertainty increased by 42, with no new confirmed conflicts. The shift and two empty methods added three low-severity findings. No medium or higher findings were added. Lighting methods at 0x008CECD0 and 0x008E7BC0 remain outside the pass because both require a still-unresolved call to 0x008E7AD0.

Private evidence is in `build/spike/integration468/trial03/` and `build/spike/integration468/`.
