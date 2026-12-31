# VC9 compile and link diagnostics

589/589 headers, 180/180 TUs, 11 /W3 warnings, 0 duplicate symbols, 1738 resolved and 1721 unresolved external names

14564 definitions across 25505 sections (24975 COMDATs). 11912 distinct external definitions. 572 repeated names accepted by COMDAT/common rules.

The /NODEFAULTLIB /NOENTRY probe includes unreferenced code. It checks the landed objects without supplying engine or library dependencies.

| Unresolved external names | Count |
| --- | ---: |
| Landed VA from relocation | 0 |
| Possible landed VA from name alone | 0 |
| Remaining native code and data | 1393 |
| CRT, Win32 and middleware | 273 |
| Likely synthetic anchors and shims | 55 |

0 names have multiple target VAs. 99 have no VA. Name-based classifications are provisional. A shared VA does not establish ABI compatibility.

## Estimated ownership

These estimates describe likely providers. They do not affect the link categories or gate.

| Estimated owner | Names | File/name pairs | Recorded sites |
| --- | ---: | ---: | ---: |
| Internal | 1344 | 1609 | 4272 |
| External | 232 | 675 | 1565 |
| Unknown | 145 | 177 | 344 |
| Total | 1721 | 2461 | 6181 |

| Reason ownership is unknown | Names |
| --- | ---: |
| Synthetic name | 55 |
| Unconfirmed import | 40 |
| Name only | 39 |
| Unregistered target outside atlas | 5 |
| Shared empty return | 2 |
| Unique name candidate | 2 |
| Unregistered target in atlas | 2 |

## Landed VA mismatches

Coverage counts recorded COFF sites with target addresses. A name lookup adds no covered sites. Multiple observed targets count as mixed even when some sites lack addresses.

| Coverage | Names | Recorded sites | Sites with targets |
| --- | ---: | ---: | ---: |
| Complete, single target | 0 | 0 | 0 |
| Partial, single observed target | 0 | 0 | 0 |
| Mixed targets | 0 | 0 | 0 |
| Name only | 0 | 0 | 0 |
| Total | 0 | 0 | 0 |

## Saved relocation evidence

Verifier v4 report SHA-256 `230731c94ec6ed23798ba2ac1ed454716fade91aaa74083ce5784454f2dee377`.
CI input SHA-256 `a1245012df233912431bcdf805706bd78ddaaf2e92e8e16e3514e5a3df5dad9a`.

The verifier covers 5,193 of 6,181 recorded COFF sites. Multiple observations occur at 0 sites. 0 observations could not be joined. Of 4,803 CI sites with recovered addresses, 4,803 agree, 0 disagree and 0 lack a comparison.

Observations contradict 0 of 69 name-derived candidates, including 0 of 0 landed candidates. Agreement alone cannot prove ABI compatibility.

| Contradicted candidate | Landed | Name-derived VA | Other observed bases |
|---|---|---|---|

## Gate

Strict collision check

Passed.

## Duplicate definitions


## Compilation

| Input | Compile ms | /W3 ms | Warnings | Result |
| --- | ---: | ---: | ---: | --- |
| decomp/include/ai/AIBarrierSegment.h | - | 82 | 0 | ok |
| decomp/include/ai/AIDrivingParams.h | - | 87 | 0 | ok |
| decomp/include/ai/AIManagerService.h | - | 87 | 0 | ok |
| decomp/include/ai/AIMat44.h | - | 94 | 0 | ok |
| decomp/include/ai/AIPathManagerStuck.h | - | 667 | 0 | ok |
| decomp/include/ai/AIPathVehicleState.h | - | 90 | 0 | ok |
| decomp/include/ai/AIRoute.h | - | 113 | 0 | ok |
| decomp/include/ai/AIRouteManagers.h | - | 158 | 0 | ok |
| decomp/include/ai/AITrackedTarget.h | - | 151 | 0 | ok |
| decomp/include/ai/AIVec4.h | - | 80 | 0 | ok |
| decomp/include/ai/AIVehicleAgentState.h | - | 82 | 0 | ok |
| decomp/include/ai/AIVehicleController.h | - | 162 | 0 | ok |
| decomp/include/ai/AIVehiclePathfinder.h | - | 625 | 0 | ok |
| decomp/include/ai/AiBehaviourTreeLeaves.h | - | 83 | 0 | ok |
| decomp/include/ai/AiGridPathLeaves.h | - | 86 | 0 | ok |
| decomp/include/ai/AiMathVec4Leaves.h | - | 237 | 0 | ok |
| decomp/include/ai/AiSmallLeaves.h | - | 84 | 0 | ok |
| decomp/include/ai/AiVehicleTrafficLeaves.h | - | 122 | 0 | ok |
| decomp/include/ai/PtrHandleArg.h | - | 78 | 0 | ok |
| decomp/include/audio/AkTypes.h | - | 79 | 0 | ok |
| decomp/include/audio/AudioEmitter.h | - | 86 | 0 | ok |
| decomp/include/audio/AudioEmitterCallback.h | - | 73 | 0 | ok |
| decomp/include/audio/AudioEmitterPtr.h | - | 85 | 0 | ok |
| decomp/include/audio/AudioManager.h | - | 126 | 0 | ok |
| decomp/include/audio/AudioManagerService.h | - | 83 | 0 | ok |
| decomp/include/audio/AudioOverrideSettings.h | - | 83 | 0 | ok |
| decomp/include/audio/AudioSmallLeaves.h | - | 81 | 0 | ok |
| decomp/include/audio/AudioSubsystems.h | - | 204 | 0 | ok |
| decomp/include/audio/ChunkSoundBankPtr.h | - | 106 | 0 | ok |
| decomp/include/audio/CommentaryEvent.h | - | 89 | 0 | ok |
| decomp/include/audio/CommentaryLiabLeaves.h | - | 113 | 0 | ok |
| decomp/include/audio/CommentaryManagerCore.h | - | 199 | 0 | ok |
| decomp/include/audio/DialogsLeaderboardOneShot.h | - | 179 | 0 | ok |
| decomp/include/audio/FrameSchedulerTaskBase.h | - | 68 | 0 | ok |
| decomp/include/audio/GameSoundManager.h | - | 71 | 0 | ok |
| decomp/include/audio/ImaAdpcm.h | - | 77 | 0 | ok |
| decomp/include/audio/MusicManager.h | - | 79 | 0 | ok |
| decomp/include/audio/OneShotSoundManagerService.h | - | 78 | 0 | ok |
| decomp/include/audio/OutdoorAudioManager.h | - | 79 | 0 | ok |
| decomp/include/audio/ParticleSoundEmitter.h | - | 84 | 0 | ok |
| decomp/include/audio/PendingLoadRequest.h | - | 83 | 0 | ok |
| decomp/include/audio/Sim120HzAudioBridge.h | - | 763 | 0 | ok |
| decomp/include/audio/SoundAmbienceOverrideService.h | - | 93 | 0 | ok |
| decomp/include/audio/SoundAudioStateService.h | - | 89 | 0 | ok |
| decomp/include/audio/SoundProgressionService.h | - | 89 | 0 | ok |
| decomp/include/audio/SoundTransitionAmbienceService.h | - | 83 | 0 | ok |
| decomp/include/audio/SoundZoneLookup.h | - | 79 | 0 | ok |
| decomp/include/audio/SpeechManager.h | - | 78 | 0 | ok |
| decomp/include/audio/SpeechParticleCommentary.h | - | 250 | 0 | ok |
| decomp/include/audio/VehicleAudioManager.h | - | 79 | 0 | ok |
| decomp/include/audio/VehicleSoundState.h | - | 75 | 0 | ok |
| decomp/include/audio/WorldAudioEmitter.h | - | 82 | 0 | ok |
| decomp/include/audio/WwiseMotionManager.h | - | 74 | 0 | ok |
| decomp/include/camera/CameraAccessors.h | - | 90 | 0 | ok |
| decomp/include/camera/CameraActionLeaves.h | - | 90 | 0 | ok |
| decomp/include/camera/CameraController.h | - | 81 | 0 | ok |
| decomp/include/camera/CameraControllerScene.h | - | 116 | 0 | ok |
| decomp/include/camera/CameraEffectCollision.h | - | 78 | 0 | ok |
| decomp/include/camera/CameraEngineDirectory.h | - | 82 | 0 | ok |
| decomp/include/camera/CameraPtr.h | - | 75 | 0 | ok |
| decomp/include/camera/CameraRegistry.h | - | 87 | 0 | ok |
| decomp/include/camera/CameraSceneManager.h | - | 87 | 0 | ok |
| decomp/include/camera/CameraSystem.h | - | 124 | 0 | ok |
| decomp/include/camera/CameraSystemService.h | - | 83 | 0 | ok |
| decomp/include/camera/HeliCamBehavior.h | - | 77 | 0 | ok |
| decomp/include/citylock/CityLockBarriers.h | - | 174 | 0 | ok |
| decomp/include/citylock/CityLockManager.h | - | 80 | 0 | ok |
| decomp/include/citylock/CityLockMask.h | - | 85 | 0 | ok |
| decomp/include/citylock/GameplayTracking.h | - | 95 | 0 | ok |
| decomp/include/citylock/GameplayTrackingLeaves.h | - | 76 | 0 | ok |
| decomp/include/citylock/GameplayZapTracker.h | - | 70 | 0 | ok |
| decomp/include/citylock/RaceRoute.h | - | 81 | 0 | ok |
| decomp/include/citylock/RadiusCallbackEntry.h | - | 91 | 0 | ok |
| decomp/include/citylock/RoadSpawnDirectionalScorers.h | - | 169 | 0 | ok |
| decomp/include/citylock/RouteArrowsManager.h | - | 80 | 0 | ok |
| decomp/include/citylock/RouteArrowsTracking.h | - | 166 | 0 | ok |
| decomp/include/citylock/RouteProjectionHint.h | - | 82 | 0 | ok |
| decomp/include/cockpit/CharacterManager.h | - | 89 | 0 | ok |
| decomp/include/cockpit/CockpitOccupant.h | - | 101 | 0 | ok |
| decomp/include/cockpit/DroppedAccessory.h | - | 77 | 0 | ok |
| decomp/include/cockpit/PedestrianActors.h | - | 105 | 0 | ok |
| decomp/include/common/AnimClipHandle.h | - | 87 | 0 | ok |
| decomp/include/common/AnimControlInstance.h | - | 87 | 0 | ok |
| decomp/include/common/ChunkRngStrLeaves.h | - | 88 | 0 | ok |
| decomp/include/common/ChunkStrMathLeaves.h | - | 104 | 0 | ok |
| decomp/include/common/ClassFactoryHandle.h | - | 90 | 0 | ok |
| decomp/include/common/ClassFactoryPtr.h | - | 90 | 0 | ok |
| decomp/include/common/Color4f.h | - | 114 | 0 | ok |
| decomp/include/common/ColorRGBA.h | - | 97 | 0 | ok |
| decomp/include/common/CoreFlowCutsceneLeaves.h | - | 105 | 0 | ok |
| decomp/include/common/CoreMath1Hop.h | - | 111 | 0 | ok |
| decomp/include/common/CoreMathBandLeaves.h | - | 109 | 0 | ok |
| decomp/include/common/CoreMathLeaves.h | - | 96 | 0 | ok |
| decomp/include/common/CoreUtilsLeaves.h | - | 94 | 0 | ok |
| decomp/include/common/CriticalSection.h | - | 83 | 0 | ok |
| decomp/include/common/DeletionListenerPtr.h | - | 82 | 0 | ok |
| decomp/include/common/EngineServiceSlot.h | - | 83 | 0 | ok |
| decomp/include/common/FastRand.h | - | 82 | 0 | ok |
| decomp/include/common/FileLayer.h | - | 81 | 0 | ok |
| decomp/include/common/FixedArrayIter.h | - | 85 | 0 | ok |
| decomp/include/common/FixedContainerOperations.h | - | 103 | 0 | ok |
| decomp/include/common/FixedPoolContainer.h | - | 142 | 0 | ok |
| decomp/include/common/FixedString68.h | - | 96 | 0 | ok |
| decomp/include/common/FlowStatePtrArg.h | - | 74 | 0 | ok |
| decomp/include/common/GameWorldCoordinator.h | - | 91 | 0 | ok |
| decomp/include/common/GamerTagManager.h | - | 74 | 0 | ok |
| decomp/include/common/GearArray.h | - | 83 | 0 | ok |
| decomp/include/common/HashCrc32.h | - | 83 | 0 | ok |
| decomp/include/common/IActiveLifeBehaviour.h | - | 81 | 0 | ok |
| decomp/include/common/IPlatformHost.h | - | 78 | 0 | ok |
| decomp/include/common/IPlatformUserListener.h | - | 78 | 0 | ok |
| decomp/include/common/IPropSystemListener.h | - | 79 | 0 | ok |
| decomp/include/common/IndexedVectorLane.h | - | 85 | 0 | ok |
| decomp/include/common/InputActionMap.h | - | 79 | 0 | ok |
| decomp/include/common/InputEvaluators.h | - | 85 | 0 | ok |
| decomp/include/common/InputFactoryLeaves.h | - | 131 | 0 | ok |
| decomp/include/common/InteractiveIconsManager.h | - | 79 | 0 | ok |
| decomp/include/common/IoCodecLeaves.h | - | 77 | 0 | ok |
| decomp/include/common/KeyedMapPair.h | - | 81 | 0 | ok |
| decomp/include/common/LaggedFibRng.h | - | 85 | 0 | ok |
| decomp/include/common/LineSegmentQuery.h | - | 79 | 0 | ok |
| decomp/include/common/LoadingPump.h | - | 76 | 0 | ok |
| decomp/include/common/LoadingScreenManager.h | - | 96 | 0 | ok |
| decomp/include/common/LocalPlayerCountService.h | - | 96 | 0 | ok |
| decomp/include/common/LocalePackageManager.h | - | 90 | 0 | ok |
| decomp/include/common/LuaCbRaceInfraLeaves.h | - | 105 | 0 | ok |
| decomp/include/common/Mat34f.h | - | 83 | 0 | ok |
| decomp/include/common/Mat4IdentityLeaf.h | - | 87 | 0 | ok |
| decomp/include/common/MiscHighFaninLeaves.h | - | 205 | 0 | ok |
| decomp/include/common/MoodManager.h | - | 101 | 0 | ok |
| decomp/include/common/MoodState.h | - | 92 | 0 | ok |
| decomp/include/common/MspaceTable.h | - | 81 | 0 | ok |
| decomp/include/common/OBB.h | - | 81 | 0 | ok |
| decomp/include/common/ObjectPool.h | - | 82 | 0 | ok |
| decomp/include/common/PendingUidPair.h | - | 85 | 0 | ok |
| decomp/include/common/PerformanceCounter.h | - | 87 | 0 | ok |
| decomp/include/common/PlatformHost.h | - | 87 | 0 | ok |
| decomp/include/common/PlatformUserId.h | - | 91 | 0 | ok |
| decomp/include/common/PointerArgHandle.h | - | 87 | 0 | ok |
| decomp/include/common/PoolListBase.h | - | 86 | 0 | ok |
| decomp/include/common/PoolListLink.h | - | 95 | 0 | ok |
| decomp/include/common/QpcFrequency.h | - | 76 | 0 | ok |
| decomp/include/common/Quatf.h | - | 85 | 0 | ok |
| decomp/include/common/RaceCheckpointList.h | - | 84 | 0 | ok |
| decomp/include/common/RaceHandle.h | - | 91 | 0 | ok |
| decomp/include/common/RaceInstance.h | - | 92 | 0 | ok |
| decomp/include/common/ReadWriteBarrier.h | - | 89 | 0 | ok |
| decomp/include/common/RoadAtlas.h | - | 97 | 0 | ok |
| decomp/include/common/RoadJunctionArm.h | - | 89 | 0 | ok |
| decomp/include/common/RoadLane.h | - | 90 | 0 | ok |
| decomp/include/common/RoadSegment.h | - | 95 | 0 | ok |
| decomp/include/common/RoadSplineSpan.h | - | 81 | 0 | ok |
| decomp/include/common/SafeString.h | - | 87 | 0 | ok |
| decomp/include/common/ScalarFloatInVec.h | - | 90 | 0 | ok |
| decomp/include/common/ServiceHandle.h | - | 89 | 0 | ok |
| decomp/include/common/ServiceProxy.h | - | 96 | 0 | ok |
| decomp/include/common/ServiceSlotRef.h | - | 86 | 0 | ok |
| decomp/include/common/SimClock120Hz.h | - | 87 | 0 | ok |
| decomp/include/common/SimulationSpeed.h | - | 90 | 0 | ok |
| decomp/include/common/SplitScreenManager.h | - | 95 | 0 | ok |
| decomp/include/common/UncheckedIteratorTag.h | - | 98 | 0 | ok |
| decomp/include/common/VcallTwoHopLeaves.h | - | 110 | 0 | ok |
| decomp/include/common/Vec2f.h | - | 83 | 0 | ok |
| decomp/include/common/Vec3f.h | - | 85 | 0 | ok |
| decomp/include/common/Vec4fInit.h | - | 95 | 0 | ok |
| decomp/include/common/VehicleDeletionListener.h | - | 86 | 0 | ok |
| decomp/include/common/WaitForSingleObject.h | - | 86 | 0 | ok |
| decomp/include/common/ZLibCoreLeaves.h | - | 84 | 0 | ok |
| decomp/include/common/dsf_base.h | - | 95 | 0 | ok |
| decomp/include/common/dsf_engine_slots.h | - | 88 | 0 | ok |
| decomp/include/common/dsf_integer_types.h | - | 83 | 0 | ok |
| decomp/include/common/dsf_math.h | - | 89 | 0 | ok |
| decomp/include/core/CoreInputSchedulerLeaves.h | - | 116 | 0 | ok |
| decomp/include/core/FileLayerIO.h | - | 94 | 0 | ok |
| decomp/include/core/FrameScheduler.h | - | 87 | 0 | ok |
| decomp/include/core/Garages.h | - | 92 | 0 | ok |
| decomp/include/core/GearCore.h | - | 132 | 0 | ok |
| decomp/include/core/InputDevicesLeaves.h | - | 109 | 0 | ok |
| decomp/include/core/InputManager.h | - | 126 | 0 | ok |
| decomp/include/core/PlatformConfigBase.h | - | 80 | 0 | ok |
| decomp/include/core/UidlManager.h | - | 88 | 0 | ok |
| decomp/include/core/VehicleShadowEngineSlots.h | - | 1006 | 0 | ok |
| decomp/include/cutscene/CutsceneDirector.h | - | 102 | 0 | ok |
| decomp/include/cutscene/CutsceneDirectorAudio.h | - | 253 | 0 | ok |
| decomp/include/cutscene/CutsceneKeyframeStream.h | - | 97 | 0 | ok |
| decomp/include/cutscene/CutscenePtrHandle.h | - | 82 | 0 | ok |
| decomp/include/cutscene/CutsceneTrackCore.h | - | 211 | 0 | ok |
| decomp/include/cutscene/CutsceneTrackTypes.h | - | 222 | 0 | ok |
| decomp/include/cutscene/TrackPropertyTable.h | - | 84 | 0 | ok |
| decomp/include/dsf_decomp.h | - | 81 | 0 | ok |
| decomp/include/fx/DynamicLightPool.h | - | 150 | 0 | ok |
| decomp/include/fx/ExplosionManager.h | - | 82 | 0 | ok |
| decomp/include/fx/ParticleExplosions.h | - | 256 | 0 | ok |
| decomp/include/fx/ParticleRenderDesc.h | - | 88 | 0 | ok |
| decomp/include/fx/ParticleSystemDesc.h | - | 94 | 0 | ok |
| decomp/include/fx/ParticleSystemManager.h | - | 101 | 0 | ok |
| decomp/include/fx/ProjectedQuadPool.h | - | 79 | 0 | ok |
| decomp/include/fx/ShiftCoronaRenderer.h | - | 90 | 0 | ok |
| decomp/include/fx/ShiftInputParticleLeaves.h | - | 134 | 0 | ok |
| decomp/include/lua/LuaEnumTable.h | - | 108 | 0 | ok |
| decomp/include/lua/LuaFunctionTable.h | - | 86 | 0 | ok |
| decomp/include/lua/LuaHost.h | - | 176 | 0 | ok |
| decomp/include/lua/LuaMarkersProps.h | - | 131 | 0 | ok |
| decomp/include/lua/LuaMat44f.h | - | 93 | 0 | ok |
| decomp/include/lua/LuaModulesFelonyShop.h | - | 129 | 0 | ok |
| decomp/include/lua/LuaRaceAtlasModules.h | - | 215 | 0 | ok |
| decomp/include/lua/LuaReflectionModuleBase.h | - | 84 | 0 | ok |
| decomp/include/lua/LuaReg.h | - | 82 | 0 | ok |
| decomp/include/lua/LuaRuntimeProp.h | - | 85 | 0 | ok |
| decomp/include/lua/LuaScriptBindingManager.h | - | 92 | 0 | ok |
| decomp/include/lua/LuaSpawnRoutesModules.h | - | 244 | 0 | ok |
| decomp/include/lua/LuaSpoolPropsModules.h | - | 158 | 0 | ok |
| decomp/include/lua/LuaVec4f.h | - | 88 | 0 | ok |
| decomp/include/lua/ModuleNameBuf.h | - | 119 | 0 | ok |
| decomp/include/lua/PropModelLookupTypes.h | - | 87 | 0 | ok |
| decomp/include/lua/ReflectedLuaEntry.h | - | 88 | 0 | ok |
| decomp/include/minimap/KeyedMap16Entry.h | - | 90 | 0 | ok |
| decomp/include/minimap/MinimapCitylockZapSmallLeaves.h | - | 95 | 0 | ok |
| decomp/include/minimap/MinimapMarkerManager.h | - | 116 | 0 | ok |
| decomp/include/minimap/MinimapMspace.h | - | 216 | 0 | ok |
| decomp/include/minimap/MinimapRoadTileGrid.h | - | 87 | 0 | ok |
| decomp/include/minimap/MoviePlayer.h | - | 87 | 0 | ok |
| decomp/include/minimap/PIPManager.h | - | 90 | 0 | ok |
| decomp/include/minimap/PipCivilianTraffic.h | - | 278 | 0 | ok |
| decomp/include/minimap/QuadBatcher.h | - | 86 | 0 | ok |
| decomp/include/minimap/RoadLinkFields.h | - | 98 | 0 | ok |
| decomp/include/minimap/RoadPavement.h | - | 102 | 0 | ok |
| decomp/include/minimap/TrafficLaneConnector.h | - | 89 | 0 | ok |
| decomp/include/minimap/TrafficLaneMovie.h | - | 211 | 0 | ok |
| decomp/include/minimap/TrafficReservationMap.h | - | 91 | 0 | ok |
| decomp/include/minimap/TrafficRoadLaneTrack.h | - | 93 | 0 | ok |
| decomp/include/minimap/TrafficRoadOverlay.h | - | 97 | 0 | ok |
| decomp/include/minimap/TrafficRoadSelector.h | - | 289 | 0 | ok |
| decomp/include/minimap/TrafficSlotPool.h | - | 90 | 0 | ok |
| decomp/include/minimap/TrafficSplineEvalCache.h | - | 97 | 0 | ok |
| decomp/include/minimap/TrafficSplineLaneTrack.h | - | 93 | 0 | ok |
| decomp/include/minimap/TrafficTypes.h | - | 87 | 0 | ok |
| decomp/include/minimap/TrafficVehiclePool.h | - | 90 | 0 | ok |
| decomp/include/minimap/ZapLevel.h | - | 96 | 0 | ok |
| decomp/include/network/AsyncNetUiReplay1Hop.h | - | 120 | 0 | ok |
| decomp/include/network/CallbackTrackerList.h | - | 97 | 0 | ok |
| decomp/include/network/INetBase.h | - | 94 | 0 | ok |
| decomp/include/network/IOnlineErrorListener.h | - | 111 | 0 | ok |
| decomp/include/network/IsTrivialDtor.h | - | 93 | 0 | ok |
| decomp/include/network/MakeVec4f.h | - | 87 | 0 | ok |
| decomp/include/network/MatchmakingScoreTracker.h | - | 90 | 0 | ok |
| decomp/include/network/MatchmakingTelemetry.h | - | 100 | 0 | ok |
| decomp/include/network/MoodLoadingOnlineError.h | - | 601 | 0 | ok |
| decomp/include/network/NetBitStream.h | - | 123 | 0 | ok |
| decomp/include/network/NetReplicatedBase.h | - | 103 | 0 | ok |
| decomp/include/network/NetZSessionManager.h | - | 101 | 0 | ok |
| decomp/include/network/NetworkEvent.h | - | 96 | 0 | ok |
| decomp/include/network/NetworkEventSNO.h | - | 137 | 0 | ok |
| decomp/include/network/NetworkPackets.h | - | 95 | 0 | ok |
| decomp/include/network/NetworkPlayerDirectory.h | - | 95 | 0 | ok |
| decomp/include/network/NetworkSmallLeaves.h | - | 97 | 0 | ok |
| decomp/include/network/NetzNetworkController.h | - | 116 | 0 | ok |
| decomp/include/network/ObjPtrHandle.h | - | 94 | 0 | ok |
| decomp/include/network/OnlineDialogOverlay.h | - | 88 | 0 | ok |
| decomp/include/network/OnlinePassManager.h | - | 96 | 0 | ok |
| decomp/include/network/OnlineSessionBase.h | - | 242 | 0 | ok |
| decomp/include/network/OrbitStringOnlineAccess.h | - | 261 | 0 | ok |
| decomp/include/network/PartyBusManager.h | - | 148 | 0 | ok |
| decomp/include/network/SNVEventSyncComponentMgr.h | - | 98 | 0 | ok |
| decomp/include/network/SNVMgrCalls.h | - | 133 | 0 | ok |
| decomp/include/network/ScriptedBuffer.h | - | 135 | 0 | ok |
| decomp/include/network/SlrrTable.h | - | 127 | 0 | ok |
| decomp/include/network/SnoSnvManagers.h | - | 132 | 0 | ok |
| decomp/include/network/SnvMgrLeaves.h | - | 106 | 0 | ok |
| decomp/include/network/TrafficNoMansLand.h | - | 101 | 0 | ok |
| decomp/include/profile/ControlRemapper.h | - | 87 | 0 | ok |
| decomp/include/profile/InputControlSetManager.h | - | 95 | 0 | ok |
| decomp/include/profile/InputControlSetTypes.h | - | 101 | 0 | ok |
| decomp/include/profile/InputControlSets.h | - | 129 | 0 | ok |
| decomp/include/profile/InputControlSlot.h | - | 93 | 0 | ok |
| decomp/include/profile/ProfileBlob.h | - | 86 | 0 | ok |
| decomp/include/profile/ProfileExt.h | - | 472 | 0 | ok |
| decomp/include/profile/ProfileManager.h | - | 445 | 0 | ok |
| decomp/include/profile/ProfileManagerRecord.h | - | 224 | 0 | ok |
| decomp/include/profile/ProfilePath.h | - | 78 | 0 | ok |
| decomp/include/profile/ProfileSection7.h | - | 90 | 0 | ok |
| decomp/include/profile/ProfileStatistics.h | - | 102 | 0 | ok |
| decomp/include/profile/ProfileStatisticsBlocks.h | - | 92 | 0 | ok |
| decomp/include/profile/ProfileTaskLeaves.h | - | 211 | 0 | ok |
| decomp/include/render/D3D9BufferViews.h | - | 87 | 0 | ok |
| decomp/include/render/D3D9Device.h | - | 167 | 0 | ok |
| decomp/include/render/D3D9EffectLeaves.h | - | 108 | 0 | ok |
| decomp/include/render/D3D9Profiler.h | - | 158 | 0 | ok |
| decomp/include/render/D3D9RecyclePoolOps.h | - | 89 | 0 | ok |
| decomp/include/render/D3D9StateAndDisplayModes.h | - | 132 | 0 | ok |
| decomp/include/render/D3D9StateCaches.h | - | 96 | 0 | ok |
| decomp/include/render/D3D9TextureAndVertexDecl.h | - | 98 | 0 | ok |
| decomp/include/render/DynamicMeshFillCallbackRef.h | - | 95 | 0 | ok |
| decomp/include/render/EnvironmentLightingState.h | - | 115 | 0 | ok |
| decomp/include/render/GraphicsGlobals.h | - | 107 | 0 | ok |
| decomp/include/render/GraphicsManagerCore.h | - | 160 | 0 | ok |
| decomp/include/render/GraphicsManagerService.h | - | 106 | 0 | ok |
| decomp/include/render/GraphicsResourceMgr.h | - | 131 | 0 | ok |
| decomp/include/render/ImposterViewport.h | - | 102 | 0 | ok |
| decomp/include/render/LodThresholdTable.h | - | 94 | 0 | ok |
| decomp/include/render/MdxnWrapper.h | - | 99 | 0 | ok |
| decomp/include/render/MeshSubmission.h | - | 104 | 0 | ok |
| decomp/include/render/PlaneSet6.h | - | 99 | 0 | ok |
| decomp/include/render/RenderD3DGeometry.h | - | 108 | 0 | ok |
| decomp/include/render/RenderD3dLeaves.h | - | 183 | 0 | ok |
| decomp/include/render/RenderFrameCounter.h | - | 93 | 0 | ok |
| decomp/include/render/RenderQueueManager.h | - | 98 | 0 | ok |
| decomp/include/render/RenderSmallLeaves.h | - | 296 | 0 | ok |
| decomp/include/render/RenderStateStack.h | - | 90 | 0 | ok |
| decomp/include/render/RenderView.h | - | 96 | 0 | ok |
| decomp/include/render/RenderViewTable.h | - | 99 | 0 | ok |
| decomp/include/render/RenderViewport.h | - | 143 | 0 | ok |
| decomp/include/render/RendererMathParams.h | - | 109 | 0 | ok |
| decomp/include/render/ResourceManagerService.h | - | 88 | 0 | ok |
| decomp/include/render/ResourceObjectPoolOwner.h | - | 95 | 0 | ok |
| decomp/include/render/ResourcePendingRefCount.h | - | 85 | 0 | ok |
| decomp/include/render/ResourceSlotNode.h | - | 99 | 0 | ok |
| decomp/include/render/SceneRenderView.h | - | 124 | 0 | ok |
| decomp/include/render/ShaderParamBlock.h | - | 97 | 0 | ok |
| decomp/include/render/ShaderParamKey.h | - | 100 | 0 | ok |
| decomp/include/render/ShiftBuildScheduler.h | - | 94 | 0 | ok |
| decomp/include/render/ShiftRenderState.h | - | 146 | 0 | ok |
| decomp/include/render/ShiftRequestManager.h | - | 95 | 0 | ok |
| decomp/include/render/ShiftSceneSnapshot.h | - | 105 | 0 | ok |
| decomp/include/render/SkidmarkRibbon.h | - | 101 | 0 | ok |
| decomp/include/render/SkyCloudsRenderer.h | - | 89 | 0 | ok |
| decomp/include/render/Vec4Ex.h | - | 92 | 0 | ok |
| decomp/include/render/ViewportAndShiftQueries.h | - | 108 | 0 | ok |
| decomp/include/replay/CollisionBodyData.h | - | 147 | 0 | ok |
| decomp/include/replay/DirectorShot.h | - | 100 | 0 | ok |
| decomp/include/replay/FilmDirectorUI.h | - | 221 | 0 | ok |
| decomp/include/replay/FixedHashMap.h | - | 100 | 0 | ok |
| decomp/include/replay/IReplayClient.h | - | 95 | 0 | ok |
| decomp/include/replay/ReplayCamera.h | - | 90 | 0 | ok |
| decomp/include/replay/ReplayCloudUploader.h | - | 84 | 0 | ok |
| decomp/include/replay/ReplayCollisionSubstruct.h | - | 108 | 0 | ok |
| decomp/include/replay/ReplayCore.h | - | 119 | 0 | ok |
| decomp/include/replay/ReplayDirectorLeaves.h | - | 249 | 0 | ok |
| decomp/include/replay/ReplayDirectorTrack.h | - | 156 | 0 | ok |
| decomp/include/replay/ReplayEventEnvelope.h | - | 99 | 0 | ok |
| decomp/include/replay/ReplayFixedPoolList.h | - | 145 | 0 | ok |
| decomp/include/replay/ReplayGameState.h | - | 238 | 0 | ok |
| decomp/include/replay/ReplayLeaves.h | - | 196 | 0 | ok |
| decomp/include/replay/ReplayPackedTypes.h | - | 95 | 0 | ok |
| decomp/include/replay/ReplaySaveBuffer.h | - | 94 | 0 | ok |
| decomp/include/replay/ReplaySpoolerSnap.h | - | 196 | 0 | ok |
| decomp/include/replay/ReplayStream.h | - | 117 | 0 | ok |
| decomp/include/replay/ReplayStreamHeader.h | - | 128 | 0 | ok |
| decomp/include/replay/ReplaySystem.h | - | 234 | 0 | ok |
| decomp/include/replay/ReplaySystemCalls.h | - | 102 | 0 | ok |
| decomp/include/replay/ReplaySystemLeaves.h | - | 278 | 0 | ok |
| decomp/include/replay/ReplayTrafficSpoolerProxy.h | - | 94 | 0 | ok |
| decomp/include/replay/ReplayUiPlayerLeaves.h | - | 106 | 0 | ok |
| decomp/include/replay/ReplayVehicle.h | - | 114 | 0 | ok |
| decomp/include/replay/ReplayVehicleEffects.h | - | 114 | 0 | ok |
| decomp/include/replay/ReplayVehicleLeaves.h | - | 116 | 0 | ok |
| decomp/include/scoring/DriftScoring.h | - | 101 | 0 | ok |
| decomp/include/scoring/EvidenceBoardPrompt.h | - | 131 | 0 | ok |
| decomp/include/scoring/EvidenceBoardSubB.h | - | 123 | 0 | ok |
| decomp/include/scoring/FlowStateHelpers.h | - | 115 | 0 | ok |
| decomp/include/scoring/FlowStatesScoring.h | - | 298 | 0 | ok |
| decomp/include/scoring/FlowStatesTail.h | - | 223 | 0 | ok |
| decomp/include/scoring/GameModeManager.h | - | 101 | 0 | ok |
| decomp/include/scoring/PlayerGamePlay.h | - | 121 | 0 | ok |
| decomp/include/scoring/ScoringProfileReplaySmallLeaves.h | - | 206 | 0 | ok |
| decomp/include/scoring/ScoringSystemStunts.h | - | 261 | 0 | ok |
| decomp/include/scoring/StatVariant.h | - | 98 | 0 | ok |
| decomp/include/ui/CallbackTrackerList.h | - | 95 | 0 | ok |
| decomp/include/ui/DebugFontManager.h | - | 113 | 0 | ok |
| decomp/include/ui/DialogStringIds.h | - | 96 | 0 | ok |
| decomp/include/ui/FixedEventQueue.h | - | 108 | 0 | ok |
| decomp/include/ui/FrontendMenuManager.h | - | 193 | 0 | ok |
| decomp/include/ui/FrontendOverlayManager.h | - | 103 | 0 | ok |
| decomp/include/ui/FrontendSingleplayerHud.h | - | 205 | 0 | ok |
| decomp/include/ui/GarageFrontend.h | - | 249 | 0 | ok |
| decomp/include/ui/GarageManager.h | - | 120 | 0 | ok |
| decomp/include/ui/GarageVehiclesScreen.h | - | 101 | 0 | ok |
| decomp/include/ui/HudMenuVars.h | - | 96 | 0 | ok |
| decomp/include/ui/HudUnlockItems.h | - | 116 | 0 | ok |
| decomp/include/ui/MenuControllerOps.h | - | 248 | 0 | ok |
| decomp/include/ui/MenuScreen.h | - | 102 | 0 | ok |
| decomp/include/ui/MmDkMath.h | - | 103 | 0 | ok |
| decomp/include/ui/MmDkMenuController.h | - | 262 | 0 | ok |
| decomp/include/ui/MmDkRenderViewport.h | - | 96 | 0 | ok |
| decomp/include/ui/MmDkResourceManager.h | - | 93 | 0 | ok |
| decomp/include/ui/MmDkUiHelpers.h | - | 117 | 0 | ok |
| decomp/include/ui/MmDkVarTable.h | - | 110 | 0 | ok |
| decomp/include/ui/MultiplayerOnlineHud.h | - | 277 | 0 | ok |
| decomp/include/ui/PauseMenuState.h | - | 85 | 0 | ok |
| decomp/include/ui/PreviewIcons.h | - | 100 | 0 | ok |
| decomp/include/ui/ProfileStatsDisplay.h | - | 101 | 0 | ok |
| decomp/include/ui/SingleplayerHudOnline.h | - | 254 | 0 | ok |
| decomp/include/ui/StringManager.h | - | 93 | 0 | ok |
| decomp/include/ui/TextureSlot.h | - | 101 | 0 | ok |
| decomp/include/ui/UiFontDialog.h | - | 243 | 0 | ok |
| decomp/include/ui/UiHudLeaves.h | - | 178 | 0 | ok |
| decomp/include/ui/UiHudLeavesW8B.h | - | 123 | 0 | ok |
| decomp/include/ui/UiScreensLeaves.h | - | 250 | 0 | ok |
| decomp/include/ui/UiTextAndAtlas.h | - | 221 | 0 | ok |
| decomp/include/ui/UiTextCopy.h | - | 96 | 0 | ok |
| decomp/include/ui/UiTextFormat.h | - | 107 | 0 | ok |
| decomp/include/ui/WorldMarkerRenderer.h | - | 153 | 0 | ok |
| decomp/include/ui/ZapVehiclePreviewInfo.h | - | 164 | 0 | ok |
| decomp/include/vehicle/ActiveVehicleListNode.h | - | 99 | 0 | ok |
| decomp/include/vehicle/BitFlags16.h | - | 96 | 0 | ok |
| decomp/include/vehicle/CharacterOccupantModelMgr.h | - | 109 | 0 | ok |
| decomp/include/vehicle/CollisionSystem.h | - | 100 | 0 | ok |
| decomp/include/vehicle/DeleteVehicleList.h | - | 128 | 0 | ok |
| decomp/include/vehicle/DrivingTrackers.h | - | 103 | 0 | ok |
| decomp/include/vehicle/DynamicVehicleActor.h | - | 121 | 0 | ok |
| decomp/include/vehicle/DynamicVehicleActorLeavesP2.h | - | 117 | 0 | ok |
| decomp/include/vehicle/FelonyAndVehicle.h | - | 164 | 0 | ok |
| decomp/include/vehicle/FelonyEventsLists.h | - | 206 | 0 | ok |
| decomp/include/vehicle/GameVehicleCore.h | - | 135 | 0 | ok |
| decomp/include/vehicle/GameVehicleExt.h | - | 190 | 0 | ok |
| decomp/include/vehicle/GameVehicleHandle.h | - | 102 | 0 | ok |
| decomp/include/vehicle/GameVehicleKinematics.h | - | 451 | 0 | ok |
| decomp/include/vehicle/GameVehicleLeaves.h | - | 104 | 0 | ok |
| decomp/include/vehicle/GameVehicleLeavesP2.h | - | 137 | 0 | ok |
| decomp/include/vehicle/GameVehicleTuningOverrides.h | - | 114 | 0 | ok |
| decomp/include/vehicle/LaneTrackData.h | - | 107 | 0 | ok |
| decomp/include/vehicle/LaneTrackDataService.h | - | 96 | 0 | ok |
| decomp/include/vehicle/LaneTrackTrajectory.h | - | 326 | 0 | ok |
| decomp/include/vehicle/PhysicsVehicleCalls.h | - | 98 | 0 | ok |
| decomp/include/vehicle/PhysicsVehicleHandle.h | - | 97 | 0 | ok |
| decomp/include/vehicle/PlayerAnalysisFelony.h | - | 212 | 1 | ok |
| decomp/include/vehicle/PodVehicleHandle.h | - | 128 | 0 | ok |
| decomp/include/vehicle/TrackedNearbyVehicleSet.h | - | 105 | 0 | ok |
| decomp/include/vehicle/TrafficAndPanelQueries.h | - | 100 | 0 | ok |
| decomp/include/vehicle/TrafficAvoidanceManager.h | - | 108 | 0 | ok |
| decomp/include/vehicle/TrafficAvoidanceMaps.h | - | 110 | 0 | ok |
| decomp/include/vehicle/TrafficEvent.h | - | 151 | 0 | ok |
| decomp/include/vehicle/TrafficEventConfig.h | - | 109 | 0 | ok |
| decomp/include/vehicle/TrafficEventSpawnerBase.h | - | 98 | 0 | ok |
| decomp/include/vehicle/TrafficEventsManager.h | - | 100 | 0 | ok |
| decomp/include/vehicle/TrafficSpooler.h | - | 177 | 0 | ok |
| decomp/include/vehicle/TrafficSpoolerLeaves.h | - | 156 | 0 | ok |
| decomp/include/vehicle/TrafficSpoolerSupport.h | - | 222 | 0 | ok |
| decomp/include/vehicle/TrailerPath.h | - | 109 | 0 | ok |
| decomp/include/vehicle/TrajectoryHandles.h | - | 96 | 0 | ok |
| decomp/include/vehicle/TrajectoryVector.h | - | 107 | 0 | ok |
| decomp/include/vehicle/Vehicle1Hop.h | - | 142 | 0 | ok |
| decomp/include/vehicle/VehicleActorsLeaves.h | - | 257 | 0 | ok |
| decomp/include/vehicle/VehicleCarrierControlProxy.h | - | 112 | 0 | ok |
| decomp/include/vehicle/VehicleCollisionConfig.h | - | 218 | 0 | ok |
| decomp/include/vehicle/VehicleCollisionEvent.h | - | 104 | 0 | ok |
| decomp/include/vehicle/VehicleContainersLeaves.h | - | 110 | 0 | ok |
| decomp/include/vehicle/VehicleControlAndCallbacks.h | - | 100 | 0 | ok |
| decomp/include/vehicle/VehicleDeformLeaves.h | - | 132 | 0 | ok |
| decomp/include/vehicle/VehicleDeformSnapshot.h | - | 148 | 0 | ok |
| decomp/include/vehicle/VehicleDeletionCallbackMap.h | - | 116 | 0 | ok |
| decomp/include/vehicle/VehicleDynamicsHandle.h | - | 126 | 0 | ok |
| decomp/include/vehicle/VehicleDynamicsLeaves.h | - | 120 | 0 | ok |
| decomp/include/vehicle/VehicleHandle.h | - | 111 | 0 | ok |
| decomp/include/vehicle/VehicleLightsComponent.h | - | 104 | 0 | ok |
| decomp/include/vehicle/VehicleLodSlot.h | - | 119 | 0 | ok |
| decomp/include/vehicle/VehicleManagerBatch3.h | - | 129 | 0 | ok |
| decomp/include/vehicle/VehicleManagerLeaves.h | - | 219 | 0 | ok |
| decomp/include/vehicle/VehiclePhysicsPartsCore.h | - | 97 | 0 | ok |
| decomp/include/vehicle/VehiclePoolRouteLeaves.h | - | 121 | 0 | ok |
| decomp/include/vehicle/VehiclePowertrain.h | - | 129 | 0 | ok |
| decomp/include/vehicle/VehicleProvider.h | - | 125 | 0 | ok |
| decomp/include/vehicle/VehiclePulseOverlayComponent.h | - | 101 | 0 | ok |
| decomp/include/vehicle/VehicleRenderAiMathLeaves.h | - | 105 | 0 | ok |
| decomp/include/vehicle/VehicleRenderDamageComponent.h | - | 109 | 0 | ok |
| decomp/include/vehicle/VehicleShadowInstance.h | - | 134 | 0 | ok |
| decomp/include/vehicle/VehicleSimAnchorHandle.h | - | 120 | 0 | ok |
| decomp/include/vehicle/VehicleSimArbiter.h | - | 280 | 0 | ok |
| decomp/include/vehicle/VehicleSmallLeaves.h | - | 114 | 0 | ok |
| decomp/include/vehicle/VehicleSpatialGrid.h | - | 153 | 0 | ok |
| decomp/include/vehicle/VehicleSpatialGridLeaves.h | - | 114 | 0 | ok |
| decomp/include/vehicle/VehicleSpecManager.h | - | 119 | 0 | ok |
| decomp/include/vehicle/VehicleSpecMathCore.h | - | 171 | 0 | ok |
| decomp/include/vehicle/VehicleSpecVsct.h | - | 125 | 0 | ok |
| decomp/include/vehicle/VehicleSwapLeaves.h | - | 115 | 0 | ok |
| decomp/include/vehicle/VehicleTrailComponent.h | - | 94 | 0 | ok |
| decomp/include/vehicle/VehicleTrailLeaves.h | - | 112 | 0 | ok |
| decomp/include/vehicle/VehicleTrajectoryBuffer.h | - | 267 | 0 | ok |
| decomp/include/vehicle/VehicleWatchSettings.h | - | 107 | 0 | ok |
| decomp/include/world/AmbienceProviders.h | - | 114 | 0 | ok |
| decomp/include/world/AnimatedPropHandle.h | - | 118 | 0 | ok |
| decomp/include/world/AnimatedPropManager.h | - | 119 | 0 | ok |
| decomp/include/world/AnodChunk.h | - | 99 | 0 | ok |
| decomp/include/world/AnodProvider.h | - | 110 | 0 | ok |
| decomp/include/world/AudioResourceInterfaces.h | - | 105 | 0 | ok |
| decomp/include/world/BallisticPropFragment.h | - | 128 | 0 | ok |
| decomp/include/world/BillProvider.h | - | 120 | 0 | ok |
| decomp/include/world/BillboardManager.h | - | 100 | 0 | ok |
| decomp/include/world/CharacterAndTerrainQueries.h | - | 137 | 0 | ok |
| decomp/include/world/CharacterEntitySpooler.h | - | 100 | 0 | ok |
| decomp/include/world/ChunkProvidersAsync.h | - | 296 | 0 | ok |
| decomp/include/world/ChunkProvidersAudio.h | - | 277 | 0 | ok |
| decomp/include/world/ChunkProvidersPropBill.h | - | 681 | 0 | ok |
| decomp/include/world/ChunkReader.h | - | 100 | 0 | ok |
| decomp/include/world/ChunkResourceInterfaces.h | - | 100 | 0 | ok |
| decomp/include/world/ChunkSpoolPool.h | - | 192 | 0 | ok |
| decomp/include/world/CreditsChunkLoader.h | - | 110 | 0 | ok |
| decomp/include/world/DynamicAtrdSpatialGrid.h | - | 107 | 0 | ok |
| decomp/include/world/FChunkRequestFlags.h | - | 99 | 0 | ok |
| decomp/include/world/HinfPropSystem.h | - | 329 | 0 | ok |
| decomp/include/world/IPropSmashCallback.h | - | 112 | 0 | ok |
| decomp/include/world/IReplayPropEventRecorder.h | - | 95 | 0 | ok |
| decomp/include/world/LevelChunkLoader.h | - | 112 | 0 | ok |
| decomp/include/world/NonTrivialPtrArg.h | - | 117 | 0 | ok |
| decomp/include/world/OrphanageAssist.h | - | 233 | 0 | ok |
| decomp/include/world/PedestrianEvalScratch.h | - | 111 | 0 | ok |
| decomp/include/world/PhysicsFragmentPool.h | - | 134 | 0 | ok |
| decomp/include/world/PhysicsWorld.h | - | 97 | 0 | ok |
| decomp/include/world/PropFragmentCommon.h | - | 103 | 0 | ok |
| decomp/include/world/PropFragmentManager.h | - | 136 | 0 | ok |
| decomp/include/world/PropMatrix.h | - | 113 | 0 | ok |
| decomp/include/world/PropProvider.h | - | 112 | 0 | ok |
| decomp/include/world/PropResource.h | - | 130 | 0 | ok |
| decomp/include/world/PropSmashContext.h | - | 109 | 0 | ok |
| decomp/include/world/PropSpawnParams.h | - | 130 | 0 | ok |
| decomp/include/world/PropTypeOverrides.h | - | 127 | 0 | ok |
| decomp/include/world/PropTypeProxyClass.h | - | 140 | 0 | ok |
| decomp/include/world/PropTypeProxyStruct.h | - | 108 | 0 | ok |
| decomp/include/world/PropVector.h | - | 108 | 0 | ok |
| decomp/include/world/RenderListSentinel.h | - | 103 | 0 | ok |
| decomp/include/world/ResourceRegistry.h | - | 132 | 0 | ok |
| decomp/include/world/ResourceRegistryLayout.h | - | 111 | 0 | ok |
| decomp/include/world/RuntimePropFragments.h | - | 254 | 0 | ok |
| decomp/include/world/RuntimePropHandle.h | - | 97 | 0 | ok |
| decomp/include/world/RuntimePropLinks.h | - | 101 | 0 | ok |
| decomp/include/world/SceneModelLeaves.h | - | 117 | 0 | ok |
| decomp/include/world/SceneResourceBase.h | - | 115 | 0 | ok |
| decomp/include/world/ShiftSceneTracking.h | - | 101 | 0 | ok |
| decomp/include/world/ShiftTerrainManager.h | - | 99 | 0 | ok |
| decomp/include/world/SkyDomeAnimatedProp.h | - | 249 | 0 | ok |
| decomp/include/world/SpatialRoadProxy.h | - | 103 | 0 | ok |
| decomp/include/world/SpolProvider.h | - | 97 | 0 | ok |
| decomp/include/world/SpoolAsyncIoJob.h | - | 123 | 0 | ok |
| decomp/include/world/SpoolCentrePos.h | - | 111 | 0 | ok |
| decomp/include/world/StaticPropInstance.h | - | 97 | 0 | ok |
| decomp/include/world/StreamingJobs.h | - | 102 | 0 | ok |
| decomp/include/world/WorldCutsceneFx1Hop.h | - | 182 | 0 | ok |
| decomp/include/world/WorldLightmap.h | - | 97 | 0 | ok |
| decomp/include/world/WorldSectorPool.h | - | 117 | 0 | ok |
| decomp/include/world/WorldSmallLeaves.h | - | 217 | 0 | ok |
| decomp/include/world/WorldStreaming.h | - | 297 | 0 | ok |
| decomp/include/zap/AbilityLeaves.h | - | 116 | 0 | ok |
| decomp/include/zap/AsymmetricFloatFilter.h | - | 154 | 0 | ok |
| decomp/include/zap/CityLockAutoPilot.h | - | 149 | 0 | ok |
| decomp/include/zap/FixedList.h | - | 101 | 0 | ok |
| decomp/include/zap/GhostCarLeaves.h | - | 123 | 0 | ok |
| decomp/include/zap/IZapTransitionTaskBase.h | - | 164 | 0 | ok |
| decomp/include/zap/IntrusiveCallbackNode.h | - | 105 | 0 | ok |
| decomp/include/zap/PlayerVehicleMgrLeaves.h | - | 113 | 0 | ok |
| decomp/include/zap/PlayerZapController.h | - | 192 | 0 | ok |
| decomp/include/zap/PlayerZapState.h | - | 117 | 0 | ok |
| decomp/include/zap/PlayerZapTransitionMgr.h | - | 118 | 0 | ok |
| decomp/include/zap/ZapAttackShield.h | - | 176 | 0 | ok |
| decomp/include/zap/ZapAutoPilot.h | - | 110 | 0 | ok |
| decomp/include/zap/ZapCallbackMgr.h | - | 127 | 0 | ok |
| decomp/include/zap/ZapCamera.h | - | 109 | 0 | ok |
| decomp/include/zap/ZapCameraCtrls.h | - | 135 | 0 | ok |
| decomp/include/zap/ZapCameraHandle.h | - | 93 | 0 | ok |
| decomp/include/zap/ZapCameraRoadBoundaryController.h | - | 98 | 0 | ok |
| decomp/include/zap/ZapCameraTargetController.h | - | 113 | 0 | ok |
| decomp/include/zap/ZapComponentBase.h | - | 116 | 0 | ok |
| decomp/include/zap/ZapControllerBandLeaves.h | - | 241 | 0 | ok |
| decomp/include/zap/ZapControllerLeaves.h | - | 123 | 0 | ok |
| decomp/include/zap/ZapCore.h | - | 199 | 0 | ok |
| decomp/include/zap/ZapCoreExtended.h | - | 279 | 0 | ok |
| decomp/include/zap/ZapCutsceneStateSnapshot.h | - | 156 | 0 | ok |
| decomp/include/zap/ZapEventDispatcher.h | - | 105 | 0 | ok |
| decomp/include/zap/ZapEventsTasks.h | - | 140 | 0 | ok |
| decomp/include/zap/ZapFacadeLeaves.h | - | 131 | 0 | ok |
| decomp/include/zap/ZapGameplay1Hop.h | - | 147 | 0 | ok |
| decomp/include/zap/ZapHelperTypes.h | - | 105 | 0 | ok |
| decomp/include/zap/ZapInputController.h | - | 123 | 0 | ok |
| decomp/include/zap/ZapLevel.h | - | 115 | 0 | ok |
| decomp/include/zap/ZapLevelConstants.h | - | 105 | 0 | ok |
| decomp/include/zap/ZapLevelSettings.h | - | 102 | 0 | ok |
| decomp/include/zap/ZapListsSettings.h | - | 150 | 0 | ok |
| decomp/include/zap/ZapMathSettingsLeaves.h | - | 213 | 0 | ok |
| decomp/include/zap/ZapSelectorSpawn.h | - | 195 | 0 | ok |
| decomp/include/zap/ZapSettings.h | - | 138 | 0 | ok |
| decomp/include/zap/ZapShieldZoneMgr.h | - | 157 | 0 | ok |
| decomp/include/zap/ZapState.h | - | 201 | 0 | ok |
| decomp/include/zap/ZapTimeController.h | - | 139 | 0 | ok |
| decomp/include/zap/ZapTransitionEnterL0.h | - | 289 | 0 | ok |
| decomp/include/zap/ZapVec4Helpers.h | - | 111 | 0 | ok |
| decomp/include/zap/ZapVehicleDeletionListener.h | - | 111 | 0 | ok |
| decomp/include/zap/ZapVehicleListMgr.h | - | 135 | 0 | ok |
| decomp/include/zap/ZapVehiclePool.h | - | 113 | 0 | ok |
| decomp/include/zap/ZapVisualComponent.h | - | 121 | 0 | ok |
| decomp/include/zap/ZapVisualController.h | - | 150 | 0 | ok |
| decomp/src/ai/ai_path_manager_stuck.cpp | 788 | 741 | 0 | ok |
| decomp/src/ai/ai_small_leaves.cpp | 327 | 328 | 0 | ok |
| decomp/src/ai/ai_vehicle_pathfinder.cpp | 822 | 742 | 0 | ok |
| decomp/src/ai/ai_vehicle_traffic_leaves.cpp | 164 | 139 | 0 | ok |
| decomp/src/audio/audio_manager.cpp | 254 | 202 | 0 | ok |
| decomp/src/audio/audio_small_leaves.cpp | 717 | 536 | 0 | ok |
| decomp/src/audio/audio_subsystems.cpp | 324 | 297 | 0 | ok |
| decomp/src/audio/commentary_event_accessors.cpp | 232 | 270 | 0 | ok |
| decomp/src/audio/commentary_liab_leaves.cpp | 238 | 224 | 0 | ok |
| decomp/src/audio/commentary_manager_core.cpp | 281 | 377 | 0 | ok |
| decomp/src/audio/dialogs_leaderboard_oneshot.cpp | 302 | 350 | 0 | ok |
| decomp/src/audio/particle_sound_median.cpp | 289 | 263 | 0 | ok |
| decomp/src/audio/sim120hz_audio_bridge.cpp | 899 | 841 | 0 | ok |
| decomp/src/audio/speech_particle_commentary.cpp | 554 | 341 | 1 | ok |
| decomp/src/camera/camera.cpp | 310 | 269 | 0 | ok |
| decomp/src/camera/camera_controller_scene.cpp | 170 | 161 | 0 | ok |
| decomp/src/camera/camera_scene_cross_tu.cpp | 140 | 135 | 0 | ok |
| decomp/src/camera/camera_system.cpp | 167 | 156 | 0 | ok |
| decomp/src/citylock/citylock_active_barrier.cpp | 203 | 231 | 0 | ok |
| decomp/src/citylock/citylock_barrier_builder.cpp | 216 | 194 | 0 | ok |
| decomp/src/citylock/citylock_barriers.cpp | 424 | 363 | 0 | ok |
| decomp/src/citylock/route_arrow_array.cpp | 193 | 187 | 0 | ok |
| decomp/src/citylock/route_arrows_tracking.cpp | 282 | 280 | 0 | ok |
| decomp/src/cockpit/cockpit_occupant.cpp | 234 | 204 | 0 | ok |
| decomp/src/cockpit/pedestrian_accessories.cpp | 129 | 133 | 0 | ok |
| decomp/src/common/chunk_rng_str_leaves.cpp | 139 | 201 | 0 | ok |
| decomp/src/common/chunk_str_math_leaves.cpp | 282 | 262 | 0 | ok |
| decomp/src/common/core_flow_cutscene_leaves.cpp | 221 | 267 | 0 | ok |
| decomp/src/common/core_math_1hop.cpp | 188 | 142 | 0 | ok |
| decomp/src/common/core_math_band_leaves.cpp | 173 | 147 | 0 | ok |
| decomp/src/common/core_math_leaves.cpp | 294 | 288 | 0 | ok |
| decomp/src/common/core_utils_leaves.cpp | 370 | 326 | 0 | ok |
| decomp/src/common/input_factory_leaves.cpp | 194 | 173 | 0 | ok |
| decomp/src/common/lua_cb_race_infra_leaves.cpp | 164 | 145 | 0 | ok |
| decomp/src/common/mat4_identity_leaf.cpp | 109 | 182 | 0 | ok |
| decomp/src/common/misc_high_fanin_leaves.cpp | 271 | 278 | 0 | ok |
| decomp/src/common/non_icf_stubs_leaves.cpp | 253 | 273 | 0 | ok |
| decomp/src/common/vcall_two_hop_leaves.cpp | 136 | 126 | 0 | ok |
| decomp/src/common/zlib_core_leaves.cpp | 172 | 146 | 0 | ok |
| decomp/src/core/calibration_core.cpp | 282 | 213 | 0 | ok |
| decomp/src/core/core_input_scheduler_leaves.cpp | 175 | 155 | 0 | ok |
| decomp/src/core/engine_service_trivial_dtors.cpp | 1044 | 936 | 0 | ok |
| decomp/src/core/file_layer_io.cpp | 216 | 240 | 0 | ok |
| decomp/src/core/gear_core.cpp | 208 | 181 | 0 | ok |
| decomp/src/core/vehicle_shadow_engine_slots.cpp | 1116 | 1030 | 0 | ok |
| decomp/src/cutscene/cutscene_director_audio.cpp | 295 | 295 | 0 | ok |
| decomp/src/cutscene/cutscene_track_core.cpp | 297 | 266 | 0 | ok |
| decomp/src/cutscene/cutscene_track_types.cpp | 307 | 309 | 0 | ok |
| decomp/src/fx/dynamic_light_pool.cpp | 256 | 339 | 0 | ok |
| decomp/src/fx/particle_explosions.cpp | 434 | 325 | 0 | ok |
| decomp/src/fx/shift_input_particle_leaves.cpp | 195 | 226 | 0 | ok |
| decomp/src/lua/lua_host.cpp | 244 | 192 | 3 | ok |
| decomp/src/lua/lua_markers_props.cpp | 226 | 199 | 0 | ok |
| decomp/src/lua/lua_modules_felony_shop.cpp | 278 | 193 | 0 | ok |
| decomp/src/lua/lua_race_atlas_modules.cpp | 306 | 282 | 0 | ok |
| decomp/src/lua/lua_spawn_routes_modules.cpp | 355 | 349 | 0 | ok |
| decomp/src/lua/lua_spool_props_modules.cpp | 234 | 222 | 1 | ok |
| decomp/src/minimap/minimap_citylock_zap_small_leaves.cpp | 133 | 134 | 0 | ok |
| decomp/src/minimap/minimap_marker_manager.cpp | 270 | 243 | 0 | ok |
| decomp/src/minimap/minimap_mspace.cpp | 299 | 338 | 0 | ok |
| decomp/src/minimap/pip_civilian_traffic.cpp | 365 | 364 | 0 | ok |
| decomp/src/minimap/traffic_lane_movie.cpp | 436 | 248 | 0 | ok |
| decomp/src/minimap/traffic_lane_reset.cpp | 271 | 231 | 0 | ok |
| decomp/src/minimap/traffic_road_selector.cpp | 421 | 387 | 0 | ok |
| decomp/src/network/async_net_ui_replay_1hop.cpp | 138 | 131 | 0 | ok |
| decomp/src/network/mood_loading_online_error.cpp | 759 | 737 | 0 | ok |
| decomp/src/network/network_event_sno.cpp | 272 | 225 | 0 | ok |
| decomp/src/network/network_small_leaves.cpp | 162 | 153 | 0 | ok |
| decomp/src/network/online_session_base.cpp | 284 | 335 | 0 | ok |
| decomp/src/network/orbit_string_online_access.cpp | 407 | 327 | 0 | ok |
| decomp/src/network/party_bus_manager.cpp | 160 | 181 | 0 | ok |
| decomp/src/network/sno_snv_managers.cpp | 223 | 197 | 0 | ok |
| decomp/src/network/snv_mgr_leaves.cpp | 156 | 139 | 0 | ok |
| decomp/src/network/snv_vehicle.cpp | 162 | 135 | 0 | ok |
| decomp/src/network/traffic_event_ids.cpp | 179 | 143 | 0 | ok |
| decomp/src/profile/input_control_sets.cpp | 212 | 170 | 2 | ok |
| decomp/src/profile/profile_device_task.cpp | 457 | 465 | 0 | ok |
| decomp/src/profile/profile_ext.cpp | 945 | 751 | 2 | ok |
| decomp/src/profile/profile_manager.cpp | 552 | 534 | 0 | ok |
| decomp/src/profile/profile_task_leaves.cpp | 226 | 231 | 0 | ok |
| decomp/src/render/d3d9_primitive_type.cpp | 128 | 151 | 0 | ok |
| decomp/src/render/d3d9_profiler.cpp | 152 | 129 | 0 | ok |
| decomp/src/render/d3d9_recycle_pool_ops.cpp | 176 | 239 | 0 | ok |
| decomp/src/render/d3d9_state_and_display_modes.cpp | 247 | 291 | 0 | ok |
| decomp/src/render/d3d9_texture_and_vertex_decl.cpp | 131 | 122 | 0 | ok |
| decomp/src/render/graphics_manager_core.cpp | 318 | 284 | 0 | ok |
| decomp/src/render/graphics_resource_mgr.cpp | 312 | 271 | 0 | ok |
| decomp/src/render/render_d3d_leaves.cpp | 239 | 267 | 0 | ok |
| decomp/src/render/render_small_leaves.cpp | 282 | 291 | 0 | ok |
| decomp/src/render/renderer_math_params.cpp | 219 | 194 | 0 | ok |
| decomp/src/render/scene_render_view.cpp | 213 | 193 | 0 | ok |
| decomp/src/replay/film_director_ui.cpp | 251 | 291 | 0 | ok |
| decomp/src/replay/replay_core.cpp | 129 | 187 | 0 | ok |
| decomp/src/replay/replay_director_leaves.cpp | 305 | 300 | 0 | ok |
| decomp/src/replay/replay_game_state.cpp | 264 | 317 | 0 | ok |
| decomp/src/replay/replay_gameplay_leaves.cpp | 272 | 245 | 0 | ok |
| decomp/src/replay/replay_spooler_snap.cpp | 305 | 201 | 0 | ok |
| decomp/src/replay/replay_stream.cpp | 163 | 159 | 0 | ok |
| decomp/src/replay/replay_system.cpp | 216 | 237 | 0 | ok |
| decomp/src/replay/replay_system_leaves.cpp | 255 | 264 | 0 | ok |
| decomp/src/replay/replay_ui_player_leaves.cpp | 148 | 129 | 0 | ok |
| decomp/src/replay/replay_vehicle.cpp | 177 | 160 | 0 | ok |
| decomp/src/replay/replay_vehicle_leaves.cpp | 149 | 162 | 0 | ok |
| decomp/src/scoring/flow_states_scoring.cpp | 416 | 330 | 0 | ok |
| decomp/src/scoring/flow_states_tail.cpp | 307 | 229 | 0 | ok |
| decomp/src/scoring/player_gameplay.cpp | 181 | 158 | 0 | ok |
| decomp/src/scoring/scoring_profile_replay_small_leaves.cpp | 184 | 316 | 0 | ok |
| decomp/src/ui/frontend_singleplayer_hud.cpp | 273 | 258 | 0 | ok |
| decomp/src/ui/garage_frontend.cpp | 381 | 282 | 0 | ok |
| decomp/src/ui/menu_controller_ops.cpp | 282 | 255 | 0 | ok |
| decomp/src/ui/mmdk_math.cpp | 274 | 203 | 0 | ok |
| decomp/src/ui/mmdk_menu_controller.cpp | 414 | 260 | 0 | ok |
| decomp/src/ui/mmdk_ui_helpers.cpp | 147 | 138 | 0 | ok |
| decomp/src/ui/multiplayer_online_hud.cpp | 289 | 265 | 0 | ok |
| decomp/src/ui/singleplayer_hud_online.cpp | 348 | 286 | 0 | ok |
| decomp/src/ui/ui_font_dialog.cpp | 315 | 321 | 0 | ok |
| decomp/src/ui/ui_hud_leaves.cpp | 240 | 222 | 0 | ok |
| decomp/src/ui/ui_hud_leaves_w8b.cpp | 123 | 119 | 0 | ok |
| decomp/src/ui/ui_screens_leaves.cpp | 295 | 325 | 0 | ok |
| decomp/src/ui/ui_text_and_atlas.cpp | 275 | 268 | 0 | ok |
| decomp/src/vehicle/dynamic_vehicle_actor_leaves_p2.cpp | 259 | 232 | 0 | ok |
| decomp/src/vehicle/felony_events_lists.cpp | 262 | 343 | 0 | ok |
| decomp/src/vehicle/felony_vehicle_core.cpp | 255 | 187 | 0 | ok |
| decomp/src/vehicle/game_vehicle_core.cpp | 207 | 157 | 0 | ok |
| decomp/src/vehicle/game_vehicle_ext.cpp | 264 | 199 | 0 | ok |
| decomp/src/vehicle/game_vehicle_kinematics.cpp | 448 | 413 | 0 | ok |
| decomp/src/vehicle/game_vehicle_leaves.cpp | 128 | 127 | 0 | ok |
| decomp/src/vehicle/game_vehicle_leaves_p2.cpp | 283 | 182 | 0 | ok |
| decomp/src/vehicle/lane_track_trajectory.cpp | 472 | 431 | 0 | ok |
| decomp/src/vehicle/lane_track_trajectory_entries.cpp | 352 | 338 | 0 | ok |
| decomp/src/vehicle/player_analysis_felony.cpp | 331 | 287 | 1 | ok |
| decomp/src/vehicle/traffic_spooler_leaves.cpp | 252 | 272 | 0 | ok |
| decomp/src/vehicle/vehicle_1hop.cpp | 172 | 163 | 0 | ok |
| decomp/src/vehicle/vehicle_actors_leaves.cpp | 274 | 276 | 0 | ok |
| decomp/src/vehicle/vehicle_containers_leaves.cpp | 298 | 269 | 0 | ok |
| decomp/src/vehicle/vehicle_manager_batch3.cpp | 176 | 145 | 0 | ok |
| decomp/src/vehicle/vehicle_manager_leaves.cpp | 267 | 245 | 0 | ok |
| decomp/src/vehicle/vehicle_pool_route_leaves.cpp | 166 | 151 | 0 | ok |
| decomp/src/vehicle/vehicle_sim_anchor_getters.cpp | 322 | 303 | 0 | ok |
| decomp/src/vehicle/vehicle_sim_arbiter.cpp | 370 | 350 | 0 | ok |
| decomp/src/vehicle/vehicle_small_leaves.cpp | 269 | 212 | 0 | ok |
| decomp/src/vehicle/vehicle_spatial_grid_leaves.cpp | 232 | 181 | 0 | ok |
| decomp/src/vehicle/vehicle_spec_vsct.cpp | 215 | 204 | 0 | ok |
| decomp/src/vehicle/vehicle_swap_leaves.cpp | 163 | 161 | 0 | ok |
| decomp/src/world/assist_manager_ctor.cpp | 241 | 242 | 0 | ok |
| decomp/src/world/atrd_record.cpp | 319 | 227 | 0 | ok |
| decomp/src/world/chunk_providers_async.cpp | 319 | 290 | 0 | ok |
| decomp/src/world/chunk_providers_audio.cpp | 356 | 354 | 0 | ok |
| decomp/src/world/chunk_providers_prop_bill.cpp | 819 | 754 | 0 | ok |
| decomp/src/world/chunk_spool_pool.cpp | 201 | 214 | 0 | ok |
| decomp/src/world/hinf_prop_system.cpp | 311 | 272 | 0 | ok |
| decomp/src/world/orphanage_assist.cpp | 314 | 272 | 0 | ok |
| decomp/src/world/runtime_prop_fragments.cpp | 324 | 284 | 0 | ok |
| decomp/src/world/skydome_animated_prop.cpp | 289 | 302 | 0 | ok |
| decomp/src/world/speech_chunk_data.cpp | 307 | 302 | 0 | ok |
| decomp/src/world/spool_package_capacity.cpp | 207 | 221 | 0 | ok |
| decomp/src/world/world_cutscene_fx_1hop.cpp | 167 | 136 | 0 | ok |
| decomp/src/world/world_small_leaves.cpp | 305 | 230 | 0 | ok |
| decomp/src/world/world_streaming.cpp | 535 | 521 | 0 | ok |
| decomp/src/zap/ability_leaves.cpp | 141 | 123 | 0 | ok |
| decomp/src/zap/citylock_autopilot.cpp | 177 | 184 | 0 | ok |
| decomp/src/zap/ghost_car_leaves.cpp | 151 | 285 | 0 | ok |
| decomp/src/zap/player_vehicle_mgr_leaves.cpp | 137 | 114 | 0 | ok |
| decomp/src/zap/player_zap_controller.cpp | 184 | 175 | 0 | ok |
| decomp/src/zap/zap_attack_shield.cpp | 163 | 225 | 0 | ok |
| decomp/src/zap/zap_camera_ctrls.cpp | 314 | 233 | 0 | ok |
| decomp/src/zap/zap_controller_band_leaves.cpp | 179 | 166 | 0 | ok |
| decomp/src/zap/zap_core.cpp | 167 | 151 | 0 | ok |
| decomp/src/zap/zap_core_extended.cpp | 270 | 234 | 0 | ok |
| decomp/src/zap/zap_events_tasks.cpp | 163 | 264 | 0 | ok |
| decomp/src/zap/zap_facade_leaves.cpp | 143 | 193 | 0 | ok |
| decomp/src/zap/zap_gameplay_1hop.cpp | 158 | 151 | 0 | ok |
| decomp/src/zap/zap_input_controller.cpp | 153 | 152 | 0 | ok |
| decomp/src/zap/zap_lists_settings.cpp | 174 | 147 | 0 | ok |
| decomp/src/zap/zap_math_settings_leaves.cpp | 155 | 167 | 0 | ok |
| decomp/src/zap/zap_selector_spawn.cpp | 179 | 174 | 0 | ok |
| decomp/src/zap/zap_state.cpp | 152 | 158 | 0 | ok |
| decomp/src/zap/zap_transition_enter_l0.cpp | 336 | 274 | 0 | ok |
| decomp/src/zap/zap_transition_tasks_l5.cpp | 171 | 149 | 0 | ok |
| decomp/src/zap/zap_visual_controller.cpp | 175 | 143 | 0 | ok |

