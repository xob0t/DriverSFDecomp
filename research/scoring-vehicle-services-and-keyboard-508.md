# Pass 508 ? Scoring, vehicle services and keyboard data

The focused gate matched all 1,147 tracked functions in 18 translation units. The 34 new functions add 731 bytes. The full gate matched 6,266 functions covering 494,190 bytes. The accepted trial is in `build/spike/integration508/trial05/`. Original code, direct callers, boundaries and initial data are recorded in the adjacent native, extra, refs, gear and globals2 JSON files.

## Native signatures and ownership

The jump-off wrappers load the scoring service at engine +0x2DC into ECX. The two setters receive a single float and return with four bytes of stack cleanup. The shared thresholds at 0x00F2AAA4 and 0x00F2AB10 start at 22.5 and 13.5. Overtaking has a separate two-player vehicle array at +0x664. Removing score prompts rewinds a 20-slot pool, clears the two counts and relinks both ends of its sentinel.

The spawning service at engine +0x708 has an enable byte at +0x7D. The tracker at +0x70C owns the watched vehicle at +4. Both watch getters use the four-byte VehicleHandle return convention. The getaway driving parameters start after the evader pointer. The issuing service at +0x714 stores a five-entry model count and total weight immediately before its exclusion center and radius.

The physics owner at +0xA50 supplies the damage-disable flag. Two views of PhysicsVehicle now separate five part indices from front engine damage at +0x11EC. The handling pointer at +0xAE8 leads to the speed value at +0x2BE0. A single-field return preserves the original stack transfer before the x87 multiplication by the float at 0x00DE37A0.

The grid constructor at 0x0055FA60 constructs 48 sidewalk chains at +0xF684 with stride 0x30. Reset and construction preserve the opposite edge, lateral offset, lane count and jaywalk flag. The cooldown update decrements a nonzero counter. The predicate at 0x0056D230 remains open because its caller uses only AL. The helicopter camera behavior has its own transform filter, path time and cached flight matrix.

## Link and relocation evidence

The direct call at 0x00402194 now binds GearString::HashMod. The indexed loop consumes signed characters with unsigned wraparound and keeps the frame pointer. The caller supplies a nonzero bucket count. The 62-byte native method ends with ret 4. The original caller and all other tracked functions in the translation unit still match.

The virtual keyboard uses four read-only mode words and three writable pointer arrays. Its 15 non-null pointers share eight UTF-16 strings plus the existing empty string. The last body pointer is null. The second trial matched the payloads but lacked verified anchors for the string targets. The third put the short empty string immediately before the aligned filter, causing trailing padding to be attributed to the empty string. Placing the empty string last kept the correct two-byte extent. The accepted build verifies all 15 table references.

The emergency-type getter at 0x0088CF90 can return 4. The read-only siren table therefore contains five words, including the value 3 at 0x00E3A738. The verifier compared all 20 bytes. The three writable render-pass hashes have native initializers at 0x00F401CC, 0x00F401D0 and 0x00F401F4. The animated-prop sentinel at 0x0122457C is eight zero-filled bytes. The VC9 listings show three initialized words and one BSS object without a new runtime initializer.

All nine new function references and 15 new table references verify. Ten previously unresolved names across eleven file/name pairs now resolve. The full link still fails with 1,754 unresolved names, including 22 matched-address mismatches. The native UID bounds array overlaps the existing UID table. It remains open until its callers share a single storage owner.
