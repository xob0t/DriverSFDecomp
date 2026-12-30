# Pass 478 – Vehicle state, AI and global storage

The PC 1.04 landing gate matched all 1,338 functions across the 26 focused translation units and all 5,133 tracked functions. The 37 additions account for 570 bytes. The total is 417,342 bytes (10.1366%). Relocation verification covers all 37 additions, bringing the verified total to 4,418 functions and 344,925 bytes. There are three new literal references, for the follow timer, pulse scale and angular conversion.

## Vehicle layout and state

The damage transfer methods at 0x008E6120 and 0x008E6180 each span 89 bytes. The packed record holds three masks, four zone values, overall damage and 105 deformation bytes. The last byte is at offset 0x94. Transferring individual fields preserves the runtime metadata pointer and variant index. The three 64-bit members have offsets 0, 8 and 16 but a byte buffer can start at an unaligned address. This layout describes VC9 on x86. The binary does not establish caller alignment or object lifetime.

One header now supplies the pulse component to both callers. The effect timer at +4 drives a triangle wave. The spatial countdown reloads four when it reaches zero. Both driving tracker declarations now share one definition each. Vehicle queries use the checked kinematics layout, including the embedded tuning object and the proxy pointer.

## AI, camera and control flow

The road handle comparison checks the top two bits. VC9 emitted 24 of the required 29 bytes for the unsigned byte return. Structured diagnosis isolated a missing EAX clear. A C++ bool restored the full instruction sequence. The follow controller copies both floats only when the caller requests the timer. The transition contains five encoded 16-byte segments before the count. Prediction cleanup uses the same guarded clear as deactivation.

The camera methods cover the target count, road candidate count and cursor, custom forward flag, nitro completion flag and render mask. Other additions cover the cell iterator, two driving metrics, garage count, getaway activity, current flow state, spool capacity and angular conversion.

## Storage and link comparison

The original image on dsf-build has a writable .data zero-fill interval [0x00FE7400, 0x01D760D8). Each of the 31 definitions below has a confirmed static catalog entry, a matching scalar declaration and one target across its observed references. All 91 reference sites were already verified with zero addend. The definitions preserve volatile qualifiers. These are initial image values. Runtime initialization can change them.

The 2,051 remaining unresolved names account for 2,816 translation unit and symbol pairs. This removes 31 names and 40 pairs. Both link comparisons found no new unresolved sites. The link remains incomplete.

| Address | Declaration | Sites |
|---|---|---:|
| 0x01222148 | `uint32_t g_ShiftVisDebugCellZ` | 2 |
| 0x0122214C | `volatile uint32_t g_ShiftVisDebugCellX` | 2 |
| 0x01222150 | `uint8_t g_ShiftVisDebugSelectionValid` | 2 |
| 0x01223FA0 | `float g_PropBreakThresholdPreset0` | 1 |
| 0x01223FA4 | `float g_PropBreakThresholdPreset1` | 1 |
| 0x0123C214 | `bool8_t g_SpoolAvailabilityTableInitialized` | 3 |
| 0x01245438 | `volatile bool8_t g_MenuDeferPageCallbacksFlag` | 1 |
| 0x012456E8 | `volatile int32_t g_MenuDeferredEventCount` | 5 |
| 0x012493F0 | `bool8_t g_SplitScreenSessionActive` | 1 |
| 0x0124A7B0 | `uint32_t g_NextSystemDialogId` | 6 |
| 0x013C1D9C | `uint32_t g_TrafficRoadOverlayCount` | 1 |
| 0x013C1FB8 | `uint32_t g_TrafficReservationNextId` | 4 |
| 0x01435BA0 | `uint8_t g_BootSyncFlagInstance` | 1 |
| 0x01435CF0 | `bool8_t g_PauseMenuActiveFlag` | 7 |
| 0x0143D104 | `uint32_t g_AudioEmitterDefaultEnvCount` | 2 |
| 0x0143D108 | `bool8_t g_AudioDopplerDisabled` | 1 |
| 0x016E5324 | `uint32_t g_MmDkGlobalDisplayFlag` | 1 |
| 0x016EC884 | `int32_t g_RenderStateStack_DepthA` | 4 |
| 0x016EC888 | `int32_t g_RenderStateStack_DepthB` | 4 |
| 0x016EC890 | `int32_t g_GraphicsPoolStack_Depth` | 4 |
| 0x016EC8AC | `uint8_t g_Graphics_ResolutionChangedFlag` | 3 |
| 0x016ECB1C | `int32_t g_BackbufferWidth` | 3 |
| 0x016ECB20 | `int32_t g_BackbufferHeight` | 3 |
| 0x016ECB24 | `uint8_t g_Graphics_ResourceMutationBusy` | 13 |
| 0x016ECB26 | `uint8_t g_DrawListThread_IsExecuting` | 3 |
| 0x016ECB27 | `uint8_t g_Graphics_PendingFrameSyncFlag` | 1 |
| 0x019B163A | `uint8_t g_RenderQueue_SkipFilterConsume` | 1 |
| 0x019B3910 | `volatile long g_RenderDrawJobAtomicSeq` | 3 |
| 0x019B3914 | `uint8_t g_Graphics_FrameSyncAcknowledged` | 1 |
| 0x019B6454 | `uint8_t g_Graphics_DeviceSuspendedOrShutdown` | 5 |
| 0x019B6455 | `uint8_t g_Graphics_ImmediateReleaseMode` | 2 |

## Holds and checks

The panel-state setter at 0x008E5F40 matched in the vehicle specification unit but added an unresolved __allshl call at +0x14. The existing compiler helper references elsewhere did not cover that site. The light reset at 0x008E8140 also needs two missing callees. Both remain outside the landing.

All 495 headers and 176 units compiled. The 9 compiler warnings and 39 confirmed ABI findings are unchanged. Nine uncertain ABI findings were added for the three packed masks, the two buffer types, the follow parameter pointer and three Boolean returns. The shared pulse definition removed one alignment finding, leaving 1,101 uncertain. The type registry dropped one error and two warnings. The UB report still has 83 medium and 282 low findings. The two reviewed renderer pointer expressions are unchanged. Their review fingerprints were renewed after verifying the original function bodies and the appended storage definitions.

Private evidence is in `build/spike/integration478/trial05/` and `build/spike/integration478/`. The byte, relocation, registry, ABI and UB results agree between the isolated and live trees. The paired link reports agree after normalizing build timing and anonymous identifiers.
