# Character lifecycle, spatial road IDs and Shift level bindings, pass 511

The full landing gate matched 6,367 of 18,242 functions (34.9030%), covering 497,765 of 4,117,174 native bytes (12.0900%). The 38 additions account for 1,463 bytes across 17 translation units, and all 38 new functions pass relocation verification.

## Character lifecycle and animation handles

Native teardown at `0x005731D0` shows `CharacterBase::~CharacterBase` delegating directly to `AnimControlInstance::~AnimControlInstance` (`0x0085DF80`), resolving the external destructor reference. `OutdoorCharacter` (`0x0056F260`, `0x0056F270`, `0x0056F290`, `0x0056F2C0`) and `CutsceneCharacter` (`0x0057F180`, `0x0057F1B0`) construct and tear down around `CharacterBase`. The pedestrian update path (`0x00575AF0`, `0x00576C00`, `0x0057D5D0`, `0x0057E780`) advances the idle timer and appends flag, float and two-component vector commands into `CharacterUpdateOutput`.

`AnimClipHandle` (`0x0085DC60`, `0x0085DD20`, `0x0085DD60`) moves into its own shared header (`decomp/include/common/AnimClipHandle.h`). Returning `bool8_t` from `IsValid` matches the native one-byte non-zero comparison; `GetZeroFloat` is a three-byte `fldz` return.

## Spatial road IDs and camera pools

`RoadSpatial_GetIdForRoadSegment` (`0x00916BD0`) and `RoadSpatial_GetIdForJunction` (`0x00916BF0`) compute table indices against `TrafficSettingsTable::m_spatialRoads` (`+0x54`) and `m_spatialJunctions` (`+0xFC`, ORed with `0x8000`), keeping both distinct from the traffic road array at `+4` and resolving both external helper symbols. `RoadJunction::FindArmForRoad` (`0x00909BF0`) and `FindArmIndexForRoad` (`0x00909C40`) scan the global junction arm table.

In `camera.cpp` and `felony_vehicle_core.cpp`, `ICamShotCandidateBank` places `road_pool` at `+0x1A4`, four bytes earlier than the prior ledger entry (corrected in `symbols/fields.jsonl`), and matches `ResetCursors` (`0x005C60F0`), `ClearAll` (`0x005C64F0`), `ICamVehicleCandidatePool::Push` (`0x005C63E0`), `SphericalCamera::SetDamping` (`0x005BA560`) and `ICamTarget::GetSpeed` (`0x005C6BC0`).

## Other subsystems and Shift level bindings

- `ZapLevel` callers in `zap_core_extended.cpp`, `MinimapMspace.h`, `PlayerGamePlay.h`, `CutsceneDirectorAudio.h` and `ZapLevel.h` now bind to the existing `g_ZapLevel_*` constant storage (`One`, `Five`, `Six`, `Seven`, `Eight`), resolving five external static-member symbols without changing any compiled bytes.
- Additional exact matches cover `CommentarySpoolSlot` queries (`0x0059A4C0`, `0x0059A4E0`, `0x0059A520`), `PropSystem::FindRuntimePropsFiltered` (`0x0058A470`), `SceneModelType1`/`SceneModelType2::GetBufferData` (`0x00857A20`, `0x00858A60`), `MinimapManager` colour and float setters (`0x0075A5D0`, `0x0075A5F0`, `0x0075A750`, `0x0075A9A0`, `0x0075A9C0`), `ProfileStatistics::SetVehicleTakeARide` (`0x0050A170`), `ReplayMemStream::GetMaxStreamSize` (`0x00745530`) and `FelonyChase::GetChasers` (`0x007FD840`).

## Linkage and verification summary

Eight external symbols resolved, bringing unresolved externals down from 1,749 to 1,741 (including 21 matched-address mismatches). All 546 headers and 176 translation units compile with 9 warnings and zero duplicate symbols. The ABI audit remains at 27 confirmed conflicts (1,175 uncertainties). The type registry drops by one error to 1,226 errors and 2,706 warnings. The UB audit stays at 83 medium and adds 4 low findings (302 total, none higher): three tiny helpers (`0x0056F270`, `0x0085DF80`, `0x0085DD20`) and the padded tail-call thunk `CharacterBase::~CharacterBase` (`0x005731D0`). The verifier counts 5,859 verified functions, 297 unproven and 211 failed across 16,303 relocation sites.
