# Six destructor differences at `03ddadc`

**The audio declarations disagree on unlinking a live task. The cutscene declarations disagree on the secondary base destroyed at `+0x84`.** For each deleting destructor, the shorter provider sees only a declaration of the ordinary destructor and refers to it externally. None of the 13 definitions has a CI `landed_va`. None of the six exact names occurs as a v4 site owner or target. The related observations below cannot select a provider.

## Which source emits each variant

Each entry gives the source unit, CI section index and size in bytes. The first four names expand to `??1<Class>@@UAE@XZ`, the last two to `??_G<Class>@@UAEPAXI@Z`.

| Class | Providers (section / bytes) |
|---|---|
| `CommonInterfaceBase` | [audio_manager](../decomp/src/audio/audio_manager.cpp#L1) 7 / 7, [speech_particle_commentary](../decomp/src/audio/speech_particle_commentary.cpp#L1) 8 / 1 |
| `FrameSchedulerTaskBase` | audio_manager 101 / 32, speech_particle_commentary 22 / 1 |
| `CutsceneCameraTrackBase` | [cutscene_track_core](../decomp/src/cutscene/cutscene_track_core.cpp#L90-L95) 280 / 15, [cutscene_track_types](../decomp/src/cutscene/cutscene_track_types.cpp#L80-L92) 157 / 21 |
| `CutsceneTransformTrackBase` | cutscene_track_core 256 / 15, cutscene_track_types 141 / 21 |
| `DamageFakerVehicleList` | [felony_events_lists](../decomp/src/vehicle/felony_events_lists.cpp#L184-L187) 31 / 42, [felony_vehicle_core](../decomp/src/vehicle/felony_vehicle_core.cpp#L29-L37) 22 / 42, [player_analysis_felony](../decomp/src/vehicle/player_analysis_felony.cpp#L119-L123) 212 / 30 |
| `ZapRoadTracker` | [zap_camera_ctrls](../decomp/src/zap/zap_camera_ctrls.cpp#L103-L114) 46 / 36, [zap_core_extended](../decomp/src/zap/zap_core_extended.cpp#L287-L300) 117 / 30 |

## Cleanup and inheritance

**Audio.** Both headers give the common base an empty virtual destructor. Only [Speech](../decomp/include/audio/SpeechParticleCommentary.h#L69-L88) marks that base `novtable`. Both mark the task `novtable` and place the link at `+4`. [Audio](../decomp/include/audio/AudioManager.h#L105-L132) unlinks and self-links in the member destructor. Speech self-links on construction and supplies no unlinking destructor. The distinction matters if the node is still linked. [Speech shutdown](../decomp/src/audio/speech_particle_commentary.cpp#L200-L212) explicitly unregisters it.

V[931,943] for Speech and V[804,809] for [ScheduledTask](../decomp/include/audio/Sim120HzAudioBridge.h#L184-L203) reach the same registration and removal routines. The latter declaration reverses the audio headers' prev/next labels. Symmetric unlinking cannot settle direction. V[323,324] trace [AudioManager destruction](../decomp/src/audio/audio_manager.cpp#L310-L315) through `0x00EA5C30` to `_purecall`, both unproven.

**Cutscene.** [Core](../decomp/include/cutscene/CutsceneTrackCore.h#L461-L483) gives `ICutsceneTransformProvider` its own empty virtual destructor and a void `VSlot04`. [Types](../decomp/include/cutscene/CutsceneTrackTypes.h#L446-L484) derives it from `CutsceneInterfaceBase` with a defined pure virtual destructor and supplies a vector-returning `GetPosition` at that slot. Only Types explicitly defines the empty transform destructor. Both camera destructors are implicit. The matrix remains at [`+0x88`](../symbols/fields.jsonl#L2076-L2077). Both Types sections reference [Core's channel cleanup](../decomp/src/cutscene/cutscene_track_core.cpp#L353-L359) at section offset 17. Core owns that definition in section 239. CI omits local relocation identities.

- The [archived object comparison](../progress/provider-comparison.md#provider-sections) confirms the different tables in the two seven-byte `~ICutsceneTransformProvider` sections (Core 72, Types 37). Core references a three-slot interface table (73), Types a one-slot pure base table (35). Both references occur at offset 2. Neither appears in `coff.undefined`.
- V[2436,2571] give `VSlot04` and `GetPosition` the same slot `0x00E33FE8` and target `0x00820420`. Another overlap starts at [Core's `GetParentTrackUid`](../decomp/include/cutscene/CutsceneTrackCore.h#L417). V[2502] reads `0x00E30EB0 + 0x34` as a primary slot, exactly where the [ledger starts the transient secondary table](../symbols/vtables.jsonl#L680-L681). This leaves the primary extent open.
- [Character teardown](../decomp/src/cutscene/cutscene_track_types.cpp#L155-L163) references `0x00E30CC8`, `0x00EA5C30` and `0x008223A0` in order (V[2624,2640,2642], only the last verified). This supports the Types cleanup sequence in that caller. The camera base, concrete camera and transform base primary deleting slots all reach [`0x0082C130`](../symbols/functions.jsonl#L14679) (V[2414,2554,2625], all unproven). Its body is absent from v4 `functions`.

## Deleting wrappers

**DamageFakerVehicleList.** [Events](../decomp/include/vehicle/FelonyEventsLists.h#L349-L365) pads over the four [Player Analysis pools](../decomp/include/vehicle/PlayerAnalysisFelony.h#L475-L500) and agrees on `+0x504/+0x508`. [Core](../decomp/include/vehicle/FelonyAndVehicle.h#L47-L51) declares no fields and explicitly instantiates [the deletion helper](../decomp/include/vehicle/DeleteVehicleList.h#L7-L14). Both 22-byte ordinary destructors (Events 28, Core 19) call `UnregisterAndClear`. Both 42-byte sections reference it at +10. V[10905,10896] verify `0x007F30F0` only in Core's ordinary destructor and Events' named wrapper. Player Analysis only declares the destructor. Its 30-byte section references `??1` at +4 with no recovered target.

**ZapRoadTracker.** The [camera fields](../decomp/include/zap/ZapCameraCtrls.h#L55-L79) and [typed projections](../decomp/include/zap/ZapCoreExtended.h#L529-L557) share [one base](../decomp/include/zap/ZapComponentBase.h#L20-L23). Camera's `m_roadProjection1` at `+0x5C` occupies the first projection's lateral offset. The second projection starts at `+0x88`. Camera defines the tracker destructor and [its pure, noinline base destructor](../decomp/src/zap/zap_camera_ctrls.cpp#L79-L81). V[13125,13127] verify the base at `0x007B6E40` in tracker destruction and the named wrapper. Extended's +4 reference to `??1ZapRoadTracker` lacks a target. The [padded third declaration](../decomp/include/zap/ZapTransitionEnterL0.h#L476-L483) contributes a [controller teardown](../decomp/src/zap/zap_transition_enter_l0.cpp#L393-L396) reference to `0x007B7B90` (V[13881], verified), with no third deleting provider.

V[10893–10895,13118,13122] target the separately named `ScalarDeletingDtor` methods at `0x007F3AF0` and `0x007B81B0`. All five `??_E` slots remain unproven. Both named wrappers condition deletion on `flags & 1`. Their `operator delete` bindings fail at V[10898,13128].

## Selectors

Under `build/`, use `ci_v4_integrity23/report.json` and `relocs/v4_local_slots_5.json` (V indexes its zero-based `sites`). The [snapshot hashes](verification-v4.md#L87-L88), paired input digests and [normalized CI source digest](../tools/ci_compile_link_diag.py#L65-L86) agree. Join `coalescible[name]` to `units[].path` and `coff.sections[].index`, then filter `coff.undefined[symbol][]` by `section` and decimal `section_offset`. Check `resolved[weakName].aliases[].target` separately from V's exact `symbol`, `owner`, `owner_file` and `owner_section`.
