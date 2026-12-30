# Pass 480 - Road segments, UI state and global storage

The private PC 1.04 gate matched 1,273 functions across 27 focused translation units. The full gate matched all 5,166 functions, totaling 417,832 bytes (10.1485%). The 33 additions account for 490 bytes. All 22 new global references and all 33 new functions passed relocation verification.

## Road network

The AI, audio, chunk, vehicle and Zap consumers now use the same 0x34-byte road layout as the atlas. The five flag queries read the checked 16-bit word at +0x2A. These methods require a valid handle. The low 14 bits of an AI handle must differ from the sentinel 0x3FFF. An endpoint link uses 15 bits for the road index and one bit for the connected end. The name getter adds the unsigned offset at +0x1C to the string pool.

The original endpoint lookup at 0x00906DC0 reads the segment table pointer at 0x016DA800. The audio bridge calls this method for an adjacent link. Its junction branch reads the distinct network table pointer at 0x016DA834. The class declaration changed the decorated return type of the endpoint getter in the audio bridge. The new definition resolves that reference and the relocation audit verifies its original destination.

## UI and rendering

The menu state methods read the active page, split-screen selections, display dimensions, MmDk class IDs and service pointers. The free-drive reset clears a single byte. The Zap preview uses the existing vehicle model getter in the kinematics unit. The impostor buffer handle is 64 bits at +8. The cascade split block occupies 0x108 bytes at +0xB8 in a 0x3C0-byte cascade.

The ABI audit has 39 confirmed and 1,105 uncertain findings. Six new uncertainties concern the three provisional MmDk input timing names, two catalog void-pointer results refined to page and context pointers, and a handle assignment whose catalog argument is a pointer to one unsigned word. The three input functions return 120, 500 and 2000. The units and timing roles remain hypotheses.

## Global storage

All 51 definitions lie in the original writable zero-filled region [0x00FE7400, 0x01D760D8). Each declaration below has verified references to its catalog address. The last column counts references bearing that symbol and target in the paired relocation report.

The lane table occupies 0x83D60 bytes up to the count at 0x01390A14. Dividing by the checked stride of 0x3C gives 9,000 entries. The catalog note giving 8,968 disagrees with its own address expression. The overlay table occupies 0xDAC0 bytes at a stride of 0x1C for 2,000 entries. The visibility cache is a flat 0x4000-byte array indexed as two banks of 32 masks of 256 bytes each. Each shader parameter bank contains two 0x54-byte entries. The four 32-entry menu event arrays retain their volatile qualifiers.

