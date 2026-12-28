# Failed relocations with a resolved undefined symbol

**Three of the 219 failures have a locally contradicted target.** All three have one direct provider with a recorded address. The other 216 fail only the [binding check](../tools/verify_relocs.py#L513). Their local results are 215 unproven and one verified. A [CI resolution](../tools/ci_compile_link_diag.py#L1121) establishes that a definition is available under the name or a fallback. The original destination and C++ declaration still need separate checks.

## Three cross-unit contradictions

Addresses below are hexadecimal. The field is the relocation address. All addends in the failed set are zero.

| Referenced member | Field | Observed | Provider | Source evidence |
|---|---|---|---|---|
| `TrafficLaneTrack::TrafficLaneTrack()` | `00773DD3` | `0077D8B0` | `00769DC0` | The empty [road constructor](../decomp/src/minimap/traffic_road_selector.cpp#L551) implicitly constructs [five 0x7FC-byte lanes](../decomp/include/minimap/TrafficRoadSelector.h#L728). The [provider](../decomp/src/minimap/traffic_lane_movie.cpp#L298) initializes a [0x16C-byte pool element](../decomp/include/minimap/TrafficLaneMovie.h#L393). |
| `OnlineRaceManagerLuaModule::InitMetadata` | `00E0D024` | `00C28B85` | `006762B0` | The [constructor](../decomp/src/lua/lua_spawn_routes_modules.cpp#L703) installs [table `00E0D010`](../symbols/vtables.jsonl#L405). Its `+14` slot points to [`_purecall`](../symbols/functions.jsonl#L18894). The [provider](../decomp/src/lua/lua_race_atlas_modules.cpp#L68) sets up the module name, tables and enums. |
| `MenuController::UpdateImpl` | `00E1A5DC` | `006D3E20` | `006CC020` | The [online table](../symbols/vtables.jsonl#L440) inherits [slot 1](../decomp/include/ui/SingleplayerHudOnline.h#L399) in the reconstruction. The [derived declaration](../decomp/include/ui/SingleplayerHudOnline.h#L1067) explicitly overrides only `ResetState`. The [ledger](../symbols/functions.jsonl#L9801) describes a derived update that conditionally calls the [base implementation](../decomp/src/ui/menu_controller_ops.cpp#L394). |

**Lane storage.** The [larger constructor](../symbols/functions.jsonl#L12046) initializes lists at `+4BC` and `+72C`, beyond the smaller object. The [road](../decomp/include/minimap/TrafficRoadSelector.h#L701) and [pool](../decomp/include/minimap/TrafficLaneMovie.h#L401) views share length fields at `+14C..+154`. All five const `WrapDistance` observations from those units reach `0064E340`. This supports investigating a common prefix while keeping the two storage types distinct.

**Lua registration.** Both [spawn](../decomp/include/lua/LuaSpawnRoutesModules.h#L292) and [race](../decomp/include/lua/LuaRaceAtlasModules.h#L249) macros put the override on the registered class. In these two units ten other `?InitMetadata@` observations have the same pure target and a same-unit error, outside this count. The [spool adapter](../decomp/include/lua/LuaSpoolPropsModules.h#L265) leaves the slot pure and gives [a derived binding](../decomp/src/lua/lua_spool_props_modules.cpp#L181) the method. Its `TransitionsLuaModule` slot at `00E088F4` is locally verified as `__purecall`. This is a source model to test for both declarations.

**Menu dispatch.** This is the only local failure with a binding error too. The [qualified multiplayer call](../decomp/src/ui/multiplayer_online_hud.cpp#L469) at `006D6CFF` reaches `006CC020` and is locally verified. Keep that call distinct from the suspected missing override. The headers also place the base destructor at [slot 0](../decomp/include/ui/MenuControllerOps.h#L375) and [slot 5](../decomp/include/ui/SingleplayerHudOnline.h#L403). The base table's `+14` field at `00E19074` reaches the [deleting destructor](../symbols/functions.jsonl#L9656). The ledger's derived `float` signature leaves the exact override parameters open.

## Single providers with unproven local targets

**Allocation and release account for 185 failures.** The sole definitions of `??2@YAPAXI@Z` and `??3@YAXPAX@Z` are [global forwarding operators](../decomp/include/world/HinfPropSystem.h#L11) in the Hinf unit. Both are five-byte `ANY` sections without a landed address. Sections 3 and 5 each reference the corresponding unresolved C++ `GameAllocator` helper at offset 1.

| Operator | Frequent destination | Other destination | Field and source |
|---|---|---|---|
| new | 42 × `00C28780` | 1 × `00C27A03` | `00502AC1` [allocates 143 entries](../decomp/src/profile/input_control_sets.cpp#L460) |
| delete | 141 × `00C2875A` | 1 × `00C296F2` | `00500D9E` [releases that array](../decomp/src/profile/input_control_sets.cpp#L5) |

The two outliers concern one [localized key table](../decomp/include/profile/InputControlSets.h#L128). Both destinations recur in [Orbit string allocation](../decomp/include/network/OrbitStringOnlineAccess.h#L45) and [release](../decomp/include/network/OrbitStringOnlineAccess.h#L88), with two mapped references each. Those four observations are themselves unproven. The pair suggests reviewing the array's allocator contract together. It cannot establish Orbit ownership.

**Five weak destructor names account for ten failures.** Each `??_E` name falls back to one 31-byte `??_G` provider. Each slot-zero COFF field was observed twice. Construction points through `00DD7938` for [IOverlayRenderable](../decomp/include/cutscene/CutsceneTrackTypes.h#L177) and [ICreditsSecondaryBase](../decomp/include/scoring/FlowStatesScoring.h#L578), or `00DE45EC` for [IOnlinePassScreenListener](../decomp/include/network/OrbitStringOnlineAccess.h#L406), [ICameraEffectListener](../decomp/include/scoring/FlowStatesTail.h#L105) and [IVehicleListener](../decomp/include/zap/ZapCameraCtrls.h#L49). Both tables start with `00791990`. Destruction points through `00EA5C30`, starting with `_purecall`. For example, the [Zap constructor and destructor](../decomp/src/zap/zap_camera_ctrls.cpp#L122) reference these tables at `007C00A7` and `007C0169`. Review which base owns each table during construction and teardown before assigning a destructor identity.

## Controls outside the failed set

Apart from the two operators, only two direct single-provider names in the 1,224 observations lack a landed address. Both calls are unproven. The [session wrapper](../decomp/src/audio/sim120hz_audio_bridge.cpp#L77) at `0053A3D4` reaches [subsystem teardown](../symbols/functions.jsonl#L4769) at `00538B00`. The [fragment wrapper](../decomp/src/world/skydome_animated_prop.cpp#L63) at `005925C4` reaches [pool cleanup and listener removal](../symbols/functions.jsonl#L6065) at `00591240`. The [session](../decomp/include/core/VehicleShadowEngineSlots.h#L292) and [fragment](../decomp/include/world/RuntimePropFragments.h#L527) providers have empty inline destructor bodies of 7 and 14 compiled bytes respectively. Neither explicitly implements the recorded cleanup.

The **sole `/alternatename` observation** at `004A4512` is unproven. The [caller](../decomp/src/network/orbit_string_online_access.cpp#L600) instantiates [`OpenConnectingAscii<OnlineAccessManager>`](../decomp/include/network/OrbitStringOnlineAccess.h#L267). CI follows the [fallback](../tools/ci_compile_link_diag.py#L435) to the [non-template member](../decomp/src/network/online_session_base.cpp#L38) at the observed `004A5DD0`. The verifier flags a different callee name.

One call later, `004A5E9F` reaches `0072B630` with a verified target and an unresolved `matched_va_mismatch`. [Network](../decomp/include/network/OnlineSessionBase.h#L125) passes `const OnlineDialogCallbackHandle&`. [Audio](../decomp/src/audio/dialogs_leaderboard_oneshot.cpp#L146) takes `const CallbackHandle&`. Their [network](../decomp/include/network/OnlineSessionBase.h#L86) and [audio](../decomp/include/audio/DialogsLeaderboardOneShot.h#L93) layouts place the tracker at `+10`, but represent `+04` as a member pointer versus two context words and `+0C` as a two- versus four-argument function pointer. The fallback does not settle callback compatibility.

## Reproduction and scope

Use [the paired snapshots](verification-v4.md#L87) `build/ci_v4_integrity23/report.json` and `build/relocs/v4_local_slots_5.json`. Their relocation input digests agree. For each verifier site require empty `binding_scope`, exact `symbol` in `ci["resolved"]` and `owner_file` in that record's `referrers`. All 1,224 observations join uniquely to `units[].coff.undefined` by owner file, symbol, [section and offset](../tools/verify_relocs.py#L505), and relocation type.

Filtering `status == "failed"` gives **219 observations, 203 distinct COFF fields and 12 names**. Single providers account for 189 direct and ten weak observations. The remaining 20 are multi-provider weak references to `IVehicleDeletionListener` and `IOnlineErrorListener`. CI and verifier targets agree on all 187 failed code observations. The 32 vtable observations have no CI target, so their destinations come from the verifier alone. These are saved static observations, with no new binary or runtime verification.
