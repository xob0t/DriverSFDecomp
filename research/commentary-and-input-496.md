# Pass 496 ? Commentary banks, DirectInput focus and vehicle state

The private PC 1.04 build gained 37 exact methods and 832 bytes. All 244 functions in the six affected units and all 5,857 tracked functions matched. Total coverage is 32.1072% of 18,242 functions and 485,630 of 4,117,174 native bytes (11.7952%). Eight additions are indexed. Indexed coverage is 5,619 functions and 472,395 bytes.

## Native evidence

- The tables at 0x00E2956C and 0x00E2958C select the 20- and 60-bank commentary pools. Slots 1, 5 and 6 reset the pool, look up a bank by index and release banks by character ID. Defining both GetBank specializations before the first use resolves two missing providers. The original signed test checks only the upper bound. Callers must supply a nonnegative index. Ten additional event methods read line IDs, fallback entries, flags and variation state.
- Input focus callback 0x00851340 pushes an index before each manager call. Both callees ignore it and return with RET 4. Their 84-byte spans include a ten-byte alignment gap. Keyboard and mouse methods check the device pointer before invoking the COM slots at +0x1C and +0x20. The joystick methods assume a valid device. At 0x00851460 the enumeration starts with a zero count. Callback 0x008513F0 increments it after successful creation and stops at one, consistent with the single 0x16C-byte joystick at +0x348.
- FelonyGetaway holds ten 0x38-byte chasers at +0x1DC, followed by the count at +0x40C. The capacity test uses an unsigned comparison. The HUD count lives at +0x528. The other vehicle methods access patrol spawning, damage scaling and the player analysis debug flag.
- Three zap methods expose the damping field at attack controller +0xDC, store the vehicle lock byte at list manager +0x4E0 and test the shift effect at visual controller +0xD4. The native damping getter returns an address. The previous signature described a Lua wrapper.

## Held candidates

The four zap forwarding methods at 0x007CC2D0, 0x007CC2E0, 0x007CBF90 and 0x007CC400 lack the AOT evidence required for external tails. Both AddBankEntry bodies at 0x007313D0 and 0x00731530 check only the upper bound before writing through a signed count. Their scratch matches add six medium findings. The existing placeholder implementations remain unchanged.

## Verification

All ten new call sites verify. The verifier covers 5,339 functions and 435,939 bytes. Of 15,533 relocation sites, 14,238 verify, 996 are unproven and 299 fail. All 532 headers and 176 translation units compile with nine warnings and no duplicate definitions. The link remains incomplete with 1,823 unresolved names, 2,538 file/name pairs and 22 matched-address mismatches. The ABI audit reports 28 confirmed and 1,138 uncertain findings. The type registry reports 1,237 errors and 2,683 warnings. The UB audit reports 83 medium and 293 low findings with none higher.

Local evidence is in `build/spike/integration496/`. The remote captures are `anchors.json`, `device-count.json`, `di-bounds.json` and `device-enum.json`. The accepted isolated build is `trial05/paired/`.