| VA | Definition | References |
| --- | --- | ---: |
| 0x0121E040 | `uint8_t g_ShiftVisExpandedMaskCache[0x4000]` | 1 |
| 0x01222140 | `void *g_ShiftSectorVisibility_AllOnesPtr` | 4 |
| 0x012221E4 | `void *g_ShiftSectorVisibility_GlobalMaskPtr` | 2 |
| 0x0122B540 | `char g_LuaErrorFormatBuffer[256]` | 2 |
| 0x0123B960 | `LuaEnumTable g_MarkerTypeEnums` | 1 |
| 0x0123B968 | `LuaEnumTable g_MarkerIconEnums` | 1 |
| 0x0123B970 | `LuaEnumTable g_MarkerAnimTypeEnums` | 2 |
| 0x0123C2B8 | `LuaEnumTable g_SpoolEntityTypeEnums` | 8 |
| 0x0123C8B8 | `LuaEnumTable g_RoadDirectionEnums` | 1 |
| 0x0123CDC8 | `LuaEnumTable g_RaceManager_RoadDirectionEnums` | 1 |
| 0x0123CDD8 | `LuaEnumTable g_Atlas_RoadExtremityEnums` | 1 |
| 0x0123CDE0 | `LuaEnumTable g_Atlas_RoadDirectionEnums` | 1 |
| 0x0123DF68 | `LuaEnumTable g_ChaseEnumTable` | 1 |
| 0x0123EDF0 | `LodThresholdTable *g_PrimaryCityViewportAuxObject` | 2 |
| 0x012450A8 | `SharedParamSlotBankEntry g_MainPassSharedParamBank[2]` | 1 |
| 0x01245150 | `SharedParamSlotBankEntry g_ShadowPassSharedParamBank[2]` | 1 |
| 0x012452F0 | `ShaderParamBlock *g_WorldEnvironmentShaderParamBlock` | 5 |
| 0x012454E8 | `MenuScreen * volatile g_MenuDeferredEventTargets[32]` | 1 |
| 0x01245568 | `volatile uint32_t g_MenuDeferredEventParamA[32]` | 1 |
| 0x012455E8 | `volatile uint32_t g_MenuDeferredEventKind[32]` | 1 |
| 0x01245668 | `volatile uint32_t g_MenuDeferredEventParamB[32]` | 1 |
| 0x01245AF0 | `MenuDescriptor *g_MenuDescriptorRegistry[13]` | 5 |
| 0x012495E0 | `int32_t g_SplitScreenCompSelectedModeIndex` | 1 |
| 0x012495E4 | `int32_t g_SplitScreenCompSelectedModeId` | 1 |
| 0x012497C8 | `int32_t g_SplitScreenCoopSelectedModeIndex` | 1 |
| 0x012497CC | `int32_t g_SplitScreenCoopSelectedMissionId` | 1 |
| 0x01249B57 | `bool8_t g_SplitScreenFreeDriveSelected` | 1 |
| 0x0124A790 | `FontManager *g_FontManager` | 1 |
| 0x0124A7DC | `VoiceAudioStream *g_VoiceAudioStream` | 2 |
| 0x0130CCB4 | `TrafficLaneMeta g_TrafficLaneMetaTable[9000]` | 1 |
| 0x013B42DC | `TrafficRoadOverlay g_TrafficRoadOverlayTable[2000]` | 2 |
| 0x01435BA4 | `uint8_t *g_BootSyncFlagPtr` | 2 |
| 0x0143D100 | `AkEnvironmentValue *g_AudioEmitterDefaultEnvironments` | 2 |
| 0x016DA800 | `RoadSegment *g_RoadSegmentTable` | 11 |
| 0x016DA828 | `const char *g_RoadNameStringPool` | 1 |
| 0x016DA834 | `RoadSegment *g_RoadNetworkSegmentTable` | 1 |
| 0x016DA880 | `RoadCrossSectionProfile *g_RoadCrossSectionTable` | 2 |
| 0x016E51E0 | `uint32_t g_MmDkClassId_016E51E0` | 1 |
| 0x016E51E8 | `uint32_t g_MmDkClassId_016E51E8` | 1 |
| 0x016E51F0 | `uint32_t g_MmDkClassId_016E51F0` | 1 |
| 0x016E5218 | `uint32_t g_MmDkClassId_016E5218` | 1 |
| 0x016E52FC | `MmDkRenderContext *g_MmDkActiveRenderContext` | 3 |
| 0x016E5314 | `void *g_MmDkMathInstance` | 1 |
| 0x016E5378 | `int32_t g_MmDkDisplayWidth` | 1 |
| 0x016E537C | `int32_t g_MmDkDisplayHeight` | 1 |
| 0x016EC8A0 | `void *g_Graphics_MainHwnd` | 2 |
| 0x016ECB28 | `AsyncTaskGroupHolder *g_Graphics_AsyncTaskGroupHolder` | 1 |
| 0x017329C0 | `uint32_t g_Graphics_ViewportLayerFlags[128]` | 1 |
| 0x019B3918 | `RenderView *g_Graphics_DefaultRenderView` | 2 |
| 0x01D726E0 | `void *g_GearSystemManager` | 1 |
| 0x01D726E8 | `GearAllocator *g_GearDefaultAllocator` | 1 |

## Verification and holds

All 498 headers and 176 units compiled with nine existing warnings and no duplicate symbols. Resolving 36 previously external globals and the endpoint method removed 37 unresolved names and 38 unit/name pairs. The link remains incomplete at 2,014 names and 2,778 pairs. There are 24 matched-address mismatches. The type registry has 1,243 errors and 2,674 warnings after eliminating the RoadSegment definition conflict. The UB audit remains at 83 medium and 282 low findings. The quality checks covered 285 size boundaries, 171 steering rows and 18 pointer reviews. The Gear destructor still needs a typed representation of the second word. Its two accesses retain their debt classification.

The preview output-pointer getter at 0x007AD5A0 changed register allocation in its owner unit. The LOD helper at 0x006A4E10 included switch tables past the measured function boundary. Both remain outside the ledger. The 44-byte takedown state copied at 0x004724B0 matched but conflicted with the catalog's individual controller fields. That method is also on hold.

Private evidence is in build/spike/integration480/trial04/ and build/spike/integration480/. The live and trial relocation, ABI, type and UB reports agree. The paired link reports agree after normalization of timings and anonymous identifiers.