- decomp/include/vehicle/PlayerAnalysisFelony.h — decomp/include/vehicle/PlayerAnalysisFelony.h(371) C4584 'AbandonedVehicles' : base-class 'IActiveLifeBehaviour' is already a base-class of 'IVehicleDeletionListener'
- decomp/src/audio/speech_particle_commentary.cpp — decomp/src/audio/speech_particle_commentary.cpp(130) C4996 'sscanf': This function or variable may be unsafe. Consider using sscanf_s instead. To disable deprecation, use _CRT_SECURE_NO_WARNINGS. See online help for details.
- decomp/src/lua/lua_host.cpp — decomp/src/lua/lua_host.cpp(82) C4996 'fopen': This function or variable may be unsafe. Consider using fopen_s instead. To disable deprecation, use _CRT_SECURE_NO_WARNINGS. See online help for details.
- decomp/src/lua/lua_host.cpp — decomp/src/lua/lua_host.cpp(254) C4996 'sscanf': This function or variable may be unsafe. Consider using sscanf_s instead. To disable deprecation, use _CRT_SECURE_NO_WARNINGS. See online help for details.
- decomp/src/lua/lua_host.cpp — decomp/src/lua/lua_host.cpp(312) C4996 'strcpy': This function or variable may be unsafe. Consider using strcpy_s instead. To disable deprecation, use _CRT_SECURE_NO_WARNINGS. See online help for details.
- decomp/src/lua/lua_spool_props_modules.cpp — decomp/src/lua/lua_spool_props_modules.cpp(92) C4996 'sscanf': This function or variable may be unsafe. Consider using sscanf_s instead. To disable deprecation, use _CRT_SECURE_NO_WARNINGS. See online help for details.
- decomp/src/profile/input_control_sets.cpp — decomp/src/profile/input_control_sets.cpp(520) C4996 'fopen': This function or variable may be unsafe. Consider using fopen_s instead. To disable deprecation, use _CRT_SECURE_NO_WARNINGS. See online help for details.
- decomp/src/profile/input_control_sets.cpp — decomp/src/profile/input_control_sets.cpp(549) C4996 'fopen': This function or variable may be unsafe. Consider using fopen_s instead. To disable deprecation, use _CRT_SECURE_NO_WARNINGS. See online help for details.
- decomp/src/profile/profile_ext.cpp — decomp/src/profile/profile_ext.cpp(36) C4996 'sprintf': This function or variable may be unsafe. Consider using sprintf_s instead. To disable deprecation, use _CRT_SECURE_NO_WARNINGS. See online help for details.
- decomp/src/profile/profile_ext.cpp — decomp/src/profile/profile_ext.cpp(132) C4996 'sprintf': This function or variable may be unsafe. Consider using sprintf_s instead. To disable deprecation, use _CRT_SECURE_NO_WARNINGS. See online help for details.
- decomp/src/vehicle/player_analysis_felony.cpp — decomp/include/vehicle/PlayerAnalysisFelony.h(371) C4584 'AbandonedVehicles' : base-class 'IActiveLifeBehaviour' is already a base-class of 'IVehicleDeletionListener'

## Unresolved externals

See report.json for reference sites, matched providers, and full object inventories.

### import (273)

