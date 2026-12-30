# Pass 469 ? Traffic events, player settings and render resources

The PC 1.04 landing gate matched all 368 focused functions and all 4,882 tracked functions with relocation bytes masked. The 41 additions account for 390 bytes. All 41 passed relocation verification. These functions have no relocation operands of their own. Existing failures remain in the raw verifier.

## Link and layout evidence

The traffic event spawner now defines its probability, entry count and indexed entry accessors. The event owner setter also clears both far-despawn timers. Together they remove four unresolved external names and seven file and name pairs, leaving 2,093 names and 2,868 pairs. No new unresolved sites appeared. Both the city barrier and network code now use one declaration for the progression sound service, including the emitter at +0x2C.

The world marker renderer has a checked prefix through the cached page pointers. Its six new methods write tag offsets, scaling distances, visibility and target steps. The interactive icon flag occupies +0x311D. Vehicle damage controls now expose the byte at +0x5EC and the non-player damage cap. The split-screen methods use the mode at +0x04.

## Compiler details and holds

Thirteen party methods use the existing one-byte fields. Returning native bool from an unsigned byte generated CMP and SETNE in six getters. Returning bool8_t preserves the original direct loads. The script signatures and several Boolean prototypes remain uncertain. The render methods initialize only the observed buffer and texture state. Surface dimensions occupy +0x18 and +0x1C. The reviewed texture UID write at line 745 was unchanged.

The shared sound layout removes one registry error. Registry warnings increased by seven and uncertain ABI findings by fifteen. No new confirmed ABI or medium-to-critical UB findings appeared. Four small render methods add low-severity findings. The particle descriptor changes remain separate because their aggregate fields disagree with the flat registry descriptions.

Private evidence is in `build/spike/integration469/trial04/` and `build/spike/integration469/`.
