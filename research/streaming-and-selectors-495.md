# Pass 495 ? Streaming, render and selector methods

The private PC 1.04 build gained 37 exact functions and 881 bytes. The full gate matched 5,820 of 18,242 functions (31.9044%) covering 484,798 of 4,117,174 native bytes (11.7750%). Eight additions are indexed. The other 29 have explicit sizes verified against the original executable. Indexed coverage is 5,611 functions and 472,151 bytes.

## Native evidence

- The ShiftGridCell table at 0x00DE4A80 identifies 13 methods. The key lives at +8 and its presence flag at +0x4E. The resource getter at 0x0059C280 zero-extends the 16-bit ID to EAX. The backing state at +0x2C and job state at +0x44 are separate.
- The two sorted spool maps return the address of a pair of links. Four package membership queries call these range methods, normalize the comparison and return a full word. The labels for the maps at +0x6CBC and +0x6FD4 remain hypotheses. The ABI audit consequently adds two uncertain entries at 0x005A1000 and 0x005A1040.
- Three imposter queries read a scale and the two dimensions on the pointed-to card. Three viewport methods read or replace the external camera or retrieve the context slot. Two further methods write a boolean shader parameter and check the screenshot pending byte. The two new type warnings describe refinements of void pointers to Camera and ImposterCard.
- The two character helpers scan a pot table with a 16-bit index and clear two occupant flags. Eight selector methods read and write the selection and release radii for normal and higher zap levels. The existing script bindings identify the roles. Direct calls from 0x007ADD9E through 0x007ADE86 establish the individual native targets. The four getters return floats in ST0 and the setters pop one argument.

The four map calls and four floating-point relocations verify. The cache reset at 0x006B4100 remains in scratch because it would introduce an unresolved memset call site. The linked image is still incomplete.

## Cutscene animation cache

At 0x00829B10 the first constructor receives Vehicle Default at 0x00E338F0 and writes to 0x0143BA7C. The second receives DriverSaloon at 0x00DE3DB4 and writes to 0x0143BA78. EDX holds the comparison hash and ESI the replacement. The loop remaps Vehicle Default to DriverSaloon in 347 descriptor entries. The previous symbol records had both addresses and the direction reversed.

The two hashes and their shared guard at 0x0143BA80 are zero-filled four-byte local objects. File-scoped COFF bindings preserve their original local-static initialization. All nine previously unproven sites now verify. No duplicate global storage was introduced.

## Verification

All 395 focused functions and all 5,820 tracked functions passed. The relocation verifier covers 5,302 functions and 435,107 bytes. Of 15,523 sites, 14,228 verify, 996 are unproven and 299 fail. All 532 headers and 176 units compile with nine warnings and no duplicate definitions. There are 1,825 unresolved externals, 2,540 file/name pairs and 22 matched-address mismatches. The ABI audit reports 28 confirmed and 1,138 uncertain findings. The type registry reports 1,237 errors and 2,683 warnings. The UB audit reports 83 medium and 293 low findings with none higher.

Local evidence is under `build/spike/integration495/`. The remote captures are `anchors.json` and `zap.json`. The accepted isolated build is `trial05/paired/`.
