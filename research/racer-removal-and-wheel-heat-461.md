# Pass 461 | Racer removal and driven tire heat

## Removal

The caller at 0x007E7640 uses the same 0x007E8510 equal-range search as the four queries in pass 460. A miss returns the sentinel and leaves the vehicle unchanged. On a hit, the call at 0x007E7680 clears the vehicle race ID through 0x008CD590 before unlinking the racer. The previous link becomes the free-list link. The recycled count increases and the active count decreases. The setter uses the checked field at +0x52C in the existing vehicle view.

VC9 changed the registers when the setter body was visible in the same translation unit. Keeping the setter with the vehicle accessors and using a force-inlined erasure helper in the race unit reproduces the original 99-byte removal and 13-byte setter. The call relocations to the search and the setter both verified.

## Tire heat

The dynamic actor gets the wheel count at 0x008AC6E0, then calls 0x008AC700 for each index. The thunk jumps to the existing checked wheel lookup at 0x008BBD60. Only valid driven wheels contribute to the sum. The actor divides by their count or returns zero. The 0x15D driven flag and 0x140 heat offset are checked on the 0x164-byte wheel. The C and C++ layouts agree on the counters at 0xD80, 0xDB0 and 0xDB8. The C layout still occupies 0x13D4 bytes.

## Shared declarations

The world and render consumers share the three mood states in the lighting block. The HUD preview uses the vehicle pointer, gamertag fields and preview scale from the field ledger. The remaining local physics handle declaration was replaced with the existing shared wrapper. The audit removed three uncertain ABI findings and nine registry errors. No confirmed ABI or medium-or-higher UB findings were added.

## Results

All 292 focused and 4,596 full relocation-masked matches passed. The five new functions add 284 bytes and resolve the removal and tire-heat externals. All five call sites and both floating-point constants verified. CI compiled 429 headers and 175 units with nine warnings and no duplicate symbols. The raw relocation audit still exits 1 with 546 existing failed sites. The resource allocation candidate remained outside this pass because its two helper bindings are unresolved. The viewport getter and weight-transfer chain did not match. Private evidence is in `build/spike/integration461/trial02/` and `build/spike/integration461/`.
