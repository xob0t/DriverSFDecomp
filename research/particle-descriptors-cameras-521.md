# Pass 521 particle descriptors and camera layouts

The PC 1.04 landing gate verified 6,858 functions and 524,479 bytes. The 50 Reflections engine additions account for 4,983 bytes and 212 verified relocation sites. All existing function verdicts were unchanged. Totals are 6,475 verified, 383 unproven and zero failed.

| Translation unit | New functions |
| --- | ---: |
| `decomp/src/cockpit/cockpit_occupant.cpp` | 1 |
| `decomp/src/lua/lua_particle_getters.cpp` | 40 |
| `decomp/src/lua/lua_particle_pool.cpp` | 1 |
| `decomp/src/profile/profile_usage.cpp` | 5 |
| `decomp/src/render/scene_render_view.cpp` | 1 |
| `decomp/src/render/viewport_camera.cpp` | 2 |

## Lua particle pool

The static initializer at 0x00D53E90 passes 0x01237518 to the constructor at 0x0061D280. The constructor installs the callback node and clears 64 handles starting at +0x0C. The teardown code at 0x00DC5190 unlinks the same node through its first two pointers. This establishes the address independently of the 40 getters. The field ledger places 64 effect UIDs at +0x110.

Each getter checks the metatable, asks the pool for a descriptor and pushes the selected float. For every getter the relocation audit verified the metatable string at 0x00DEEA6C, userdata check at 0x005F6870, pool address, cross-unit call to 0x0061D2C0 and numeric push at 0x005E9620. The pool returns the current system descriptor for a live handle and constructs the default descriptor for an empty slot. VC9 emits the 0x490-byte copy when assigning the result to an output object.

## Shared records and checks

The viewport and scene render code use the same 0x114-byte scene camera. The full camera stores its near-plane scaling flag at +0x205 and the scene camera stores it at +0x111. The shared matrix declaration preserves the 0x40-byte layout. Replay now shares the 0x24-byte vehicle effect record. The byte write in 0x0074A940 identifies the flag at +0x20. The profile stores 30 ability keys at +0x13B0. Layout tests check the offsets across their consumers.

The shader parameter allocator now starts the block lifetime with placement construction before writing members. The cast-view check still flags the original conversion from frame storage to a block pointer. The audit reports 63 medium and 322 low findings. There are no high or critical findings. The type registry reports 1,077 errors, down from 1,080.

## Remaining work

The diagnostic link still has 1,699 unresolved names. The three new dependencies are storage for the Lua particle pool and the two world-to-screen projection implementations. The pool needs its startup and teardown behavior before a storage definition can be added. Nine viewport methods with external tail jumps are excluded pending independent size evidence.
