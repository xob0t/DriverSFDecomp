# Pass 494 ? Particle solver methods and a shared vector receiver

The private PC 1.04 build gained 128 exact functions and 2,812 bytes. The landing gate matched 5,783 of 18,242 functions (31.7016%) and 483,917 of 4,117,174 native bytes (11.7536%). The new entries sit outside the AOT index. Indexed coverage remains 5,603 functions and 471,788 bytes. All 529 explicit size boundaries passed the remote check.

## Particle solver tables

The existing descriptor query at slot +0x48 identifies each table. The PC table words give independent start addresses. The symbol records identify the slot, owner and measured byte length for each new function. Each span ends at its return or tail transfer. Padding is excluded.

| Solver | Table | Descriptor query | Backend offset | Added |
|---|---|---|---|---|
| DustResting | 0x00DE2588 | 0x00519910 | 0x10 | 17 |
| DustVortex | 0x00DE25F0 | 0x0051AB40 | 0x08 | 17 |
| Fluid | 0x00DE2658 | 0x0051B030 | 0x08 | 17 |
| Generic | 0x00DE26C0 | 0x0051B4E0 | 0x08 | 17 |
| Rain | 0x00DE2728 | 0x0051B960 | 0x10 | 17 |
| Sand | 0x00DE2790 | 0x0051BE40 | 0x08 | 17 |
| Smoke | 0x00DE27F8 | 0x0051C340 | 0x10 | 17 |
| Wire | 0x00DE28C0 | 0x0051C890 | 0x08 | 9 |

The emitter begins eight bytes into the shared solver state. The reset method clears a float at +0x1F8 relative to that state. The descriptor accessors at +0x54 and +0x58 return the same address. The const and mutable distinction follows the existing interface and remains inferred. The auxiliary flag, auxiliary vector and accumulator names describe observed storage and operations. Their gameplay roles remain unknown. The dispatch table evidence does not establish complete class hierarchies or signatures for the unused slots.

Seven setters build a local matrix with four copies of the velocity argument. All seven new call relocations verify against Mat44f::SetRows at 0x00412E10. All 128 functions pass the relocation verifier.

## Vector selection

The cockpit matrix row and vehicle attachment output now call Vec4f::SetWFromSelectMask at 0x00415430 directly. The existing AI vector union exposes a named Vec4f view at offset zero. Explicit lane references preserve the nested select calls in 0x00420490. The selector at 0x004085D0 copies the two inputs into local word arrays with memcpy before applying the mask. This avoids the eight high-severity union reads reported in an earlier isolated trial.

The focused gate matched 426 functions. The live compile accepted all 532 headers and 176 translation units with nine warnings and no duplicate definitions. The two stale receiver symbols disappeared. Unresolved externals fell from 1,827 to 1,825, file/name pairs from 2,542 to 2,540 and matched-address mismatches from 24 to 22. Linking still fails.

## Checks and holds

The relocation verifier covers 5,264 functions and 434,089 bytes. Of 15,515 sites, 14,211 verify, 1,005 remain unproven and 299 fail. The ABI audit reports 28 confirmed and 1,136 uncertain findings. The type registry reports 1,237 errors and 2,681 warnings. The undefined-behavior audit reports 83 medium and 293 low findings with none higher. No new failures appeared in the baseline comparisons.

The two Zap target callers still require different argument construction. A plain pointer lost seven bytes in 0x007C2140. A nontrivial handle copy added four bytes in 0x007CBCE0. Both experiments remain isolated. The pedestrian scheduler and text renderer candidates still need owner and dependency work. No scratch result counts toward progress until the complete checks pass.

Local evidence is under `build/spike/integration494/`. The table and boundary captures are `particle.json` and `particle-slots.json`. The accepted isolated build is `trial12/paired/`.
