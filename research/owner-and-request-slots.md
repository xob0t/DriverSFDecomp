# Owner and request ID slots

Pass 231 verifies nine COFF observations at five original vtable words. The four Zap words have two compiled owners apiece. The AI word has one. The comparison with integration229 requires identical table dependencies, function verdicts, alias groups and conflicts. Only evidence and verification status changed on these nine entries.

## Zap

The outer constructor at 007CD010 selects three distinct subobjects. Their constructors install the tables below. Each slot-zero dispatch passes the enclosing controller. Each implementation stores that pointer at member +4. The later update paths independently use the stored owner.

| Class | Member offset | Table | Dispatch | Target |
|---|---|---|---|---|
| ZapRoadTracker | 004 | 00E2DF24 | 007CB9CA | 007B7BA0 |
| PlayerZapState | 39C | 00E2E038 | 007CBA1C | 007BAAC0 |
| ZapTimeController | AE0 | 00E2E194 | 007CBAD6 | 007BD9B0 |

The road update dispatch at 007CC792 uses the same subobject and slot +0C. It follows the owner to the player state. Identical short initializer bodies alone cannot select the class. Scalar deletion behavior does not resolve the generated deleting-destructor spelling or conflicting definitions.

## AI request

The request manager at 00423A2E passes the local ID address to slot +18 in table 00DD6B44. The target copies through this address into request +30. Cancellation and completion read that same field. Four PE tables refer to the target and the existing twelve-byte definition has the same checksum. The empty flag-clearing stub and deleting destructor remain open.

Private replay evidence is under build/spike/000F0253/pass218 and build/spike/000F0254/pass218. All four tables retain unresolved slots. No function gained full coverage from this change.
