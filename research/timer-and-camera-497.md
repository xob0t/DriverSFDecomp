# Pass 497 ? Shared timer cache, camera dispatch and gameplay helpers

The private PC 1.04 build gained 34 exact functions and 2,340 bytes. The focused gate matched all 585 functions in the affected units. All 5,891 tracked functions match, covering 487,970 native bytes. Seven additions are indexed, bringing indexed coverage to 5,626 functions and 473,160 bytes. The other 27 additions have measured SIZE boundaries.

## Native evidence

- Six timer routines at 0x004A6190, 0x004A61E0, 0x0053A740, 0x006C7EF0, 0x006D2FA0 and 0x00740DA0 share a float at 0x00FEA750 and a guard at 0x00FEA754. Both words start at zero. The routines set bit zero before querying the performance counter frequency. Sharing the declarations and retaining the existing query helpers verifies 23 references and preserves each unit's import convention. Inlining a common query introduced five unresolved import sites.
- The constructor at 0x00829100 installs table 0x00E31438. The six camera accessors at 0x00829170 through 0x008291C0 occupy slots +0x34 through +0x48. All six table entries verify.
- Three zap initializers store the controller at +4. The vehicle list initializer clears all four pools. The deletion callback reloads the vehicle argument for each removal, reproduced with a volatile read. These five providers and the timer words resolve seven external names.
- Ten marker accessors use the existing typed pools. Three reticle setters use the corresponding level indices. The profile counter visits all 180 mission records.
- The seven vector helpers preserve the observed reference and aggregate return conventions. The comparison code evaluates all four integer masks before combining them. The two route-arrow helpers preserve the indirect comparator, skip self-swaps and retain the out-of-line three-element ordering call.

## Held candidates

Four profile bit-index wrappers matched with an unchecked shift and raised four new low-severity findings. Masking the index changed the generated instructions. Both variants remain in scratch.

## Verification

All 34 new functions and all 16 new sites verify, including seven calls, three global references and the six camera slots. The verifier covers 5,378 functions and 438,899 bytes. Of 15,549 sites, 14,277 verify, 973 are unproven and 299 fail. All 533 headers and 176 translation units compile with nine warnings and no duplicate definitions. Linking still fails with 1,816 unresolved names, 2,530 file/name pairs and 22 matched-address mismatches. The ABI audit reports 28 confirmed and 1,138 uncertain findings. The type registry reports 1,237 errors and 2,683 warnings. The UB audit reports 83 medium and 293 low findings with none higher.

Local evidence is in `build/spike/integration497/`. The remote captures are `qpc.json`, `camera.json`, `anchors.json` and `vecadd.json`. The accepted isolated build is `trial06/paired/`.
