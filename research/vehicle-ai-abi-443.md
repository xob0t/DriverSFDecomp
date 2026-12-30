# Pass 443 | Vehicle and AI checks

Fifteen spans from the supplied vehicle and AI sources add 2,183 bytes. All 28 relocation sites in those spans verified, including the two switch targets at `0x0088C770`. No prior function changed verification status. Both CI checks against pass 442 and the standalone paired check found zero regressions.

* Seven specification, matrix and shader routines from `000F07ED` share the existing vector helper. The shader store uses memcpy to preserve representation without writing through a cast pointer.
* Six small functions from `000F07ED` and `000F07EF` cover clamped interpolation, effect defaults, wheel blur, reciprocal square root, drive force and simulation state initialization.
* Two functions from `000F07F6` use the recorded unsigned takedown mode and 52 target waypoints. The grid constructor and its alternate matrix binding stay out.

## Hardening

The direct calls to `Math_FastSin` (30), `GameVehicle::IsActive` (9) and `AudioEmitter::PostEventSimple` (7) use the existing C++ provider signatures. Four alternate linker names were removed. Confirmed ABI findings fell from 43 to 40, with 9 safe and 800 uncertain findings. The 1,365 resolved names reflect consolidation of caller spellings. The 2,154 unresolved names are unchanged.

The cutscene header only changed the declaration of `GameVehicle::IsActive`. Its pointer review digest includes the entire header. The expression at line 424 still uses a runtime stride and the literal +8 payload offset. The refreshed review preserves the debt verdict and reason. The independent provenance baseline is unchanged.

## Holds

The first combined specification build duplicated the existing vector helper. Removing the duplicate fixed compilation. A larger trial then matched 24 functions but added five medium observations. This pass excludes the tint lookup with no trailing padding, the lane operation with a typed alias, and the convex vertex insertion with conflicting capacity and count-index observations. Pool internals also remain in scratch because the structured fields need reconciliation with the registry. No medium finding was added. The two additional low findings concern the switch table and the signed model size calculation at `0x00898F40`. The registry still has 1,376 errors and now has 2,526 warnings. Four additional warnings concern names and unmapped fields in the dynamics model.

Raw evidence is in `build/spike/integration443/`. The whole-corpus relocation command exits 1 for pre-existing failures.
