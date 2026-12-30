# Pass 474 ? Streaming, input and audio

The PC 1.04 gate matched all 351 focused functions and all 5,000 tracked functions. The 40 additions cover 1,211 bytes and bring coverage to 412,672 of 4,117,174 native bytes (10.0232%). All 40 passed relocation verification, including three floating-point references.

## Implementation details

Spool centres have two slots with a 0x1C stride. Vehicle assignment clears camera tracking. The shift grid job resets its task, channel, cell and flags. Pedestrian grid records use a 0x10140 stride. Character spooling keeps two arrays of 400 reference counts. The buffer constructor leaves its size word alone and the aligned file size method returns all ones for a closed file.

The horn, pass-by emitter and granular playback methods preserve the original initialization and history order. The keyboard test shifts a byte in place. Mouse initialization writes the device pointer first. The device methods also cover XInput and joystick state. At 0x00854A30 and 0x00854A50 the VC9 native bool return introduced a register clear. Returning bool8_t reproduces AL and leaves two uncertain ABI findings for later review.

The plane copy uses six assignments. The vector minimum uses a temporary. Shot quality clamps the upper bound first. Collision probes initialize their radius to 0.15f. Both flow transitions retain the end sentinel. The additional include moved the ShaderParamBlock pointer review one line. Its layout and verdict are unchanged.

## Checks and holds

The registry added four unmapped-field warnings. There were no new registry errors, confirmed ABI findings, UB findings or unresolved references. The link still has 2,084 unresolved names across 2,858 referring unit and symbol pairs.

Two commentary slot methods matched only with unsigned 16-bit IDs, in conflict with the signed registry entries. They remain outside the landing along with checked copies lacking verified call targets and a traffic abort predicate with unresolved dependencies.

Private evidence is in `build/spike/integration474/trial03/` and `build/spike/integration474/`.
