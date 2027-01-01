# Pass 532 file service, chunk readers and vehicle dispatch

PC 1.04 static comparison added 30 exact functions covering 1,336 bytes. All 64 relocation fields in those functions verified. The ten Lua enum definitions added 69 verified string fields. Two existing cutscene vtable entries at 0x00E30DD8 and 0x00E30DFC now resolve to the interpolated channel activation method. Every previous effective target and addend stayed the same.

## Storage and dispatch

The asynchronous file service uses a circular list at +0x218C. The file pointer follows the two links at +8. Successful cancellation unlinks the node and moves it to the free list, updates both counters and recomputes the pending byte. The transfer size rounds up to 0x800 while the file offset rounds down. The span at 0x0085B5B0 includes the final three-byte RET 4 missed by the export.

The terrain shutdown flag lies at +0x1661E. The detailed job vector at +0x165F8 stores a data pointer, capacity and count. The visitor reaches the low detail job after the vector.

The ChunkReader vtable at 0x00E3AF64 points to 0x008FC730. VC9 emits a weak reference from the vector deleting destructor spelling to a 36-byte scalar deleting destructor. Both the native instructions and the compiler listing install the vptr, call Close, test bit zero of the flags, optionally release the allocation and return the receiver with RET 4. Only the ordinary constructor, destructor and ChainSize are counted in the reader translation unit.

## Vehicle and cutscene evidence

The actor at 0x008DB2F0 loads its physics vehicle from +8 and jumps to 0x00880200. The callers at 0x008D0F00 and 0x008D1020 substitute a zero vector in opposite positions. The physics methods preserve the body across wake, pass two pointers and set AL to one. The provider entries document the external calls without adding middleware implementations. The collision tables at 0x00F3CF88 and 0x00F3CFB8 have twelve words each. The active tier is read again after the layer call.

The vehicle track reads the director through Engine +0x754 and the saved vehicle model at director +0x78. The two channel factories use a hidden return slot for PtrHandle. The indirect event activation at 0x00820FD0 remains outside coverage because its tail size was not independently verified. The scene unload candidate at 0x008587B0 also remains outside coverage. The available callers do not prove sufficient capacity for repeated appends to a shared pending array.

The marker type table intentionally keeps value 4 for both Checkpoint and Willpower. All ten tables retain their null terminators. The diagnostic link still reports 1,652 unresolved names and 236 functions retain unproven relocations. Static checks establish neither a full link nor runtime behavior.
