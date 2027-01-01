# Pass 526 shared pure virtual table and Lua properties

The PC 1.04 gate matched 7,394 functions covering 574,773 bytes. All 47 new functions and 86 older functions passed relocation verification. The audit now verifies 7,141 functions and 19,601 of 20,274 sites, leaving 253 functions unproven and zero failed.

## One-word base table

At 0x00EA5C30 the PC image contains the word 0x00C28B85, the CRT pure virtual call handler. The adjacent word 0x00C5AE30 at 0x00EA5C34 starts a different table. The instruction at 0x00C59AAD stores that second table at object offset +4, following the primary table store at 0x00C59AA7.

The 145 operands in 124 matched functions were checked against an independent scan of native MOV instructions. The base table appears at the end of teardown, for example after Shutdown in ActiveLifeBehaviour at 0x0046362E and after module removal in ZapControllerLuaModule at 0x006606CD. In the latter case the first concrete slot selects the deleting destructor at 0x006606A0. Some functions reuse a register across subobjects. AudioManager loads the table into ECX at 0x0084A060 and writes it to both +0x2C and +0x28.

The aliases below identify a common table address. The classes remain separate types. Twelve existing virtual destructors now use pure declarations with inline definitions for base teardown. This models the observed ABI. The original source spelling is unknown. All 59 emitted providers span four bytes with exactly one relocation to the handler. The changes leave the concrete destructor targets intact. Other unproven dependencies still count against their owning functions.

| Base | Operands | Example native owner | Function VA | MOV operand VA |
| --- | ---: | --- | --- | --- |
| CommentaryInterfaceBase | 1 | CommentaryManager_Dtor | 0x007324A0 | 0x00732518 |
| CommonInterfaceBase | 1 | AudioManager_Destruct | 0x00849FF0 | 0x0084A061 |
| CutsceneInterfaceBase | 1 | CutsceneCharacterTrack_Destruct | 0x008298B0 | 0x00829924 |
| FmvOverlayBase | 1 | FmvFlowState_Destruct | 0x00797A60 | 0x00797A97 |
| IActiveLifeBehaviour | 83 | AIVehicleController_Dtor | 0x00411EE0 | 0x00411F10 |
| IActiveLifeBehaviourB | 1 | WireParticleSystem_ScalarDeletingDtor | 0x0051CBF0 | 0x0051CC08 |
| IAsyncSpoolTask | 2 | AsyncFChunkLoader_Dtor | 0x0048B200 | 0x0048B218 |
| IAtrdTypeHandler | 1 | DynamicAtrdSpatialGrid_Dtor | 0x00488DC0 | 0x00488DC1 |
| ICameraRenderListener | 1 | Camera_ctor | 0x005ABC90 | 0x005ABC97 |
| ICommonPureBase | 1 | GraphicsManager_Destruct | 0x00BACCC0 | 0x00BACD42 |
| IMinimapManagerBase | 1 | MinimapManager_Destroy | 0x0075E730 | 0x0075E79C |
| INetBase | 8 | NetworkEventMgr_RemoveEventNode | 0x007A1650 | 0x007A16C8 |
| INetSyncComponent | 1 | SNVEventSyncComponentMgr_Destruct | 0x0068DC60 | 0x0068DC71 |
| IPathRequestBase | 1 | LowLevelAIPathRequest_Dtor | 0x00417220 | 0x00417273 |
| IReplaySpoolerObserver | 2 | ReplayTrafficSpoolerProxy_Destruct | 0x0074B720 | 0x0074B756 |
| IZapTransitionTaskBase | 2 | IZapTransitionTask_Dtor | 0x007C5D10 | 0x007C5D12 |
| LuaModuleLifetime | 37 | ZapControllerLuaModule_ScalarDeletingDtor | 0x006606A0 | 0x006606CF |

## Lua and storage

The 21 minimap setters read the player index before validating the value. The 12 tracking callbacks pass their literal tag, payload and integer to 0x004F8320 through Engine +0x634. The 14 vehicle effects callbacks read and write the same float offsets through 0x0086D180. The reflection records and the paired loads and stores identify eleven additional fields. The landing velocity coefficient is at +0x4C and the timeout is at +0x50. The configuration declaration covers only the accessed prefix.

The two Lua integer conversion spellings both led to 0x005ED8E0. The three remaining uses of the alternate spelling now reference lua_tointeger. The network allocator and session units supply four zero-initialized symbols at 0x016DB582, 0x016DB584, 0x016DB588 and 0x016DB594. Each has one external definition in BSS. All five observed references verify.

The diagnostic link has 1,684 unresolved names. TrackingClient::SendEventTag and VehicleFXConfig_GetSingleton still need implementations. File and name pairs rose from 2,451 to 2,487, including 25 more files referring to the CRT pure virtual call handler. No duplicate symbols, conflicting targets or confirmed ABI conflicts were reported. The registry retained 1,058 errors and 2,632 warnings. UB findings remained at 63 medium and 325 low.
