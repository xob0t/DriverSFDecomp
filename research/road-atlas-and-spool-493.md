# Pass 493 ? Road atlas, spool queries and 32 exact functions

PC 1.04 now has 5,655 of 18,242 functions matched (31.00% rounded), covering 481,105 of 4,117,174 native bytes (11.6853%). The 32 additions account for 4,400 bytes. All 1,329 functions in the focused gate and all 5,655 functions in the full gate passed.

## Shared definitions

Traffic, Lua and city-lock callers now share a single declaration of the pointer at 0x00FE7AC0. The atlas prefix holds the road count and road array at offsets 0 and 4. The table extends it with lane and traffic data. RoadSegment uses RoadChunk as its 0x34-byte data base so the crossing callbacks retain their existing parameter type. This is a source layout choice. The checked offsets and stride are the binary evidence.

The four spool callers now use a const receiver, 32-bit package index, 16-bit entity ID and bool result. The dispatcher at 0x0059C620 steps by 0x734C and calls 0x005A0A80 on the slot at +0xAF68. All five references resolve to the new definition. The shared 16-entry vehicle pool resolves the zap flash insertion to 0x00599620.

The two marker tables at 0x0123B980 and 0x0123B988, city presets at 0x0122B47C and title flag at 0x01435AF0 account for five previously unproven sites. The two indexed preset loads start at 0x005E3725 and 0x005E373E. The ten input action IDs at 0x00F080A0 were checked against the original data. The viewport reciprocals at +0x38A8 and +0x38AC use the scaled width and a fixed height of 720 respectively.

## Matching and verification

Five additional IMA block decoders occupy 357-byte spans before known stream partners. Each uses its partner's step and index tables. The pool copies reuse existing nodes before returning a surplus suffix or constructing missing entries. Vehicle-part fragments use the existing 0x120-byte node type and insert at sentinel.next. The box face switch has six verified entries and one verified table base. Its index ranges from zero to five.

The 63 new relocation sites all verified. Three existing functions also became verified, bringing coverage to 5,136 functions and 431,277 bytes. Of 15,508 sites, 14,204 verify, 1,005 are unproven and 299 fail. The failures comprise 264 function pointers, 32 vtable entries and three calls. The verifier reports 308 unproven and 211 failed functions. The dashboard groups 288 as unproven and 231 as failed.

All 532 headers and 176 units compiled with nine existing warnings and no duplicate definitions. Unresolved names fell from 1,839 to 1,827 and file/name pairs from 2,557 to 2,542. The link still fails with 24 matched-address mismatches. Confirmed ABI findings fell from 29 to 28. Uncertain findings rose from 1,127 to 1,136, including signatures with opaque symbol records. Type errors fell to 1,237 with 2,681 warnings. The UB audit reports 83 medium and 293 low findings. The additional low finding records the six-way jump table. The quality gate passed all 401 boundaries, 172 steering rows and 18 pointer reviews. The isolated and live reports agree after normalizing timing and anonymous namespace identifiers.

## Deferred work

Changing CameraPtr copy construction broke eight existing matches. The input manager definitions introduced two unresolved atexit sites. Both changes were dropped. The pointer array insert, race constructor and unchecked append helpers remain outside the batch. The paired evidence is in build/spike/integration493/trial16/ and the live evidence in build/spike/integration493/.