- `??0AnimNameHash@@QAE@PBD@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BC9380 AnimEventKey_InitFromString
- `??0LaneTrackWorkerThread@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00922D10 ??0LaneTrackWorkerThread@@QAE@XZ
- `??0MmDkCLocalize@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADBF20 MmDkCLocalize_Construct
- `??0MmDkCResCamera3D@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADFD20 MmDkCResCamera3D_Construct
- `??0MmDkCResCamera@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADF940 MmDkCResCamera_Construct
- `??0MmDkCResData@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADFF60 MmDkCResData_Construct
- `??0MmDkCResLight3D@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADFBF0 MmDkCResLight3D_Construct
- `??0MmDkCResLines@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADCD40 MmDkCResLines_Construct
- `??0MmDkCResMaterial@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADFE50 MmDkCResMaterial_Construct
- `??0MmDkCResMesh2D@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADC5A0 MmDkCResMesh2D_Construct
- `??0MmDkCResMesh3D@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADC370 MmDkCResMesh3D_Construct
- `??0MmDkCResRenderTarget@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADFAE0 MmDkCResRenderTarget_Construct
- `??0MmDkCResSound@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADC9E0 MmDkCResSound_Construct
- `??0MmDkCResSpecialTexture@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADF460 MmDkCResSpecialTexture_Construct
- `??0MmDkCResSprite@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AD8430 MmDkCResSprite_Construct
- `??0MmDkCResStillImage@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADF010 MmDkCResStillImage_Construct
- `??0MmDkCResText@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADC110 MmDkCResText_Construct
- `??0MmDkCResVideo@@QAE@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADF5A0 MmDkCResVideo_Construct
- `??0MmDkFontData@@QAE@XZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00ACDFB0 MmDkFontData_Construct
- `??0MmDkIResBase@@QAE@PAX@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00AD60B0 MmDkIResBase_Construct
- `??0OnlineInviteSessionDesc@@QAE@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner external) 0x00957630 ??0OnlineInviteSessionDesc@@QAE@XZ
- `??1HermesSessionSubObj@@QAE@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner external) 0x00957670 ??1OnlineInviteSessionDesc@@QAE@XZ
- `??1LaneTrackWorkerThread@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00922DB0 ??1LaneTrackWorkerThread@@QAE@XZ
- `??1MmDkFontData@@QAE@XZ` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner external) 0x00ACE0A0 MmDkFontData_Destruct
- `??1MmDkIResBase@@UAE@XZ` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner external) 0x00AD61A0 MmDkIResBase_Destruct
- `??1MmDk_ITexture@@UAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner external) 0x00AC6290 MmDk_ITexture_Destruct
- `??1OnlineInviteSessionDesc@@QAE@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner external) 0x00957670 ??1OnlineInviteSessionDesc@@QAE@XZ
- `??4OnlineInviteSessionDesc@@QAEAAU0@ABU0@@Z` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner external) 0x009577C0 ??4OnlineInviteSessionDesc@@QAEAAU0@ABU0@@Z
- `?AK_SoundEngine_GetIDFromString@@YAIPBD@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C52670 AK::SoundEngine::GetIDFromString_00C52670
- `?AK_SoundEngine_LoadBank@@YAHIPAX0H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C51E70 AK::SoundEngine::LoadBank_00C51E70
- `?AK_SoundEngine_UnloadBank@@YAHIPAX0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C51FD0 AK::SoundEngine::UnloadBank_00C51FD0
- `?Acquire@AsyncTaskManager@@QAEPAVAsyncTaskGroup@@PAPAV2@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BC8BF0 AsyncTaskGroup_Acquire
- `?AudioVoiceStream_SetCallbacks@@YAXPAX00@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00CCF3A0 AudioVoiceStream_SetCallbacks
- `?CancelEventCallbackCookie@SoundEngine@AK@@YAXPAX@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C51860 AK::SoundEngine::CancelEventCallbackCookie
- `?ClearPreparedEvents@SoundEngine@AK@@YAHXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C52140 AK::SoundEngine::ClearPreparedEvents
- `?Destroy@AsyncTaskGroup@@QAEXXZ` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BC8850 AsyncTaskGroup_Destroy
- `?Destruct@AsyncTaskGroup@@QAEXXZ` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BC8850 AsyncTaskGroup_Destroy
- `?Dispatch@AsyncTaskGroup@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BC88D0
- `?FindList@MmDkPage@@QAEPAXPBDH@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00ABF910 MmDkPage_FindList
- `?FindObject@MmDkPage@@QAEPAVMmDkObject@@PBDH@Z` (relocation, partial, single observed target, 9/10 sites with targets, estimated owner external) 0x00ABED70 MmDk_Page_FindObject
- `?FindObject@MmDkPage@@QAEPAXPBDH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ABED70 MmDk_Page_FindObject
- `?FindPage@MmDkMenu@@QAEPAVMmDkPage@@PBD@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner external) 0x00AB83C0 MmDk_Menu_FindPage
- `?FindTimeline@MmDkTimelineManager@@QAEPAXPBD@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AD3090 MmDkTimelineManager_FindTimeline
- `?FindVariable@MmDkVarStore@@QAEPAHPBDH@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner external) 0x00ACBE20 MmDk_Menu_FindVariable
- `?GameAllocator_Allocate@@YAPAXI@Z` (relocation, partial, single observed target, 12/17 sites with targets, estimated owner external) 0x00C28780 Game_OperatorNew
- `?GameAllocator_Free@@YAXPAX@Z` (relocation, partial, single observed target, 120/140 sites with targets, estimated owner external) 0x00C2875A GameAllocator_Free
- `?Gear_GearDefaultAllocator_Dtor@@YIXPAVGearDefaultAllocator@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00CF5DA0 Gear_GearDefaultAllocator_Dtor
- `?Gear_GearFileOwnerA_Dtor@@YIXPAVGearFileOwnerA@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00CFB730 Gear_GearFileOwnerA_Dtor
- `?Gear_GearObject004010D0_Dtor@@YIXPAVGearObject004010D0@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00CF6D20 Gear_GearObject004010D0_Dtor
- `?Gear_GearObject00401130_Dtor@@YIXPAVGearObject00401130@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00CF6B70 Gear_GearObject00401130_Dtor
- `?Gear_GearObject004012E0_Dtor@@YIXPAVGearObject004012E0@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00CF62D0 Gear_GearObject004012E0_Dtor
- `?Gear_GearObject00401360_Dtor@@YIXPAVGearObject00401360@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00CEE8C0 Gear_GearObject00401360_Dtor
- `?Gear_GearThreadDerived_Dtor@@YIXPAVGearThreadDerived@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00CF8730 Gear_GearThreadDerived_Dtor
- `?Gebi_PostLoadNotify@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD75F0 Gebi_PostLoadNotify
- `?Gepm_ParsePayload@@YAPAXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD6490 Gepm_ParsePayload
- `?GetFirstChild@MmDkObject@@QAEPAV1@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ABE040 MmDkObject_GetFirstChild
- `?GetIDFromString@SoundEngine@AK@@YAIPBD@Z` (relocation, complete, single target, 8/8 sites with targets, estimated owner external) 0x00C52670 AK::SoundEngine::GetIDFromString_00C52670
- `?GetInstance@QuazalLanManager@@SAPAV1@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00959720 Hermes_GetLANService
- `?GetMainContext@MmDkMenu@@QAEPAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AB5E00 MmDkMenu_GetMainContext
- `?GetMaxLength@MmDkCResText@@QAEHXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00ADC2A0 MmDkCResText_GetMaxLength
- `?GetNextSibling@MmDkObject@@QAEPAV1@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ABE3B0 MmDkObject_GetNextSibling
- `?GetProperty@MmDkObject@@QAEXPAX0PBX@Z` (relocation, complete, single target, 7/7 sites with targets, estimated owner external) 0x00AB2BC0 MmDkObject_GetProperty
- `?GetScriptState@MmDkMenu@@QAEPAUMmDkMenuScriptState@@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner external) 0x00AB5E20 MmDkMenu_GetScriptState
- `?GetSlot@MmDkVarTableOverflow@@QAEPAXH@Z` (relocation, partial, single observed target, 3/5 sites with targets, estimated owner external) 0x00AD7D10 MmDkVarTableOverflow_GetSlot
- `?GetState@MmDkAnimation@@QAEHXZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00AD2EB0 MmDkAnimation_GetState
- `?GetTextureSlot@MmDkCResSprite@@QAEPAVTextureSlot@@XZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00ADA7F0 MmDk_CResSprite_GetTextureSlot
- `?GetTextureSlot@SpriteRes@@QAEPAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ADA7F0 MmDk_CResSprite_GetTextureSlot
- `?GetTimelineState@MmDkTimelineController@@QAEXPAFPBDHHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AE2960 MmDkTimelineController_GetTimelineState
- `?GetUserData@MmDkPage@@QAEPAVMenuScreen@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ABDFE0 MmDkPage_GetUserData
- `?GotoPage@MmDkMenu@@QAEXPBD@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00AB4FE0 MmDkMenu_GotoPage
- `?HasTimeline@MmDkTimelineController@@QAEHPBD@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AE28A0 MmDkTimelineController_HasTimeline
- `?Hermes_GetLANService@@YAPAVHermesLANService@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00959720 Hermes_GetLANService
- `?Hermes_SetAllocators@@YAXP6APAXI@ZP6APAXPAXI@ZP6AX1@Z@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00958480 Hermes_SetAllocators
- `?Init@ZapComponentBase@@UAEXPAVPlayerZapController@@@Z` (unique_name_candidate, 0/7 sites with targets, estimated owner unknown) 0x009275C0 ZapComponentBase_Init
- `?InitFromString@AnimEventKey@@QAEXPBD@Z` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BC9380 AnimEventKey_InitFromString
- `?IsLANMode@HermesLANService@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x009580A0 HermesLANService_IsLANMode
- `?IsLanActive@QuazalLanManager@@QAEEXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x009580A0 HermesLANService_IsLANMode
- `?IsOfflineMode@OnlineSessionService@@QAEEXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00B8A720 OnlineSessionService_IsOfflineMode
- `?IsSessionHost@QuazalSessionHostCheck@@SAEXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x009402B0 QuazalSessionHostCheck_IsSessionHost
- `?Jnr_ParsePayload@@YAPAXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD6480 Jnr_ParsePayload
- `?JumpToScreen@MmDkMenu@@QAEXPBD@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AB4FE0 MmDkMenu_GotoPage
- `?LoadBank@SoundEngine@AK@@YAHPBXIP6AXIHHPAX@Z1AAI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C51ED0 AK::SoundEngine::LoadBank_00C51ED0
- `?Lock@QuazalMutex@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x0095EBB0 QuazalMutex_Lock
- `?LuaUpdateHook_Step@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x006093B0
- `?MarkDirty@MmDkCResText@@QAEXHH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00AD6310 MmDkCResText_MarkDirty
- `?MmDk_GetSecondaryContext2@@YAPAVMmDkSecondaryContext@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AD7230 MmDk_GetSecondaryContext2
- `?MmDk_LoadMenuFromMemory@@YAXPAXPAPAUMmDkLoadResult@@HH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AE38F0 MmDk_LoadMenuFromMemory
- `?MmDk_SetSecondaryContext2@@YAXPAVMmDkSecondaryContext@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AD7220 MmDk_SetSecondaryContext2
- `?Orbit_Alloc@@YAPAXI@Z` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner external) 0x00C27A03 CRT_OperatorNewArray
- `?Orbit_Free@@YAXPAX@Z` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner external) 0x00C296F2 CRT_OperatorDeleteArray
- `?Orbit_StrLenAnsi@@YAHPBD@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00B89B50 Orbit_StrLenAnsi
- `?Orbit_StrLenWide@@YAHPBG@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00B89BA0 Orbit_StrLenWide
- `?Orbit_ThrowOutOfRange@@YAXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00B89C80 Orbit_ThrowOutOfRange
- `?PhysicsBody_Destroy@@YAXPAX@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BCFBE0 PhysicsBody_Destroy
- `?PhysicsBody_GetAngularVelocity@@YA?AUVec4fArr@@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD0A50 PhysicsBody_GetAngularVelocity
- `?PhysicsBody_GetLinearVelocity@@YA?AUVec4fArr@@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BCFCC0 PhysicsBody_GetLinearVelocity
- `?PhysicsBody_GetMotionState@@YAEPAX@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BCFE50
- `?PhysicsBody_GetTransform@@YA?AUMat44fEx@@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BCFC90
- `?PhysicsBody_GetTransformOut@@YAPAUMat44fEx@@PAU1@PAX@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BCFC90
- `?PhysicsBody_SetTransform@@YAXPAXPBUMat44fEx@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD0AD0 PhysicsBody_SetTransform
- `?PhysicsConstraint_Destroy@@YAXPAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BE89B0 PhysicsConstraint_Destroy
- `?PhysicsConstraint_SetAngular@@YAXPAXMH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BE8D40 PhysicsConstraint_SetAngular
- `?PhysicsConstraint_SetLimitA@@YAXPAXMMH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BE6D20 PhysicsConstraint_SetLimitA
- `?PhysicsConstraint_SetLimitB@@YAXPAXMMH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BE6E70 PhysicsConstraint_SetLimitB
- `?PhysicsJnr_GetSectorId@@YAHPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD5930 PhysicsJnr_GetSectorId
- `?PhysicsWall_DestroyBody@@YAXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BCFBE0 PhysicsBody_Destroy
- `?PhysicsWall_InitInlineStorage@@YAXPAXI@Z` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD20B0 PhysicsWall_InitInlineStorage
- `?PhysicsWorld_AttachSectorJnr@@YAXPAX00@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD58B0
- `?PhysicsWorld_DetachSectorJnr@@YAXPAX0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD5910
- `?PhysicsWorld_LookupPropShape@@YAEPAXHPBUPropPhysicsShapeDesc@@PAI@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD5940 PhysicsWorld_LookupPropShape
- `?PhysicsWorld_RegisterGepm@@YAXPAX0I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD5810 PhysicsWorld_RegisterGepm
- `?PhysicsWorld_ReleaseWallBody@@YAXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BCFBE0 PhysicsBody_Destroy
- `?PhysicsWorld_ResetSector@@YAXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BE6340 PhysicsWorld_ResetSector
- `?PhysicsWorld_UnregisterTerrainProvider@@YAXPAXHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD5AD0
- `?PopScreen@MmDkMenu@@QAEXHHH@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner external) 0x00AB85E0 MmDkMenu_PopScreen
- `?PostEvent@SoundEngine@AK@@YAIIIIP6AXHPAX@Z0IPAUAkExternalSourceInfo@@@Z` (relocation, complete, single target, 10/10 sites with targets, estimated owner external) 0x00C54DA0 AK::SoundEngine::PostEvent_00C54DA0
- `?PostTrigger@SoundEngine@AK@@YAHII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C51370 AK::SoundEngine::PostTrigger
- `?Prepare@MmDkMenu@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ABB6A0 MmDkMenu_Prepare
- `?PrepareBank@SoundEngine@AK@@YAHHII@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C53270 AK::SoundEngine::PrepareBank_00C53270
- `?PrepareBank@SoundEngine@AK@@YAHHIP6AXIHHPAX@Z0I@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C52050 AK::SoundEngine::PrepareBank
- `?PrepareEvent@SoundEngine@AK@@YA?AW4AkResultEnum@@HPBII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C520B0 AK::SoundEngine::PrepareEvent
- `?PrepareEvent@SoundEngine@AK@@YA?AW4AkResultEnum@@HPBIIP6AXIHHPAX@Z1@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C52110 AK::SoundEngine::PrepareEvent_00C52110
- `?PushScreen@MmDkMenu@@QAEXPBDHHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AB8450 MmDkMenu_PushScreen
- `?QuazalMemoryManager_Init@@YAPAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00964E20 QuazalMemoryManager_Init
- `?Quazal_SetAllocators@@YAXP6APAXI@ZP6APAXPAXI@ZP6AX1@Z@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00958460 Quazal_SetAllocators
- `?RegisterDefaultCallbacks@MmDkMenu@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ABAEB0 MmDkMenu_RegisterDefaultCallbacks
- `?RegisterGameObj@SoundEngine@AK@@YAHI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C51970 AK::SoundEngine::RegisterGameObj
- `?RegisterGameObj@SoundEngine@AK@@YAHIPBD@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C51970 AK::SoundEngine::RegisterGameObj
- `?Release@AsyncTaskGroup@@QAEXXZ` (relocation, partial, single observed target, 3/6 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BC8850 AsyncTaskGroup_Destroy
- `?Release@DrawListSyncObj@@QAEXXZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner unknown due to unconfirmed import) 0x00922C20 LaneTrackWorkerThread_Stop
- `?RemovePlayerMotionDevice@MotionEngine@AK@@YAXIII@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C52470 AK::MotionEngine::RemovePlayerMotionDevice
- `?SetActiveListeners@SoundEngine@AK@@YAHII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C51170 AK::SoundEngine::SetActiveListeners
- `?SetAttenuationScalingFactor@SoundEngine@AK@@YAHIM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C510D0 AK::SoundEngine::SetAttenuationScalingFactor
- `?SetDimensions@TextureSlot@@QAEXII@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00AC6370 TextureSlot_SetDimensions
- `?SetElementVisible@MenuPage@@QAEXPBDH@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00ABEBF0 MenuPage_SetElementVisible
- `?SetGameObjectEnvironmentsValues@SoundEngine@AK@@YAHIPAUAkEnvironmentValue@@I@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C51450 AK::SoundEngine::SetGameObjectEnvironmentsValues
- `?SetInputState@MmDkMenu@@QAEXH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00AB4EC0 MmDkMenu_SetInputState
- `?SetListenerPipeline@SoundEngine@AK@@YAHI_N0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C51280 AK::SoundEngine::SetListenerPipeline
- `?SetProperty@MmDkObject@@QAEXPAXPBX1HH@Z` (relocation, complete, single target, 24/24 sites with targets, estimated owner external) 0x00AB25C0 MmDkObject_SetProperty
- `?SetRTPCValue@SoundEngine@AK@@YAHIMI@Z` (relocation, complete, single target, 6/6 sites with targets, estimated owner external) 0x00C512D0 AK::SoundEngine::SetRTPCValue
- `?SetState@SoundEngine@AK@@YAHII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C52BB0 AK::SoundEngine::SetState
- `?SetSwitch@SoundEngine@AK@@YAHIII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C51320 AK::SoundEngine::SetSwitch
- `?SetVisibility@MmDkObject@@QAEXHHH@Z` (relocation, complete, single target, 5/5 sites with targets, estimated owner external) 0x00AB3220 MmDkObject_SetVisibility
- `?Start@LaneTrackWorkerThread@@QAEXP6AXPAX@Z0HIHPBD@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00922CA0 LaneTrackWorkerThread_Start
- `?StaticProp_GetFullTransformMatrix@@YAPBUMat44f@@PBX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BD7800 StaticProp_GetFullTransformMatrix
- `?Stop@LaneTrackWorkerThread@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00922C20 LaneTrackWorkerThread_Stop
- `?StopAll@SoundEngine@AK@@YAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C52380 AK::SoundEngine::StopAll
- `?StopPlayingID@SoundEngine@AK@@YAXI@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C523D0 AK::SoundEngine::StopPlayingID
- `?TriggerAction@MmdkMenu@@QAEXHHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AB85E0 MmDkMenu_PopScreen
- `?TriggerEvent@MmDkMenu@@QAEXPBDHHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AB8450 MmDkMenu_PushScreen
- `?UnloadBank@SoundEngine@AK@@YAHIP6AXIHHPAX@Z0@Z` (relocation, partial, single observed target, 4/5 sites with targets, estimated owner external) 0x00C51FD0 AK::SoundEngine::UnloadBank_00C51FD0
- `?Unlock@QuazalMutex@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x0095EBD0 QuazalMutex_Unlock
- `?UnregisterDefaultCallbacks@MmDkMenu@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00ABAED0 MmDkMenu_UnregisterDefaultCallbacks
- `?UnregisterGameObj@SoundEngine@AK@@YAHI@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00C519C0 AK::SoundEngine::UnregisterGameObj
- `?Update@MmDkMenu@@QAEXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00AB7680
- `?Update@ZapComponentBase@@UAEXXZ` (unique_name_candidate, 0/6 sites with targets, estimated owner unknown) 0x0097D7B0 ZapComponentBase_Update
- `?Wait@AsyncTaskGroup@@QAEXXZ` (relocation, partial, single observed target, 11/21 sites with targets, estimated owner unknown due to unconfirmed import) 0x00BC8B20 AsyncTaskGroup_Wait
- `?_Raise_handler@std@@3P6AXABVexception@stdext@@@ZA` (relocation, partial, single observed target, 2/9 sites with targets, estimated owner external) 0x01224910 g_StdRaiseHandler
- `?_Xlen@_String_base@std@@SAXXZ` (relocation, partial, single observed target, 3/13 sites with targets, estimated owner external) 0x00C27A0E std__String_base__Xlen
- `?_Xran@_String_base@std@@SAXXZ` (name_only, 0/4 sites with targets, estimated owner external)
- `?mg_OrbitClient_ExecuteAction@@YIXPAVDirectoryDeleter@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00B8A740 mg_OrbitClient_ExecuteAction
- `?mg_OrbitClient_GetSingleton@@YAPAVOnlineSessionService@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00B8A670 mg_OrbitClient_GetSingleton
- `?mg_OrbitClient_GetSingleton@@YGPAVDirectoryDeleter@@PB_W@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00B8A670 mg_OrbitClient_GetSingleton
- `_HavokShapeContainer_GetShape` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00BD2230 HavokShapeContainer_GetShape
- `_ShiftHierarchy_PrefilterLeafMask@16` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unconfirmed import) 0x00B9F190
- `__CIacos` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner external) 0x00C2E2B0 _CIacos
- `__CIfmod` (relocation, partial, single observed target, 4/5 sites with targets, estimated owner external) 0x00C28F2A _CIfmod
- `__aligned_free` (relocation, complete, single target, 6/6 sites with targets, estimated owner external) 0x00C2E9BD _aligned_free
- `__aligned_malloc` (relocation, complete, single target, 4/4 sites with targets, estimated owner external) 0x00C2E9D7 _aligned_malloc
- `__alloca_probe_16` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C2D290 _alloca_probe_16
- `__allshl` (relocation, complete, single target, 7/7 sites with targets, estimated owner external) 0x00C28F60 _allshl
- `__aullshr` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C2BEA0 _aullshr
- `__chkstk` (relocation, complete, single target, 11/11 sites with targets, estimated owner external) 0x00C287F0 _chkstk
- `__finite` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C2D1A2 _finite
- `__fltused` (name_only, no recorded sites, estimated owner external)
- `__ftol2` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00C28666 _ftol2
- `__ftol2_sse` (relocation, complete, single target, 8/8 sites with targets, estimated owner external) 0x00C28630 _ftol2_sse
- `__imp__CloseHandle@4` (relocation, partial, single observed target, 2/8 sites with targets, estimated owner external) 0x00DC91F0
- `__imp__CreateDirectoryA@8` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00DC9244
- `__imp__EnterCriticalSection@4` (relocation, complete, single target, 6/6 sites with targets, estimated owner external) 0x00DC9200
- `__imp__GetCurrentDirectoryA@8` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00DC9240
- `__imp__InterlockedDecrement@4` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00DC915C
- `__imp__InterlockedIncrement@4` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00DC9160
- `__imp__LeaveCriticalSection@4` (relocation, complete, single target, 5/5 sites with targets, estimated owner external) 0x00DC91FC
- `__imp__MessageBoxA@16` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00DC93DC
- `__imp__MultiByteToWideChar@24` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00DC91E4
- `__imp__QueryPerformanceCounter@4` (relocation, partial, single observed target, 13/14 sites with targets, estimated owner external) 0x00DC91D8
- `__imp__QueryPerformanceFrequency@4` (relocation, partial, single observed target, 6/14 sites with targets, estimated owner external) 0x00DC91D4
- `__imp__ReleaseSemaphore@12` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00DC9288
- `__imp__SetCurrentDirectoryA@4` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00DC923C
- `__imp__WaitForSingleObject@8` (relocation, partial, single observed target, 10/12 sites with targets, estimated owner external) 0x00DC91F4
- `__imp__WideCharToMultiByte@32` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00DC91E8
- `__imp__closesocket@4` (relocation, partial, single observed target, 2/8 sites with targets, estimated owner external) 0x00DC94B8
- `__invalid_parameter_noinfo` (relocation, partial, single observed target, 20/56 sites with targets, estimated owner external) 0x00C29685 _invalid_parameter_noinfo
- `__purecall` (name_only, 0/139 sites with targets, estimated owner external)
- `__stricmp` (relocation, complete, single target, 13/13 sites with targets, estimated owner external) 0x00C294D6 _stricmp
- `__strnicmp` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00C29E4A _strnicmp
- `__tls_array` (name_only, 0/1 sites with targets, estimated owner external)
- `__tls_index` (name_only, 0/1 sites with targets, estimated owner external)
- `__vsnprintf` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C28EFD
- `__vsnwprintf` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner external) 0x00C2FA0C
- `_atexit` (relocation, partial, single observed target, 6/8 sites with targets, estimated owner external) 0x00C28590 atexit
- `_fclose` (relocation, partial, single observed target, 3/4 sites with targets, estimated owner external) 0x00C2BA37 fclose
- `_floor` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner external) 0x00C28C60 floor
- `_fopen` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00C2CC9A Game_Fopen
- `_fread` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C2C9AE fread
- `_free` (relocation, complete, single target, 9/9 sites with targets, estimated owner external) 0x00C28F7F Game_Free
- `_fseek` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C2B8F6 fseek
- `_ftell` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00C2CB68 ftell
- `_fwrite` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner external) 0x00C2B77C fwrite
- `_luaL_checkinteger` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x005F6BE0 luaL_checkinteger
- `_luaL_checklstring` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x005F69C0 luaL_checklstring
- `_luaL_checkudata` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x005F6870 luaL_checkudata
- `_luaL_openlibs` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00602060 luaL_openlibs
- `_luaL_ref` (relocation, complete, single target, 7/7 sites with targets, estimated owner external) 0x005EF810 luaL_ref
- `_luaL_register` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00602C60 luaL_register
- `_luaL_unref` (relocation, complete, single target, 8/8 sites with targets, estimated owner external) 0x005EF8F0 luaL_unref
- `_lua_close` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x005F4F70 lua_close
- `_lua_createtable` (relocation, complete, single target, 7/7 sites with targets, estimated owner external) 0x005F2EA0 lua_createtable
- `_lua_equal` (relocation, complete, single target, 4/4 sites with targets, estimated owner external) 0x005ED7E0
- `_lua_getfield` (relocation, complete, single target, 11/11 sites with targets, estimated owner external) 0x005EF640 lua_getfield
- `_lua_getmetatable` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x005E96D0 lua_getmetatable
- `_lua_gettable` (relocation, complete, single target, 26/26 sites with targets, estimated owner external) 0x005EF610 lua_gettable
- `_lua_gettop` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x005E9300 lua_gettop
- `_lua_ismatrix` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x005EF5F0 lua_ismatrix
- `_lua_isnumber` (relocation, complete, single target, 47/47 sites with targets, estimated owner external) 0x005ED760 lua_isnumber
- `_lua_isstring` (relocation, complete, single target, 10/10 sites with targets, estimated owner external) 0x005E9480 lua_isstring
- `_lua_isuserdata` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x005E94B0 lua_isuserdata
- `_lua_isvector` (relocation, complete, single target, 8/8 sites with targets, estimated owner external) 0x005EF5D0 lua_isvector
- `_lua_newstate` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x005F4E40 lua_newstate
- `_lua_newuserdata` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x005F6680 lua_newuserdata
- `_lua_next` (relocation, complete, single target, 10/10 sites with targets, estimated owner external) 0x005F25D0 lua_next
- `_lua_pcall` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x005F1CA0 lua_pcall
- `_lua_pushboolean` (relocation, complete, single target, 14/14 sites with targets, estimated owner external) 0x005E9660 lua_pushboolean
- `_lua_pushcclosure` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00601540 lua_pushcclosure
- `_lua_pushinteger` (relocation, complete, single target, 15/15 sites with targets, estimated owner external) 0x005E9640 lua_pushinteger
- `_lua_pushmatrix` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x006013F0 lua_pushmatrix
- `_lua_pushnil` (relocation, complete, single target, 75/75 sites with targets, estimated owner external) 0x005E9600 lua_pushnil
- `_lua_pushnumber` (relocation, complete, single target, 9/9 sites with targets, estimated owner external) 0x005E9620 lua_pushnumber
- `_lua_pushstring` (relocation, complete, single target, 26/26 sites with targets, estimated owner external) 0x005F2DD0 lua_pushstring
- `_lua_pushvalue` (relocation, complete, single target, 9/9 sites with targets, estimated owner external) 0x005E93E0 lua_pushvalue
- `_lua_pushvector` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x006013C0 lua_pushvector
- `_lua_pushvector_raw` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x006013C0 lua_pushvector
- `_lua_rawequal` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x005ED7A0
- `_lua_rawgeti` (relocation, complete, single target, 15/15 sites with targets, estimated owner external) 0x005ED9E0 lua_rawgeti
- `_lua_rawset` (relocation, complete, single target, 6/6 sites with targets, estimated owner external) 0x005EDA20 lua_rawset
- `_lua_replace` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x005F2520
- `_lua_setfield` (relocation, complete, single target, 71/71 sites with targets, estimated owner external) 0x005EF6D0 lua_setfield
- `_lua_setmatrix` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00601490 lua_setmatrix
- `_lua_setmetatable` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x005EDA90 lua_setmetatable
- `_lua_settable` (relocation, complete, single target, 5/5 sites with targets, estimated owner external) 0x005EF6A0 lua_settable
- `_lua_settop` (relocation, complete, single target, 43/43 sites with targets, estimated owner external) 0x005E9310 lua_settop
- `_lua_setvector` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x00601500 lua_setvector
- `_lua_toboolean` (relocation, complete, single target, 13/13 sites with targets, estimated owner external) 0x005E94E0 lua_toboolean
- `_lua_tointeger` (relocation, complete, single target, 7/7 sites with targets, estimated owner external) 0x005ED8E0 lua_tointeger
- `_lua_tointeger_u` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x005ED8E0 lua_tointeger
- `_lua_tolstring` (relocation, complete, single target, 16/16 sites with targets, estimated owner external) 0x005F2D20 lua_tolstring
- `_lua_tomatrix` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00601340 lua_tomatrix
- `_lua_tonumber` (relocation, complete, single target, 56/56 sites with targets, estimated owner external) 0x005ED880 lua_tonumber
- `_lua_topointer` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x005E9590 lua_topointer
- `_lua_touserdata` (relocation, complete, single target, 19/19 sites with targets, estimated owner external) 0x005E9540 lua_touserdata
- `_lua_tovector` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x006012F0 lua_tovector
- `_lua_tovector_raw` (relocation, complete, single target, 4/4 sites with targets, estimated owner external) 0x006012F0 lua_tovector
- `_lua_type` (relocation, complete, single target, 23/23 sites with targets, estimated owner external) 0x005E9410 lua_type
- `_malloc` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C2905C Game_Malloc
- `_memcpy` (relocation, partial, single observed target, 22/23 sites with targets, estimated owner external) 0x00C28820 Game_Memcpy
- `_memcpy_s` (relocation, partial, single observed target, 18/56 sites with targets, estimated owner external) 0x00C28BD6 memcpy_s
- `_memmove_s` (relocation, partial, single observed target, 2/10 sites with targets, estimated owner external) 0x00C29695 memmove_s
- `_memset` (relocation, partial, single observed target, 37/49 sites with targets, estimated owner external) 0x00C286E0 memset
- `_sprintf` (relocation, complete, single target, 2/2 sites with targets, estimated owner external) 0x00C2BC36 sprintf
- `_sscanf` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00C2BE58 sscanf
- `_strcpy_s` (relocation, complete, single target, 3/3 sites with targets, estimated owner external) 0x00C297DC strcpy_s
- `_strstr` (relocation, complete, single target, 4/4 sites with targets, estimated owner external) 0x00C29EB0 strstr

### synthetic (55)

