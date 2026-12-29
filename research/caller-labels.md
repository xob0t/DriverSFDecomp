# Caller spellings for confirmed PC 1.04 records

The names added in pass 172 refer to particular binary entries or storage. Keep the original names, types, function extents and status. These labels do not define the missing linker symbols. A common binary entry alone cannot establish that two C++ classes are interchangeable. The reverse-name reviews remain in force.

## Matrix identity

At 0x0040A4F0 the no-argument receiver routine sets float lanes 0, 5, 10 and 15 to one and the remaining lanes to zero. The 64-byte layout is recorded in types/include/dsf_types.h. SetRotationY at 0x00448DB4 uses this initialization before replacing its four rotation terms. CameraSceneOutput construction initializes transforms at +4 and +0x44.

The five void member calls share that receiver contract. AIMat44 uses four rows. Cockpit Mat44 uses the first matrix of CharacterUpdateOutput, including the six scheduler loops. Camera and sim audio Mat44fOps use an identity fallback. Mat44fEx in the explosion path precedes the position at +0x40. The minimap Mat44Ex temporary goes to MovieDraw. See decomp/include/ai/AIMat44.h, cockpit/CockpitOccupant.h, camera/CameraSceneManager.h, audio/Sim120HzAudioBridge.h, fx/ParticleExplosions.h and minimap/PipCivilianTraffic.h under the same include root. Exclude the 3x4, 2D and zero setters. Separate emitted copies of the camera spline and character reset wrappers have no mapped caller addresses.

## Archive reader

The entry array at reader+8 has stride 16. Tag, version byte, name length and raw payload size are at entry offsets 0, 8, 9 and 12. The reader has separate entry count (+0x44C8), payload pointers (+0x44CC) and pointer count (+0x55FC). See symbols/fields.jsonl and decomp/include/world/ChunkReader.h.

- The JNR and GEPM consumers distinguish the version byte from the archive header version. The GWLD walk at 0x0086CC00 uses the count, FourCC and payload pointers. The two pointer spellings return the same indexed pointer. The ordinary VC9 name lookup covers both const and mutable GetPtr declarations.
- MenuChunkLoader_OnChunkLoaded at 0x006C8220 identifies Name before matching 13 descriptors and pairs Ptr with Size. Name receives an index and destination, copies the recorded name and terminates it. ReadEntryNameSync also cleans eight bytes but loads an entire entry. AlignedSize and ReadSize are separate operations.
- The 0x5618-byte reader at AsyncFChunkLoader+0x70 and the GWLD stack lifetime identify the constructor and ordinary destructor. Construction installs 0x00E3AF64 and initializes both counts. Destruction restores the vptr and transfers to Close at 0x008FB620. Exclude the 0x00599EE0 thunk and the scalar deleting destructor at 0x008FC730. The shorter audio view and OpenFromMemory discrepancies remain separate.

## Replay

The Lua entry for StartScriptedCamera and wrapper 0x006463A0 identify the native at 0x0073E850. Engine+0x22C supplies the system, and system+0x43D18 is the director track. Its flag at +0xA640 is the system byte at +0x4E358. The restart path at 0x0073B230 preserves this byte and adjusts the receiver before the final transfer.

ReplaySystemFull in FilmDirectorUI.h and ReplaySystemTail in ReplayGameState.h both begin with ReplaySystem. The two clip getters use the active stream at +0x4E58C and the start and end indices at +0x4EA08 and +0x4EA0C. They return float in ST(0). The two stream views place the same indexed time at +0x28+8*i. Playback speed is a float at +0x4E99C. The tail callers truncate at a float cutoff and walk the client list at +0x4E580. Preserve separate bool and byte declarations for RequestSeek and RefreshCameraAndVehicles.

## Lua services

The EffectsFlares constructor at 0x0067F430 and deleting destructor at 0x0067FE20 independently identify AddModule and RemoveModule on Engine+0x3D4 (F5). The engine access and callgraph exports record these calls at 0x0063EA50 and 0x0063EA70. Both take one module pointer. The supplied module interface is the single base of the 0x44-byte descriptor. The array begins at zero with a count at +0x400. These two names apply only to those methods. The F6 service at +0x3D8 has separate virtual startup and shutdown. Its ownership attribution remains unresolved. LuaFunctionTable registration is also separate.

## Shared shader handle

Campaign D recorded g_RenderPassSkyDome at 0x00F3FFB4 from the draw at 0x005957F0. Audit E0 D1-11 identified the same four bytes in overlay, movie and PIP draws and renamed the record. The existing SceneRenderView wrapper holds one dword. Retain the shared canonical name and the old caller spelling.

## Verification

Use tools/verify_relocs.py on the live paired inputs. Compare the previous and new fields by unit, function, owner, section, field offset, address, relocation, decorated name, addend and destination. Require that only the documented unproven fields become verified. Compare the unresolved COFF sites independently. The ledger cannot supply missing definitions or repair failed fields.
