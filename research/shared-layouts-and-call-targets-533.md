# Pass 533 shared layouts and call targets

The PC 1.04 comparison adds 32 exact functions and 2,617 bytes. All 68 new relocation fields verified. Every old site kept its effective address and addend. This is a static comparison. The diagnostic link still has 1,648 unresolved names.

## Virtual calls and input

The registration sequence at 0x0085CA26 loads the service vtable, selects +4, pushes the owner and calls through the slot at 0x0085CA35. The target 0x009275C0 copies that pointer to receiver +4 and pops four bytes. Eleven flow tables use the same body as the Zap initialization slot. The relocation audit observes 0x00E2C720 twice for PauseMenuFlowState. This accounts for twelve verified observations and two newly verified functions, 0x0078E300 and 0x0078E880. The SetFlowOwner name describes the observed data flow. Other virtual slots such as RequestShutdown remain open.

The shared input controller and map declarations preserve the device counts at +0x654 and +0x656, the slot array at +0x10 and the count at +0x1410. The audio caller now uses the common pad binding signature at 0x00850810. Replay core uses the existing full camera and replay definitions.

## Lighting, wheels and timing

At 0x006C2C90 scene creation calls 0x00498BF0. This jumps to the reset body at 0x00498B80. The constructor at 0x00498C00 calls the body directly. Using one target for both calls produced equal masked bytes but conflicting relocation targets.

The wheel contact frame begins at +0x44 and spans four rows. Its reset at 0x008B7A00 invokes the identity helper at 0x0040A4F0. The traffic slot at SNV +0xBC groups the lane and vehicle IDs. The registry still reports grouped fields against separate scalar or row records for these views. The clock reads the frame rate through slot +0x18 of the service at Engine +8. The direct entry and callback select the same 30 Hz threshold.

## Score maps and nested readers

The score getter at 0x007F6100 passes the original receiver to the map lookup. The update at 0x007F6248 forms a second map at +0x58, increments its timer and later writes the score through the original receiver. This reverses the earlier annotations for the two maps. The 69-byte reset includes its full epilogue.

The secondary string table begins at +0x20. At 0x00835718 the loader takes an index from the second argument and a ChunkReader receiver from the first. It uses the returned entry pointer to open a nested reader. The six already tracked string routines were excluded from the new count. The wide parser remains outside the pass because its external scan call lacked independent verification.
