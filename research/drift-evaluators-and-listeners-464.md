# Pass 464 ? Drift thresholds, bounds and evaluator ownership

The PC 1.04 gate matched all 185 focused and 4,624 full functions. The 13 additions account for 231 bytes. All 13 have no relocation sites, bringing the verified total to 3,908 functions and 332,208 bytes. The raw verifier still exits 1 on existing debt.

## Evidence and scope

* The ten float accessors from 0x007881C0 through 0x00788250 read and write the five thresholds at +4 through +0x14 of the 0xA8-byte drift record. The scoring translation unit already uses floating point, avoiding a new reference to __fltused.
* The ribbon at 0x005310B0 copies the bounds at +0x508 and +0x518 in order. The 64-element manager array establishes the 0x570 stride. The HINF unload method at 0x005860F0 only clears +8 of its receiver. The first eight bytes remain opaque.
* Three destructor paths at 0x008618D0, 0x00899710 and 0x007E4550 call 0x0060B490 at the end of array lifetime. The C++ array owns up to 128 evaluators, starts empty and disallows copying. The destructor deletes via the virtual interface. The two map count offsets remain 0x1C54 and 0x1E58 in C and C++.
* Platform broadcasts compare each link to the sentinel before downcasting. The 8-byte link, 12-byte node, 0x84 sentinel offset and 0x8C list are checked.

## Deferred work

Mapping only the online-error specialization at 0x005072B0 leaves the profile caller with a different decorated name. The map initializer and destructor matched in scratch after constraining inlining, but added unresolved class-factory sites. Both experiments remain outside this pass. No aliases or baseline exceptions were added.

Private evidence is under `build/spike/integration464/trial07/` and `build/spike/integration464/`.
