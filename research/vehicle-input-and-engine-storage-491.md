# Pass 491 ? Vehicle systems, input and shared engine storage

The PC 1.04 landing gate matched all 916 functions in the focused run and all 5,532 in the full run. The 30 additions cover 2,754 bytes. Coverage is 30.3256% of 18,242 functions and 441,194 of 4,117,174 native bytes (10.7159%). All 27 calls and three floating-point constant references in the new functions verified.

## Shared storage and calling conventions

The Lua host now owns the zero-initialized state pointer at 0x0122B498. The speech and cutscene callback declarations use the same opaque Lua state type as the other callers. All 134 references to that address were already verified.

The graphics pool owner at 0x019B3BE0 occupies 0x284C zero-initialized bytes. The next global starts at 0x019B642C. The minimap, graphics and renderer headers now share one declaration with 21 pool sets of stride 0x5C and the auxiliary handle pool at +0x2848. This removes the 1-byte versus 10,316-byte ABI conflict.

The game vehicle returns a one-pointer dynamics handle. The scoring caller needs a local handle to keep its stack comparison. The audio event callback passes an aggregate iterator by value. Its erase method returns that iterator via hidden storage. A converting constructor changes the caller's push sequence. The animated panel uses the same matrix receiver for both identity calls and the override copy. The 32 collision events share the intrusive node layout with the two list sentinels.

The boost wrapper forwards nine floats through the dynamic actor. The physics object stores the last argument second, then clears the dynamics boost state. The vehicle audio toggle selects the primary emitter for routes 0 and 2. The exact gameplay trigger remains unknown.

## Checks and holds

The remote compiler accepted 528 headers and 176 translation units, with nine existing warnings and no duplicate definitions. Unresolved external names fell by eight to 1,841 and file/name pairs fell by 25 to 2,578. The link still fails. There are 24 matched-address mismatches. No new unresolved sites were accepted.

The verifier covers 5,010 functions and 390,941 bytes. Of 15,081 sites, 13,772 verify, 1,010 are unproven and 299 fail. The failures comprise 264 function pointers, 32 vtable entries and three calls. The raw function split is 311 unproven and 211 failed. The dashboard split is 291 and 231.

There are 29 confirmed and 1,127 uncertain ABI findings. The type registry reports 1,238 errors and 2,681 warnings. The UB audit reports 83 medium and 292 low findings with no high or critical findings. All 294 size checks, 172 steering rows, 18 pointer reviews and 105 optional live tests passed.

Five part-mask functions remain in scratch because they add unresolved runtime shift calls. The texture-slot writer adds unchecked count-indexed stores. The camera wrapper and submesh table constructor still differ in their integrated forms. The paired evidence is in `build/spike/integration491/trial10/` and the live evidence in `build/spike/integration491/`.
