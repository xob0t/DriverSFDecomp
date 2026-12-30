# Pass 481 - Behaviour trees, vehicle controls and replay

The focused PC 1.04 gate matched 563 functions in 11 translation units. The full gate matched all 5,206 tracked functions, covering 419,322 bytes (10.1847%). The 40 additions account for 1,490 bytes. All 40 passed relocation verification, including 34 calls, ten strings and nine floating-point constants.

## AI execution and trajectory sampling

The two planner methods use 40 samples spaced 50 ms apart. The speed table starts at +0xC90 and distance at +0xD30. The forward lookup caps the lower index at 38 so the upper sample stays in range. The inverse lookup bisects with (hi + lo) >> 1 and sets the fraction to zero when the distance difference is below 0.0001f.

Nine behaviour tree methods use the node start, stop and tick slots at +0x0C, +0x10 and +0x18. The status values are running (0), success (1) and failure (2). Restart reloads the root after Stop. Three derived classes preserve the byte returned by the base Start across child calls. Normalizing this result to bool changes the instruction sequence. The decorator methods at 0x00468BA0 and 0x00468BD0 remain outside the ledger because their epilogues differ under the existing byte signature.

## Vehicle controls and replay

The 11 control and spline methods use the actor at +0x53C, simulation mode at +0x544, manual control proxy at +0x54C and control mode at +0x554. The full input copy checks control mode 1. The individual setters forward directly. The visual damage test at 0x008E6060 checks the attached, detached and ajar masks, the deformation snapshot and four zones with a strict threshold of 0.05f.

Ten replay functions at 0x00757A60 through 0x00757B80 call ByteSwap_StructByFormat at 0x00859640. The formats were checked against the original image on dsf-build, including short strings missing from the export and the spaces in the collision descriptor.

## Audio and return widths

Seven audio methods share the emitter pointer at +0x34. Both 0x0053DDC0 and 0x0053DE00 pass this field in ECX to emitter methods. The queries at 0x0053DE20 and 0x0053DE40 take one ID each. They clear AL and return with four bytes of stack cleanup on the null path. Otherwise they tail-call 0x0084C8E0 and 0x0084C890 respectively. The tree start and damage tests at 0x004634E0 and 0x008E6060 also return a byte. The separate PostEvent callback signature remains unresolved.

## Global storage

The three mass presets initialized by 0x0058CE10 occupy adjacent four-byte floats. The earlier 16-byte declarations overlapped. The remaining definitions cover the MmDk resource bridge, two unsigned skinning counters, the volatile deferred reset flag, a sampler table pointer and the physics world handle. All nine addresses lie in the original writable zero-fill range [0x00FE7400, 0x01D760D8). The 18 references in the paired report verified with zero addends.

| Address | Symbol | References |
| --- | --- | ---: |
| 0x00FEDD74 | `g_PhysicsWorldHandle` | 7 |
| 0x01223FA8 | `g_PropMassPresetHeavy` | 1 |
| 0x01223FAC | `g_PropMassPresetMedium` | 1 |
| 0x01223FB0 | `g_PropMassPresetLight` | 1 |
| 0x01245018 | `g_SkinningBatchCountA` | 2 |
| 0x0124501C | `g_SkinningBatchCountB` | 2 |
| 0x016E5354 | `g_MmDkResourceBridge` | 1 |
| 0x019B6430 | `g_RenderQueue_DeferredResetPending` | 2 |
| 0x019B6450 | `g_Graphics_SamplerStateLut` | 1 |

## Verification

All 498 headers and 176 translation units compiled with nine existing warnings and no duplicates. The link still has 2,005 unresolved names and 2,767 unit/name pairs, down nine and eleven. There are 24 matched-address mismatches. Existing relocation failures remain at 544 sites. The comparison found no new failed or unproven sites.

The type registry has 1,243 errors and 2,675 warnings. The additional warning reflects the manual control proxy pointer where the catalog records void*. The ABI audit reports 39 confirmed and 1,105 uncertain findings. The undefined behaviour audit reports 83 medium and 282 low findings. Quality checks passed for 285 size boundaries, 171 steering rows and 18 pointer reviews.

The private evidence is in build/spike/integration481/trial06/ and build/spike/integration481/. The relocation, ABI, type and undefined behaviour reports agree between the trial and the live tree. The paired link reports agree after normalizing timings and anonymous identifiers.
