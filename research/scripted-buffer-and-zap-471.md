# Pass 471 ? Scripted buffers and zap state

The PC 1.04 landing gate matched 521 focused functions and all 4,936 tracked functions with relocation bytes masked. The 24 additions cover 869 bytes. Separate verification confirmed all 24, including three calls and the paused clock's floating-point constant. The zap selector and player state definitions resolve three external names. The link still has 2,087 unresolved names and 2,861 file and name pairs.

## Buffer and field evidence

Four callers now use a single 0xE8-byte ScriptedBuffer declaration. The original field records described the correct contents but recorded four-byte sizes for both the embedded stream and the peer table. The stream fills +0x10 through +0xA3, with its own checked size of 0x94. The owner at +0xA4 precedes eight eight-byte peer records starting at +0xA8. The final entry ends at +0xE8. Register and unregister write the revision before the station. StopWriting clears the mode before calling RewindRead. The two stream calls bind to the existing GetByteSize and RewindRead methods.

The commentary manager and debugger now each have one declaration. Lua matrix users share a checked four-row layout. The AI pathfinder spells out its existing handle type, preserving the separate vehicle allocation handle. The road cell now has two checked 16-bit fields. These changes and the buffer corrections remove 13 registry errors, including five conflicting layouts. Three uncertain alignment findings cleared. The activity counter adds one uncertain Boolean parameter finding. Confirmed ABI and UB counts are unchanged.

## Holds

The mood traversal uses the player stack directly. A local list reference moved the 0x4C displacement into the base calculation. Snapshot creation remains outside this pass because its output index needs a capacity proof. Five single-player assertion methods remain on hold after the size probe rejected a path beginning with a breakpoint. Other stream wrappers need verified callees.

Private evidence is in `build/spike/integration471/trial05/` and `build/spike/integration471/`.
