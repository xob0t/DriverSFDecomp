# Pass 522 Lua particle properties and module dispatch

The PC 1.04 landing gate verified 6,953 functions covering 537,063 bytes. All 95 additions belong to the Reflections engine. Their 697 relocation sites verified. Another 28 existing functions moved from unproven to verified, bringing the totals to 6,598 verified, 355 unproven and zero failed.

## Particle bindings

The 56 setters fetch the slot descriptor and copy it into a 0x490-byte output object. They check the metatable again after reading the value and apply the new descriptor to the slot. The code reads argument two with `lua_tonumber` at 0x005ED880 or `lua_tointeger` at 0x005ED8E0. Those targets agree with the existing Lua call sites. Earlier descriptions of the conversions as checking functions are imprecise.

For a nonzero handle, 0x0061D340 first updates the live system and then overwrites the effect template using the slot's 64-bit UID. The getters push 17 flags as integers and copy 16 vectors and four matrices to Lua buffers. The first matrix in the render descriptor is the color curve at descriptor offset +0x2A0.

| Translation unit | New functions |
| --- | ---: |
| `decomp/src/lua/lua_module_name.cpp` | 1 |
| `decomp/src/lua/lua_particle_flags.cpp` | 17 |
| `decomp/src/lua/lua_particle_pool.cpp` | 1 |
| `decomp/src/lua/lua_particle_setters.cpp` | 56 |
| `decomp/src/lua/lua_particle_vectors.cpp` | 20 |

## Module and global evidence

The TrafficSpooler and Spawn tables at 0x00E0A104 and 0x00E0AC1C have the same targets at +0x10 and +0x18. The getter at 0x00647B70 returns the inline module name at +4. The cleanup function at 0x00488A40 is an empty one-argument method shared by identical code folding. The alias records this slot without changing the existing provider name. The relocation audit verified 35 references to each method, including repeated table emissions.

The Atlas constructor and both deleting destructors use the same base table at 0x00E0D9F8. Sharing one C++ base removes a duplicate set of seven slots and the extra unresolved UnbindFromLua declaration. All seven slots verify, and the named and address-based checks agree on the constructor at 0x00677870.

The global ledger identifies 0x012536AC as zero-filled heap manager pointer storage. All seven references in Lua and the online access code verify against it. The paired VC9 objects contain one external definition in non-COMDAT BSS. The Lua host is the chosen owner for this reconstruction.

The minimap and common helpers now share the grid cell pair, iterator and distance predicate. Six frontend headers share the menu screen list provider. Layout tests cover the shared types and the module and particle offsets.

## Remaining work

The diagnostic link resolved the two module methods and the heap pointer. The particle manager methods at 0x0051ECF0 and 0x0051F080 are new dependencies. Their call targets are verified but their definitions are still missing. The link has 1,697 unresolved names, including 1,369 native names, 273 imports or library names and 55 synthetic names.

The type registry reports 1,077 errors and 2,632 warnings. The undefined behavior audit still reports 63 medium and 322 low findings. The dynamic light bounds changes were excluded because they change the generated code.
