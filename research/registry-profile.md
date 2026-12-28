# Profile registry at `3fb451e`

The saved `type_registry_methods17.json` contains **200 rows in 154 original [triage groups](../tools/triage_registry.py)** for these two owners. Cells show rows/groups. Ownership uses `canonical` when present, otherwise `type`.

| Severity and code | `ProfileManager` | `ProfileBlob` |
|---|---:|---:|
| **Errors (67/53)** | **38/24** | **29/29** |
| `odr.layout` | 1/1 | 1/1 |
| `layout.size` | 2/1 | 0/0 |
| `layout.align` | 5/2 | 1/1 |
| `field.size` | 6/5 | 12/12 |
| `field.type` | 24/15 | 15/15 |
| **Warnings (133/101)** | **63/37** | **70/64** |
| `layout.prefix` | 4/4 | 0/0 |
| `assert.missing` | 5/1 | 3/1 |
| `field.name` | 4/3 | 20/17 |
| `field.unmapped` | 50/29 | 47/46 |

By reported spelling, the error/warning counts are `ProfileManager` 36/62, `dsf_ProfileManager` 2/1, `ProfileBlob` 18/28 and `dsf_ProfileBlob` 11/42. Each ODR row counts once. All 39 repeated field/layout groups (35 manager, 4 blob) span multiple recorded layouts. The [header assertion check](../tools/type_registry.py#L692) groups by spelling alone. Audio checks [the blob offset in source](../decomp/src/audio/audio_subsystems.cpp#L14).

## Seven incompatible `ProfileManager` definitions

[ProfileManager.h](../decomp/include/profile/ProfileManager.h#L189) declares `m_vftable`. [ProfileExt.h](../decomp/include/profile/ProfileExt.h#L396) derives from `IPlatformUserListener`. Both record size/alignment `0x9BF8/8`. [`dsf_ProfileManager`](../types/include/ReplayAndProfile.h#L286) ends after `staging_blob` at `0x9A94/4`. Its own macros extend beyond that boundary. [QPC writes](../decomp/src/profile/profile_ext.cpp#L12), [metadata copies](../decomp/src/profile/profile_manager.cpp#L219) and [flag resets](../decomp/src/profile/profile_manager.cpp#L236) support later storage through `+0x9BF0`. Exact allocation size remains open.

Both larger definitions repeat nine type comparisons against [manager symbols](../symbols/fields.jsonl#L5934). [`FixedString68`](../decomp/include/profile/ProfileManager.h#L20) combines `profile_name_buf` (0x44 bytes) and `profile_name_len` at `+0x48`, explaining the size and name rows. The other eight compare two strings and one vector against `dsf_StdString` and `dsf_StdVectorFixedString68`, three `wchar_t` arrays against `uint16_t` arrays and two typed blobs against `uint8_t[0x4CF8]`. The portable manager repeats both blob comparisons. [Save](../decomp/src/profile/profile_manager.cpp#L43) and [load](../decomp/src/profile/profile_ext.cpp#L122) copy in opposite directions.

Four definitions expose prefixes. [Replay](../decomp/include/replay/ReplaySystem.h#L68) supplies only [`GetName`](../decomp/src/replay/replay_system.cpp#L50) and contributes solely to ODR.

- [Audio](../decomp/include/audio/AudioSubsystems.h#L185) and [world](../decomp/include/world/HinfPropSystem.h#L110) place `ProfileBlobView` (0xA8) and `ProfileBlobData[2]` (0x80) at `+0xA4`. Each triggers size/type errors against both references. [Wwise](../decomp/src/audio/audio_subsystems.cpp#L59) and [world code](../decomp/src/world/hinf_prop_system.cpp#L182) read vibration at `0xA4 + 0x28 + i*0x40`, consistent with [controller slots](../symbols/fields.jsonl#L5891).
- [Lua asserts](../decomp/include/lua/LuaRaceAtlasModules.h#L390) and [resets](../decomp/src/lua/lua_race_atlas_modules.cpp#L546) progression and statistics at `+0x14C` and `+0x1BA8`. Subtracting `0xA4` recovers [blob offsets](../symbols/fields.jsonl#L5996) `0xA8` and `0x1B04`. The [HUD](../decomp/include/ui/SingleplayerHudOnline.h#L157) reads `m_activeWillpower` into [displayed credits](../decomp/src/ui/singleplayer_hud_online.cpp#L131) at the [first progression word](../symbols/fields.jsonl#L5971).

## Three incompatible `ProfileBlob` definitions

All occupy `0x4CF8`. [ProfileBlob.h](../decomp/include/profile/ProfileBlob.h#L8) names ten [tested sentinels](../decomp/src/core/calibration_core.cpp#L7). [ProfileExt.h](../decomp/include/profile/ProfileExt.h#L67) exposes four-byte `m_inputDeviceType` at the start of [two controller records](../symbols/fields.jsonl#L5891) spanning 0x80 bytes. Its opaque `m_body` begins on `vibration_enabled`. Signed `m_profileVersion` conflicts with unsigned [`version`](../symbols/fields.jsonl#L5925) and [`profile_version`](../types/include/ReplayAndProfile.h#L282). The [manager symbol](../symbols/fields.jsonl#L5946) at `0x4D9C + 0x4CF0 = 0x9A8C` is signed. Checking equality to 1 leaves signedness unresolved.

[ProfileManager.h](../decomp/include/profile/ProfileManager.h#L46) alone aligns the blob to 1 versus 4. Its [reset](../decomp/src/profile/profile_manager.cpp#L245) targets all `0x1A58` bytes of [progression](../symbols/fields.jsonl#L5900). [`dsf_ProfileBlob`](../types/include/ReplayAndProfile.h#L241) splits out `s4_prog_header` (0x38). This and `s0_display`, `s2_misc`, `s5_stats_head` and `s8_head` each trigger name, size and type rows at coincident starts. `s3_controllers` adds name and type rows at equal size.

## Unmapped fields

[Unmapped](../tools/type_registry.py#L556) means no matching name or starting offset in that reference. Of 50 manager rows, 40 compare against the three-field portable view. The ten against symbols cover three Lua/HUD fields, `is_ready` and two occurrences each of `m_isReady`, `m_isLoadedFromDisk` and `m_pendingFlag`.

Only `m_body` is unmapped against the portable blob. The 46 rows against symbols include 33 portable fields, `m_sentinel0` through `m_sentinel9`, two `m_head` fields (0x24 and 0xA8) and `m_tail`. The same heads and tail collide with portable `sentinel_0` and `sentinel_5`. [Assertions](../types/include/ReplayAndProfile.h#L315) locate the sentinels and `owned_vehicle_counter`. The latter also appears [within section 8](../symbols/fields.jsonl#L5994) at `0x4CA4 + 0x27 = 0x4CCB`.
