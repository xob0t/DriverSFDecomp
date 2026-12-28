# Wave 2B link and ABI fixes

Both columns cover the same 93 Driver PC 1.04 translation units. Counts are findings or distinct external names. The earlier 82-TU ABI report and 79-TU registry report cover smaller trees.

| Check | `df76730` | Wave 2B |
| --- | ---: | ---: |
| VC9 objects compiled | 93 | 93 |
| Standalone headers compiled | 95 | 105 |
| /W3 warnings | 45 | 45 |
| LNK2005 names | 14 | 3 |
| Two strong definitions | 2 | 0 |
| Mixed ANY / NODUPLICATES names | 12 | 3 |
| Resolved / unresolved external names | 529 / 2,896 | 548 / 2,879 |
| Confirmed ABI findings | 124 | 79 |
| Calling convention / parameter type / global linkage | 4 / 3 / 1 | 0 / 0 / 0 |
| Return / linkage / global type / global size | 65 / 31 / 16 / 4 | 28 / 31 / 16 / 4 |
| ABI parse issues | 1 | 0 |
| Engine offset / type findings | 14 / 76 | 4 / 63 |
| Other field offset findings | 4 | 0 |
| Registry errors / warnings | 1,775 / 4,370 | 1,740 / 4,324 |

## Link ownership

The Level-5 transition destructors now live only in `zap_transition_tasks_l5.cpp`. The events TU retains the base constructor and destructor. Removed 19 stale match TODOs in the six owned files and separated the replay header guards.

The paired VC9 instruction listings agree for the pause, zap state, zap time and two vehicle-list destructors. Explicit instantiation of the shared list deletion helper keeps both annotated destructors in `felony_vehicle_core.cpp`. The spawner destructor and replicated-object setters use their landed definitions. Both menu users share the variable table lookup implementation.

The remaining mixed COMDAT pairs cross reserved boundaries.

| Symbol | Reserved TU | Other TU |
| --- | --- | --- |
| `StaticPropSmashContext::StaticPropSmashContext` | 2A `lua_markers_props.cpp` | `hinf_prop_system.cpp` |
| `CutsceneAudioTrack::~CutsceneAudioTrack` | 2A `cutscene_director_audio.cpp` | `cutscene_track_types.cpp` |
| `AIVec4::operator-=` | 2C `ai_vehicle_pathfinder.cpp` | `ai_path_manager_stuck.cpp` |

The diagnostic link intentionally omits engine libraries. Its strict gate still reports these three names and the pre-existing COFF/link disagreement for `ErrorMessageManager::OpenConnectingAscii`.

## Evidence and verification

- VC9 /FAsc shows the const Engine accessors returning `[ECX+offset]` in EAX at `0x584` (network clock), `0x68C` (city lock), `0x728` (one-shot sound) and `0x764` (minimap markers). Service-reference wrappers preserve the register sequence at `0x007944F0` and `0x006D3B10`. The title screen consumes AL at `0x007901A0`.
- Three Lua module views register through the script binding manager at `+0x3D4`. Reflection occupies `+0x3D8`. The four remaining offset findings compare the two reserved Lua views with both references. The cutscene lookup at `+0x04C` is distinct from the bank at `+0x044`.
- Six views now store the `+0x744` word as a `uint32_t` service address. The original loads it at `0x007A8916` and dereferences it at `0x007A891C`. Only the reserved route-arrows view retains the pointer declaration. The corrected query and callback palette offsets have compile-time checks.
- The ABI audit now models the primary `std::swap` template for the road selector specialization. All 3,485 markers join by VA. Six decorated names changed with their types. The reserved progress records retain the old spellings until the coordinator refreshes them. `type_registry.py --check` still exits 1 for the outstanding registry findings.
- On dsf-build, `match.py` verified 3,485/3,485 functions across all 93 TUs with zero byte differences. The read-only landing gate passed. `verify_relocs.py` checked 279 relocations in `zap_core_extended.cpp` with zero failures. The yaw divisor at `0x007B6860` widens a float to double (`401921FB60000000`). Derived overrides account for the distinct vtable targets. All ten offline suites passed.