- `?DummyVMethod@NetMsg_CoreStatsSnapshot@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot01@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot02@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot03@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot04@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot05@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot06@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot07@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot08@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot09@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot10@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot11@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot12@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot13@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot14@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot15@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot16@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?Slot17@GearSocket@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot00@GameVehicle@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot00@MenuDescriptor@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot00@MenuScreen@@UAEXXZ` (name_only, 0/3 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot01@MenuDescriptor@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot01@MenuScreen@@UAEXXZ` (name_only, 0/3 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot01@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot02@MenuController@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot02@MenuDescriptor@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot02@MenuScreen@@UAEXXZ` (name_only, 0/3 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot02@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot03@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot04@MenuScreen@@UAEXXZ` (name_only, 0/3 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot05@MenuScreen@@UAEXXZ` (name_only, 0/3 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot06@MenuScreen@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot06@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot07@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot08@MenuScreen@@UAEXXZ` (name_only, 0/2 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot08@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot09@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot10@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot11@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot12@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot13@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot14@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot15@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot16@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot17@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot18@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot19@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot20@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot21@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot22@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VSlot23@MmDkIResBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown due to synthetic name)
- `?VaListHelper_ConsumeArgs@@YAXPAGHPBX@Z` (name_only, 0/2 sites with targets, estimated owner unknown due to synthetic name)
- `?VaListHelper_ConsumeThis@@YIXPAD@Z` (name_only, 0/2 sites with targets, estimated owner unknown due to synthetic name)
- `?vslot6@IZapTransitionTask@@UAEXXZ` (name_only, 0/3 sites with targets, estimated owner unknown due to synthetic name)
- `_Gear_OpaqueExternal` (name_only, 0/33 sites with targets, estimated owner unknown due to synthetic name)

### unmatched_native (1393)

- `??0AIRouteGoal@@QAE@XZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004602C0 AIRouteGoal_Ctor
- `??0AIVehicleSimState@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004156E0 AIVehicleSimState_Ctor
- `??0AmbientAlertEffectAdapter@@QAE@PBU?$VehicleKeyedMap16@$0BA@@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008CAEC0 AmbientAlertEffectAdapter_Construct
- `??0AmbientPoolEffectAdapter@@QAE@PBU?$VehicleFixedPoolList12@PAVGameVehicle@@$0BA@@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008CAF30 AmbientPoolEffectAdapter_Construct
- `??0AnimatedPropInstance@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005969C0 AnimatedPropInstance_Construct
- `??0CVehicleSpecification@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00890F60 CVehicleSpecification_Construct
- `??0CallbackHandle@@QAE@PAX0PAUCallbackTrackerList@@@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00701790 CallbackHandle_InitAndRegister
- `??0CallbackHandle@@QAE@PAX0PAVCallbackTrackerList@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00701790 CallbackHandle_InitAndRegister
- `??0CameraSceneTrackingBlock@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005AE690 CameraSceneTrackingBlock_Construct
- `??0ChunkReader@@QAE@XZ` (relocation, complete, single target, 5/5 sites with targets, estimated owner internal) 0x008FBE30 ChunkReader_Construct
- `??0CommentaryLIABDebugger@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00736530 ??0CommentaryLIABDebugger@@QAE@XZ
- `??0ControlSetActionRange@@QAE@XZ` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x00500D80 ??0ControlSetActionRange@@QAE@XZ
- `??0CreditsRenderer@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0083C350 CreditsRenderer_Ctor
- `??0CutsceneTransformTrackBase@@QAE@XZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00822420 CutsceneTransformTrackBase_Construct
- `??0EnvironmentLightingState@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00498C00 EnvironmentLighting_Construct
- `??0EvidenceBoard2DContext@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00840D30 EvidenceBoard2DContext_Ctor
- `??0EvidenceBoardScene@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0083F0D0 EvidenceBoardScene_Ctor
- `??0EvidenceBoardUI@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008427E0 EvidenceBoardInput_Ctor
- `??0FileLayerSlotTable@@QAE@XZ` (relocation, partial, single observed target, 6/7 sites with targets, estimated owner internal) 0x00857320 FileLayerSlotTable_Construct
- `??0GameplaySubTrackers@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D74C0 GameplayTracking_ConstructSubTrackers
- `??0LaggedFibRng@@QAE@I@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00866510 LaggedFibRng_ConstructWithSeed
- `??0MdxnInnerObj@@QAE@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x00BBC260 ??0MdxnInnerObj@@QAE@XZ
- `??0MdxnWrapperBase@@QAE@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x00BB9700 ??0MdxnWrapperBase@@QAE@XZ
- `??0MenuBackgroundMovie@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006DD8C0 MenuBackgroundMovie_Construct
- `??0MoodState@@QAE@ABU0@@Z` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x0049F380 MoodState_CopyConstruct
- `??0MoodState@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0049F350 MoodState_Construct
- `??0NetBitStream@@QAE@XZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004EC150 NetBitStream_Construct
- `??0OnlinePlayerManagerBase@@QAE@XZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x004EC080 OnlinePlayerManagerBase_Construct
- `??0OnlinePlayerSlot@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00786FF0 OnlinePlayerSlot_Constructor
- `??0Orphanage@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00485590 Orphanage_Ctor
- `??0ParticleSystemDesc@@QAE@XZ` (relocation, complete, single target, 6/6 sites with targets, estimated owner internal) 0x00519CF0 ParticleSystem_create
- `??0ProfileBlob@@QAE@XZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00507500 ProfileDefaults_Init
- `??0ProfileProgression@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00508760 ProfileSettings_ClearProgression
- `??0ProfileProgressionData@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00508760 ProfileSettings_ClearProgression
- `??0ProfileStatisticsData@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0050A790 ProfileSettings_ClearStatistics
- `??0QuadBatchRenderer64@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008671E0 QuadBatchRenderer64_Construct
- `??0ReplayEventClient@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00736A90 ReplayEventClient_Ctor
- `??0SafeDrivingTracker@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007F61D0 SafeDrivingTracker_Construct
- `??0SceneResource@@QAE@ABV0@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x005840F0 SceneResource_CopyConstruct
- `??0SectorCallbackPalette@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006B6100 SectorCallbackPalette_Construct
- `??0SingleplayerHUD@@QAE@PAVMenuDescriptor@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D0860 SingleplayerHUD_Construct
- `??0TrafficEvent@@QAE@XZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007EFE30 TrafficEvent_Construct
- `??0UiSpriteDrawCmd@@QAE@ABU0@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0071DC10 UiSpriteDrawCmd_CopyCtor
- `??0UiTextDrawCmd@@QAE@ABU0@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00722E00 UiTextDrawCmd_CopyCtor
- `??0VehicleDynamicsSnapshot@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0074B210 DynamicVehicleState_Init
- `??0VehicleShadowMeshDesc@@QAE@GG@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00532BE0 VehicleShadowMeshDesc_Construct
- `??0VehicleSpecAllocator@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0088A4C0 VehicleSpecAllocator_Construct
- `??0ViewportPostProcessContext@@QAE@XZ` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x005DF910 ViewportPostProcessContext_Ctor
- `??1AIRouteGoal@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x004601F0 AIRouteGoal_Dtor
- `??1AISessionService@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x0047FD80 AISessionService_Destroy
- `??1ActiveLifeBehaviourSub@@QAE@XZ` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x00463620 ActiveLifeBehaviour_Dtor
- `??1AnimNameHash@@QAE@XZ` (name_only, 0/2 sites with targets, estimated owner unknown)
- `??1AnimResourceBanks@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x00861710 AnimResourceBanks_Shutdown
- `??1ApplicationBase@@UAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x0085D390 ApplicationBase_Destruct
- `??1BillboardManager@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x0081D8A0 BillboardManager_Destruct
- `??1CAkFileLocationBase@@UAE@XZ` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x0084CFF0 CAkFileLocationBase_Destruct
- `??1CAkFilePackageLUT@@QAE@XZ` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner internal) 0x0084D870 CAkFilePackageLUT_Destruct
- `??1CheckpointTracker@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x0080B120 CheckpointTracker_Destruct
- `??1ChunkReader@@QAE@XZ` (relocation, complete, single target, 7/7 sites with targets, estimated owner internal) 0x008FBE80 ChunkReader_Destruct
- `??1CreditsRenderer@@QAE@XZ` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x0083C840 Credits_Dtor
- `??1CutsceneDirector@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x00824010 CutsceneDirector_Shutdown
- `??1D3D9VertexDeclaration@@UAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BC1F40 VertexDeclaration_Destruct
- `??1DynamicLightPoolManager@@UAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0050ECE0 DynamicLightPoolManager_Destruct
- `??1EvidenceBoard2DContext@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00840F20 EvidenceBoard2DContext_Dtor
- `??1FollowVehicleController@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x007E3330 FollowVehicleController_Reset_Thunk
- `??1GameWorldCoordinator@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x00499F10 GameWorldCoordinator_Shutdown
- `??1HighLevelAIRoute@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x00454C00 HighLevelAIRoute_Dtor
- `??1InputActionMap@@QAE@XZ` (relocation, partial, single observed target, 10/21 sites with targets, estimated owner internal) 0x008618D0 InputActionMap_Destroy
- `??1LocalPlayerCountService@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x00787140 LocalPlayerCountMgr_Destructor
- `??1LocalePackageManager@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00847690 AudioLocalePackageManager_Dtor
- `??1LowLevelAIDynamic@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x00442CF0 LowLevelAIDynamic_Dtor
- `??1MaterialResource@@UAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BC5380 Material_Destruct
- `??1MdxnInnerObj@@QAE@XZ` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner internal) 0x00BBC290 RenderStateObject_Destruct
- `??1MdxnWrapperBase@@UAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x00BB9370 MdxnWrapper_Destruct
- `??1MenuBackgroundMovie@@QAE@XZ` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner internal) 0x006DD9B0 MenuBackgroundMovie_Destruct
- `??1MmDkIResourceFactory@@UAE@XZ` (name_only, 0/2 sites with targets, estimated owner unknown)
- `??1PlayerAbilityController@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x007AA670 PlayerAbilityController_Destroy
- `??1PlayerVehicleMgr@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x007A7F80 PlayerVehicleMgr_Destroy
- `??1PropSystem@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0058A5F0 PropSystem_Destruct
- `??1QuadBatchRenderer64@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x008677B0 QuadBatchRenderer64_Destruct
- `??1RaceManager@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x007DF9F0 RaceManager_Shutdown_Thunk
- `??1RadiusCallbackManager@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x007E24D0 RadiusCallbackManager_Shutdown
- `??1ReplayEventClient@@UAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00736AA0 ReplayEventClient_Dtor
- `??1ReplaySystem@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x0073B2B0 ReplaySystem_Shutdown
- `??1ReplayTimelineRenderer@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00747640 ReplayTimelineRenderer_Destruct
- `??1SNVPhysicsSyncComponentMgr@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x006934F0 SNVPhysicsSyncComponentMgr_Destruct
- `??1SceneViewportLayer@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x005A8A20 SceneViewportLayer_Destruct
- `??1ScriptedBuffer@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x004EE790 ScriptedBuffer_ClearBitStream
- `??1ScriptedBufferContainer@@UAE@XZ` (relocation, partial, single observed target, 5/13 sites with targets, estimated owner internal) 0x004EF000 ScriptedBufferContainer_Destruct
- `??1ShiftRenderCache@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB6660 ShiftRenderCache_Destruct
- `??1SpoolCentreManager@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x0059F770 SpoolCentreManager_Destruct
- `??1TextFileReader@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0049E6B0 TextFileReader_DestructThunk
- `??1TimeMgr@@UAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00797160 TimeMgr_Destruct
- `??1TrafficEventPlayerTargeted@@UAE@XZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `??1TrafficFelony@@UAE@XZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `??1TrafficPromotionArbiter@@UAE@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x0079FF20 TrafficPromotionArbiter_Destruct
- `??1TrafficVehiclePool@@QAE@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x0077AA10 TrafficVehiclePool_Dtor
- `??1VehicleLightFlareRenderer@@QAE@XZ` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x0050B1F0 NonProfile_Thunk_AddECX0xE8_0x00867680
- `??1ViewportPostProcessContext@@QAE@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x005DF9B0 ViewportPostProcessContext_ClearQuadBatchers
- `??1WorldAudioZoneService@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x0053F0A0 WorldAudioZoneService_Destruct
- `??1WorldPauseGuard@@QAE@XZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x0079E910 WorldPauseGuard_Resume_Thunk
- `??1ZapController@@QAE@XZ` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner internal) 0x007AED40 ZapController_Destroy
- `??1ZapEventDispatcher@@QAE@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AD310 ZapEventDispatcher_Destroy
- `??1ZapTransitionTask_EnterLevel0@@UAE@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x007CA1F0 ZapTransitionTask_EnterLevel0_Dtor
- `??4CallbackHandle@@QAEAAU0@ABU0@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00835AD0 CallbackHandle_CopyAssign
- `??4PlayerAnalysisChannel@@QAEAAV0@ABV0@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007F5D70 PlayerAnalysisChannel_Assign
- `??A?$FixedKeyedMap@HM$05@@QAEAAMABH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0067DA60 KeyedMap16Cap6_GetOrInsert
- `??A?$FixedKeyedMap@HVPlayerAnalysisChannel@@$03@@QAEAAVPlayerAnalysisChannel@@ABH@Z` (relocation, complete, single target, 9/9 sites with targets, estimated owner internal) 0x007F5FA0 PlayerAnalysis_GetOrCreateChannel
- `??DMat44fOps@@QBE?AU0@ABU0@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0040A5D0 Mat4_Multiply
- `?AIRng_RandFloat@@YAMXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0045C590 AIRng_RandFloat
- `?AIRng_RandRangeInt@@YAIHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0045C520 AIRng_RandRangeInt
- `?AIStuckDetector_TestStaticBarrierObstacle@@YAEPBVAIVehicleController@@PBUAIVec4@@1PBM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00416530 AIStuckDetector_TestStaticBarrierObstacle
- `?AbortAllExceptPriority1@ErrorMessageManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072BAB0 ErrorMessageManager_AbortAllExceptPriority1
- `?AbortAndResetState@QuazalSessionBrowser@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004DF6C0 QuazalSessionBrowser_AbortAndResetState
- `?AbortInternal@TrafficFelony@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007EE790 TrafficEvent_Shutdown
- `?AcquireInitialRoadSegment@ZapAutoPilot@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007AF2F0 ZapAutoPilot_AcquireInitialRoadSegment
- `?AcquireLightsComponent@GameVehicleManager@@QAEXUVehicleHandle@@_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C81E0 GameVehicleManager_AcquireLightsComponent
- `?AcquireNearbyVehicleToFollow@ZapAutoPilot@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AFCD0 ZapAutoPilot_AcquireNearbyVehicleToFollow
- `?ActivateMood@CutsceneMoodTrack@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0082AF00 CutsceneMoodTrack_ActivateMood
- `?ActivatePendingState@SoundAbilityAudioService@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0053C950 SoundAbilityAudioService_ActivatePendingState
- `?ActiveLifeBT_FormatNodeName@@YAPBDPBDZZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00463990 ActiveLifeBT_FormatNodeName
- `?Add@OccupantModelIdSet@@QAEXF@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008CD160 OccupantModelIdSet_Add
- `?AddChaser@FelonyChaseManager@@QAEXPAVGameVehicle@@ABU?$FixedArray@PAVGameVehicle@@$09@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008015D0 Chase_AddChaser
- `?AddEntry@TrafficEventSpawnerBase@@UAEXHI@Z` (unique_name_candidate, 0/3 sites with targets, estimated owner internal) 0x007EE1C0 TrafficEventSpawnerBase_AddEntry
- `?AddLight@DynamicLightPoolManager@@QAEXPBUDynamicLightDesc@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0050E120 DynamicLightPoolManager_AddLight
- `?AddModelType@FelonyVehicleSpawnManager@@QAEPAUFelonySpawnModelEntry@@IM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008026F0 FelonyVehicleSpawnMgr_AddModelType
- `?AddOrientedQuad@ProjectedQuadPool@@QAEXPBMM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00535730 ProjectedQuadPool_AddOrientedQuad
- `?AddOverlay@OverlayRenderLayer@@QAEXU?$CopyPtrHandle@VIOverlayRenderable@@@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005A8D30 OverlayRenderLayer_AddOverlay
- `?AddPlayer@OnlineRaceManager@@QAEXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DF3F0 OnlineRaceManager_AddPlayer
- `?AddRacer@RaceInstance@@QAEXPAVGameVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007E7530 RaceInstance_AddRacer
- `?AddRoadSpanBarrier@CityLockBarrierBuilder@@QAEXPAURoadChunk@@PAURoadSplineSpan@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D2BD0 CityLockBarrierBuilder_AddRoadSpanBarrier
- `?AddSpoolCentre@SpoolCentreManager@@QAEXULuaVec4f@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0059F4A0 SpoolCentreManager_AddSpoolCentre
- `?AddTrailType@VehicleTrailComponent@@QAEXUVehicleHandle@@II@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E8950 VehicleTrailComponent_AddTrailType
- `?AllocNode@?$ReplayFixedHashMap@IUReplayVehicleSample@@$0DAA@$0DAB@@@QAEPAU?$FixedHashNode@IUReplayVehicleSample@@@@ABU?$FixedHashPair@IUReplayVehicleSample@@@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBEB90 Pool56_AllocNode
- `?AllocPulseOverlayComponent@VehicleComponentMgr@@QAE?AUPulseOverlayHandle@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E5830 VehicleComponentMgr_AllocPulseOverlayComponent
- `?AllocRenderDamageComponent@VehicleComponentMgr@@QAE?AURenderDamageHandle@@XZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008E5A80 VehicleComponentMgr_AllocRenderDamageComponent
- `?AllocTrailComponent@VehicleComponentMgr@@QAE?AUTrailComponentAllocHandle@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E57E0 VehicleComponentMgr_AllocTrailComponent
- `?Allocate@ResourceObjectPool@@QAEPAUShaderParamPoolEntry@@III@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00BB5470 ResourceObjectPool_Allocate
- `?Append@GearString@@QAEXPBDI@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x004032C0 GearString_Append
- `?ApplyDeadzonesFromProfile@InputManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00851620 InputMgr_ApplyDeadzonesFromProfile
- `?ApplyDisplaySettings@D3D9Device@@QAEIPBUDisplaySettings@@@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00BB2F80 D3D9Device_ApplyDisplaySettings
- `?ApplyDrivingParams@AIVehicleController@@QAEXPBUAIDrivingParams@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00410A80 AIVehicleController_ApplyDrivingParams
- `?ApplyLinearAndAngularImpulse@DynamicVehicleActor@@QAEXPBUVec4f@@0@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x008DB2F0 DynamicVehicleActor_ApplyLinearAndAngularImpulse
- `?ApplyOverrides@PropTypeProxy@@QAEXPBUPropTypeOverrides@@@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x00588430 PropTypeProxy_ApplyOverrides
- `?ApplyPerformanceMultiplier@GameVehicle@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008CFB40 GameVehicle_ApplyPerformanceMultiplier
- `?ApplyPlannedTrajectory@AIVehicleAgent@@QAEXPAVVehicleTrajectoryBuffer@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00414E50 AIVehicleAgent_ApplyPlannedTrajectory
- `?ApplyPointImpulse@DynamicVehicleActor@@QAEXPBUVec4f@@0@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x008DB2E0 DynamicVehicleActor_ApplyPointImpulse
- `?ApplyRenderStates@DefaultRenderStates@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBC310 DefaultRenderStates_ApplyRenderStates
- `?ApplySamplerStates@DefaultRenderStates@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBC7F0 DefaultRenderStates_ApplySamplerStates
- `?ApplySettingsToEngine@ProfileManager@@QAEXXZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x005048C0 ProfileManager_ApplySettingsToEngine
- `?ApplyToViewportCamera@ZapClipPlaneController@@QAEXABUZapLevel@@0M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B9C30 ZapClipPlaneController_ApplyToViewportCamera
- `?ApplyTransformState@PhysicsVehicle@@QAEXPAVVehicleDynamicsSnapshot@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008796B0 PhysicsVehicle_ApplyTransformState
- `?ApplyWorldMatrix@GameVehicle@@QAEXPBUMat44f@@@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x008D6CC0 GameVehicle_ApplyWorldMatrix
- `?ApproxEquals@Vec4fCtor@@QBE_NPBUVec4f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0049CA20 Vec4_ApproxEquals
- `?ApproxEquals@Vec4fEx@@QBEEABU1@@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x0049CA20 Vec4_ApproxEquals
- `?Assign@GearString@@QAEXPBDI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00403EE0 GearString_Assign
- `?AsyncSpoolJobManager_CancelAll@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0085A8F0 AsyncSpoolJobManager_CancelAll
- `?AsyncSpoolJobManager_Update@@YAXXZ` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x0085A870 AsyncSpoolJobManager_Update
- `?AtrdEventBroadcaster_Dispatch@@YAXPBUAtrdLoadEvent@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0048DCC0 AtrdEventBroadcaster_Dispatch
- `?AtrdKdTree_TraverseCircleRecursive@@YAXUAtrdKdTreeIter@@0PBUAtrdCircleQuery@@PAVIAtrdQueryVisitor@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0048DF20 AtrdKdTree_TraverseCircleRecursive
- `?AttachCameraToPlayerVehicle@PIPManager@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0076D4A0 PIPManager_AttachCameraToPlayerVehicle
- `?AudioEmitter_WwiseCallbackThunk@@YAXHPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084C9B0 AudioEmitter_WwiseCallbackThunk
- `?BeginClosePanelsForSimDemotion@GameVehicle@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008CDFE0 GameVehicle_BeginClosePanelsForSimDemotion
- `?BeginConnection@PartyBusManager@@QAEX_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00833930 PartyBusManager_StartConnectionScreen
- `?BeginRead@Win32AsyncFile@@QAEIPAXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0085AD10 Win32AsyncFile_BeginRead
- `?BeginTransition@ZapAIPresence@@QAEXPAVGameVehicle@@0HMMM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007CD860 ZapAIPresence_BeginTransition
- `?BeginViewportFrame@VehicleLightFlareRenderer@@QAEXII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0050BCD0 VehicleLightFlareRenderer_BeginViewportFrame
- `?Bind@FrontEndMenuVars@@QAEXPAVMmDkMenu@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006CCBE0 FrontEndMenuVars_Bind
- `?Bind@ReplayCallbackHandle@@QAEXPAX0PAVCallbackTrackerList@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00744E20 ReplayCallbackHandle_Bind
- `?BindBoundaryShaderParams@CityLockManager@@QAEXPAUShaderParamBlock@@E@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007D0270 CityLockManager_BindBoundaryShaderParams
- `?BindIconToTextureSlot@OnlineIconSpooler@@QAEXUTextureSlotRef@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0083A080 OnlineIconSpooler_BindIconToTextureSlot
- `?BindMinimapSprites@SingleplayerHUD@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006CF790 SingleplayerHUD_BindMinimapSprites
- `?BindToLua@AlleyChaserLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x0066B470 AlleyChaserLuaModule_BindToLua
- `?BindToLua@BillboardManagerLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x0066BBA0 BillboardManagerLuaModule_BindToLua
- `?BindToLua@GamerTagLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00660D90 GamerTagLuaModule_BindToLua
- `?BindToLua@GuiSpoolerLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x0066C820 GuiSpoolerLuaModule_BindToLua
- `?BindToLua@LocalisationSpoolerLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x0066CD50 LocalisationSpoolerLuaModule_BindToLua
- `?BindToLua@LuaModule_AbandonedVehicles@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00680690 LuaModule_AbandonedVehicles_BindToLua
- `?BindToLua@LuaModule_Chase@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00683210 LuaModule_Chase_BindToLua
- `?BindToLua@LuaModule_FelonyVehicleSpawnManager@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00684CB0 LuaModule_FelonyVehicleSpawnManager_BindToLua
- `?BindToLua@LuaModule_Garages@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00681AD0 LuaModule_Garages_BindToLua
- `?BindToLua@LuaModule_Getaway@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00685370 LuaModule_Getaway_BindToLua
- `?BindToLua@LuaModule_PlayerAnalysis@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00681140 LuaModule_PlayerAnalysis_BindToLua
- `?BindToLua@LuaModule_Shop@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00682AD0 LuaModule_Shop_BindToLua
- `?BindToLua@LuaModule_SplitScreen@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00682DD0 LuaModule_SplitScreen_BindToLua
- `?BindToLua@LuaModule_damageFakerVehicleList@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x0067FFA0 LuaModule_damageFakerVehicleList_BindToLua
- `?BindToLua@MarkerLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00662080 MarkerLuaModule_BindToLua
- `?BindToLua@PropSystemLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00667F70 PropSystemLuaModule_BindToLua
- `?BindToLua@PvsDiagnosticsLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x0066AF70 PvsDiagnosticsLuaModule_BindToLua
- `?BindToLua@ScorePromptLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00667980 ScorePromptLuaModule_BindToLua
- `?BindToLua@SpoolSystemLuaModuleBase@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x0066D2B0 SpoolSystemLuaModuleBase_BindToLua
- `?BindToLua@TransitionsLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x0066A890 TransitionsLuaModule_BindToLua
- `?BindToLua@ZapControllerLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x0065ABA0 ZapControllerLuaModule_BindToLua
- `?BindToLua@ZapHighlightLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00660780 ZapHighlightLuaModule_BindToLua
- `?BindToTextureSlot@OnlineIconManager@@QAEXUTextureSlotHandle@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0083A080 OnlineIconSpooler_BindIconToTextureSlot
- `?BootSyncFlag_Teardown@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00791700 BootSyncFlag_Teardown
- `?Build@DynamicLightGeometryBuilder@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?BuildAndUploadEffects@ForceFeedbackMgr@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00851AC0 ForceFeedbackMgr_BuildAndUploadEffects
- `?BuildBoundaryTransformAtPoint@CityLockManager@@QAE?AUMat44fInit@@PBUVec4f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D1600 CityLockManager_BuildBoundaryTransformAtPoint
- `?BuildCameraFrustum@Orphanage@@QAEXPAUCameraFrustum@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00485290 Orphanage_BuildCameraFrustum
- `?BuildLinearTrajectory@LowLevelAIPathManager@@QAEXPAVAIVehicleController@@PAVVehicleTrajectoryBuffer@@MI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00420FB0 AIVehicleController_BuildLinearTrajectory
- `?BuildNetworkOrExtrapolatedTrajectory@LowLevelAIPathManager@@QAEXPAVAIVehicleController@@PAVVehicleTrajectoryBuffer@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00421CE0 AIVehicleController_BuildNetworkOrExtrapolatedTrajectory
- `?BuildSpatialQuadtree@SceneResource@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005817E0 SceneResource_BuildSpatialQuadtree
- `?BuildTrailerPathFromCarrier@TowingLink@@QAEXUTrajectoryHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008EA820 TowingLink_BuildTrailerPathFromCarrier
- `?BuildWantedRoadSet@TrafficRoadSelector@@QAEXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00772800 Traffic_BuildWantedRoadSet
- `?BuildZoneBoundaries@TrafficLaneTrack@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00768BE0 TrafficLaneTrack_BuildZoneBoundaries
- `?Call@LuaFunctionTable@@QAEHPAUlua_State@@PBDH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0063EC30 LuaFunctionTable_Call
- `?CallLuaFunction@@YAXPBD0@Z` (relocation, complete, single target, 5/5 sites with targets, estimated owner internal) 0x005E47A0 CallLuaFunction
- `?CallLuaFunction@@YAXPBD0ZZ` (relocation, complete, single target, 10/10 sites with targets, estimated owner internal) 0x005E47A0 CallLuaFunction
- `?CameraHandoff@PlayerZapTransitionMgr@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007C19D0 Zap_CameraHandoff
- `?CancelActiveCheck@OnlinePassManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004DB8C0 OnlinePassManager_CancelActiveCheck
- `?CancelRequest@HighLevelAIRouteManager@@QAEEPBH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004160B0 HighLevelAIRouteManager_CancelRequest
- `?CancelRequest@HighLevelAIRouteManager@@QAEXPAH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004160B0 HighLevelAIRouteManager_CancelRequest
- `?CancelRequest@LowLevelAIDynamicManager@@QAEEABH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00416150 LowLevelAIDynamicManager_CancelRequest
- `?CancelRequest@LowLevelAIPathManager@@QAEEPBH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00416020 LowLevelAIPathManager_CancelRequest
- `?CapturePlayerPosAndZapLevel@MoodManager@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0049FE40 MoodManager_CapturePlayerPosAndZapLevel
- `?CaptureWorldKeyframe@ReplayGameStateClient@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0074C320 ReplayGameStateClient_CaptureWorldKeyframe
- `?CheckAndResetDevice@D3D9Device@@QAEIE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB2DB0 D3D9Device_CheckAndResetDevice
- `?CheckNeedsReblend@MoodManager@@QAE_NH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A0190 MoodManager_CheckNeedsReblend
- `?CheckTargetVehicleProximityCapture@ZapAutoPilot@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B0600 ZapAutoPilot_CheckTargetVehicleProximityCapture
- `?CityLockBarrierSegment_DistanceToNearestPlayer@@YAMPBUCityLockBarrierSegment@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D3D60 CityLockBarrierSegment_DistanceToNearestPlayer
- `?ClassFactory_MakeObject@@YA?AUClassFactoryHandle@@I@Z` (relocation, complete, single target, 17/17 sites with targets, estimated owner internal) 0x0086A360 ClassFactory_MakeObject
- `?ClassFactory_MakeObject@@YAPAXPAPAXH@Z` (relocation, partial, single observed target, 16/20 sites with targets, estimated owner internal) 0x0086A360 ClassFactory_MakeObject
- `?ClassFactory_MakeObject@@YAPAXPAXI@Z` (relocation, complete, single target, 9/9 sites with targets, estimated owner internal) 0x0086A360 ClassFactory_MakeObject
- `?ClassFactory_MakeObject@@YAXPAPAVVehicleShadowInstance@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0086A360 ClassFactory_MakeObject
- `?ClassFactory_MakeObject@@YAXPAPAXI@Z` (relocation, partial, single observed target, 6/8 sites with targets, estimated owner internal) 0x0086A360 ClassFactory_MakeObject
- `?Clear@AIRoute@@QAEXXZ` (relocation, partial, single observed target, 6/12 sites with targets, estimated owner internal) 0x0044FDB0 thunk_AIRoute_Clear
- `?Clear@AbandonedVehicles@@QAEXXZ` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x007F4950 AbandonedVehicles_Clear
- `?Clear@QuadBatcher@@QAEXXZ` (relocation, partial, single observed target, 4/8 sites with targets, estimated owner internal) 0x005A98E0 QuadBatcher_Clear
- `?ClearActiveArrows@MinimapUnderTrailerArrows@@QAEXXZ` (relocation, partial, single observed target, 2/5 sites with targets, estimated owner internal) 0x0075B560 MinimapUnderTrailerArrows_ClearActiveArrows
- `?ClearAll@NetworkEventMgr@@QAEXE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007A1AF0 NetworkEventMgr_ClearAll
- `?ClearAll@ReplayVehicleManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0074AA30 ReplayVehicleManager_ClearAll
- `?ClearOwnedTargets@ViewportPostProcessContext@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005DF7F0 RenderTargetPool_ClearOwnedTargets_Thunk
- `?ClearPlayerFlashEffect@GameVehicle@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008D3CA0 GameVehicle_ClearPlayerFlashEffect
- `?ClearTextCache@MmDkResourceBridge@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007215C0 UiTextRenderer_ClearCache
- `?ClearTracks@CutsceneScene@@QAEXXZ` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner internal) 0x0081FC30 CutsceneScene_ClearTracks
- `?ClearTrailerPath@TowingLink@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008EB710 TowingLink_ClearTrailerPath
- `?ClearVehicle@PlayerVehicleRegistry@@QAEXE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004934F0 PlayerVehicleRegistry_ClearVehicle
- `?Close@FileLayerSlotTable@@QAEXH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00857770 FileLayerSlotTable_Close
- `?CloseAsync@BinkPlayer@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084FE50 BinkPlayer_CloseAsync
- `?CloseScriptPackage@ScriptLoaderService@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0065A370 ScriptLoader_CloseScriptPackage_Thunk
- `?CollectCandidates@RoadSpawnSearchManager@@QAEXULuaVec4f@@MMPAVRoadSpawnScorerBase@@IPAURoadSpawnCandidateArray@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007FA050 RoadSpawnSearch_CollectCandidates
- `?CollectSpawnCandidates@TrafficLaneTrack@@QAEXPAUTrafficSpawnCandidateList@@M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077ED70 TrafficLaneTrack_CollectSpawnCandidates
- `?CommitAsyncCarrierStep@GameVehicle@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008CDE90 GameVehicle_CommitAsyncCarrierStep
- `?CommitParamBlock@RenderDrawJobHeader@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006C1A10 RenderDrawJobHeader_CommitParamBlock
- `?ComputeAlignedTrailerMatrix@TowingLink@@QAE?AUMat44f@@U2@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E9AD0 TowingLink_ComputeAlignedTrailerMatrix
- `?ComputeAndInjectSteeringInput@ZapAutoPilot@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007B0190 ZapAutoPilot_ComputeAndInjectSteeringInput
- `?ComputeAngularVelocityAtIndex@VehicleTrajectoryBuffer@@QBE?AUVec4@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F2620 VehicleTrajectoryBuffer_ComputeAngularVelocityAtIndex
- `?ComputeClampedOrbitPosition@ZapCamera@@QAEXMMM_N00PAUVec4f@@PAM2@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005B9340 ZapCamera_ComputeClampedOrbitPosition
- `?ComputeClosestBoundaryPoint@CityLockManager@@QAEXPBUVec4f@@@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x007D1000 CityLockManager_ComputeClosestBoundaryPoint
- `?ComputeCornerSpeeds@AIRoute@@QAEXMM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0044D290 AIRoute_ComputeCornerSpeeds
- `?ComputeTransform@CutsceneCharUpdateSlot@@QAEXPAUCharacterUpdateOutput@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00573D30 CutsceneCharUpdateSlot_ComputeTransform
- `?ComputeTransform@OutdoorCharUpdateSlot@@QAEXPAUCharacterUpdateOutput@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0057DA10 OutdoorCharUpdateSlot_ComputeTransform
- `?ComputeUpdate@InCarArmsUpdateSlot@@QAEXPAUCharacterUpdateOutput@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005756E0 InCarArmsUpdateSlot_ComputeUpdate
- `?ComputeUpdate@PedestrianUpdateSlot@@QAEXPAXPAUCharacterUpdateOutput@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0057D4F0 PedestrianUpdateSlot_ComputeUpdate
- `?ComputeUpdate@VehicleOccupantUpdateSlot@@QAEXPAUCharacterUpdateOutput@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0057E9A0 VehicleOccupantUpdateSlot_ComputeUpdate
- `?ComputeWorldBounds@SceneResource@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00581AF0 SceneResource_ComputeWorldBounds
- `?Construct@AnimControlInstance@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0085F5A0 AnimControlInstance_Construct
- `?ConstructWithParam@AIRouteGoal@@QAEXM@Z` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x007DC920 AIRouteGoal_ConstructWithParam
- `?Copy@VehicleWheelContact@@QAEXPBU1@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C1A90 VehicleWheelContact_Copy
- `?CopyToBuffer@NetBitStream@@QAEIPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EC8B0 NetBitStream_CopyToBuffer
- `?Create@CityLockPhysicsWall@@QAEXUVec4f@@0M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D3810 CityLockPhysicsWall_Create
- `?CreateAndInsertSpec@VehicleSpecManager@@QAEXHPBUVehicleSpecResourceInfo@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0086BAB0 VehicleSpecManager_CreateAndInsertSpec
- `?CreateDynamicMesh@GraphicsManager@@QAE_KPBUVertexDeclPosOnly@@HHHUDynamicMeshOwnerRef@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BACD90 GraphicsManager_CreateDynamicMesh
- `?CreateDynamicMesh@GraphicsManager@@QAE_KPBXIIIUMeshGenPtr@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BACD90 GraphicsManager_CreateDynamicMesh
- `?CreateEventInternal@NetworkEventMgr@@QAE?AU?$ObjPtrHandle@VTrafficEventNetObj@@@@ABUTrafficVehicleId@@ABUVec4f@@IHEE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007A2110 NetworkEventMgr_CreateEventInternal
- `?CreateIntelligentCamera@CameraSystem@@QAE?AUCameraPtr@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005AAA50 CameraSystem_CreateIntelligentCamera
- `?CreateLeaveLevel0Task@PlayerZapTransitionMgr@@QAEXM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007C1F40 PlayerZapTransition_CreateLeaveLevel0Task
- `?CreateLocalObject@NetworkController@@QAEXEPAVNetReplicatedObject@@E@Z` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x004E9340 NetworkController_CreateLocalObject
- `?CreatePlayerTargetMarkers@MultiplayerHUD@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D5FD0 MultiplayerHUD_CreatePlayerTargetMarkers
- `?CreateRenderTarget@MinimapManager@@QAEXPAIIII@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0075C500 MinimapManager_CreateRenderTarget
- `?CreateResourceByType@MmDkResourceFactory@@UAEPAVMmDkIResBase@@PAXHH@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x006C9700 MmDk_ResourceFactory_CreateResourceByType
- `?CreateSingleton@ReplayStreamEngine@@SAPAV1@XZ` (relocation, partial, single observed target, 4/5 sites with targets, estimated owner internal) 0x0040A690 Engine_GetSingleton
- `?CreateTextureFromDesc@GraphicsManager@@QAE_KPBUTextureDesc48@@PAPAPAUTextureResource@@PAPAPAUD3DTextureWrapper@@_KH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BAD1C0 GraphicsManager_CreateTextureFromDesc
- `?Ctor@TrafficLaneTrack@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077D8B0 TrafficLaneTrack_Ctor
- `?CutsceneScene_DeserializeCtsn@@YA?AU?$PtrHandle@VCutsceneScene@@@@PBXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0081ED10 CutsceneScene_DeserializeCtsn
- `?Cutscene_ComputeAutoZapLevel@@YA?AUZapLevel@@PAM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00823A20 Cutscene_ComputeZapLevelFromCameraHeight
- `?DBGSendMSG@NetworkController@@QAEXPAVNetMsgBase@@HE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004E5490 Network_DBGSendMSG
- `?DBGSendMSG@NetworkController@@QAEXPAXII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004E5490 Network_DBGSendMSG
- `?DBGSendMSG@NetworkController@@QAEXPBX_NE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004E5490 Network_DBGSendMSG
- `?DeactivateSceneCamera@CameraSceneManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005ADE50 CameraSceneManager_DeactivateSceneCamera
- `?DecodeYawMatrix@StaticPropInstance@@QBE?AUMat44f@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00582D80 StaticPropInstance_DecodeYawMatrix
- `?DefaultErrorSink_GetSingleton@@YAPAVIErrorSink@@XZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x0086A8C0 DefaultErrorSink_GetSingleton
- `?DeleteBehaviour@CameraController@@QAEXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005AC9A0 camera_deleteBehaviour
- `?DeleteSNVById@SNVMgr@@QAEXIH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007A6A90 SNVMgr_DeleteSNVById
- `?DemoteEntryToWreckedPool@Orphanage@@QAE_NPAUOrphanEntry@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00485BE0 Orphanage_DemoteEntryToWreckedPool
- `?DeserializeAllSlots@ScriptedBufferContainer@@QAEXPAVNetBitStream@@@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x004EF4A0 ScriptedBufferContainer_DeserializeAllSlots
- `?DeserializeFromBuffer@InputControlSetManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00503250 InputControlSetManager_DeserializeFromBuffer
- `?DeserializeRecordedEntries@ReplayDirectorTrack@@QAEXPBXM@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0073DC80 ReplayDirectorTrack_DeserializeRecordedEntries
- `?DespawnAndPromotePendingEvent@NetworkEventMgr@@QAEXABUTrafficVehicleId@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007A2500 NetworkEventMgr_DespawnAndPromotePendingEvent
- `?DespawnCutsceneCharacter@CharacterManager@@QAEXPAPAVCutsceneCharacter@@@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x0055A470 CharacterManager_DespawnCutsceneCharacter
- `?Destroy@CAkFilePackage@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084D770 CAkFilePackage_Destroy
- `?DestroyAnchorAndDecrementTier@VehicleSimulationArbiter@@QAEXPAVVehicleSimAnchor@@@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x008F7AA0 VehicleSimulationArbiter_DestroyAnchorAndDecrementTier
- `?DestroyAndFree@VehicleDeletionCallbackNodeDeleter@@QAEXPAUVehicleDeletionCallbackNode@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C4DA0 VehicleDeletionCallbackNode_DestroyAndFree
- `?DestroyObjectImmediate@NetworkController@@QAEXPAVNetReplicatedObject@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004E93F0 NetworkController_DestroyObjectImmediate
- `?DestroyObjectQueued@NetworkController@@QAEXPAVNetReplicatedObject@@@Z` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x004E9380 NetworkController_DestroyObjectQueued
- `?DestroyOrphanVehicle@Orphanage@@QAEXPAUOrphanEntry@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004858A0 Orphanage_DestroyOrphanVehicle
- `?DestroyPlayer@BinkManager@@QAEXPAPAVBinkPlayer@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00850010 BinkManager_DestroyPlayer
- `?DestroyRuntimePropInternal@PropSystem@@QAEXPAURuntimeProp@@I@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00589C50 PropSystem_DestroyRuntimePropInternal
- `?DestroyVehicle@TrafficVehiclePool@@QAE_NPAVTrafficVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077AB30 TrafficVehiclePool_DestroyVehicle
- `?DestroyViewportAndRenderTarget@ShiftRenderOwner@@QAEXPAPAX@Z` (relocation, partial, single observed target, 4/5 sites with targets, estimated owner internal) 0x00699170 ShiftRenderOwner_DestroyViewportAndRenderTarget
- `?Destruct@AIRouteGoal@@QAEXXZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x007DC940 AIRouteGoal_Destruct
- `?Destruct@GpuQueryTracker@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB81D0 GpuQueryTracker_Destruct
- `?Destruct@IndexBufferResource@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB9080 IndexBufferResource_Destruct
- `?Destruct@PropFragmentManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00591240 PropFragmentManager_Destruct
- `?Destruct@ShiftRenderOwner@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00698560 ShiftRenderOwner_Destruct
- `?Destruct@VertexBufferResource@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB9170 VertexBufferResource_Destruct
- `?Destruct@WorldSectorPool@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00583340 WorldSectorPool_Destruct
- `?DetachAIAndReleaseSlot@OnlineOrphanage@@QAE_NPAUOnlineOrphanEntry@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00481EE0 OnlineOrphanage_DetachAIAndReleaseSlot
- `?DetachComponent@NetReplicatedObject@@UAEXU?$ObjPtrHandle@VNetComponent@@@@@Z` (unique_name_candidate, 0/5 sites with targets, estimated owner internal) 0x007A1150 NetReplicatedObject_DetachComponent
- `?DetachRuntimePropInternal@PropSystem@@QAEXPAURuntimeProp@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00589980 PropSystem_DetachRuntimePropInternal
- `?DetachTrailer@GameVehicle@@QAEXE@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008D4290 GameVehicle_DetachTrailer
- `?DetachTrailer@GameVehicle@@QAEX_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008D4290 GameVehicle_DetachTrailer
- `?DetachWheelByIndex@PhysicsVehicle@@QAEXHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00884FC0 PhysicsVehicle_DetachWheelByIndex
- `?DisableAllActions@LobbyPlayerOptionsScreen@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006E8D30 LobbyPlayerOptionsScreen_DisableAllActions
- `?DisableOverlay@PartyBusManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00833A10 PartyBusManager_DisableSessionOverlayState
- `?DismissOrStartCreditBankAnim@SingleplayerHUD@@QAEXUIterator@?$FixedPoolHashMapBase@IUCreditEntry@@$09$0L@$0A@@@E@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006CFEE0 SingleplayerHUD_DismissOrStartCreditBankAnim
- `?DispatchAdd@ScndProviderOwner@@QAEXU?$ObjectHandle@VScndResourceWrapper@@@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00490400 TypedResourceListenerList_DispatchAdd
- `?DispatchAndClear@VehicleDeletionCallbackMap@@QAEXPAVGameVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C4D30 VehicleDeletionCallbackMap_DispatchAndClear
- `?DispatchRead@StatisticsManager@@QAEXHHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004F8BE0 Statistics_dispatchRead
- `?DispatchSimStep@LitterManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00518DE0 LitterManager_DispatchSimStep
- `?DowngradeOccupants@DynamicVehicleActor@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DB040 DynamicVehicleActor_DowngradeOccupants
- `?DrainReleaseQueue@ResourceManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BAE6B0 ResourceReleaseList_Drain
- `?Draw@MenuBackgroundMovie@@QAEXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006DDB60 MenuBackgroundMovie_Draw
- `?DrawSortKey_BuildFromCameraDepth@@YAPAUDrawSortKey@@PAU1@IPBUVec4Ctor@@PBUMat44f@@GEE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0050F6F0 DrawSortKey_BuildFromCameraDepth
- `?DrawWorldAsciiText@UiTextRenderer@@QAEXPBUMat44f@@MMPAXPBDUColorRGBA@@HMH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00722700 UiTextRenderer_DrawWorldAsciiText
- `?DrawWorldUtf16Text@UiTextRenderer@@QAEXPBUMat44f@@MMPAXPBGUColorRGBA@@HMH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00722740 UiTextRenderer_DrawWorldUtf16Text
- `?Eight@ZapLevel@@2U1@B` (relocation, partial, single observed target, 20/27 sites with targets, estimated owner internal) 0x00F2DD8C g_ZapLevel_Eight
- `?EmitFlushMarker@RenderQueueHolder@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB6510 RenderQueue_EmitFlushMarker
- `?EmitTransitionCompleted@ZapEventDispatcher@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AD510 ZapEventDispatcher_EmitTransitionCompleted
- `?EmitTransitionStarted@ZapEventDispatcher@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AD450 ZapEventDispatcher_EmitTransitionStarted
- `?EnableOverlay@PartyBusManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008339E0 PartyBusManager_EnableSessionOverlayState
- `?EndClosePanelsForChain@PhysicsVehicle@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00877370 PhysicsVehicle_EndClosePanelsForChain
- `?EndConnection@PartyBusManager@@QAEX_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008339A0 PartyBusManager_StopConnectionScreen
- `?EndOcclusionQuery@D3D9Device@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BAFE40 D3D9Device_EndOcclusionQuery
- `?Engine_DestroyIntrusiveListServiceSlot@@YAXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0069A2B0 Engine_DestroyIntrusiveListServiceSlot
- `?Engine_DestroyServiceSlot@@YAXH@Z` (relocation, partial, single observed target, 24/31 sites with targets, estimated owner internal) 0x0085D6A0 Engine_DestroyServiceSlot
- `?Engine_DestroyServiceSlotVirtual4@@YAXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008665C0 Engine_DestroyServiceSlotVirtual4
- `?Engine_GetSingleton@@YAPAVEngine@@XZ` (relocation, partial, single observed target, 824/1132 sites with targets, estimated owner internal) 0x0040A690 Engine_GetSingleton
- `?Engine_GetSlot@@YA?AUEngineServiceHandle@@H@Z` (relocation, complete, single target, 16/16 sites with targets, estimated owner internal) 0x004D1910 Engine_GetSlot
- `?Engine_ShutdownSubsystems@@YIXPAVSimWorldSession@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00538B00 Engine_ShutdownSubsystems
- `?EnqueueProfileSignIn@ProfileTaskManager@@QAEEPAUReplayCallbackHandle@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00838360 ProfileTaskManager_EnqueueProfileSignIn
- `?EnsureCommandStats@RenderQueueHolder@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB64D0 RenderQueueHolder_EnsureCommandStats
- `?EnterAudioState@SoundAudioStateService@@QAE_NHIIEE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0053D190 Sound_EnterAudioState
- `?EnterEditCameraModePage@ReplayDirectorHUD@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D9CD0 ReplayDirectorHUD_EnterEditCameraModePage
- `?EnterFootageEditorPage@ReplayDirectorHUD@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D9C70 ReplayDirectorHUD_EnterFootageEditorPage
- `?EnterFrontendAudio@GameSoundManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00544830 GameSoundManager_EnterFrontendAudio
- `?EnterPausedSceneMode@CameraSceneManager@@QAEXHI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005AD9D0 CameraSceneManager_EnterPausedSceneMode
- `?EnumerateProfileDirs@ProfileManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005052A0 ProfileManager_EnumerateProfileDirs
- `?EnvironmentClouds_BindHorizonFadeParams@@YAXPAUShaderParamBlock@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006C3E30 EnvironmentClouds_BindHorizonFadeParams
- `?EnvironmentClouds_BindScrollAndCoverageParams@@YAXPAUShaderParamBlock@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006C3B80 EnvironmentClouds_BindScrollAndCoverageParams
- `?ErrorService_AssertHandler@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unregistered target in atlas) 0x0086A5E0
- `?EulerYXZ_ToMat44@@YAXABUVec3fXYZ@@PAUMat44fOps@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00822BD0 EulerYXZ_ToMat44
- `?EvaluateAndBlendStack@MoodManager@@QAEXPAUMoodState@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A0270 MoodManager_EvaluateAndBlendStack
- `?EvaluateCommandPreview@AIManoeuvreRunner@@QBE?AUAIManoeuvreCommand@@U?$PtrHandleArg@VAIVehicleController@@@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00441820 AIManoeuvreRunner_EvaluateCommandPreview
- `?EvaluateCubicTangent@VehicleTrajectoryKeyframe@@QBE?AUVec4@@MABU1@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F5380 VehicleTrajectoryKeyframe_EvaluateCubicTangent
- `?EvaluateCubicWorldMatrix@VehicleTrajectoryKeyframe@@QBEPAUMat44@@PAU2@MABU1@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F5D70 VehicleTrajectoryKeyframe_EvaluateCubicWorldMatrix
- `?EvaluateEndpointMatrix@RoadOffsetCurve@@QBE?AUMat44f@@IH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0090BE40 RoadOffsetCurve_EvaluateEndpointMatrix
- `?EvaluateEndpointMatrix@RoadSplineSpan@@QBE?AUMat44f@@H@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00911740 RoadSplineSpan_EvaluateEndpointMatrix
- `?EvaluateEndpointPosition@JunctionLaneBezier@@QBE?AUVec4f@@HPBVRoadLane@@H0H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0090C3E0 JunctionLaneBezier_EvaluateEndpointPosition
- `?EvaluateEndpointPosition@RoadSplineSpan@@QBE?AUVec4f@@H@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x009119D0 RoadSplineSpan_EvaluateEndpointPosition
- `?EvaluateMatrix@TrafficLaneConnector@@QBE?AUMat44fWords@@M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0090E6B0 TrafficLaneConnector_EvaluateMatrix
- `?EvaluateMatrixAtDistance@RoadLane@@QBE?AUMat44fWords@@MIPAURoadSplineSpanCache@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0090DD60 RoadLane_EvaluateMatrixAtDistance
- `?EvaluateMatrixAtDistanceEx@RoadSplineSpan@@QBEXPAUMat44f@@UVec4f@@PBURoadSplineSubsegCache@@PAU4@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00911540 RoadSplineSpan_EvaluateMatrixAtDistanceEx
- `?EvaluatePosition@JunctionLaneBezier@@QBE?AUVec4f@@MMPBVRoadLane@@H0H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0090C550 JunctionLaneBezier_EvaluatePosition
- `?EvaluatePositionAtDistance@TrafficLaneTrack@@QBE?AUVec4f@@MPAUTrafficSplineEvalCache@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0076ACD0 TrafficLaneTrack_EvaluatePositionAtDistance
- `?EvaluatePositionAtDistanceEx@RoadSplineSpan@@QBE?AUVec4f@@U2@PBURoadSplineSubsegCache@@PAU3@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x009117C0 RoadSplineSpan_EvaluatePositionAtDistanceEx
- `?EvaluateTransformAtDistance@TrafficLaneTrack@@QBE?AUMat44f@@MPAUTrafficSplineEvalCache@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0076ABD0 TrafficLaneTrack_EvaluateTransformAtDistance
- `?EvictActiveEntryForNew@Orphanage@@QAE_NPAUOrphanEntry@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00486840 Orphanage_EvictActiveEntryForNew
- `?EvictEntryTransitive@UiTextureAtlasCache@@QAEXPAUAtlasEntry@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00728A80 UiTextureAtlasCache_EvictEntryTransitive
- `?EvidenceBoardData_SpoolLoadBoard@@YAXPAUEvidenceBoardDef@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0083FDD0 EvidenceBoardData_SpoolLoadBoard
- `?EvidenceBoardData_SpoolUnloadBoard@@YAXPAUEvidenceBoardDef@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0083FF60 EvidenceBoardData_SpoolUnloadBoard
- `?EvidenceBoardDb_Reset@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008401B0 EvidenceBoardData_ReleaseLoadedData
- `?Execute@ZapEvent_OnArriveLevel0@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007C4B70 ZapTransition_OnArriveLevel0
- `?Execute@ZapEvent_OnExitZap@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007C4230 ZapEvent_OnExitZap_Execute
- `?Execute@ZapEvent_OnLeaveLevel@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007C4110 ZapEvent_OnLeaveLevel_Execute
- `?Execute@ZapEvent_OnLevelChanged@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007C4480 ZapTransition_OnLevelChanged
- `?ExecuteConsumerQueue@RenderQueueFacade@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB82A0 RenderQueueFacade_ExecuteConsumerQueue
- `?ExecuteRestore@ReplayTrafficSpoolerProxy@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0074BA20 TrafficSpooler_restore
- `?ExitState@SoundAudioStateService@@QAE_NH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0053D1E0 SoundAudioStateService_ExitState
- `?ExplodeSingle@GameVehicle@@QAEHIMM_N0@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x008D7330 GameVehicle_ExplodeSingle
- `?FelonyChaseSettings_ParseLuaField@@YAXPAUlua_State@@PAUFelonyChaseSettings@@UFixedString132@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00683AE0 FelonyChaseSettings_ParseLuaField
- `?FelonyGetawaySettings_ParseLuaField@@YAXPAUlua_State@@PAUFelonyGetawaySettings@@UFixedString132@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00685AD0 FelonyGetawaySettings_ParseLuaField
- `?FileLayer_SectorSize@@YAIXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00857620 FileLayer_SectorSize
- `?FileLayer_Seek@@YAHHI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00857490 FileLayer_Seek
- `?FileLayer_WaitWhileBusy@@YAXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008FB080 FileLayer_WaitWhileBusy
- `?FillAudioRecord@PhysicsVehicle@@QBEXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00873150 PhysicsVehicle_FillAudioRecord
- `?FilmDirectorUI_HandleCancelUploadChoice@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007424A0 FilmDirectorUI_HandleCancelUploadChoice
- `?FilmDirectorUI_HandleConfirmDialogEvent@@YAXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00740FA0 FilmDirectorUI_HandleConfirmDialogEvent
- `?FilmDirectorUI_HandleOkDialogEvent@@YAXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00740F40 FilmDirectorUI_HandleOkDialogEvent
- `?FilmDirectorUI_HandleSaveOverwriteChoice@@YAXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00740E60 FilmDirectorUI_HandleSaveOverwriteChoice
- `?FilmDirectorUI_HandleSaveRetryChoice@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00740E90 FilmDirectorUI_HandleSaveRetryChoice
- `?Find@TextureManager@@QAEE_KPAUTextureInfo@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BAC620 TextureMgr_Find
- `?FindAction@InputActionMap@@QAE?AUInputActionHandle@@I@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00861BE0 InputActionMap_FindAction
- `?FindActiveTrackByUid@CutsceneScene@@QAE?AU?$PtrHandle@VCutsceneTrackBase@@@@I@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0081EAA0 CutsceneScene_FindActiveTrackByUid
- `?FindClosestRoad@RoadAtlas@@QBEPBVRoadSegment@@PBULuaVec4f@@P6A_NPBV2@@ZPAM3PAURoadSampleHint@@M@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00906580 Atlas_ClosestRoadIndexAndDistanceAlong
- `?FindControllerByVehicle@AIManager@@QAE?AUAIVehicleControllerHandle@@UVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0040D590 AIManager_FindControllerByVehicle
- `?FindHighestOverlappingRoad@RoadProjectionQuery@@QAEPAVRoadSegment@@PBUVec4f@@PAUZapRoadProjection@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DD1C0 RoadProjection_FindHighestOverlappingRoad
- `?FindIterAtDistance@TrafficLaneTrack@@QBE?AUTrafficSplineIter@@MPAUTrafficSplineEvalCache@@0@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0076A510 TrafficLaneTrack_FindIterAtDistance
- `?FindMatrixHandle@RenderViewTable@@QAEIUShaderViewId@@H@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00BB85A0 RenderViewTable_FindMatrixHandle
- `?FindNearestSlot@TrafficLaneTrack@@QAE?AUTrafficSlotHandle@@MPBUTrafficSlotSearchFilter@@PAXPAM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077CCC0 TrafficLaneTrack_FindNearestSlot
- `?FindNearestVehicleInList@ZapTargetSelector@@QBE_NABU?$FixedList@PAVGameVehicle@@$09@@PAUGameVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007C3190 ZapTargetSelector_FindNearestVehicleInList
- `?FindNearestVehicleInRadius@GameVehicleManager@@QAE?AUGameVehicleHandle@@UVec4f@@MPAVIVehicleSearchFilter@@_N2@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C6D10 GameVehicleManager_FindNearestVehicleInRadius
- `?FindNodeByRoad@AIRoute@@QBE?AUAIRouteIterator@@ABUAIRoadHandle@@HE@Z` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x0044F610 AIRoute_FindNodeByRoad
- `?FindOrInsertSlot@InputActionDigitalPoolOps@@QAEPAUInputActionDigitalSlotVal@@PBH@Z` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x00861FB0 InputActionMap_FindOrInsertDigitalSlot
- `?FindPlayerEngineSound@VehicleAudioManager@@QAEPAVVehicleEngineSound@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00555E40 VehicleAudioManager_FindPlayerEngineSound
- `?FindRaceById@RaceManager@@QBE?AURaceHandle@@ABH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DF830 RaceManager_FindRaceById
- `?FindRaceById@RaceManager@@QBE?AURaceHandle@@ABI@Z` (relocation, complete, single target, 13/13 sites with targets, estimated owner internal) 0x007DF830 RaceManager_FindRaceById
- `?FindSlotByLaneAndVehicleId@TrafficLaneTrack@@QAE?AUTrafficSlotHandle@@HH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077EBF0 TrafficLaneTrack_FindSlotByLaneAndVehicleId
- `?FindSlotByTrafficVehicle@TrafficLaneTrack@@QAE?AUTrafficSlotHandle@@PAVTrafficVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077ECF0 TrafficLaneTrack_FindSlotByTrafficVehicle
- `?FindSubsegmentForDistance@RoadSplineSpan@@QBEHUVec4f@@PBURoadSplineSubsegCache@@PAU3@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x009102B0 RoadSplineSpan_FindSubsegmentForDistance
- `?FindTrackByUid@CutsceneScene@@QAE?AU?$PtrHandle@VCutsceneTrackBase@@@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0081EA60 CutsceneScene_FindTrackByUid
- `?FindTrafficSet@TrafficSettingsTable@@QAEPAURoadAtlasTrafficSetEntry@@I@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x0040A780 RoadAtlasHashMap_Find
- `?Five@ZapLevel@@2U1@B` (relocation, partial, single observed target, 18/25 sites with targets, estimated owner internal) 0x00F2DD80 g_ZapLevel_Five
- `?FlushAndDraw@VehicleLightFlareRenderer@@QAEXU?$PtrHandle@URenderView@@@@IPAURenderParamStack@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0050BC00 VehicleLightFlareRenderer_FlushAndDraw
- `?FlushExpired@BufferRecyclePool@@QAEEPAUExpiredMeshUidList@@_K@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBE170 BufferRecyclePool_FlushExpired
- `?FlushExpired@TextureRecyclePool@@QAEEPAUExpiredTextureUidList@@_K@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBDF40 TextureRecyclePool_FlushExpired
- `?FlushLuaCallbacks@MoodManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0049F810 MoodManager_FlushLuaCallbacks
- `?FlushStateCaches@D3D9Device@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BAF7E0 D3D9Device_FlushStateCaches
- `?FlushTerrainSegment@GameplayDrivingTracker@@QAEXXZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x007D8C90 GameplayDrivingTracker_FlushTerrainSegment
- `?ForceDetachablePanelsState@PhysicsVehicle@@QAEXIHMIII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00880420 PhysicsVehicle_ForceDetachablePanelsState
- `?ForceOffTrackState@DynamicVehicleActor@@QAEXM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DDE00 DynamicVehicleActor_ForceOffTrackState
- `?FormatReport@GraphicsProfiler@@QAEEPAX0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBE700 GraphicsProfiler_FormatReport
- `?Four@ZapLevel@@2U1@B` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x00F2DD7C g_ZapLevel_Four
- `?FrameHighHandleBank_Reset@ResourceObjectPoolOwner@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB4F80 FrameHighHandleBank_Reset
- `?Free@ResourceObjectPoolOwner@@QAEXPAX@Z` (relocation, partial, single observed target, 4/5 sites with targets, estimated owner internal) 0x00BB4EE0 ResourceObjectPool_Free
- `?FreeTrailComponent@VehicleComponentMgr@@QAEXPAPAVVehicleTrailComponent@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008E5BB0 VehicleComponentMgr_FreeTrailComponent
- `?FromRenderBoundsBox@AABB@@QAEXUVec4Ex@@000@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BA39F0 AABB_FromRenderBoundsBox
- `?GameVehicleResource_ComputeDisplayedSpeed@@YAMM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008994F0 GameVehicleResource_displayedTopSpeed
- `?Game_LuaAlloc@@YAPAXPAX0II@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005E4AB0 Game_LuaAlloc
- `?GetActionBindingIcon@InputControlSetManager@@QBEIHHH_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00502150 InputControlSetManager_GetActionBindingIcon
- `?GetActiveRenderTarget@MinimapManager@@QAEPAPAVRenderTarget@@PAPAV2@H@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0075C650 MinimapManager_GetActiveRenderTarget
- `?GetAxisValue@InputMgr@@QAEMHI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008503B0 InputMgr_GetAxisValue
- `?GetBoolConfig@OnlineGameConfig@@QAEEPBD0@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x004C4140 OnlineGameConfig_GetBoolConfig
- `?GetBuffer@ScriptedBufferContainer@@QAEXAAPAVScriptedBuffer@@E@Z` (relocation, complete, single target, 11/11 sites with targets, estimated owner internal) 0x004EF300 ScriptedBufferContainer_GetBuffer
- `?GetButtonValue@InputMgr@@QAEMHI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00851210 InputMgr_GetButtonValue
- `?GetCarriagewayEdgeAtEnd@RoadSplineSpan@@QBE?AUVec4f@@EH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x009104A0 RoadSplineSpan_GetCarriagewayEdgeAtEnd
- `?GetComponent@NetReplicatedObject@@UAE?AU?$ObjPtrHandle@VNetComponent@@@@H@Z` (unique_name_candidate, 0/5 sites with targets, estimated owner internal) 0x007A1110 NetReplicatedObject_GetComponent
- `?GetCurrentCultureCode@OnlineLocale@@QAEPBDXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004D1F10 OnlineLocale_GetCurrentCultureCode
- `?GetDigitalAction@InputActionMap@@QAE?AUDigitalActionState@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00861AC0 InputActionMap_GetDigitalAction
- `?GetDisplayModeResolution@D3D9Device@@QAEIIPAI0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB01E0 D3D9Device_GetDisplayModeResolution
- `?GetDynamicsVec4_ABC50@PhysicsVehicle@@QBE?AUVec4f@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00871BB0 PhysicsVehicle_GetDynamicsVec4_ABC50
- `?GetEffectiveWeightTransfer@DynamicVehicleActor@@QBEMXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DB540 DynamicVehicleActor_GetEffectiveWeightTransfer
- `?GetEffectiveZapLevelFloat@MoodManager@@QAEMH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0049FDD0 MoodManager_GetEffectiveZapLevelFloat
- `?GetFilteredWorldAccel@VehicleDynamics@@QBE?AUVec4f@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008AD670 VehicleDynamics_GetFilteredWorldAccel
- `?GetFogShaderParams@EnvironmentLightingState@@QAEXPAUVec4f@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00498650 EnvironmentLighting_GetFogShaderParams
- `?GetFrameAtDistance@RoadSegment@@QBE?AUMat44f@@MPAURoadSampleHint@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x009081F0 RoadSegment_GetFrameAtDistanceInPlace
- `?GetHeading@DynamicVehicleActor@@QBEMXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DC180 DynamicVehicleActor_GetHeading
- `?GetInstance@DefaultRenderStates@@SAPAU1@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBC410 DefaultRenderStates_GetInstance
- `?GetInstance@GraphicsProfiler@@SAPAU1@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBE920 GraphicsProfiler_GetInstance
- `?GetInstance@RenderQueueProfiler@@SAPAU1@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BC5110 RenderQueueProfiler_GetInstance
- `?GetInterpolatedWorldMatrix@DynamicVehicleActor@@QBE?AUMat44f@@M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DB870 DynamicVehicleActor_GetInterpolatedWorldMatrix
- `?GetName@LuaReflectionModuleBase@@UAEPBDXZ` (name_only, 0/36 sites with targets, estimated owner unknown)
- `?GetOrCreate@VertexDeclarationCache@@QAEPAUD3D9VertexDeclaration@@PBUVertexElementDescSpan@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBFD30 VertexDeclarationCache_GetOrCreate
- `?GetOrCreateShotAtPlayhead@FilmDirectorUI@@QAE?AUDirectorShotRef@@XZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x007414B0 FilmDirectorUI_GetOrCreateShotAtPlayhead
- `?GetOuterEdgeAtEnd@RoadSplineSpan@@QBE?AUVec4f@@EH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00910930 RoadSplineSpan_GetOuterEdgeAtEnd
- `?GetPlayerPosition3D@PlayerGamePlay@@QAE?AUVec4f@@E@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00782EF0 PlayerGamePlay_GetPlayerPosition3D
- `?GetPlayerPosition@PlayerVehicleMgr@@QAEPAUVec4fInit@@PAU2@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007A7B30 player_position
- `?GetPlayerRank@OnlineRaceManager@@QAEHI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DEBB0 OnlineRaceManager_GetPlayerRank
- `?GetPlayerVehicle@PlayerVehicleMgr@@QAE?AU?$PtrHandle@VGameVehicle@@@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007A7650 PlayerVehicleMgr_GetPlayerVehicle
- `?GetPlayerVelocity@PlayerVehicleMgr@@QBE?AUVec4f@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007A7400 player_speed_or_velocity
- `?GetSettings@FelonyChaseManager@@QAEPBUFelonyChaseSettings@@PAVGameVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00801690 FelonyChaseManager_GetSettings
- `?GetSingleton@CityInitData@@SAPAU1@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00498360 CityInitData_GetSingleton
- `?GetSlotPtr@EngineSlotRegistry@@QAEPAPAXH@Z` (relocation, partial, single observed target, 3/5 sites with targets, estimated owner internal) 0x0040A720 Engine_GetSlotPtr
- `?GetStartCheckpointIndex@RaceInstance@@QAEIXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007E6E50 RaceInstance_GetStartCheckpointIndex
- `?GetSubsegmentEndPosition@RoadSplineSpan@@QBE?AUVec4f@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00910E50 RoadSplineSpan_GetSubsegmentEndPosition
- `?GetSubsegmentStartPosition@RoadSplineSpan@@QBE?AUVec4f@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00910DF0 RoadSplineSpan_GetSubsegmentStartPosition
- `?GetSurfaceLevel@D3DTextureWrapper@@QAEXPAUD3DSurfaceView@@I@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00BB8D20 D3DTextureWrapper_GetSurfaceLevel
- `?GetTextureObject@ViewportPostProcessContext@@QAE?AUTextureHandle@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005DF370 RenderTargetPool_GetTextureObject
- `?GetTransformAtDistanceAndLateralEx@RoadSegment@@QBE?AUMat44f@@MMPBURoadSampleHint@@PAU3@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00908210 Atlas_RoadTransformationAtDistanceAlongAndDistanceAcross
- `?GetTypeId@MmDkIResBase@@UAEIXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?GetUnlockedPlaylistCount@PartyBusManager@@QAEIXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00831880 PartyBusManager_GetUnlockedPlaylistCount
- `?GetVehicleRoadLocationSimple@AIRoadNetwork@@QBE?AUAIRoadHandle@@U?$PtrHandleArg@VGameVehicle@@@@PAM1@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0047BAA0 AIRoadNetwork_GetVehicleRoadLocationSimple
- `?GetVelocity@GameVehicle@@QAEPBUVec4f@@XZ` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x008D4470 GameVehicle_GetVelocity
- `?GetViewportCamera@PlayerVehicleMgr@@QAE?AUCameraHandle@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007A7990 PlayerVehicleMgr_GetViewportCamera
- `?GetWheelSurfaceTypes@DynamicVehicleActor@@QBE_NPAHI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DB490 DynamicVehicleActor_GetWheelSurfaceTypes
- `?GraphicsParentArena_Shutdown@D3D9Device@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BAF420 GraphicsParentArena_Shutdown
- `?HandleCharInput@MmDkInputDriver@@QAEXPAVMmDkMenu@@IIH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007192C0 MenuInput_HandleCharInput
- `?HandleMouseWheel@MmDkInputDriver@@QAEXPAVMmDkMenu@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00719600 MenuInput_HandleMouseWheel
- `?HandleVirtualKey@MmDkInputDriver@@QAEXPAVMmDkMenu@@III@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00719650 MenuInput_HandleVirtualKey
- `?HasTransitionForEvent@AnimControlInstance@@QAE_NABUAnimEventKey@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0085E2E0 AnimControlInstance_HasTransitionForEvent
- `?Init@IZapTransitionTask@@UAEXPAVPlayerZapController@@@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?Init@InputControlMap@@QAEXIPAUCompiledActionTable@@PAXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00863030 InputControlMap_Init
- `?Init@LitterManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00518970 LitterManager_Init
- `?Init@ParticleRibbonPool@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00515220 ParticleRibbonPool_Init
- `?Init@PhysicsPropFragment@@QAE_NPBX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00593440 PhysicsPropFragment_Init
- `?Init@PlayerZapTransitionMgr@@UAEXPAVPlayerZapController@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007C1910 PlayerZapTransitionMgr_Init
- `?Init@VehicleShadowInstance@@QAEX_KPAVGameVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00534E00 VehicleShadowInstance_InitFromVehicle
- `?Init@ZapCameraHeightController@@UAEXPAVPlayerZapController@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007B6170 ZapCameraHeightController_Init
- `?Init@ZapCameraRoadBoundaryController@@UAEXPAVPlayerZapController@@@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?Init@ZapCameraTargetController@@UAEXPAVPlayerZapController@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007C04A0 ZapCameraTargetController_Init
- `?Init@ZapSpawnValidator@@UAEXPAVPlayerZapController@@@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?Init@ZapTimeController@@UAEXPAVPlayerZapController@@@Z` (unique_name_candidate, 0/2 sites with targets, estimated owner internal) 0x007BD9B0 ZapTimeController_Init
- `?Init@ZapTransitionTask_EnterLevel0@@QAEXPAVPlayerZapController@@UGameVehicleHandle@@EEEEEEPBUVec4f@@M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007C8870 ZapTransitionTask_EnterLevel0_Init
- `?Init@ZapVisualController@@UAEXPAVPlayerZapController@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007B8D80 ZapVisualController_Init
- `?InitCapabilityFlags@VehicleLightSlot@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008E65D0 VehicleLightSlot_InitCapabilityFlags
- `?InitConstrained@PhysicsPropFragment@@QAE_NPBX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00593740 PhysicsPropFragment_InitConstrained
- `?InitDefault@ZapTransitionTask_EnterLevel0BaseExtern@@UAEXPAVPlayerZapController@@@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?InitExtended@ZapTransitionTask_EnterLevel0Base@@UAEXPAVPlayerZapController@@UGameVehicleHandleCopy@@EEEEPBUVec4f@@M@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007CAFF0 ZapTransitionTask_EnterLevel0Base_InitExtended
- `?InitExtended@ZapTransitionTask_EnterLevel0BaseExtern@@UAEXPAVPlayerZapController@@UGameVehicleHandle@@EEEEPBUVec4f@@M@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007CA420 ZapTransitionTask_EnterLevel0BaseExtern_InitExtended
- `?InitFlowWaveToTime@TrafficLaneTrack@@QAEXMEM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077E110 TrafficLaneTrack_InitFlowWaveToTime
- `?InitMetadata@LuaModule_Garages@@UAEXPAUlua_State@@@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?InitMetadata@ZapHighlightLuaModule@@UAEXPAUlua_State@@@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?Initialize@BaseCamera@@QAEXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005B5A20 BaseCamera_Initialize
- `?Initialize@BonnetCamera@@QAEXIPAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005CD460 BonnetCamera_Initialize
- `?Initialize@DriverEyeCamera@@QAEXIPAXIH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005B7C70 DriverEyeCamera_Initialize
- `?Initialize@DriverEyeTargetCamera@@QAEXIPAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005B8E20 DriverEyeTargetCamera_Initialize
- `?Initialize@DynamicVehicleBumperCamera@@QAEXIPAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005B5630 DynamicVehicleBumperCamera_Initialize
- `?Initialize@DynamicVehicleChaseCamera@@QAEXIPAXIH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005B09C0 DynamicVehicleChaseCamera_Initialize
- `?Initialize@RenderTarget@@QAEXPBX@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00BBCFE0 RenderTargetSet_Initialize
- `?Initialize@RenderView@@QAEPAU1@PAURenderTarget@@IE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB4200 RenderViewport_Initialize
- `?Initialize@ResourceHashMap@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BAEE50 ResourceHash_Construct
- `?Initialize@SceneViewportLayer@@QAEXPAVCityRenderView@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005A88E0 SceneViewportLayer_Initialize
- `?Initialize@SubtitleManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00496370 SubtitleManager_Initialize
- `?Initialize@VehicleChaseTargetCamera@@QAEXIPAX0I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005B4720 VehicleChaseTargetCamera_Initialize
- `?InputControlDesc_Evaluate@@YAMPAPBEIHH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00863350 InputControlDesc_Evaluate
- `?InputControllers_FlushState@@YAXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0079E3F0 InputControllers_FlushState
- `?Insert@BufferRecyclePool@@QAEEI_KPAUExpiredMeshUidList@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBE540 BufferRecyclePool_Insert
- `?Insert@TextureRecyclePool@@QAEEI_KPAUExpiredTextureUidList@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBE2E0 TextureRecyclePool_Insert
- `?InsertBefore@CollisionSeverityMap@@QAE?AUCollisionSeverityIter@@PAUCollisionSeverityNode@@ABUCollisionSeverityKV@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007EE0F0 KeyedMap36_Insert
- `?IntToString@LuaEnumTable@@QAEPBDPAUlua_State@@H@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0063ED70 LuaEnumTable_IntToString
- `?InterpolateRuntimePropTransform@PropSystem@@QAEXPAURuntimeProp@@PBXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00589AF0 PropSystem_InterpolateRuntimePropTransform
- `?InvertRigidAffine@Mat44fOps@@QAEXABUMat44f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004376E0 Mat4_InvertRigidAffine
- `?InvertRigidAffine@Mat44fOps@@QAEXPBUMat44f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004376E0 Mat4_InvertRigidAffine
- `?InvertRigidAffine@Mat44fOps@@QAEXPBV1@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004376E0 Mat4_InvertRigidAffine
- `?IsCameraInsideVehicleBounds@PlayerZapController@@QAE_NIPAVGameVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007CD150 ZapCamera_IsInsideVehicleBounds
- `?IsCurrentThread@ThreadAffinityGuard@@QAEEXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x008FC840 ThreadAffinityGuard_IsCurrentThread
- `?IsEntityLoaded@SpoolSystem@@QAE_NHG@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0059CFC0 SpoolManager_IsLoaded
- `?IsEventFromLocalPartyMember@PartySessionService@@QAEEPBUOnlineSessionInviteData@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004CBDD0 PartySessionService_IsEventFromLocalPartyMember
- `?IsEventTypeEnabled@TrafficEventsManager@@QAE_NH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007EDB20 TrafficEventsManager_IsEventTypeEnabled
- `?IsFileSentPageActive@ReplayDirectorHUD@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D9A00 ReplayDirectorHUD_IsFileSentPageActive
- `?IsIdle@Win32AsyncFile@@QAE_NXZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x0085AB10 Win32AsyncFile_IsIdle
- `?IsLoaded@SpoolManager@@QBE_NII@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0059CFC0 SpoolManager_IsLoaded
- `?IsLoaded@SpoolSystem@@QAE_NHG@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x0059CFC0 SpoolManager_IsLoaded
- `?IsLoaded@SpoolSystem@@QAE_NHI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0059CFC0 SpoolManager_IsLoaded
- `?IsLocationResident@SpoolCentreManager@@QAE_NPBULuaVec2f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0059F3A0 spoolsystem_IsLocationResident
- `?IsMissionVehicleLoaded@TrafficSpooler@@QAE_NH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005A6EA0 TrafficSpooler_IsMissionVehicleLoaded
- `?IsNoAccountWarningActive@ReplayDirectorHUD@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D9980 ReplayDirectorHUD_IsNoAccountWarningActive
- `?IsOpen@GearSocket@@UAE_NXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?IsOpen@GearSocketDerivedA@@UAE_NXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?IsOpen@GearSocketDerivedB@@UAE_NXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?IsOrthonormalUpper3x3@Mat44fEx@@QBE_NM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00513F10 Mat4_IsOrthonormalUpper3x3
- `?IsProblemSendingWarningActive@ReplayDirectorHUD@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D9A40 ReplayDirectorHUD_IsProblemSendingWarningActive
- `?IsSendingFileActive@ReplayDirectorHUD@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D99C0 ReplayDirectorHUD_IsSendingFileActive
- `?IsSplitScreenActive@SplitScreenManager@@QAE_NXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00846DB0 player_isSplitScreenActive
- `?IsStalled@SpoolSystem@@QAEIXZ` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x0059C690 spoolsystem_IsStalled
- `?IsUplayEnabledForRegion@UplayManager@@QAEEXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004D4560 UplayManager_IsUplayEnabledForRegion
- `?IsVehicleOrTrailerInFrustum@Orphanage@@QAE_NPBUOrphanEntry@@PBUCameraFrustum@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00484690 Orphanage_IsVehicleOrTrailerInFrustum
- `?IsVehicleZappable@ZapTargetSelectorFull@@QAE_NUGameVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007C3390 ZapTargetSelector_IsVehicleZappable
- `?JoinLanSessionByIndex@QuazalSessionBrowser@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004E0830 QuazalSessionBrowser_JoinLanSessionByIndex
- `?LaneTrackData_ThreadProc@@YAXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F0AF0 LaneTrackData_ThreadProc
- `?LeaveAndResetCallContext@QuazalSessionBrowser@@QAEXXZ` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x004DFA50 QuazalSessionBrowser_LeaveAndResetCallContext
- `?LeaveParty@PartySessionService@@QAEX_N@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x004CBD40 PartySessionService_LeaveParty
- `?LeaveSession@MatchmakingSearchMgr@@QAEX_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004B85C0 MatchmakingSearchMgr_LeaveSession
- `?LitterManager_RenderNodeCallbackThunk@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00519630 LitterManager_RenderNodeCallbackThunk
- `?LoadBandConfigFromLua@MatchmakingSearchMgr@@QAEEXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004B8910 MatchmakingBandConfig_LoadFromLua
- `?LoadBankAsync@SoundBankManager@@QAE_NIH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084BC00 SoundBankManager_LoadBankAsync
- `?LoadBuffer@NetBitStream@@QAEXPBXII@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004EC1B0 NetBitStream_LoadBuffer
- `?LoadControlSetTextFile@InputControlSetManager@@QAE_NHPBD@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x005024A0 InputControlSetManager_LoadControlSetTextFile
- `?LoadForceFeedbackIni@ProfileManager@@QAEXEE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00505660 ProfileManager_LoadForceFeedbackIni
- `?LoadOrResetControlsAndFFB@ProfileManager@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x005058D0 ProfileManager_LoadOrResetControlsAndFFB
- `?LoadSyncConfigFromLua@NetZSessionManager@@QAEEXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004DC560 NetZSessionManager_LoadSyncConfigFromLua
- `?LoadingPump_TickOnce@@YAXXZ` (relocation, complete, single target, 6/6 sites with targets, estimated owner internal) 0x00836060 LoadingPump_TickOnce
- `?LoadingPump_WaitForAsyncSpoolQueue@@YAXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008360C0 LoadingPump_WaitForAsyncSpoolQueue
- `?LockCutscenePhysics@DynamicVehicleActor@@QAEHXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DC7C0 DynamicVehicleActor_LockCutscenePhysics
- `?LookupById@StringManager@@QAEPBGI@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x008352B0 StringManager_LookupById
- `?LookupByStr@StringManager@@QAEPB_WPBD@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008353A0 StringManager_LookupByStr
- `?LookupEntryA@AnimEntryLookup@@QAE?AU?$PtrHandle@VAnimEntryA@@@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00861660 AnimResourceBank_LookupEntryA
- `?LookupEntryB@AnimResourceBankB@@QAE?AU?$PtrHandle@VAnimEntryB@@@@IPAVAnimEntryA@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00847130 AnimClipBankPool_FindClip
- `?LuaCallback_InvokeInt@@YAXPAXHI@Z` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x0064B3A0 LuaCallback_InvokeInt
- `?LuaCallback_InvokeVoid@@YAXPAUlua_State@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0064B350 LuaCallback_InvokeVoid
- `?LuaCallback_InvokeVoid@@YAXPAXH@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x0064B350 LuaCallback_InvokeVoid
- `?LuaCallback_ReleaseRef@@YAXPAUlua_State@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0064B3F0 LuaCallback_ReleaseRef
- `?LuaCallback_ReleaseRef@@YAXPAXH@Z` (relocation, partial, single observed target, 16/24 sites with targets, estimated owner internal) 0x0064B3F0 LuaCallback_ReleaseRef
- `?LuaController_ShutdownCameraActionMaps@@YAXXZ` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner internal) 0x0060DC00 LuaController_ShutdownCameraActionMaps
- `?LuaController_Step@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0060DBC0 LuaController_Step
- `?Lua_IsGameVehicleUserdata@@YAHPAUlua_State@@H@Z` (relocation, complete, single target, 13/13 sites with targets, estimated owner internal) 0x0064FA80 Lua_IsGameVehicleUserdata
- `?Lua_PrintCallback@@YAHPAUlua_State@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005E9180 Lua_PrintCallback
- `?Lua_PushGameVehicle@@YAXPAUlua_State@@UGameVehicleHandle@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x006504E0 Lua_PushGameVehicle
- `?Lua_PushGameVehicle@@YAXPAUlua_State@@UGameVehicleHandleCopy@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x006504E0 Lua_PushGameVehicle
- `?Lua_PushGameVehicle@@YAXPAUlua_State@@UVehicleHandle@@@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x006504E0 Lua_PushGameVehicle
- `?Lua_RegisterAllLibraries@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005E4C70 Lua_RegisterAllLibraries
- `?Lua_UnregisterAllLibraries@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005E69C0 Lua_UnregisterAllLibraries
- `?Lua_UnwrapGameVehicle@@YA?AUVehicleHandle@@PAUlua_State@@H@Z` (relocation, complete, single target, 8/8 sites with targets, estimated owner internal) 0x0064FB00 Lua_UnwrapGameVehicle
- `?Lua_UnwrapGameVehicleOut@@YAPAUVehicleHandle@@PAU1@PAUlua_State@@H@Z` (relocation, complete, single target, 5/5 sites with targets, estimated owner internal) 0x0064FB00 Lua_UnwrapGameVehicle
- `?Mat34_UnpackTwoAxisCompressed@@YAPAUMat34f@@PAU1@PBUVec4f@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00564700 Mat34_UnpackTwoAxisCompressed
- `?Mat3x3_ToQuaternion@@YA?AUVec4f@@ABUMat34f@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x006BE810 Mat3x3_ToQuaternion
- `?Mat4_InterpolateBasisAndPos@@YAPAUMat44@@PAU1@ABU1@1MHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BA86E0 Mat4_InterpolateBasisAndPos
- `?Mat4_InterpolateBasisAndPos@@YAPAUMat44f@@PAU1@PBU1@1MHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BA86E0 Mat4_InterpolateBasisAndPos
- `?Mat4_Lerp@@YAXPAUMat44fEx@@PBU1@1M@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x005105F0 Mat4_Lerp
- `?MeasureSerializedSize@ScriptedBufferContainer@@SAHPAVNetBitStream@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004EEDA0 ScriptedBufferContainer_MeasureSerializedSize
- `?MigrateSNOToLocal@NetworkController@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004E6950 SNO_migrateToLocal
- `?MmDkScript_RegisterCustomFunctions@@YAXPAVMmDkMenu@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007207E0 MmDkScript_RegisterCustomFunctions
- `?MountCoreArchives@LevelChunkLoader@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0048A5A0 LevelChunkLoader_MountCoreArchives
- `?MovieDraw@MoviePlayer@@QAEXPAXMMMMPBUMat44f@@II@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0076C5D0 MovieDraw
- `?MspaceAlloc_HermesCallback@@YAPAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A3A40 MspaceAlloc_HermesCallback
- `?MspaceAlloc_QuazalCallback@@YAPAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A3AA0 MspaceAlloc_QuazalCallback
- `?MspaceRealloc_HermesCallback@@YAPAXPAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A3A60 MspaceRealloc_HermesCallback
- `?MspaceRealloc_QuazalCallback@@YAPAXPAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A3AC0 MspaceRealloc_QuazalCallback
- `?Multiply@Mat44fEx@@QBE?AU1@ABU1@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0040A5D0 Mat4_Multiply
- `?Multiply@Mat44fOps@@QBE?AU1@ABUMat44f@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0040A5D0 Mat4_Multiply
- `?MultiplyOut@Mat44fEx@@QBEPAU1@PAU1@PBU1@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0040A5D0 Mat4_Multiply
- `?NetAlloc_HermesFree@@YAXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A3A80 NetAlloc_HermesFree
- `?NetAlloc_QuazalFree@@YAXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A3AE0 NetAlloc_QuazalFree
- `?NetworkController_GetAssertHandlerSlot@@YAPAP6AXXZXZ` (relocation, partial, single observed target, 3/4 sites with targets, estimated owner internal) 0x004EAB90 NetworkController_GetAssertHandlerSlot
- `?NoOpDestructStub@EngineService@@QAEXXZ` (relocation, partial, single observed target, 2/6 sites with targets, estimated owner internal) 0x006B5CF0 EngineService_NoOpDestructStub
- `?NoOpStub_004F7B20@MatchmakingTelemetry@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004F7B20 MatchmakingTelemetry_NoOpStub_004F7B20
- `?NoOpStub_00BAFFB0@D3D9Device@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BAFFB0 D3D9Device_NoOpStub_00BAFFB0
- `?NullSub_Ret_0x00598590@@YAXABVStdExtException@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to shared empty return) 0x00598590 NullSub_Ret_0x00598590
- `?ObjectPoolTable_Teardown@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unregistered target in atlas) 0x00869B50
- `?ObjectPool_Create@@YAXHH@Z` (relocation, complete, single target, 12/12 sites with targets, estimated owner internal) 0x0086A070 ObjectPool_Create
- `?ObjectPool_Create@@YAXII@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0086A070 ObjectPool_Create
- `?ObjectPool_GetFreeCount@@YAIH@Z` (relocation, complete, single target, 6/6 sites with targets, estimated owner internal) 0x00869E80 ObjectPool_GetFreeCount
- `?ObjectPool_GetFreeCount@@YAII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00869E80 ObjectPool_GetFreeCount
- `?OnAbilityStartedThunk@GameplaySubTrackers@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D7450 GameplayTracking_OnAbilityStarted_Thunk
- `?OnArriveLevel0@ZapCallbackMgr@@QAEXABUZapLevel@@U?$WeakHandle@VGameVehicle@@@@_N22@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AD3A0 ZapEventDispatcher_OnArriveLevel0
- `?OnArriveLevel0@ZapEventDispatcher@@QAEXABUZapLevel@@UGameVehicleHandle@@EEE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AD3A0 ZapEventDispatcher_OnArriveLevel0
- `?OnBackEvent@MenuScreen@@UAEXIIPAUWidgetEventInfo@@I@Z` (name_only, 0/2 sites with targets, estimated owner unknown)
- `?OnConfigLoaded@PartyBusManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00833A40 PartyBusManager_InitializeMissionPoolsAndPlaylists
- `?OnConnectingOverlayDialogEvent@OnlineAccessManager@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A3CA0 OnlineAccessManager_OnConnectingOverlayDialogEvent
- `?OnDisconnectQuit@PartyBusManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00832990 PartyBusManager_OnLobbySyncFailure15
- `?OnDrivingCollisionThunk@GameplaySubTrackers@@QAEXHPBX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D7440 GameplayTracking_OnDrivingCollision_Thunk
- `?OnExit@FrontEndSplashController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004978E0 FrontEndSplashController_OnExit
- `?OnExitZapCB@ZapCallbackMgr@@QAEXUGameVehicleHandle@@_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AD360 ZapController_OnExitZapCB
- `?OnLeaderboardRowsReceived@ChallengeLeaderboardController@@QAEXPAXIE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072CB90 ChallengeLeaderboardController_OnLeaderboardRowsReceived
- `?OnLeaveLevel@ZapCallbackMgr@@QAEXABUZapLevel@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AD3F0 ZapEventDispatcher_OnLeaveLevel
- `?OnLevelChanged@ZapCallbackMgr@@QAEXABUZapLevel@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AD320 ZapEventDispatcher_OnLevelChanged
- `?OnLevelChanged@ZapEventDispatcher@@QAEXABUZapLevel@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AD320 ZapEventDispatcher_OnLevelChanged
- `?OnLoaded@MenuController@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?OnMissionComplete@GameplayMissionTracker@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D78B0 GameplayMissionTracker_OnMissionComplete
- `?OnPassedFrontNode@HighLevelAIRouteManager@@QAEXU?$PtrHandleArg@VAIVehicleController@@@@PAVAIRoute@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00458FF0 AIRoute_OnPassedFrontNode
- `?OnPlatformUserEvent@ProfileManager@@UAEXIIHII_N@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00504440 ProfileManager_OnPlatformUserEvent
- `?OnPlayerJoined@PlayerCoreStats@@UAEXEI@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00782210 PlayerCoreStats_OnPlayerJoined
- `?OnPlayerJoined@PlayerGamePlay@@UAEXEI@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x00782DE0 PlayerGamePlay_OnPlayerJoined
- `?OnPlayerLeft@ActiveVehicles@@QAEXE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0068CF50 ActiveVehicles_OnPlayerLeft
- `?OnPlayerLeft@OnlineIconSpooler@@QAEXE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0083A4A0 OnlineIconSpooler_RemovePlayer
- `?OnPreUnload@MenuController@@UAEXXZ` (name_only, 0/2 sites with targets, estimated owner unknown)
- `?OnPropFound@PropSystemLuaSearchVisitor@@UAEXURuntimePropHandle@@@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?OnRegisterCallbacks@MenuController@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x006CA2A0 MenuController_OnRegisterCallbacks
- `?OnSessionExit@GameplayMissionTracker@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D7A90 GameplayMissionTracker_OnSessionExit
- `?OnSpawnVehicle@GameplayZapTracker@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DA9E0 GameplayTrackingZapStats_OnSpawnVehicle
- `?OnSwapVehicle@GameplayZapTracker@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DA960 GameplayTrackingZapStats_OnSwapVehicle
- `?OnTrafficEventRemoved@SNVMgr@@QAEXUTrafficVehicleId@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007A5F30 SNVMgr_OnTrafficEventRemoved
- `?OnUnbindCleanup@LuaReflectionModuleBase@@UAEXPAUlua_State@@@Z` (name_only, 0/36 sites with targets, estimated owner unknown)
- `?OnUnregisterCallbacks@MenuController@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x006CA330 MenuController_OnUnregisterCallbacks
- `?OnVehicleDeleted@CommentaryVehicleDeletionListener@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?OnVehicleDeleted@ZapCameraTargetController@@UAEXPAVGameVehicle@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007C0050 ZapCameraTargetController_OnVehicleDeleted
- `?OnVehicleDeleted@ZapTransitionTask_EnterLevel0Base@@UAEXPAVGameVehicle@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007CA700 ZapTransitionTask_EnterLevel0Base_OnVehicleDeleted
- `?OnVehicleDeleted@ZapTransitionTask_EnterLevel0BaseExtern@@UAEXPAVGameVehicle@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007CA1C0 ZapTransitionTask_EnterLevel0BaseExtern_OnVehicleDeleted
- `?OnVehicleDeleted@ZapVisualController@@UAEXPAVGameVehicle@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007B8E10 ZapVisualController_OnVehicleDeleted
- `?OnWidgetEvent0@MenuScreen@@UAEXIIII@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?OnWidgetEvent1@MenuScreen@@UAEXIIII@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?OnWidgetEvent4@MenuScreen@@UAEXIIII@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?OnWidgetEvent5@MenuScreen@@UAEXIIII@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?One@ZapLevel@@2U1@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F2DD70 g_ZapLevel_One
- `?OnlineAccessManager_BackgroundConnectCb1@@YAXHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A3E00 OnlineAccessManager_BackgroundConnectCb1
- `?OnlineAccessManager_BackgroundConnectCb2@@YAXHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A3E10 OnlineAccessManager_BackgroundConnectCb2
- `?OnlineAccessManager_StoreOnlinePassCheckResult@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A40D0 OnlineAccessManager_StoreOnlinePassCheckResult
- `?OnlineConnectionFlowState_NetworkEventThunk@@YAXXZ` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner internal) 0x00799290 OnlineConnectionFlowState_NetworkEventThunk
- `?OnlineDialogCallback_DispatchMemberEvent@@YAXPAXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004A5A70 OnlineDialogCallback_DispatchMemberEvent
- `?OnlineErrorManager_OnErrorDialogEvent@@YAXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004A27B0 OnlineErrorManager_OnErrorDialogEvent
- `?Open@FileLayerSlotTable@@QAEHPBDH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00857270 FileLayerSlotTable_Open
- `?Open@PlatformKeyboardHost@@QAEXIPBG00EEI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00835990 VirtualKeyboardBuffer_SetWideText
- `?OpenFile@MoviePlayer@@QAE_NPBD@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0076C0B0 MoviePlayer_OpenFile
- `?OpenFromMemory@BinkPlayer@@QAE_NPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084F8A0 BinkPlayer_OpenFromMemory
- `?OpenFromMemory@ChunkReader@@QAE_NPAXI@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x008FC650 ChunkReader_OpenFromMemory
- `?OpenScriptLoader@@YAXPAUlua_State@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0065A810 OpenScriptLoader
- `?OpenScriptPackage@ScriptLoaderService@@QAEHPBD_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0065A700 ScriptLoader_OpenScriptPackage
- `?OpenSelectionAscii@ErrorMessageManager@@QAEIHPAX0P6AX00HPAVSystemMessageDialog@@@ZPBD3333H3@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00836730 ErrorMessageManager_OpenSelectionAscii
- `?OpenSelectionAscii@ErrorMessageManager@@QAEIIPAVCallbackTrackerList@@PAX1PBD2222I2@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00836730 ErrorMessageManager_OpenSelectionAscii
- `?OpenSyncHeader@ChunkReader@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008FC4E0 ChunkReader_OpenSyncHeader
- `?OperatorIndex@SpidPayloadMap@@QAEPAPAXPBH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00556F60 KeyedMap16_OperatorIndex
- `?PackUpdate@SNO@@UAEHPAXHPAVNetBitStream@@@Z` (unique_name_candidate, 0/2 sites with targets, estimated owner internal) 0x007A2FD0 SNO_PackUpdate
- `?Pair8_InsertionSortPred@@YAXURoadDirPairIter@@0P6A_NABURoadDirPair@@1@ZPAU2@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F95A0 Pair8_InsertionSortPred
- `?Pair8_IntroSortPred@@YAXPAUSimScorePair@@0HP6A_NABU1@1@Z@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008F9A90 Pair8_IntroSortPred
- `?Pair8_MakeHeapPred@@YAXURoadDirPairIter@@0P6A_NABURoadDirPair@@1@ZPAHPAU2@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F9090 Pair8_MakeHeapPred
- `?Pair8_SortHeapPred@@YAXURoadDirPairIter@@0P6A_NABURoadDirPair@@1@Z@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F9A20 Pair8_SortHeapPred
- `?ParseMissionChunk@SpeechChunkWrapper@@QAEGPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0048F1D0 SpeechChunkWrapper_ParseMissionChunk
- `?PauseFlowWatcher_OnNetworkErrorThunk@@YAXXZ` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner internal) 0x007925F0 PauseFlowWatcher_OnNetworkErrorThunk
- `?PauseRecordingInternal@ReplaySystem@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00739CB0 ReplaySystem_PauseRecordingInternal
- `?PedestrianPropManager_RenderNodeCallbackThunk@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00564260 PedestrianPropManager_RenderNodeCallbackThunk
- `?PickRandomDestinationRoad@ZapAutoPilot@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AF810 ZapAutoPilot_PickRandomDestinationRoad
- `?Play@MenuBackgroundMovie@@QAEXXZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x006DDA70 MenuBackgroundMovie_Play
- `?PlayAtPositionByEventId@OneShotSoundManager@@QAEIIPBUVec4f@@00H_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072E990 OneShotSound_PlayAtPositionByEventId
- `?PlayAtPositionByEventId@OneShotSoundManager@@QAEIIPBUVec4f@@00IE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072E990 OneShotSound_PlayAtPositionByEventId
- `?PlayByEventId@SpeechManager@@QAEHIHHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072F250 SpeechManager_PlayByEventId
- `?PlayZapZoomDeniedSound@SoundTransitionAmbienceService@@QAEX_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0054C5A0 SoundTransitionAmbienceService_PlayZapZoomDeniedSound
- `?PlayerCrossedFinishLine@OnlineRaceManager@@QAEXII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DF2F0 OnlineRaceManager_PlayerCrossedFinishLine
- `?Poll@ChunkReader@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008FC0A0 ChunkReader_Poll
- `?PollButtonStates@MenuController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006CB2C0 MenuController_PollButtonStates
- `?PopBoolean@ScriptedBuffer@@QAEEXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EEA90 ScriptedBuffer_PopBoolean
- `?PopBytes@ScriptedBuffer@@QAEXPADI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EEAC0 ScriptedBuffer_PopBytes
- `?PopFloat@ScriptedBuffer@@QAEMXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EEB50 ScriptedBuffer_PopFloat
- `?PopInt16@ScriptedBuffer@@QAEFXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EEB20 ScriptedBuffer_PopInt16
- `?PopInt32@ScriptedBuffer@@QAEHXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EEB30 ScriptedBuffer_PopInt32
- `?PopInt8@ScriptedBuffer@@QAECXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EEB10 ScriptedBuffer_PopInt8
- `?PopUInt16@ScriptedBuffer@@QAEGXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EEAE0 ScriptedBuffer_PopUInt16
- `?PopUInt32@ScriptedBuffer@@QAEIXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EEAF0 ScriptedBuffer_PopUInt32
- `?PopUInt8@ScriptedBuffer@@QAEEXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EEAD0 ScriptedBuffer_PopUInt8
- `?PopulateMmDkList@ProfileStatsDisplay@@QAEXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006DC0A0 ProfileStatsDisplay_PopulateMmDkList
- `?PopulateSlots@TrafficLaneTrack@@QAEXPBUTrafficLanePopulateDesc@@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077CF80 TrafficLaneTrack_PopulateSlots
- `?PredictTransformAndVelocity@GameVehicle@@QAE?AUMat44f@@MPAUVec4f@@_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008D62B0 GameVehicle_PredictTransformAndVelocity
- `?PresentFrame@D3D9Device@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00BB2710 D3D9Device_PresentFrame
- `?Process@DrspJob@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBBB20 DrspJob_Process
- `?ProcessZoomInput@PlayerZapState@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007BAED0 PlayerZapState_ProcessZoomInput
- `?ProjectPointGlobalOriented@RaceRoute@@QAEMPBUVec4f@@0PAMPAURouteProjectionHint@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007E1720 RaceRoute_ProjectPointGlobalOriented
- `?ProjectPointToDistance@JunctionLaneBezier@@QBEMPBUVec4f@@MPBVRoadLane@@H1H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0090C8A0 JunctionLaneBezier_ProjectPointToDistance
- `?PropFragmentManager_RenderNodeCallbackThunk@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005925E0 PropFragmentManager_RenderNodeCallbackThunk
- `?PruneEventQueue@CommentaryManager@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007319B0 CommentaryManager_PruneEventQueue
- `?PurgeAllOnlineEntries@IOrphanage@@QAEX_N0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004829D0 OnlineOrphanage_PurgeAllEntries
- `?PurgeAllSPEntries@IOrphanage@@QAEX_N0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00485AE0 Orphanage_PurgeAllEntries
- `?PushCommandMarker@RenderQueueManager@@QAEXIIII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB5B70 RenderQueueManager_PushCommandMarker
- `?PushFront@FixedPoolIntList@@QAEXPBH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00635560 FixedPoolIntList_PushFront
- `?QuatSlerpVec4@Vec4fEx@@QBEXPAUVec4f@@PBU2@PBUVec4Ctor@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00516490 Quat_SlerpVec4
- `?Quat_UnpackSmallestThree32@@YAXPAUVec4f@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BA8AD0 Quat_UnpackSmallestThree32
- `?QuazalSlot2_Alloc@@YAPAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EB510 QuazalSlot2_Alloc
- `?QuazalSlot2_Free@@YAXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EB530 QuazalSlot2_Free
- `?QueryVehiclesInRadius@GameVehicleManager@@QAEXPBUAIVec4@@MPAUVehicleQueryList700@@PAXEEE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C68E0 GameVehicleManager_QueryVehiclesInRadius
- `?QueueClipUpload@ReplayCloudUploader@@QAEXPAVReplaySaveBufferRef@@IPBD@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004B6450 ReplayCloudUploader_QueueClipUpload
- `?QueueRequest@LowLevelAIDynamicManager@@QAEXPAVAIVehicleController@@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00443060 LowLevelAIDynamicManager_QueueRequest
- `?RaycastClusterGround@DebrisManager@@QAEXHPAXPAPAUDebrisTransformBuffer@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00510940 DebrisManager_RaycastClusterGround
- `?RaycastSlotGroundHeights@LitterManager@@QAEXIPAULitterSimContext@@PAULitterFrameContext@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00516DE0 LitterManager_RaycastSlotGroundHeights
- `?RaycastTargetVehicle@ZapAttackController@@QAE?AUGameVehicleHandle@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B2D00 ZapAttackController_RaycastTargetVehicle
- `?RaymarchWithQuad@HinfHeightGrid@@QAEMUVec4f@@0MPAU2@PAUHeightGridQuad@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005865F0 HinfHeightGrid_RaymarchWithQuad
- `?ReadFromStreamImpl@MmDkIResBase@@UAE_NPAXII@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?ReadInt32@NetBitStream@@QAEHXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004EC850 NetBitStream_ReadInt32
- `?ReadSize@ChunkReader@@QAEIHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008FB720 ChunkReader_ReadSize
- `?ReadStat@StatisticsManager@@QAEXH@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x004F8A10 Statistics_readStat
- `?ReadUInt16@NetBitStream@@QAEGXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EC7B0 NetBitStream_ReadUInt16
- `?ReadUInt32@NetBitStream@@QAEIXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EC7C0 NetBitStream_ReadUInt32
- `?ReadUInt8@NetBitStream@@QAEEXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004EC7A0 NetBitStream_ReadUInt8
- `?RebuildOccupancy@LaneTrackData@@QAEXMPBUMat44@@PBUVec4@@1MPBVRoadLocationTracker@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008EF730 VehicleTrafficLaneOccupancy_RebuildOccupancy
- `?RecordAttachBlastCloudToVehicle@ReplaySFXClient@@QAEXHUGameVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00753AF0 ReplaySFXClient_RecordAttachBlastCloudToVehicle
- `?RecordCameraModeChange@ReplayDirectorTrack@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0073E700 ReplayDirectorTrack_RecordCameraModeChange
- `?RecordClearAllBlastClouds@ReplaySFXClient@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00753BF0 ReplaySFXClient_RecordClearAllBlastClouds
- `?RecordDestroyBlastCloud@ReplaySFXClient@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00753A80 ReplaySFXClient_RecordDestroyBlastCloud
- `?RecordSetSkyDome@ReplayMoodEventClient@@QAEXPBUNameHash@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00750BE0 ReplayMoodEventClient_RecordSetSkyDome
- `?RecordStopBlastCloud@ReplaySFXClient@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00753B80 ReplaySFXClient_RecordStopBlastCloud
- `?RecordUpdateBlastCloud@ReplaySFXClient@@QAEXPBUBlastCloudSlot@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00754510 ReplaySFXClient_RecordUpdateBlastCloud
- `?Refresh@EvidenceBoardUI@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008425C0 EvidenceBoardInput_ResetForBoard
- `?Refresh@OnlinePlayerListScreen@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006DF870 OnlinePlayerListScreen_Refresh
- `?RefreshAchievementsPage@FrontEndMenuController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006CD770 FrontEndMenuController_RefreshAchievementsPage
- `?RefreshActiveMemberPrincipalIds@PartySessionService@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004CB890 PartySessionService_RefreshActiveMemberPrincipalIds
- `?RefreshAmbientTrafficEffectSet@GameVehicleManager@@QAEXPAVAmbientTrafficSetAdapterBase@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008C7D40 GameVehicleManager_RefreshAmbientTrafficEffectSet
- `?RefreshCameraAndVehicles@ReplaySystemFull@@QAEXE@Z` (relocation, complete, single target, 5/5 sites with targets, estimated owner internal) 0x00738DA0 ReplaySystem_RefreshCameraAndVehicles
- `?RefreshCategoryCounts@ChallengeBrowserScreen@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006FBDA0 ChallengeBrowserScreen_RefreshCategoryCounts
- `?RefreshItemList@ChallengeBrowserScreen@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006FBFC0 ChallengeBrowserScreen_RefreshItemList
- `?RefreshSplineSpanCache@RoadSegment@@QBEXMPAURoadSplineSpanCache@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00909B10 RoadSegment_RefreshSplineSpanCache
- `?RefreshWorldMatrix@GameVehicle@@QAEPBUMat44f@@XZ` (relocation, partial, single observed target, 6/7 sites with targets, estimated owner internal) 0x008D2290 GameVehicle_RefreshWorldMatrix
- `?Register@LuaEnumTable@@QAEXPAUlua_State@@PBULuaEnumEntry@@@Z` (relocation, complete, single target, 6/6 sites with targets, estimated owner internal) 0x0063EF20 LuaEnumTable_Register
- `?Register@LuaEnumTable@@QAEXPAUlua_State@@PBUReflectedLuaEnumEntry@@@Z` (relocation, complete, single target, 7/7 sites with targets, estimated owner internal) 0x0063EF20 LuaEnumTable_Register
- `?Register@LuaFunctionTable@@QAEXPAUlua_State@@PBUReflectedLuaEntry@@@Z` (relocation, complete, single target, 90/90 sites with targets, estimated owner internal) 0x0063EB80 LuaReflection_RegisterModule
- `?RegisterActiveEvent@TrafficEventSpawner@@QAEXUTrafficEventHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007F2040 TrafficEventSpawner_RegisterActiveEvent
- `?RegisterEvictionHandler@AIManager@@QAEXHUPointerArgHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0040DF40 AIManager_RegisterEvictionHandler
- `?RegisterHandle@CallbackTrackerList@@QAEXPAUOnlineDialogCallbackHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00835A90 CallbackTrackerList_RegisterHandle
- `?RegisterListener@PlatformUserService@@QAEXUPlatformUserListenerPtrArg@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005071D0 PlatformUserService_RegisterListener
- `?RegisterModelFlags@SceneResource@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005819F0 SceneResource_RegisterModelFlags
- `?RegisterNativeDeletionListener@GameVehicleManager@@QAE_NUVehicleHandle@@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C85F0 GameVehicleManager_RegisterNativeDeletionListener
- `?RegisterSpatialRoadProxy@GameVehicleManager@@QAEXUVehicleHandle@@PAVVehicleSpatialRoadProxy@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C8050 GameVehicleManager_RegisterSpatialRoadProxy
- `?RegisterStateService@FlowStateMachine@@QAEPAPAXPAPAXHUFlowStatePtrArg@@@Z` (relocation, complete, single target, 7/7 sites with targets, estimated owner internal) 0x0085C9F0 FlowStateMachine_RegisterStateService
- `?RegisterTask@FrameScheduler@@QAEXPAVFrameSchedulerTaskBase@@M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0085D7A0 FrameScheduler_RegisterTask
- `?RegisterTask@FrameScheduler@@QAEXPAVScheduledTask@@M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0085D7A0 FrameScheduler_RegisterTask
- `?RegisterTrailVehicle@GameVehicleManager@@QAEXUVehicleHandle@@PAVVehicleTrailComponent@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C8110 GameVehicleManager_RegisterTrailVehicle
- `?RegisterVehicle@TrafficAvoidanceManager@@QAE_NUVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F9DD0 TrafficAvoidanceManager_RegisterVehicle
- `?Release@AnimatedPropInstance@@QAEXXZ` (relocation, complete, single target, 5/5 sites with targets, estimated owner internal) 0x005967A0 AnimatedPropInstance_Release
- `?Release@ReplaySaveBuffer@@QAEXXZ` (relocation, partial, single observed target, 7/11 sites with targets, estimated owner internal) 0x00736F10 ReplaySaveBuffer_Release
- `?ReleaseComponent@SNVEventSyncComponentMgr@@QAEXPAVSNVEventSyncComponent@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0068DC00 SNVEventSyncComponentMgr_ReleaseComponent
- `?ReleaseDynamicBuffer@ParticleRibbonPool@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005154E0 ParticleRibbonPool_ReleaseDynamicBuffer
- `?ReleaseLightsComponent@GameVehicleManager@@QAE?AULightsListIterHandle@@UVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C8340 GameVehicleManager_ReleaseLightsComponent
- `?ReleaseMissionVehicle@TrafficSpooler@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005A78D0 TrafficSpooler_release_hook
- `?ReleaseRequest@AsyncFChunkLoader@@QAEXPAPAVChunkBatchLoader@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0048B3D0 AsyncFChunkLoader_ReleaseRequest
- `?ReleaseRequest@AsyncFChunkLoader@@QAEXPAPAVFChunkRequest@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0048B3D0 AsyncFChunkLoader_ReleaseRequest
- `?ReleaseRequest@AsyncFChunkLoader@@QAEXPAPAX@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0048B3D0 AsyncFChunkLoader_ReleaseRequest
- `?ReleaseSet@RenderTarget@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00BBCA20 RenderTargetSet_Release
- `?ReleaseVehicleKeepGameVehicle@TrafficVehiclePool@@QAEXPAVTrafficVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077AB90 TrafficVehiclePool_ReleaseVehicleKeepGameVehicle
- `?ReleaseVertexDeclaration@SubmodelGeometry@@QAEXXZ` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner internal) 0x00BB89D0 SubmodelGeometry_ReleaseVertexDeclaration
- `?ReloadPlaybackAfterSave@FilmDirectorUI@@QAEXE@Z` (relocation, complete, single target, 5/5 sites with targets, estimated owner internal) 0x00742550 FilmDirectorUI_ReloadPlaybackAfterSave
- `?RelocatePointers@AnodChunkHeader@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0048D950 AnodChunkData_RelocatePointers
- `?Remove@?$PlatformFixedPoolList@UPlatformUserListenerPtr@@$09@@QAEXABUPlatformUserListenerPtr@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005072B0 PlatformUserListenerList_Remove
- `?Remove@?$TU04FixedPoolList@UOnlineErrorListenerPtr@@$09@@QAEXABUOnlineErrorListenerPtr@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005072B0 PlatformUserListenerList_Remove
- `?RemoveAllHighlightedVehicleModelUIDs@MinimapManager@@QAEXH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0075BCF0 minimap_RemoveAllHighlightedVehicleModelUIDs
- `?RemoveAllTrails@VehicleTrailComponent@@QAEXUVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E9060 VehicleTrailComponent_RemoveAllTrails
- `?RemoveAsrdWrapper@ShiftAsrdAtrdOwner@@QAEXPAU?$ObjectHandle@VAsrdResourceWrapper@@@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00488CB0 ShiftAsrdAtrdOwner_RemoveAsrdWrapper
- `?RemoveAtrdWrapper@ShiftAsrdAtrdOwner@@QAEXPAU?$ObjectHandle@VAtrdResourceWrapper@@@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00488D30 ShiftAsrdAtrdOwner_RemoveAtrdWrapper
- `?RemoveMood@MoodManager@@QAEXABUMoodInstanceName@@MHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0049F970 MoodManager_RemoveMood
- `?RemoveRace@RaceManager@@QAEXABI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DF960 RaceManager_RemoveRace
- `?RemoveShot@ReplayDirectorTrack@@QAEXPAPAUDirectorShot@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0073E980 ReplayDirectorTrack_RemoveShot
- `?RemoveTrailType@VehicleTrailComponent@@QAEXUVehicleHandle@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E8F80 VehicleTrailComponent_RemoveTrailType
- `?RemoveWrapper@ScndProviderOwner@@QAEXPAU?$ObjectHandle@VScndResourceWrapper@@@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0048E320 ScndProviderOwner_RemoveWrapper
- `?Render@InCarArms@@QAEXURenderContextArg@@PAX1@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00566FD0 InCarArms_Render
- `?Render@MmDkMenu@@QAEXPAX@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?Render@SkyDomeManager@@QAEXPAX00@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005957F0 SkyDomeManager_Render
- `?Render@SubtitleManager@@QAEXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004963B0 SubtitleManager_Render
- `?Render@ZapShiftTargetVisual@@QAEXURenderContextHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006BF940 ZapShiftTargetVisual_Render
- `?RenderClampedMarkers@MinimapManager@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0075B9D0 MinimapManager_RenderClampedMarkers
- `?RenderHudOverlayPass@WorldMarkerRenderer@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00813CD0 WorldMarkerRenderer_RenderHudOverlayPass
- `?RenderLayer@TransitionsManager@@QAEXPAXH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x005E0E00 TransitionsManager_RenderLayer
- `?RenderMarkers@WorldMap3DRenderer@@QAEXPAX0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007629C0 WorldMap3D_RenderMarkers
- `?RenderVisibleTiles@MinimapRoadTileGrid@@QAEXPAXIMMUVec4f@@IM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007686F0 MinimapRoadTileGrid_RenderVisibleTiles
- `?RenderWorldPass@WorldMarkerRenderer@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00813BF0 WorldMarkerRenderer_RenderWorldPass
- `?ReplayLog_WriteError@@YAXPBD0ZZ` (relocation, complete, single target, 7/7 sites with targets, estimated owner internal) 0x0073B8B0 ReplayLog_WriteError
- `?ReplayVehicleRecord_InterpolateAndApply@@YAXPAUReplayVehicleRecord@@M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00749DD0 ReplayVehicleRecord_InterpolateAndApply
- `?Replay_Compress@@YAIPBXIPAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0073F4C0 Replay_Compress
- `?ReportFatalError@LogOutputService@@QAAXPBDZZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x0086A560 ErrorHandler_ReportFatalError
- `?RequestEntityChecked@SpoolSystem@@QAEXHGHH@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x0059DB40 SpoolSystem_RequestEntityChecked
- `?RequestEntityChecked@SpoolSystem@@QAEXHGII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0059DB40 SpoolSystem_RequestEntityChecked
- `?RequestEntityChecked@SpoolSystem@@QAEXHGPBMH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0059DB40 SpoolSystem_RequestEntityChecked
- `?RequestEntityChecked@SpoolSystem@@QAEXHHHH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0059DB40 SpoolSystem_RequestEntityChecked
- `?RequestEntityChecked@SpoolSystem@@QAEXHIHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0059DB40 SpoolSystem_RequestEntityChecked
- `?RequestHint@LoadingHintScreenRotating@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D2DF0 LoadingHintScreenRotating_RequestHint
- `?RequestLoad@MdxnWrapperBase@@QAEXH@Z` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x00BB9310 MdxnWrapper_RequestLoad
- `?RequestMissionVehicle@TrafficSpooler@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005A7860 TrafficSpooler_request_hook
- `?RequestRoute@HighLevelAIRouteManager@@QAEHPAVAIVehicleController@@PAXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00459AC0 HighLevelAIRouteManager_RequestRoute
- `?RequestSeek@ReplaySystemFull@@QAE_NME@Z` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x00739F60 ReplaySystem_RequestSeek
- `?RequestShutdown@SpoolSystem@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0059D580 SpoolSystem_RequestShutdown
- `?RequestSimMode@GameVehicle@@QAEXIH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008D9060 GameVehicle_RequestSimMode
- `?RequestTrafficVehicles@TrafficSpooler@@QAEXPBIH@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x005A79F0 TrafficSpooler_RequestTrafficVehicles
- `?RequestUserPresence@PresenceService@@QAEXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004CDDD0 PresenceService_RequestUserPresence
- `?RequeuePendingPathOnLodChange@AIVehicleAgent@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00415240 AIVehicleAgent_RequeuePendingPathOnLodChange
- `?Reset@AIRouteGoal@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004602E0 AIRouteGoal_Reset
- `?Reset@AIVehicleNavState@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00412770 AIVehicleNavState_Reset
- `?Reset@EvidenceBoardPrompt@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00841DD0 EvidenceBoardPrompts_Reset
- `?Reset@GameplayDrivingTracker@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D85B0 GameplayDrivingTracker_Reset
- `?Reset@GraphicsProfiler@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBE8F0 GraphicsProfiler_Reset
- `?Reset@QuadBatchRenderer64@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008673B0 QuadBatchRenderer64_Reset
- `?Reset@RepeatTimer@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00835F30 RepeatTimer_Reset
- `?Reset@RepeatTimer@@QAEX_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00835F30 RepeatTimer_Reset
- `?Reset@SectorCallbackPalette@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006B6000 SectorCallbackPalette_Reset
- `?Reset@StuntManeuverScoring@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0078D820 StuntManeuverScoring_Reset
- `?Reset@TrafficVehiclePool@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077A9F0 TrafficVehiclePool_Reset
- `?ResetAll@SafeDrivingTracker@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007F6140 SafeDrivingTracker_ResetAll
- `?ResetAllLights@VehicleLightsComponent@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E8140 VehicleLightsComponent_ResetAllLights
- `?ResetAudioOverrides@CutsceneAudioTrack@@QAEXXZ` (relocation, partial, single observed target, 3/4 sites with targets, estimated owner internal) 0x00827D10 CutsceneAudioTrack_ResetAudioOverrides
- `?ResetCameraAndTimeline@EvidenceBoardScene@@QAEXHEH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0083F410 EvidenceBoardScene_StartBoardTrack
- `?ResetDamage@PhysicsVehicle@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00885160 PhysicsVehicle_ResetDamage
- `?ResetDefaults@EnvironmentLightingState@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00498BF0 EnvironmentLighting_ResetDefaultsThunk
- `?ResetFrame@RenderQueueProfiler@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BC4E90 RenderQueueProfiler_ResetFrame
- `?ResetPlayerSlot@PlayerGamePlay@@QAEXE@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00782980 PlayerGamePlay_ResetPlayerSlot
- `?ResetProducerQueue@RenderQueueManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB5800 RenderQueueManager_ResetProducerQueue
- `?ResetRewardsSyncState@UplayManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004D4A50 UplayManager_ResetRewardsSyncState
- `?ResetSectorStateStorage@ShiftRenderOwner@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00697C60 ShiftRenderOwner_ResetSectorStateStorage
- `?ResetState@CameraSceneManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005ADB10 CameraSceneManager_ResetState
- `?ResetStoryMode@ProfileProgression@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00508F50 ProfileProgression_ResetStoryMode
- `?ResolveAttack@ZapAttackController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B4780 ZapAttackController_ResolveAttack
- `?ResolveCameraName@PIPManager@@QAEHPBD@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0076CE60 PIPManager_ResolveCameraName
- `?ResolveCollision@ZapCameraRoadBoundaryController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B7330 ZapCameraRoadBoundaryController_ResolveCollision
- `?ResolveDirectionToTargetVehicle@ZapAutoPilot@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B0090 ZapAutoPilot_ResolveDirectionToTargetVehicle
- `?ResolveInitialDirection@ZapAutoPilot@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AFF70 ZapAutoPilot_ResolveInitialDirection
- `?ResolvePath@FilesystemIOService@@QAE_NPBDIPAD@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0085B070 FilesystemIOService_ResolvePath
- `?RestoreBrowserVars@FrontEndMenuController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006CCD50 FrontEndMenuController_RestoreBrowserVars
- `?RestoreSavedOccupantModel@GameVehicle@@QAEXH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008D3650 GameVehicle_RestoreSavedOccupantModel
- `?ResumeRecordingInternal@ReplaySystem@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00739D30 ReplaySystem_ResumeRecordingInternal
- `?RetargetPoint@IZapTransitionTask@@UAEXPBUVec4f@@M@Z` (name_only, 0/3 sites with targets, estimated owner unknown)
- `?RetargetPoint@ZapTransitionTask_EnterLevel0Base@@UAEXPBUVec4f@@M@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?ReturnToMainMenu@FrontEndMenuController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006CD550 FrontEndMenuController_ReturnToMainMenu
- `?RoadAtlas_IsRoadAllowedForSpawn@@YA_NPBVRoadSegment@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0040ACF0 RoadAtlas_IsRoadAllowedForSpawn
- `?SampleHeightWithQuad@HinfHeightGrid@@QAEMUVec4f@@PAUHeightGridQuad@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005864E0 HinfHeightGrid_SampleHeightWithQuad
- `?SampleUv@TextureResource@@QAE?AUVec4Ex@@MM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBF9D0 TextureResource_SampleUv
- `?SampleVelocityAtIndex@VehicleTrajectoryBuffer@@QBE?AUVec4@@HM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F2540 VehicleTrajectoryBuffer_SampleVelocityAtIndex
- `?SaveBrowserStateBeforeGame@FrontEndMenuController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006CD1F0 FrontEndMenuController_SaveBrowserStateBeforeGame
- `?SaveIni@GraphicsManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BAA7E0 GraphicsConfig_SaveIni
- `?ScanGroundHeight@ShiftSceneTracking@@QAEMPBUVec4f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005849B0 ShiftSceneTracking_ScanA
- `?ScriptLoader_DoFile@@YAHPAUlua_State@@PBD@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0065A9A0 ScriptLoader_DoFile
- `?ScriptedBufferContainer_CopySerializedRecords@@YAXPAVNetBitStream@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EEE00 ScriptedBufferContainer_CopySerializedRecords
- `?SelectActivePool@ResourceObjectPoolOwner@@QAEXHEII@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00BB5690 ResourceObjectPoolOwner_SelectActivePool
- `?SelectBestCandidate@RoadSpawnSearchManager@@QAE_NPAVRoadSpawnScorerBase@@PAURoadSpawnCandidateArray@@PAURoadSpawnCandidate@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007FB240 RoadSpawnSearch_SelectBestCandidate
- `?SelectBestVehicle@ZapTargetSelector@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007C3670 ZapTargetSelector_SelectBestVehicle
- `?SelectProfileByIndex@ProfileManager@@QAE_NI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00504EB0 ProfileManager_SelectProfileByIndex
- `?SendPacketToPlayer@NetMessenger@@QAEXEPBVNetMsgPeerKick@@HH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004E1E70 NetMessenger_SendPacketToPlayer
- `?SerializeToBuffer@InputControlSetManager@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00502FE0 InputControlSetManager_SerializeToBuffer
- `?ServiceCreatorTable_Create@@YAPAUClassCreatorTable@@XZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0086A420 ServiceCreatorTable_Create
- `?ServiceRead@ReplayStream@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00746940 ReplayStream_ServiceRead
- `?SetActiveListenerMask@AudioManager@@QAEXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00849030 AudioManager_SetActiveListenerMask
- `?SetActiveVehicleModel@GameplayDrivingTracker@@QAEXH@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x007D87B0 GameplayDrivingTracker_SetActiveVehicleModel
- `?SetAnchorPos@AIRoute@@QAEXPBI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0044FAA0 AIRoute_SetAnchorPos
- `?SetAnimatedPanelState@PhysicsVehicle@@QAEX_NI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00877260 PhysicsVehicle_SetAnimatedPanelState
- `?SetBehaviourAndGoal@AIVehicleController@@QAEXHUAIRouteGoal@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00410700 AIVehicleController_SetBehaviourAndGoal
- `?SetCollisionBlameTimer@DynamicVehicleActor@@QAEXMPAVGameVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DC960 DynamicVehicleActor_SetCollisionBlameTimer
- `?SetCollisionFilterTier@PhysicsVehicle@@QAEXI@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00876530 PhysicsVehicle_SetCollisionFilterTier
- `?SetControlMode@GameVehicle@@QAEXH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008D1D00 GameVehicle_SetControlMode
- `?SetControlMode@GameVehicle@@QAEXI@Z` (relocation, complete, single target, 6/6 sites with targets, estimated owner internal) 0x008D1D00 GameVehicle_SetControlMode
- `?SetCurrentCamera@ReplayDirectorHUD@@QAEXIE@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x006DA5B0 ReplayDirectorHUD_SetCurrentCamera
- `?SetCurrentCheckpoint@OnlineRaceManager@@QAEXII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DEA00 OnlineRaceManager_SetCurrentCheckpoint
- `?SetCurrentPlayTime@ReplayDirectorHUD@@QAEXM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006DA4D0 ReplayDirectorHUD_SetCurrentPlayTime
- `?SetCurrentVehicle@OnlineRaceManager@@QAEXIUVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DEA50 OnlineRaceManager_SetCurrentVehicle
- `?SetDamage@PhysicsVehicle@@QAEXM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00882D90 PhysicsVehicle_SetDamage
- `?SetEffectiveRateHz@ScheduledTask@@QAEXM@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0053A7E0 ScheduledTask_SetEffectiveRateHz
- `?SetEnabled@ZapComponentBase@@UAEX_N@Z` (unique_name_candidate, 0/20 sites with targets, estimated owner internal) 0x007B5340 ZapComponentBase_SetEnabled
- `?SetEnabled@ZapInputController@@UAEX_N@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007BA3D0 ZapInputController_SetEnabled
- `?SetEnabled@ZapVisualController@@UAEX_N@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007B9E40 ZapVisualController_SetEnabled
- `?SetGlobalOverrideActive@MoodManager@@QAEXEH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0049F5D0 MoodManager_SetGlobalOverrideActive
- `?SetInterceptedTrailsColor@VehicleTrailComponent@@QAEXUVehicleHandle@@PBUVec4f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E92D0 VehicleTrailComponent_SetInterceptedTrailsColor
- `?SetLangSpecificDirName@CAkFileLocationBase@@QAEHPB_W@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084D5A0 CAkFileLocationBase_SetLangSpecificDirName
- `?SetLights@VehicleLightsComponent@@QAEXI_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008E7AD0 Lights::setLights
- `?SetLightsSingle@GameVehicle@@QAEXI_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008CECD0 GameVehicle_SetLightsSingle
- `?SetLinearVelocity@DynamicVehicleActor@@QAEXUVec4f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DC1B0 DynamicVehicleActor_SetLinearVelocity
- `?SetLocalPlayer@OnlineRaceManager@@QAEXI_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DE9B0 OnlineRaceManager_SetLocalPlayer
- `?SetLocalUserRawPresence@PresenceService@@QAEXHUPresenceParams@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004CEFF0 PresenceService_SetLocalUserRawPresence
- `?SetMasterVar@MenuController@@UAEXPBDH@Z` (unique_name_candidate, 0/2 sites with targets, estimated owner internal) 0x006CAD80 MenuController_SetMasterVar
- `?SetMatrixParam@RenderViewTable@@QAEXIHPBX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB84E0 RenderViewTable_SetMatrixParam
- `?SetMigrationType@SNVMgr@@QAEXIH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007A5D50 SNVMgr_SetMigrationType
- `?SetMixDuckVolume@AudioManager@@QAEXHM@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00849F10 AudioManager_SetMixDuckVolume
- `?SetMode@ReplaySystem@@QAEXH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0073AA90 ReplaySystem_SetMode
- `?SetMoodFocusOverride@ZapAttackController@@QAEXH_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007B1BC0 ZapAttackController_SetMoodFocusOverride
- `?SetMotionMode@PhysicsVehicle@@QAEEH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00873030 PhysicsVehicle_SetMotionMode
- `?SetPackageLanguage@CAkFilePackageLowLevelIO@@QAEHPAVCAkFilePackage@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00847C30 CAkFilePackageLowLevelIO_SetCurrentLanguageFromPath
- `?SetPartState@VehicleRenderDamageComponent@@QAEXHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E5F40 VehicleRenderDamageComponent_SetPartState
- `?SetPartyPrivacyType@PartySessionService@@QAEXH_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004CBA50 Network_setPartyPrivacyType
- `?SetPaused@BinkPlayer@@QAEX_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0084EC30 BinkPlayer_SetPaused
- `?SetPaused@SubtitleManager@@QAEX_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00495790 SubtitleManager_SetPaused
- `?SetPhysicsPriority@GameVehicle@@QAEXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008CFA30 GameVehicle_SetPhysicsPriority
- `?SetPlaybackSourceData@ReplaySystem@@QAEXHPAUReplaySaveBufferPtr@@PBD@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007387D0 ReplaySystem_SetPlaybackSourceData
- `?SetPlayerAttackTargetState@ZapAttackController@@QAEXEPAVGameVehicle@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B3CC0 ZapAttackController_SetPlayerAttackTargetState
- `?SetPlayerIcon@OnlineIconSpooler@@QAEXEH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0083A6A0 OnlineIconSpooler_SetPlayerIcon
- `?SetPropTypeDisabledMask@SceneResource@@QAEX_KE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00581700 SceneResource_SetPropTypeDisabledMask
- `?SetPropTypeDisabledMask@SceneResource@@QAEX_K_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00581700 SceneResource_SetPropTypeDisabledMask
- `?SetRenderTarget@RenderViewport@@QAEXIIHHII@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00BAF180 RenderViewport_SetRenderTarget
- `?SetRigidBodyMotionType@PhysicsVehicle@@QAEHI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00871DE0 PhysicsVehicle_SetRigidBodyMotionType
- `?SetRigidBodyUserData@PhysicsVehicle@@QAEHPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00871E20 PhysicsVehicle_SetRigidBodyUserData
- `?SetSendFileName@ReplayDirectorHUD@@QAEXPBX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D9920 ReplayDirectorHUD_SetSendFileName
- `?SetSettings@FelonyChaseManager@@QAEXPAVGameVehicle@@PBUFelonyChaseSettings@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00801650 FelonyChaseManager_SetSettings
- `?SetSirenActive@VehicleSirenAudioService@@QAEXUVehicleHandle@@HI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0054EB10 VehicleSirenAudioService_SetSirenActive
- `?SetTargetBinding@CameraSceneManager@@QAEXABUCameraSceneTarget@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005AD6F0 CameraSceneManager_SetTargetBinding
- `?SetTargetVehicle@CutsceneVehicleTrack@@QAEXUVehicleHandle@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00830970 CutsceneVehicleTrack_SetExternalVehicle
- `?SetTotalPlayTime@ReplayDirectorHUD@@QAEXM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006DA4F0 ReplayDirectorHUD_SetTotalPlayTime
- `?SetTrailAppearance@VehicleTrailComponent@@QAEXUVehicleHandle@@IMIII@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E8BE0 VehicleTrailComponent_SetTrailAppearance
- `?SetTransform@AudioEmitter@@QAEXPBUVec4f@@00I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084C9E0 AudioEmitter_SetTransform
- `?SetVarInt@MenuController@@UAEXPBDH@Z` (unique_name_candidate, 0/2 sites with targets, estimated owner internal) 0x006CAD80 MenuController_SetMasterVar
- `?SetVideoEnabled@BinkPlayer@@QAEXE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084EFB0 BinkPlayer_SetVideoEnabled
- `?SetZapAttackGlowAlpha@GameVehicle@@QAEXM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008CE3C0 GameVehicle_SetZapAttackGlowAlpha
- `?Setup@VehicleSpecPool@@QAEII@Z` (relocation, partial, single observed target, 3/6 sites with targets, estimated owner internal) 0x0088A400 VehicleSpecPool_Setup
- `?SetupPlayerInCarArms@DynamicVehicleActor@@QAEXUVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DD3F0 DynamicVehicleActor_SetupPlayerInCarArms
- `?Seven@ZapLevel@@2U1@B` (relocation, partial, single observed target, 22/29 sites with targets, estimated owner internal) 0x00F2DD88 g_ZapLevel_Seven
- `?ShouldAbort@TrafficFelony@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007F1180 TrafficFelony_ShouldAbort
- `?ShowSendingFileOverlay@ReplayDirectorHUD@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D98C0 ReplayDirectorHUD_ShowSendingFileOverlay
- `?Shutdown@AIVehicleController@@QAEXE@Z` (relocation, partial, single observed target, 2/3 sites with targets, estimated owner internal) 0x00410570 AIVehicleController_Shutdown
- `?Shutdown@D3D9Device@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB1590 D3D9Device_Shutdown
- `?Shutdown@RenderQueueFacade@@QAEEXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB8290 RenderQueueFacade_Shutdown
- `?Shutdown@ResourceObjectPoolOwner@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB5080 ResourceObjectPoolOwner_Shutdown
- `?Shutdown@SubtitleManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00495F80 SubtitleManager_Shutdown
- `?Shutdown@WorldAudioZoneService@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0053EC30 WorldAudioZoneService_Shutdown
- `?ShutdownHUD@MinimapManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0075B2D0 MinimapManager_ShutdownHUD
- `?ShutdownSession@NetZSessionManager@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004DC8A0 thunk_NetZSessionManager_ShutdownSession
- `?ShutdownWwise@AudioManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00849B10 AudioManager_ShutdownWwise
- `?Sim_SetSpeed@@YAXM@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x0079DAE0 Sim_SetSpeed
- `?SingletonRegistry_RunDestructors@@YAXXZ` (relocation, partial, single observed target, 4/6 sites with targets, estimated owner internal) 0x00408390 SingletonRegistry_RunDestructors
- `?Six@ZapLevel@@2U1@B` (relocation, partial, single observed target, 19/26 sites with targets, estimated owner internal) 0x00F2DD84 g_ZapLevel_Six
- `?SkipIntroAnimations@EvidenceBoardScene@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0083FC00 EvidenceBoardScene_SkipToEnd
- `?SkyLua_IsEnabled@@YAEXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00635030 SkyLua_IsEnabled
- `?Slerp@CutsceneQuatOps@@QAE?AUQuatf@@ABU2@0M@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00821190 Quat_Slerp
- `?SmashRuntimeProp@PropSystem@@QAEXPBURuntimePropSmashContext@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0058D6B0 PropSystem_SmashRuntimeProp
- `?SmashStaticProp@PropSystem@@QAEXPBUStaticPropSmashContext@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0058D230 PropSystem_SmashStaticProp
- `?SnapFiltersToTarget@ZapCamera@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005BA030 ZapCamera_SnapFiltersToTarget
- `?SnapTransform@VehicleTrailComponent@@QAEXUMat44f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E9300 VehicleTrailComponent_SnapTransform
- `?SortQueue@RenderQueueFacade@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB82D0 RenderQueueFacade_SortQueue
- `?SpawnInitialVehicles@TrafficLaneTrack@@QAEXPAX00@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00780300 TrafficLaneTrack_SpawnPendingSlotVehiclesAndSyncNeighbours
- `?SpawnOccupantSeat@DynamicVehicleActor@@QAEXHUVehicleHandle@@PAVVehicleSpec@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008DDF50 DynamicVehicleActor_SpawnOccupantSeat
- `?SpawnRigidBodyAndInit@PhysicsPropFragment@@QAE_NPBX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00593E60 PhysicsPropFragment_SpawnRigidBodyAndInit
- `?SpawnRuntimePropFromProxy@PropSystem@@QAE?AUPropHandleRet@@PBVPropTypeProxy@@PBUPropSpawnParams@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00589F50 PropSystem_SpawnRuntimePropFromProxy
- `?SpawnTransitionParticlesAndLight@ZapAIPresence@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007CDBE0 ZapAIPresence_SpawnTransitionParticlesAndLight
- `?SpeechChannel_WwiseCallback@@YAXHPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072EF70 SpeechChannel_WwiseCallback
- `?SpeechChunkWrapper_LoadCallback@@YAXIHHPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0048EFE0 SpeechChunkWrapper_LoadCallback
- `?SpeechChunkWrapper_UnloadCallback@@YAXIHHPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0048F010 SpeechChunkWrapper_UnloadCallback
- `?SplitScreenLobbyFlow_CheckPlayerDisconnect@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00798160 SplitScreenLobbyFlow_CheckPlayerDisconnect
- `?SplitScreenLobbyFlow_CheckSignOutCondition@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007981F0 SplitScreenLobbyFlow_CheckSignOutCondition
- `?SplitScreenPause_SetState@@YAXH@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00709910 SplitScreenPause_SetState
- `?SplitScreenViewport_GetHeight@@YAMH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x006C2FA0 SplitScreenViewport_GetHeight
- `?SplitScreenViewport_GetY@@YAMH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x006C3130 SplitScreenViewport_GetY
- `?SplitScreen_getIsDisconnectPopupShowing@@YA_NXZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00707B60 SplitScreen_getIsDisconnectPopupShowing
- `?SplitShotAtTime@ReplayDirectorTrack@@QAE_NM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0073E070 ReplayDirectorTrack_SplitShotAtTime
- `?StartLogin@OnlineAccountService@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004AAA10 OnlineAccount_StartLogin
- `?StartMission@GameplayMissionTracker@@QAEXPBDPBX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D7820 GameplayMissionTracker_StartMission
- `?StartPlayback@BinkPlayer@@QAEEE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084F930 BinkPlayer_StartPlayback
- `?StartScriptedCamera@ReplayDirectorTrack@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0073E850 ReplaySystem_StartScriptedCamera
- `?StartTransition@TransitionsManager@@QAEXHPBUColor4f@@HMMHIHHH@Z` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x005E0AB0 TransitionsManager_StartTransition
- `?StdSort_IntroSort_Ptr32@@YAXPAPAVVehicleSimAnchor@@0HP6A_NPBV1@1@Z@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0069A1A0 StdSort_IntroSort_Ptr32
- `?StdSort_MedianOfThree_Ptr32@@YAXUShadowPtrIter@@00P6A_NABQAVVehicleShadowInstance@@1@Z@Z` (relocation, complete, single target, 5/5 sites with targets, estimated owner internal) 0x00699890 StdSort_MedianOfThree_Ptr32
- `?Std_SortIntro_DynamicLightEntry@@YAXUDynamicLightIter@@0HP6A_NABUDynamicLightEntry@@1@Z@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0050FD80 Std_SortIntro_DynamicLightEntry
- `?Step@CirclingBirdTask@@QAEXPAUCharacterUpdateOutput@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0056FF90 CirclingBirdTask_Step
- `?StepDynamicControl@GameVehicle@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008CF8B0 GameVehicle_StepDynamicControl
- `?StepRequestedLevelUp@PlayerZapState@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007BAAE0 PlayerZapState_StepRequestedLevelUp
- `?StepTimeCut@CutsceneWorldTrack@@QAEEHPAH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0082CE70 CutsceneWorldTrack_StepTimelineAndClock
- `?Stl_CheckedCopy_Float14@@YAPAMPBM0PAM@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0049F480 Stl_CheckedCopy_Float14
- `?Stl_CheckedCopy_Float48@@YAPAMPBM0PAM@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00498DD0 Stl_CheckedCopy_Float48
- `?Stl_CheckedCopy_MoodBlendSlot2@@YAPAUMoodBlendSlot@@PBU1@0PAU1@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00498E90 Stl_CheckedCopy_MoodBlendSlot2
- `?Stop@CreditsRenderer@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0083C430 Credits_stop
- `?Stop@MenuBackgroundMovie@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x006DDAD0 MenuBackgroundMovie_Stop
- `?StopAndClearFlag512@BinkPlayer@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084F7F0 BinkPlayer_StopAndClearFlag512
- `?StopAndReleaseAllEffects@ForceFeedbackMgr@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00852220 ForceFeedbackMgr_StopAndReleaseAllEffects
- `?StopLobbyTimer@GameplayTracking@@QAEX_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007DB7B0 GameplayTracking_StopLobbyTimer
- `?StringToInt@LuaEnumTable@@QAEHPAUlua_State@@PBD@Z` (relocation, complete, single target, 6/6 sites with targets, estimated owner internal) 0x0063ED00 LuaEnumTable_StringToInt
- `?Stub10@MdxnWrapperBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?Stub7@MdxnWrapperBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?SubmitAsyncJob@LaneTrackDataService@@QAE_NPAVLaneTrackData@@MPBUMat44@@PBUVec4@@2MPBVRoadLocationTracker@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F0BE0 LaneTrackDataService_SubmitAsyncJob
- `?SubmitDraw@QuadBatchRenderer64@@QAEXPAURenderView@@_KIPAURenderParamStack@@PAUQuadDrawOptions@@E@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008677F0 QuadBatchRenderer64_SubmitDraw
- `?SubmitDraw@SkyCloudsRenderer@@QAEXPAX0ABUMat44f@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006C3510 SkyCloudsRenderer_SubmitDraw
- `?SubmitDynamicObject@ShiftRequestManager@@QAEXPBXPAX@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x006B6D20 ShiftRequestManager_SubmitDynamicObject
- `?SubmitToRenderOwner@SkyDomeManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00595460 SkyDomeManager_SubmitToRenderOwner
- `?SwapCompletedTrackData@TrafficAvoidanceManager@@QAE_NPAVLaneTrackData@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F9D20 TrafficAvoidanceManager_SwapCompletedTrackData
- `?SwapModel@GameVehicle@@QAEXHUVehicleShaderParams@@_N@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008D88E0 GameVehicle_SwapModel
- `?SwapRacer@RaceInstance@@QAEXPAVGameVehicle@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007E76B0 RaceInstance_SwapRacer
- `?SweepCameraSegment@ZapCameraRoadBoundaryController@@QAE?AUCameraSweepResult@@UVec4f@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B6E90 ZapCameraRoadBoundaryController_SweepCameraSegment
- `?SwitchToRemoteKinematic@SNVPhysicsSyncComponent@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0068E7E0 SNVTransformSyncComponent_SwitchToRemoteKinematic
- `?SyncCachedTrailerPose@TowingLink@@QAEXUMat44f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008EA340 TowingLink_SyncCachedTrailerPose
- `?SyncCityLockOverlayUV@ZapShieldZoneMgr@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007B13B0 ZapShieldZoneMgr_SyncCityLockOverlayUV
- `?SyncMinimapViewportRects@SingleplayerHUD@@QAEXE@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x006CF8D0 SingleplayerHUD_SyncMinimapViewportRects
- `?SyncTrafficOnTimeCut@CutsceneScene@@QAEXPAVCutsceneWorldTrack@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0081F260 CutsceneScene_SyncTrafficOnTimeCut
- `?SyncViewportLayerFlags@GraphicsManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BABCC0 GraphicsManager_SyncViewportLayerFlags
- `?SystemDialogClient_OnDialogEvent@@YAXPAX0HPAVSystemMessageDialog@@@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x0072A440 SystemDialogClient_OnDialogEvent
- `?Teardown@TrafficLaneTrack@@QAEXPAVTrafficSlotPool@@PAVTrafficVehiclePool@@PAVKeyedMap16@@PAVTrafficReservationMap@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0077E890 TrafficLaneTrack_Teardown
- `?TestQuantizedBoundsBox16@FrustumCuller@@QBEEPBUQuantizedBoundsBox16@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BA5F20 FrustumCuller_TestQuantizedBoundsBox16
- `?TestRenderBoundsBox@FrustumCuller@@QBE_NUVec4Ex@@000@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BA4F40 FrustumCuller_TestRenderBoundsBox
- `?TestRoadChunkCrossing@CityLockBarrierBuilder@@QAEXPAURoadChunk@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D3530 CityLockBarrierBuilder_TestRoadChunkCrossing
- `?TestRoadSectionCrossing@CityLockBarrierBuilder@@QAEXPAURoadChunk@@PAURoadSplineSpan@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D3400 CityLockBarrierBuilder_TestRoadSectionCrossing
- `?Three@ZapLevel@@2U1@B` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00F2DD78 g_ZapLevel_Three
- `?Tick30Hz@SelfRightVehicleList@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007F2C80 SelfRightVehicleList_Tick30Hz
- `?Tick@CameraController@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005AC8B0 CameraController_Tick
- `?Tick@CameraSceneManager@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005ADFE0 CameraSceneManager_Tick
- `?Tick@CarrierBlendController@@QAEXPAVVehicleCarrierControlProxy@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008E46F0 CarrierBlendController_Tick
- `?Tick@ConnectingDialog@@QAEHPAVMenuController@@_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072B050 ConnectingDialog_Tick
- `?Tick@DamageFakerVehicleList@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007F39C0 DamageFakerVehicleList_Tick
- `?Tick@ErrorMessageDialog@@QAEHPAVMenuController@@_N@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072AEF0 ErrorMessageDialog_Tick
- `?Tick@PhysicsPropFragment@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00593910 PhysicsPropFragment_Tick
- `?Tick@RepeatTimer@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00835E70 RepeatTimer_Tick
- `?Tick@RuntimeProp@@QAEXPBUSpoolCentrePos@@M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0058FDA0 RuntimeProp_Tick
- `?Tick@ZapCamera@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005B9BF0 ZapCamera_Tick
- `?TickActiveJobs@DrspStreamer@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBBBA0 DrspStreamer_TickActiveJobs
- `?TickCreditEntryTransferAnim@SingleplayerHUD@@QAEXPAUIterator@?$FixedPoolHashMapBase@IUCreditEntry@@$09$0L@$0A@@@PA_NPAMM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D0260 SingleplayerHUD_TickCreditEntryTransferAnim
- `?TickPhysics@DroppedAccessory@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00562700 DroppedAccessory_TickPhysics
- `?ToWorldMatrix@VehicleTrajectoryKeyframe@@QBE?AUMat44@@XZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004157C0 TrajectoryKeyframe_ToWorldMatrix
- `?TrackPointOnRoadOrNeighbors@RoadProjectionQuery@@QAEPAVRoadSegment@@PAV2@PBUVec4f@@PAUZapRoadProjection@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007DD090 RoadProjection_TrackPointOnRoadOrNeighbors
- `?TrafficEvent_CreateByType@@YA?AUTrafficEventHandle@@HPAVTrafficEventSpawnerBase@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007EE6E0 TrafficEvent_CreateByType
- `?TrafficLaneTrack_CopyCtorAddr@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00771300 TrafficLaneTrack_CopyConstruct
- `?TrafficLaneTrack_RefreshAllSpeedLimits@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00769240 TrafficLaneTrack_RefreshAllSpeedLimits
- `?TransitionSimulationMode@GameVehicle@@QAE_NH@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x008D85C0 GameVehicle_TransitionSimulationMode
- `?TriggerSpawn@TrafficEventLocationSpawner@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007F2210 TrafficEventLocationSpawner_TriggerSpawn
- `?TrimEnd@ReplayDirectorTrack@@QAEXM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0073EDF0 ReplayDirectorTrack_TrimEnd
- `?TrimRouteBeyondHorizon@AIVehicleAgent@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00414A60 AIVehicleAgent_TrimRouteBeyondHorizon
- `?TrimStart@ReplayDirectorTrack@@QAEXM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0073EDC0 ReplayDirectorTrack_TrimStart
- `?TruncateSeekPointsFromTime@ReplaySystemTail@@QAEXM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00737B70 ReplaySystem_TruncateSeekPointsFromTime
- `?TrySpawnAnimatedProp@SceneResource@@QAEXPAUStaticPropInstance@@I@Z` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x00582900 SceneResource_TrySpawnAnimatedProp
- `?Two@ZapLevel@@2U1@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F2DD74 g_ZapLevel_Two
- `?UnbindFromLua@AtlasLuaModuleBaseForDerived@@UAEXPAUlua_State@@@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?UnbindFromLua@SpawnLuaModuleBaseForDerived@@UAEXPAUlua_State@@@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?UnbindFromLua@ZapControllerLuaModule@@UAEXPAUlua_State@@@Z` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x0065AD60 ZapControllerLuaModule_Unregister
- `?UnloadScene@CutsceneDirector@@QAEXPAVCutsceneScene@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00824770 CutsceneDirector_UnloadAndDestroyScene
- `?Unlock@D3DIndexBuffer@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB9040 D3DIndexBuffer_Unlock
- `?Unlock@D3DVertexBuffer@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB9120 D3DVertexBuffer_Unlock
- `?UnpackVec4@AtrdPackedPos@@QBEPAUVec4fVal@@PAU2@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004892B0 AtrdPackedPos_UnpackVec4
- `?Unregister@RenderView@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB41D0 RenderViewport_Unregister
- `?UnregisterComponent@SNVPhysicsSyncComponentMgr@@QAEXPAVSNVPhysicsSyncComponent@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006936C0 SNVPhysicsSyncComponentMgr_UnregisterComponent
- `?UnregisterInCarArms@CharacterUpdateScheduler@@QAEXPAPAXPAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00571BD0 CharacterUpdateScheduler_UnregisterInCarArms
- `?UnregisterLuaDeletionListener@GameVehicleManager@@QAEXUVehicleHandle@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C50A0 GameVehicleManager_UnregisterLuaDeletionListener
- `?UnregisterNativeDeletionListener@GameVehicleManager@@QAEXUVehicleHandle@@PAX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C50F0 GameVehicleManager_UnregisterNativeDeletionListener
- `?UnregisterObjectByPointer@NetworkController@@QAEXPAVNetReplicatedObject@@@Z` (relocation, partial, single observed target, 3/4 sites with targets, estimated owner internal) 0x004E5400 NetworkController_UnregisterObjectByPointer
- `?UnregisterObjectManager@NetworkController@@QAEXE@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004E5360 NetworkController_UnregisterObjectManager
- `?UnregisterRef@ResourceManager@@QAEXPAX@Z` (relocation, partial, single observed target, 5/7 sites with targets, estimated owner internal) 0x00BAEA80 ResourceManager_UnregisterRef
- `?UnregisterRef@ResourceManager@@QAEXPA_K@Z` (relocation, partial, single observed target, 1/3 sites with targets, estimated owner internal) 0x00BAEA80 ResourceManager_UnregisterRef
- `?UnregisterSpatialRoadProxy@GameVehicleManager@@QAEXUVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008C80B0 GameVehicleManager_UnregisterSpatialRoadProxy
- `?UnregisterStateService@FlowStateMachine@@QAEXH@Z` (relocation, partial, single observed target, 12/24 sites with targets, estimated owner internal) 0x0085CAB0 FlowStateMachine_UnregisterStateService
- `?UnregisterTrailVehicle@GameVehicleManager@@QAEXUVehicleHandle@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008C8180 GameVehicleManager_UnregisterTrailVehicle
- `?UnregisterVehicle@TrafficAvoidanceManager@@QAE_NUVehicleHandle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008F9E60 TrafficAvoidanceManager_UnregisterVehicle
- `?UnrequestEntity@SpoolSystem@@QAEXHGHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0059DB20 SpoolSystem_UnrequestEntityWrapper
- `?UnrequestEntityWrapper@SpoolSystem@@QAEXHFHH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0059DB20 SpoolSystem_UnrequestEntityWrapper
- `?UnrequestEntityWrapper@SpoolSystem@@QAEXHGHH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0059DB20 SpoolSystem_UnrequestEntityWrapper
- `?UnrequestEntityWrapper@SpoolSystem@@QAEXHGII@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0059DB20 SpoolSystem_UnrequestEntityWrapper
- `?UnrequestEntityWrapper@SpoolSystem@@QAEXHGPBMH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0059DB20 SpoolSystem_UnrequestEntityWrapper
- `?Update15Hz@GameplayTracking@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D74F0 GameplayTracking_Update15Hz
- `?Update@AnimatedPropInstance@@QAEXPBUSpoolCentrePos@@M@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00596800 AnimatedPropInstance_Update
- `?Update@BarrelRollScoring@@QAEXPAVGameVehicle@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0078CFB0 BarrelRollScoring_Update
- `?Update@BinkPlayer@@QAE_NXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084FA30 BinkPlayer_Update
- `?Update@BoostScoring@@QAEXPAVGameVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0078D6C0 BoostScoring_Update
- `?Update@BurnoutScoring@@QAEXPAVGameVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0078C220 BurnoutScoring_Update
- `?Update@HandbrakeTurnScoring@@QAEXPAVGameVehicle@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0078C930 HandbrakeTurnScoring_Update
- `?Update@JTurnScoring@@QAEXPAVGameVehicle@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0078C410 JTurnScoring_Update
- `?Update@MdxnWrapperBase@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?Update@OnlineNameplateManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004906C0 OnlineNameplateManager_Update
- `?Update@PlayerCoreStats@@UAEXXZ` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?Update@PlayerGamePlay@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007853D0 PlayerGamePlay_Update
- `?Update@PlayerZapTransitionMgr@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007C24C0 PlayerZapTransition_Update
- `?Update@ReplayFreeCamController@@QAEIXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007400B0 ReplayFreeCamController_Update
- `?Update@SpinTurnScoring@@QAEXPAVGameVehicle@@I@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0078CAD0 SpinTurnScoring_Update
- `?Update@SpoolSystem@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0059D5E0 SpoolSystem_Update
- `?Update@SubtitleManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00495EB0 SubtitleManager_Update
- `?Update@ZapCameraHeightController@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007B61B0 ZapCameraHeightController_Update
- `?Update@ZapCameraRoadBoundaryController@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007B7A20 ZapCameraRoadBoundaryController_Update
- `?Update@ZapCameraRollController@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007B6D20 ZapCameraRollController_Update
- `?Update@ZapCameraTargetController@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007C0E00 ZapCameraTargetController_Update
- `?Update@ZapCameraYawController@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007B6970 ZapCameraYawController_Update
- `?Update@ZapInputController@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007BA580 ZapInputController_Update
- `?Update@ZapRoadTracker@@UAEXXZ` (unique_name_candidate, 0/2 sites with targets, estimated owner internal) 0x007B7F60 ZapRoadTracker_Update
- `?Update@ZapShiftTargetVisual@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006BF2E0 ZapShiftTargetVisual_Update
- `?Update@ZapSpawnValidator@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007BEE90 ZapSpawnValidator_Update
- `?Update@ZapVehicleListMgr@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007BBF60 ZapVehicleListMgr_Update
- `?Update@ZapVisualController@@UAEXXZ` (unique_name_candidate, 0/1 sites with targets, estimated owner internal) 0x007BA0C0 ZapVisualController_Update
- `?UpdateActiveRoadSegments@LitterManager@@QAEXPAULitterSimContext@@PAULitterFrameContext@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00518AE0 LitterManager_UpdateActiveRoadSegments
- `?UpdateAttachedProps@PropSystem@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0058D860 PropSystem_UpdateAttachedProps
- `?UpdateCameraMatrix@MinimapManager@@QAEXPBUMat44f@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0075AB20 MinimapManager_UpdateCameraMatrix
- `?UpdateCharging@ZapAttackController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B42A0 ZapAttackController_UpdateCharging
- `?UpdateDeadCarAutoBrakeFlag@PhysicsVehicle@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008701D0 PhysicsVehicle_UpdateDeadCarAutoBrakeFlag
- `?UpdateDopplerAndSpeedRTPCs@AudioEmitter@@QAEXPBUVec4f@@0@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084C450 AudioEmitter_UpdateDopplerAndSpeedRTPCs
- `?UpdateEntryDistanceToTarget@Orphanage@@QAEXPBUVec4fInit@@PAUOrphanEntry@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004840A0 OrphanEntry_UpdateDistanceToTarget
- `?UpdateEventFeed@MultiplayerHUD@@QAEXI@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D4C10 OnlineHUD_UpdateEventFeed
- `?UpdateForCheckpointTracker@RouteArrowsManager@@QAEXHH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D5090 RouteArrowsManager_UpdateForCheckpointTracker
- `?UpdateForVehicle@RouteArrowsManager@@QAEXHPAVGameVehicle@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007D4DB0 RouteArrowsManager_UpdateForVehicle
- `?UpdateFovAndImpactMarker@ZapAttackController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B39D0 ZapAttackController_UpdateFovAndImpactMarker
- `?UpdateJunctionTurn@ZapAutoPilot@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007AEF70 ZapAutoPilot_UpdateJunctionTurn
- `?UpdateLane@TrafficLaneTrack@@QAEXMEMHPAXH00M0MME000@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00780730 TrafficLaneTrack_UpdateActiveVehiclesAndSlots
- `?UpdateLaneOffset@ZapAutoPilot@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007AF980 ZapAutoPilot_UpdateLaneOffset
- `?UpdateMarkers@MinimapManager@@QAEXIPAUMinimapViewport@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0075E7B0 MinimapManager_UpdateMarkers
- `?UpdateMatrices@Camera@@QAEXXZ` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x005AB930 Camera_UpdateMatrices
- `?UpdateMatrices@SceneRenderCamera@@QAEXXZ` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x006C0A70 SceneRenderCamera_UpdateMatrices
- `?UpdateMinimapViewportRect@MultiplayerHUD@@QAEXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D63F0 OnlineHUD_UpdateMinimapViewportRect
- `?UpdatePlayerMarkerAndFrustum@MinimapManager@@QAEXIPAUMinimapViewport@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0075B660 MinimapManager_UpdatePlayerMarkerAndFrustum
- `?UpdatePose@InCarArms@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x005676B0 InCarArms_UpdatePose
- `?UpdatePosition@OneShotSoundManager@@QAEXIPBUVec4f@@00@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072DA70 OneShotSound_UpdatePosition
- `?UpdateProjection@ZapRoadTracker@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B7DE0 ZapRoadTracker_UpdateProjection
- `?UpdateRoadSegmentFollow@ZapAutoPilot@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007AF510 ZapAutoPilot_UpdateRoadSegmentFollow
- `?UpdateSpatialProxy@GameVehicle@@QAEXM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008D5960 GameVehicle_UpdateSpatialProxy
- `?UpdateTrackedVehicles@AssistManager@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00487FB0 AssistManager_UpdateTrackedVehicles
- `?UpdateTransitionMetrics@PlayerZapState@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007BB3D0 PlayerZapState_UpdateTransitionMetrics
- `?UpdateVehicleAndZapHUD@MultiplayerHUD@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006D6BA0 OnlineHUD_UpdateVehicleAndZapHUD
- `?UpdateVehiclePosition@VehicleSpatialGrid@@QAEXPAVGameVehicle@@UVec4f@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x008CC650 VehicleSpatialGrid_UpdateVehiclePosition
- `?UpdateViewportEffect@CameraSystem@@SAXUCameraEffectParams@@H@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x005AAE10 CameraSystem_UpdateViewportEffect
- `?UpdateWindup@ZapAttackController@@QAEXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B4DF0 ZapAttackController_UpdateWindup
- `?UpgradeOccupants@DynamicVehicleActor@@QAEXXZ` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008DB010 DynamicVehicleActor_UpgradeOccupants
- `?UploadRows@D3DSurfaceView@@QAEXPBX@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BB8E60 D3DSurfaceView_UploadRows
- `?Vec4_SafeSqrt@@YAPAUFloatInVec@@PAU1@PBU1@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0040F6C0 Vec4_SafeSqrt
- `?VehicleOccupant_BuildSeatAttachmentMatrix@@YA?AUMat44@@PAVGameVehicle@@H@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00560580 VehicleOccupant_BuildSeatAttachmentMatrix
- `?VehicleProviderEDEF_Vtable@@3PAPAXA` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00E3966C VehicleProviderEDEF_Vtable
- `?VehicleShadowManager_RenderNodeCallbackThunk@@YAXXZ` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x00536470 VehicleShadowManager_RenderNodeCallbackThunk
- `?VehicleSimAnchorPtr_CompareForEviction@@YA_NPBVVehicleSimAnchor@@0@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008F8C30 VehicleSimAnchorPtr_CompareForEviction
- `?VertexDecl_GetPosOnly@@YAXPAUVertexDeclPosOnly@@@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x006AD9F0 VertexDecl_GetPosOnly
- `?VirtualKeyboardController_OnValidationDialogEvent@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072BD60 VirtualKeyboardController_OnValidationDialogEvent
- `?VoiceAudioStream_WwiseExecuteCallback@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072F6D0 VoiceAudioStream_WwiseExecuteCallback
- `?VoiceAudioStream_WwiseFormatCallback@@YAXXZ` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0072F6B0 VoiceAudioStream_WwiseFormatCallback
- `?WorldLight_ComputeHeightAttenuatedAmbient@@YAPAUVec4f@@PAU1@PBU1@11PBUMat44fEx@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00568FE0 WorldLight_ComputeHeightAttenuatedAmbient
- `?WrapDistance@TrafficLaneTrack@@QAEMM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0064E340 TrafficLaneTrack_WrapDistance
- `?WrapDistance@TrafficLaneTrack@@QBEMM@Z` (relocation, complete, single target, 5/5 sites with targets, estimated owner internal) 0x0064E340 TrafficLaneTrack_WrapDistance
- `?WriteBytesToRing@ReplayStream@@QAEXPBXI@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00746650 ReplayStream_WriteBytesToRing
- `?WriteEvent@ReplayStream@@QAEXG_NMPBXI@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007467D0 ReplayStream_WriteEvent
- `?WriteIntStat@StatisticsManager@@QAEXHHH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x004F9990 Statistics_WriteIntStat
- `?WriteToStreamImpl@MmDkIResBase@@UAE_NPAXII@Z` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?WriteUInt16@NetBitStream@@QAEXG@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004EC4F0 NetBitStream_WriteUInt16
- `?WwiseFileLayer_CloseFile@@YAXH@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0084E120 WwiseFileLayer_CloseFile
- `?ZapAutoPilot_IsRoadSegmentNavigable@@YAEPAXPAUZapAutoPilotRoute@@@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007AF0B0 ZapAutoPilot_IsRoadSegmentNavigable
- `?ZapAutoPilot_SearchRoadRouteRecursive@@YAXPAVRoadSegment@@HABURouteGoalFilter@@PBUVec4f@@PAUZapAutoPilotRoute@@P6AEPAX3@Z3PAE@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x007B09C0 ZapAutoPilot_SearchRoadRouteRecursive
- `?ZapCameraGetTargetHeading@@YAMMM@Z` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00408470 Math_FastAtan2
- `?ZapFlashSingle@GameVehicle@@QAEXHPBUVec4f@@FFFH@Z` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x008D68B0 GameVehicle_ZapFlashSingle
- `?ZapLevel_Zero@@3UZapLevel@@A` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x014373F8 ZapLevel_Zero
- `?Zero@ZapLevel@@2U1@B` (relocation, complete, single target, 10/10 sites with targets, estimated owner internal) 0x014373F8 ZapLevel_Zero
- `?_Throw@std@@YAXABVexception@stdext@@@Z` (relocation, partial, single observed target, 2/17 sites with targets, estimated owner unknown due to shared empty return) 0x00598590 NullSub_Ret_0x00598590
- `?g_AIDrivingParamsPresets@@3PAUAIDrivingParams@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00FE7F60 g_AIDrivingParamsPresets
- `?g_ActiveErrorSink@@3PAVIErrorSink@@A` (relocation, complete, single target, 5/5 sites with targets, estimated owner internal) 0x0144B860 g_ActiveErrorSink
- `?g_ActiveSpoolSlotOwner@@3PAXA` (relocation, complete, single target, 6/6 sites with targets, estimated owner internal) 0x016DA7D0 g_ActiveSpoolSlotOwner
- `?g_AssertHandlerCallbackSlotPtr@@3PAP6AXXZA` (relocation, partial, single observed target, 6/8 sites with targets, estimated owner internal) 0x0118F93C g_AssertHandlerCallbackSlotPtr
- `?g_AsyncSpoolCriticalSection@@3UCriticalSection@@A` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x014474A4 g_AsyncSpoolCriticalSection
- `?g_AsyncSpoolInUpdateGuard@@3EA` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x014474A0 g_AsyncSpoolInUpdateGuard
- `?g_AsyncSpoolJobManager@@3PAUAsyncSpoolJobManager@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x01447498 g_AsyncSpoolJobManager
- `?g_AsyncTaskManager_Owner@@3PAVAsyncTaskManager@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x01224994 g_AsyncTaskManager_Owner
- `?g_BootSyncFlagTeardownNode@@3USingletonDestructorNode@@A` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x01435B98 g_BootSyncFlagTeardownNode
- `?g_CameraRegistry@@3UCameraRegistry@@A` (relocation, partial, single observed target, 6/7 sites with targets, estimated owner internal) 0x016ED53C g_CameraRegistry
- `?g_CancelButtonIdWide@@3PB_WB` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E29170 g_CancelButtonIdWide
- `?g_CityLockDefaultMaskTextureId@@3_KA` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x01244D78 g_CityLockDefaultMaskTextureId
- `?g_CityLockMinimapOverlayParams@@3UVec4f@@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x01438854 g_CityLockMinimapOverlayParams
- `?g_CityLockWorldOverlayParams@@3UVec4f@@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x01438844 g_CityLockWorldOverlayParams
- `?g_ControlRemapPageRowTables@@3PAPAUControlRemapRowEntry@@A` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x014474CC g_ControlRemapPageRowTables
- `?g_Crc32LookupTable@@3PAIA` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00E97C20 g_Crc32LookupTable
- `?g_CutsceneActiveCameraTrack_ChannelDesc@@3UCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E3116C g_CutsceneActiveCameraTrack_ChannelDesc
- `?g_CutsceneAnimTriggerNames@@3PAPBDA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F31080 g_CutsceneAnimTriggerNames
- `?g_CutsceneAudioTrack_ChannelDescs@@3QBUCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E31078 g_CutsceneAudioTrack_ChannelDescs
- `?g_CutsceneCameraTrack_ChannelDescs@@3QBUCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E31350 g_CutsceneCameraTrack_ChannelDescs
- `?g_CutsceneCameraTrack_PropTable@@3UTrackPropertyTable@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E312B8 g_CutsceneCameraTrack_PropTable
- `?g_CutsceneCharacterDescTable@@3PAUCutsceneCharacterDesc@@A` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00F31720 g_CutsceneCharacterDescTable
- `?g_CutsceneCharacterNames@@3PAPBDA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F311A0 g_CutsceneCharacterNames
- `?g_CutsceneCharacterPreloadTrack_ChannelDesc@@3UCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33DA0 g_CutsceneCharacterPreloadTrack_ChannelDesc
- `?g_CutsceneCharacterPreloadTrack_PropTable@@3UTrackPropertyTable@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33D94 g_CutsceneCharacterPreloadTrack_PropTable
- `?g_CutsceneCharacterTrack_ChannelDescs@@3QBUCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E31540 g_CutsceneCharacterTrack_ChannelDescs
- `?g_CutsceneCharacterTrack_PropTable@@3UTrackPropertyTable@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E31504 g_CutsceneCharacterTrack_PropTable
- `?g_CutsceneEffectTrack_ChannelDesc@@3UCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33E58 g_CutsceneEffectTrack_ChannelDesc
- `?g_CutsceneMoodTrack_ChannelDesc@@3UCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33C24 g_CutsceneMoodTrack_ChannelDesc
- `?g_CutsceneMoodTrack_PropTable@@3UTrackPropertyTable@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33C18 g_CutsceneMoodTrack_PropTable
- `?g_CutsceneMovieTrack_ChannelDescs@@3QBUCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33B00 g_CutsceneMovieTrack_ChannelDescs
- `?g_CutsceneParticleTrack_ChannelDescs@@3QBUCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33F50 g_CutsceneParticleTrack_ChannelDescs
- `?g_CutsceneParticleTrack_PropDesc@@3UTrackPropertyTable@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33F14 g_CutsceneParticleTrack_PropDesc
- `?g_CutsceneTriggerTrack_ChannelDesc@@3UCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33A14 g_CutsceneTriggerTrack_ChannelDesc
- `?g_CutsceneTriggerTrack_PropTable@@3UTrackPropertyTable@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E339FC g_CutsceneTriggerTrack_PropTable
- `?g_CutsceneVehicleOccupantTrack_ChannelDesc@@3UCutsceneChannelDesc@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33CF4 g_CutsceneVehicleOccupantTrack_ChannelDesc
- `?g_CutsceneVehicleOccupantTrack_PropTable@@3UTrackPropertyTable@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E33CE0 g_CutsceneVehicleOccupantTrack_PropTable
- `?g_D3D9Device@@3UD3D9Device@@A` (relocation, complete, single target, 21/21 sites with targets, estimated owner internal) 0x019B0CD0 g_D3D9Device
- `?g_DefaultErrorSink@@3PAVIErrorSink@@A` (relocation, partial, single observed target, 2/4 sites with targets, estimated owner unknown due to unregistered target outside atlas) 0x0144B878
- `?g_DefaultRenderStates_RenderBagHandle@@3PAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x01D46B38 g_DefaultRenderStates_RenderBagHandle
- `?g_DefaultRenderStates_SamplerBagHandle@@3PAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x01D46B3C g_DefaultRenderStates_SamplerBagHandle
- `?g_DisplayModeList@@3UDisplayModeList@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unregistered target outside atlas) 0x01D4ACA4
- `?g_DrawListThread_IsIdle@@3_NC` (relocation, partial, single observed target, 15/17 sites with targets, estimated owner internal) 0x016ECB25 g_DrawListThread_IsIdle
- `?g_DrawQueueHolder@@3URenderQueueHolder@@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x019B6434 g_DrawQueueHolder
- `?g_DrspStreamer@@3PAUDrspStreamer@@A` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x019BBA74 g_SubmodelOwner
- `?g_EBoardLuaRegs@@3QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0FF40 g_EBoardLuaRegs
- `?g_EngineSlotRegistry@@3UEngineSlotRegistry@@A` (relocation, partial, single observed target, 3/5 sites with targets, estimated owner internal) 0x0144984C g_EngineSlotRegistry
- `?g_ErrorService_Vtable@@3PAPAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E39558 g_ErrorService_Vtable
- `?g_EvidenceBoardDb@@3PAVEvidenceBoardDatabase@@A` (relocation, complete, single target, 6/6 sites with targets, estimated owner internal) 0x00F3511C g_pEvidenceBoardDatabase
- `?g_FelonyModeLuaEnums@@3QBULuaEnumEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E151C0 g_FelonyModeLuaEnums
- `?g_FileLayerSlotTable@@3PAUFileLayerSlotTable@@A` (relocation, partial, single observed target, 14/17 sites with targets, estimated owner internal) 0x0143D1C4 g_FileLayerSlotTable
- `?g_FilmDirectorDialogButtonIds@@3PAPBDA` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00F28ECC g_FilmDirectorDialogButtonIds
- `?g_FilterOutputBuffer_End@@3IA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x01D466C0 g_FilterOutputBuffer_End
- `?g_FormatIdWide@@3PBGB` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F2862C g_FormatIdWide
- `?g_FrameArenaAllocatorSingleton@@3UShaderParamAllocator@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00FD2568 g_FrameArenaAllocatorSingleton
- `?g_FrameArenaBuffers@@3PAUFrameArena@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x019B0C9C g_FrameArenaBuffers
- `?g_GearLastErrorHandler@@3P6AXIPAI@ZA` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x00FE6888 g_GearLastErrorHandler
- `?g_Head@?$EventListenerNode@PAUNetworkErrorEvent@@@@2U1@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x00F0359C g_NetworkErrorListenerListHead
- `?g_Head@?$EventListenerNode@PAUNetworkEvent@@@@2U1@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x00F035A4 g_NetworkEventListenerListHead
- `?g_Head@?$EventListenerNode@PAUOnlineConnectEvent@@@@2U1@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x00F03754 g_OnlineConnectListenerListHead
- `?g_Head@FlowEventListenerNode@@2U1@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x00F2C39C g_FlowEventListenerListHead
- `?g_Head@NetworkEventListenerNode@@2U1@A` (relocation, partial, single observed target, 4/16 sites with targets, estimated owner internal) 0x00F035A4 g_NetworkEventListenerListHead
- `?g_HeapManager@@3PAVMspaceTable@@A` (relocation, complete, single target, 7/7 sites with targets, estimated owner internal) 0x012536AC g_HeapManager
- `?g_IPropSystemListenerBaseVftable@@3PAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00DE2998 vftable_IPropSystemListener_Base
- `?g_InputControlSetManagerA@@3VInputControlSetManager@@A` (relocation, complete, single target, 9/9 sites with targets, estimated owner internal) 0x01209E98 g_InputControlSetManagerA
- `?g_InputControlSetManagerB@@3VInputControlSetManager@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x01209FF8 g_InputControlSetManagerB
- `?g_LuaModule_Spawn_CachedPtr@@3PAVSpawnLuaModule@@A` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x0123C5D8 g_LuaModule_Spawn_CachedPtr
- `?g_LuaReflEnum_ProfileUnits@@3QBUReflectedLuaEnumEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0E060 g_LuaReflEnum_ProfileUnits
- `?g_LuaReflEnum_RoadDirection@@3QBUReflectedLuaEnumEntry@@B` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x00E0D48C g_LuaReflEnum_RoadDirection
- `?g_LuaReflEnum_RoadExtremity@@3QBUReflectedLuaEnumEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0DA48 g_LuaReflEnum_RoadExtremity
- `?g_LuaReflEnum_SpoolPackage@@3QBUReflectedLuaEnumEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E09868 g_LuaReflEnum_SpoolPackage
- `?g_LuaReg_Cutscene@@3QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0FA08 g_LuaReg_Cutscene
- `?g_LuaReg_initialise@@3QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0F7C8 g_LuaReg_initialise
- `?g_MarkerAnimTypeEnumEntries@@3QBULuaEnumEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E06BE0 g_MarkerAnimTypeEnumEntries
- `?g_MarkerEventEnumEntries@@3QBULuaEnumEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E06B5C g_MarkerEventEnumEntries
- `?g_MarkerIconEnumEntries@@3QBULuaEnumEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E06C48 g_MarkerIconEnumEntries
- `?g_MarkerRadiusEnumEntries@@3QBULuaEnumEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E06B98 g_MarkerRadiusEnumEntries
- `?g_MarkerTypeEnumEntries@@3QBULuaEnumEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E06C90 g_MarkerTypeEnumEntries
- `?g_MenuController_MenuHandleCallbacks@@3PBXB` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F11804 g_MenuController_MenuHandleCallbacks
- `?g_MenuController_ObjectHandleCallbacks@@3PBXB` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F11834 g_MenuController_ObjectHandleCallbacks
- `?g_MenuController_PageEventCallbacks@@3PBXB` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F117DC g_MenuController_PageEventCallbacks
- `?g_MenuController_WidgetDefaultCallbacks@@3PBXB` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F117FC g_MenuController_WidgetDefaultCallbacks
- `?g_ModelBoundsTable@@3PAPBURenderBoundsBox@@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x0113A1F8 g_ModelBoundsTable
- `?g_NetworkErrorListenerListHead@NetworkErrorListenerNode@@2U1@A` (relocation, partial, single observed target, 4/16 sites with targets, estimated owner internal) 0x00F0359C g_NetworkErrorListenerListHead
- `?g_ObjectPoolTable@@3PAUObjectPoolSlot@@A` (relocation, partial, single observed target, 8/10 sites with targets, estimated owner internal) 0x01448BF8 g_ObjectPoolTable
- `?g_ObjectPoolTableTeardownNode@@3USingletonDestructorNode@@A` (relocation, complete, single target, 3/3 sites with targets, estimated owner unknown due to unregistered target outside atlas) 0x0144775C
- `?g_ObjectPoolTable_Storage@@3PAUObjectPoolSlot@@A` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x01447764 g_ObjectPoolTable_Storage
- `?g_OkButtonIdWide@@3PBGB` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E29174 g_OkButtonIdWide
- `?g_OnlineErrorButtonOkId@@3PB_WB` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E29174 g_OkButtonIdWide
- `?g_OnlinePassCheckResult@@3UOnlinePassCheckResult@@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x0118DC74 g_OnlinePassCheckResult
- `?g_OnlineRaceManager_RoadDirectionEnums@@3VLuaEnumTable@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0123CC80 g_OnlineRaceManager_RoadDirectionEnums
- `?g_PhysicsVehicleByteSize@@3IA` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x00F3CFF8 g_PhysicsVehicleByteSize
- `?g_ProfileSettings_UnitsEnums@@3VLuaEnumTable@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0123CF20 g_ProfileSettings_UnitsEnums
- `?g_PropModelLookupMap@@3VPropModelLookupMap@@A` (relocation, complete, single target, 7/7 sites with targets, estimated owner internal) 0x00F0DEE0 g_PropModelLookupMap
- `?g_QuazalAllocator_AllocFn@@3P6APAXI@ZA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x016DB584 g_QuazalAllocator_AllocFn
- `?g_QuazalAllocator_FreeFn@@3P6AXPAX@ZA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x016DB588 g_QuazalAllocator_FreeFn
- `?g_QuazalMemoryManager@@3PAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x016DB594 g_QuazalMemoryManager
- `?g_QuazalMutexBypassFlag@@3EA` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x016DB582 g_QuazalMutexBypassFlag
- `?g_RenderPassSkyDome@@3URenderPassHash@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F3FFB4 g_SharedQuadRenderPassShader
- `?g_RenderQueueFacade@@3URenderQueueFacade@@A` (relocation, complete, single target, 10/10 sites with targets, estimated owner internal) 0x016ED798 g_RenderQueueFacade
- `?g_RenderQueueFilter_ConsumerSemaphorePtr@@3PAPAXA` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x01D46B28 g_RenderQueueFilter_ConsumerSemaphorePtr
- `?g_RenderQueueFilter_WaitThreshold@@3IA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x01D466C4 g_RenderQueueFilter_WaitThreshold
- `?g_RenderStateHashTable@@3PAURenderStateHashTable@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x019B6440 g_Graphics_ShaderParamCache
- `?g_RenderViewTable@@3URenderViewTable@@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x016ED798 g_RenderQueueFacade
- `?g_ResourceManager_PendingPtrs@@3PAPAXA` (relocation, partial, single observed target, 4/5 sites with targets, estimated owner internal) 0x0185A6B8 g_ResourceManager_PendingPtrs
- `?g_ResourceManager_PendingRefCount@@3IA` (relocation, partial, single observed target, 16/20 sites with targets, estimated owner internal) 0x0188A6B8 g_ResourceManager_PendingRefCount
- `?g_ResourceManager_PendingUids@@3PAUPendingUidPair@@A` (relocation, partial, single observed target, 8/10 sites with targets, estimated owner internal) 0x0186A6B8 g_ResourceManager_PendingUids
- `?g_ResourceObjectPool@@3UResourceObjectPool@@A` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x019B3BE0 g_ResourceObjectPoolOwner
- `?g_SceneResourcePhysicsBaseVftable@@3PAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00EA5CF8 vftable_ICFSharedPureBase7
- `?g_ServiceCreatorTable@@3PAUClassCreatorTable@@A` (relocation, complete, single target, 2/2 sites with targets, estimated owner unknown due to unregistered target outside atlas) 0x01449848
- `?g_ShiftRenderQueueHolder@@3PAURenderQueueManager@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x019B6434 g_DrawQueueHolder
- `?g_ShiftSceneTrackingVftable@@3PAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00DE437C vftable_ShiftSceneTracking
- `?g_SpoolBufferCritSec@@3UCriticalSection@@A` (relocation, complete, single target, 8/8 sites with targets, estimated owner internal) 0x016DA7DC g_SpoolBufferCritSec
- `?g_SpoolOverflowBuffer@@3PAXA` (relocation, complete, single target, 5/5 sites with targets, estimated owner internal) 0x016DA7D4 g_SpoolOverflowBuffer
- `?g_SpoolOverflowCapacity@@3IA` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x016DA7D8 g_SpoolOverflowCapacity
- `?g_SpoolStaticBuffer@@3PAEA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0145A7D0 g_SpoolStaticBuffer
- `?g_StdRaiseHandler@@3P6AXABVStdExtException@@@ZA` (relocation, complete, single target, 1/1 sites with targets, estimated owner external) 0x01224910 g_StdRaiseHandler
- `?g_SubmodelOwner@@3PAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x019BBA74 g_SubmodelOwner
- `?g_TaskNodeListHead@@3UTaskNodeLink@@A` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x00F0507C g_EngineRenderCallbackListHead
- `?g_TaskNodeListTail@@3PAUTaskNodeLink@@A` (relocation, partial, single observed target, 3/6 sites with targets, estimated owner internal) 0x00F05080 g_VehicleShadowManager_ListTail
- `?g_TerrainPatchWallBodies@@3PAPAXA` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x01223F28 g_TerrainPatchWallBodies
- `?g_TlsMmDkRenderState@@3PAUMmDkThreadRenderState@@A` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?g_TlsMmDkSentinel@@3PAUShiftSectorStateSentinelDword@@A` (name_only, 0/1 sites with targets, estimated owner unknown)
- `?g_TrafficLaneTrackPool@@3UTrafficLaneTrackPool@@A` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x01390A18 g_TrafficLaneTrackPool
- `?g_UidTable@@3UUidTable@@A` (relocation, partial, single observed target, 3/4 sites with targets, estimated owner internal) 0x00FEE178 g_UidTableEntries
- `?g_UidTable@@3VUidTable@@A` (relocation, partial, single observed target, 5/8 sites with targets, estimated owner internal) 0x00FEE178 g_UidTableEntries
- `?g_VehicleDynamicsByteSize@@3IA` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x00F3F254 g_VehicleDynamicsByteSize
- `?g_VehicleSpecAllocator@@3PAUVehicleSpecAllocator@@A` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0144BCFC g_VehicleSpecAllocator
- `?g_VehicleSpecByteSize@@3IA` (relocation, partial, single observed target, 1/2 sites with targets, estimated owner internal) 0x00F3EE34 g_VehicleSpecByteSize
- `?g_VertexDeclarationCache@@3UVertexDeclarationCache@@A` (relocation, complete, single target, 1/1 sites with targets, estimated owner unknown due to unregistered target outside atlas) 0x00FD287C
- `?g_ZapLevel_Zero@@3UZapLevel@@A` (relocation, complete, single target, 3/3 sites with targets, estimated owner internal) 0x014373F8 ZapLevel_Zero
- `?g_cityLockDefaultOverlayUV@@3UVec4f@@A` (relocation, complete, single target, 4/4 sites with targets, estimated owner internal) 0x01438864 g_CityLock_DefaultOverlayUV
- `?g_luaState@@3PAUlua_State@@A` (relocation, complete, single target, 25/25 sites with targets, estimated owner internal) 0x0122B498 g_lua_State
- `?g_vftable_AIStuckPropFragmentVisitor@@3PAPAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00DD69D8 g_AIStuckPropFragmentVisitor_vftable
- `?g_vftable_AIStuckRuntimePropVisitor@@3PAPAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00DD69E0 g_AIStuckRuntimePropVisitor_vftable
- `?g_vftable_NetMsg_ZapAttackTargetState@@3PAXA` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00DDE63C vftable_NetMsg_ZapAttackTargetState
- `?s_aliasName@AlleyChaserLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123BF20 AlleyChaserLuaModule_s_aliasName
- `?s_aliasName@AtlasLuaModuleBase@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123CDEC AtlasLuaModuleBase_s_aliasName
- `?s_aliasName@BillboardManagerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123BFB8 BillboardManagerLuaModule_s_aliasName
- `?s_aliasName@ChaseManagerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123CA04 ChaseManagerLuaModule_s_aliasName
- `?s_aliasName@DemoLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123CF2C DemoLuaModule_s_aliasName
- `?s_aliasName@GamerTagLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123B6E8 GamerTagLuaModule_s_aliasName
- `?s_aliasName@GuiSpoolerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123C0D8 GuiSpoolerLuaModule_s_aliasName
- `?s_aliasName@IntelligentCameraLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123C8C4 IntelligentCameraLuaModule_s_aliasName
- `?s_aliasName@InterestingVehicleManagerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123D06C InterestingVehicleManagerLuaModule_s_aliasName
- `?s_aliasName@LocalisationSpoolerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123C174 LocalisationSpoolerLuaModule_s_aliasName
- `?s_aliasName@LuaModule_AbandonedVehicles@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123D7A4 g_LuaMod_AbandonedVehicles_Alias
- `?s_aliasName@LuaModule_Chase@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123DE2C g_LuaMod_Chase_Alias
- `?s_aliasName@LuaModule_FelonyVehicleSpawnManager@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123DF74 g_LuaMod_FelonyVehicleSpawnManager_Alias
- `?s_aliasName@LuaModule_Garages@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123DB34 g_LuaMod_Garages_Alias
- `?s_aliasName@LuaModule_Getaway@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123E0B4 g_LuaMod_Getaway_Alias
- `?s_aliasName@LuaModule_PlayerAnalysis@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123D9F4 g_LuaMod_PlayerAnalysis_Alias
- `?s_aliasName@LuaModule_Shop@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123DCF4 g_LuaMod_Shop_Alias
- `?s_aliasName@LuaModule_SplitScreen@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123DD90 g_LuaMod_SplitScreen_Alias
- `?s_aliasName@LuaModule_damageFakerVehicleList@@2PBDB` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0123D664 g_LuaMod_damageFakerVehicleList_Alias
- `?s_aliasName@MarkerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123B824 MarkerLuaModule_s_aliasName
- `?s_aliasName@OnlineRaceManagerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123CB44 OnlineRaceManagerLuaModule_s_aliasName
- `?s_aliasName@ProfileSettingsLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123CE88 ProfileSettingsLuaModule_s_aliasName
- `?s_aliasName@PropSystemLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123BAD4 PropSystemLuaModule_s_aliasName
- `?s_aliasName@PvsDiagnosticsLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123BDDC PvsDiagnosticsLuaModule_s_aliasName
- `?s_aliasName@RaceManagerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123CC8C RaceManagerLuaModule_s_aliasName
- `?s_aliasName@RouteArrowsManagerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123C780 RouteArrowsManagerLuaModule_s_aliasName
- `?s_aliasName@ScorePromptLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123B994 ScorePromptLuaModule_s_aliasName
- `?s_aliasName@SpawnLuaModuleBase@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123C6E8 SpawnLuaModuleBase_s_aliasName
- `?s_aliasName@SpoolSystemLuaModuleBase@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123C2C0 SpoolSystemLuaModuleBase_s_aliasName
- `?s_aliasName@TrafficSpoolerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123C358 TrafficSpoolerLuaModule_s_aliasName
- `?s_aliasName@TransitionsLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123BC14 TransitionsLuaModule_s_aliasName
- `?s_aliasName@VehicleLodSpoolerLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123C494 VehicleLodSpoolerLuaModule_s_aliasName
- `?s_aliasName@ZapHighlightLuaModule@@2PBDB` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x0123B64C ZapHighlightLuaModule_s_aliasName
- `?s_instance@Engine@@2PAV1@A` (relocation, partial, single observed target, 302/389 sites with targets, estimated owner internal) 0x00FE7228 g_Engine
- `?s_instance@ReplayStreamEngine@@2PAV1@A` (relocation, partial, single observed target, 8/10 sites with targets, estimated owner internal) 0x00FE7228 g_Engine
- `?s_instanceMetatableReg@MarkerLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0DE68 MarkerLuaModule_s_instanceMetatableReg
- `?s_instancePropertiesReg@MarkerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E06E48 g_Marker_InstancePropsTable
- `?s_metatableReg@AlleyChaserLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0F790 AlleyChaserLuaModule_s_metatableReg
- `?s_metatableReg@AtlasLuaModuleBase@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0FBE4 AtlasLuaModuleBase_s_metatableReg
- `?s_metatableReg@BillboardManagerLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0F7A8 BillboardManagerLuaModule_s_metatableReg
- `?s_metatableReg@ChaseManagerLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0FB6C ChaseManagerLuaModule_s_metatableReg
- `?s_metatableReg@DemoLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0FC70 DemoLuaModule_s_metatableReg
- `?s_metatableReg@GamerTagLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0DDBC GamerTagLuaModule_s_metatableReg
- `?s_metatableReg@InterestingVehicleManagerLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0FC98 InterestingVehicleManagerLuaModule_s_metatableReg
- `?s_metatableReg@LuaModule_Chase@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F100A4 LuaModule_Chase_s_metatableReg
- `?s_metatableReg@LuaModule_FelonyVehicleSpawnManager@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F100CC LuaModule_FelonyVehicleSpawnManager_s_metatableReg
- `?s_metatableReg@LuaModule_Shop@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F1008C LuaModule_Shop_s_metatableReg
- `?s_metatableReg@LuaModule_damageFakerVehicleList@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0FE54 LuaModule_damageFakerVehicleList_s_metatableReg
- `?s_metatableReg@MarkerLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0DE80 MarkerLuaModule_s_metatableReg
- `?s_metatableReg@OnlineRaceManagerLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0FB94 OnlineRaceManagerLuaModule_s_metatableReg
- `?s_metatableReg@PropSystemLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0DEB8 PropSystemLuaModule_s_metatableReg
- `?s_metatableReg@RaceManagerLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0FBBC RaceManagerLuaModule_s_metatableReg
- `?s_metatableReg@RouteArrowsManagerLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0FB34 RouteArrowsManagerLuaModule_s_metatableReg
- `?s_metatableReg@SpoolSystemLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0F948 SpoolSystemLuaModule_s_metatableReg
- `?s_metatableReg@VehicleLodSpoolerLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0F984 VehicleLodSpoolerLuaModule_s_metatableReg
- `?s_metatableReg@ZapControllerLuaModule@@2QBUluaL_Reg@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00F0DD84 ZapControllerLuaModule_s_metatableReg
- `?s_methodsReg@AlleyChaserLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E08E10 g_LuaReflMethods_AlleyChaser
- `?s_methodsReg@AtlasLuaModuleBase@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0DA60 g_LuaReflMethods_Atlas
- `?s_methodsReg@BillboardManagerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E09038 g_LuaReflMethods_BillboardManager
- `?s_methodsReg@ChaseManagerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0C2A0 g_LuaReflMethods_ChaseManager
- `?s_methodsReg@DemoLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E12AC0 g_LuaReflMethods_Demo
- `?s_methodsReg@GamerTagLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E062A0 g_GamerTag_MethodsTable
- `?s_methodsReg@GuiSpoolerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E09630 g_LuaReflMethods_GuiSpooler
- `?s_methodsReg@IntelligentCameraLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0B408 g_LuaReflMethods_IntelligentCamera
- `?s_methodsReg@InterestingVehicleManagerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E12C50 g_LuaReflMethods_InterestingVehicleManager
- `?s_methodsReg@LocalisationSpoolerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E09744 g_LuaReflMethods_LocalisationSpooler
- `?s_methodsReg@LuaModule_AbandonedVehicles@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E14238 LuaModule_AbandonedVehicles_s_methodsReg
- `?s_methodsReg@LuaModule_Chase@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E151D8 LuaModule_Chase_s_methodsReg
- `?s_methodsReg@LuaModule_FelonyVehicleSpawnManager@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E15488 LuaModule_FelonyVehicleSpawnManager_s_methodsReg
- `?s_methodsReg@LuaModule_PlayerAnalysis@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E14390 LuaModule_PlayerAnalysis_s_methodsReg
- `?s_methodsReg@LuaModule_Shop@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E14B38 LuaModule_Shop_s_methodsReg
- `?s_methodsReg@LuaModule_SplitScreen@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E14C90 LuaModule_SplitScreen_s_methodsReg
- `?s_methodsReg@LuaModule_damageFakerVehicleList@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E13FC0 LuaModule_damageFakerVehicleList_s_methodsReg
- `?s_methodsReg@MarkerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E06CC8 g_Marker_MethodsTable
- `?s_methodsReg@OnlineRaceManagerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0D060 g_LuaReflMethods_OnlineRaceManager
- `?s_methodsReg@ProfileSettingsLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0E080 g_LuaReflMethods_ProfileSettings
- `?s_methodsReg@PropSystemLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E07CF0 g_PropSystem_MethodsTable
- `?s_methodsReg@PvsDiagnosticsLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E08C10 g_LuaReflMethods_pvsdiagnostics
- `?s_methodsReg@RaceManagerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0D4A8 g_LuaReflMethods_RaceManager
- `?s_methodsReg@RouteArrowsManagerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0AF80 g_LuaReflMethods_RouteArrowsManager
- `?s_methodsReg@ScorePromptLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E07B48 g_ScorePrompt_MethodsTable
- `?s_methodsReg@SpoolSystemLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E09900 g_LuaReflMethods_spoolsystem
- `?s_methodsReg@TrafficSpoolerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0A140 g_LuaReflMethods_TrafficSpooler
- `?s_methodsReg@TransitionsLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E08948 g_Transitions_MethodsTable
- `?s_methodsReg@VehicleLodSpoolerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E0A998 g_LuaReflMethods_VehicleLodSpooler
- `?s_methodsReg@ZapControllerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E02EA8 g_ZapController_MethodsTable
- `?s_propertiesReg@GamerTagLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E06180 g_GamerTag_PropsTable
- `?s_propertiesReg@LuaModule_damageFakerVehicleList@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E13FA0 LuaModule_damageFakerVehicleList_s_propertiesReg
- `?s_propertiesReg@MarkerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E06D98 g_Marker_PropsTable
- `?s_propertiesReg@PropSystemLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E07CB0 g_PropSystem_PropsTable
- `?s_propertiesReg@SpoolSystemLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E098E0 g_LuaReflProps_spoolsystem
- `?s_propertiesReg@ZapControllerLuaModule@@2QBUReflectedLuaEntry@@B` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00E02B18 g_ZapController_PropsTable
- `_Gear_MemFree` (relocation, partial, single observed target, 4/6 sites with targets, estimated owner internal) 0x00407A20 Gear_MemFree
- `_Mspace_Create` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00758EE0 Mspace_Create
- `_Mspace_Destroy` (relocation, complete, single target, 2/2 sites with targets, estimated owner internal) 0x007588A0 Mspace_Destroy
- `_Mspace_FreeAndNull` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00759210 Mspace_FreeAndNull
- `_Mspace_GetUsageStats` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00758FB0 Mspace_GetUsageStats
- `_Mspace_Malloc` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00759E00 Mspace_Malloc
- `_Mspace_Memalign` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00759E40 Mspace_Memalign
- `_Mspace_Realloc` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00759E90 Mspace_Realloc
- `_RenderQueueFilter_Shutdown` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBC050 RenderQueueFilter_Shutdown
- `_RenderQueue_FilterRange` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x00BBC0C0 RenderQueue_FilterRange
- `_Vec4_BitwiseSelect` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x004377A0 Vec4_BitwiseSelect
- `_VehicleShaderVariant_CopyRange` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x0088C6A0 VehicleShaderVariant_CopyRange
- `_VertexDecl_GetMinimapVehicleQuad` (relocation, complete, single target, 1/1 sites with targets, estimated owner internal) 0x006ADCC0 VertexDecl_GetMinimapVehicleQuad
