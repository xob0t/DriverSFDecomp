# Pass 504 ? Camera, vehicle and platform settings

The focused gate matched 313 functions in five translation units. The full gate matched 6,118 functions covering 491,662 bytes. All 31 additions have verified native boundaries and no body relocations. Together they cover 282 bytes. Indexed code coverage is 11.5094%.

## Camera and vehicles

The seven HeliCam methods extend the existing declaration without moving either timer. The sound callbacks at 0x007E4690 and 0x007E46A0 set and clear the same timer flag at +0x2900. The setters at 0x007E46F0, 0x007E46D0 and 0x007E4710 write individual floats at +0x28C0, +0x28C4 and +0x28C8. The field ledger now records these separately. The control method stores state 12 at +0x28BC.

Five interesting-vehicle methods access the service at Engine +0x6D8. The caller at 0x0067CEFD passes a single count. At 0x007EB3E7 the unsigned branch accepts only values below 10. Keep the conversion to uint32_t in the comparison so negative inputs also clamp to 10.

Five suspicious-vehicle methods use the service at Engine +0x710. The creator at 0x00808550 allocates 0x70 bytes. The two callers at 0x00687983 and 0x006879AF set the watched pointer at +0x10. The getter at 0x00807B00 remains in scratch because a VehicleHandle return and an explicit output argument produce identical code but different linkage.

The two garage reads use slots +0x44 and +0x4C of the table installed at 0x006C7A67. The constructor initializes the six adjacent flag bytes at +4 through +9, with only the first set. Their purposes remain unknown.

## Platform configuration

The constructor at 0x00867DC0 installs 0x00E38FF0 and 0x00E38FEC. The PC constructor replaces the primary table with 0x00E392B8 at 0x008686BB. Both primary tables select the same twelve accessors. The stores from 0x00867DEA through 0x00867E0D identify separate 32-bit fields and a float at +0x2C. The flag bytes use offset-based names where their purposes are unknown.

The first trial introduced a new __fltused reference in the profile unit. The accepted trial keeps the platform methods in the core input unit, which already uses floating point. The indexed language methods remain in scratch pending range evidence.

## Hardening and verification

At 0x007CE950 the native code returns the address of a level and the caller reads one word through EAX. Using the same pointer spelling in both declarations resolves the reference-versus-pointer uncertainty recorded in pass 503. This is an ABI modeling choice. Original source spelling is unknown.

The garage field records eliminate six unmapped-field warnings. The prior two graphics backbuffer size findings still refer to the identical field record, which moved from line 3460 to 3466. The live and isolated reports agree. The 1,794 unresolved names, 2,505 file/name pairs and 22 matched-address mismatches are unchanged. Native evidence and the accepted trial are under `build/spike/integration504/native.json` and `build/spike/integration504/trial02/`.
