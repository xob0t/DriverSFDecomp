# Scalar and string globals at `2e99a55`

The ABI audit confirms **10 declaration conflicts** across 30 header sites. Seven names split into multiple COFF symbols. Only one spelling appears for each of Zap One, Zap Four and the pending count. All 18 emitted names are unresolved in the reconstructed MSVC 2008 SP1 x86 build. A common address supports shared storage but cannot establish the original C++ declaration.

Fractions give **references with a target / all references** per exact decoration. Of 85 references, 49 have verifier status `verified` (global database), 22 are `unproven` and 14 lack a target. All 71 observed sites have zero addend. [Project typedefs](../decomp/include/common/dsf_integer_types.h#L8) map `int32_t` to `int` and `uint32_t` to `unsigned int`.

## Six Zap levels

Each row represents `g_ZapLevel_<suffix>`. All observed global references below are verified in `.data`. A dash means no declaration in that column. “Declared only” means no such COFF reference in this report.

| Suffix | Base | `int32_t` | `ZapLevel` (class) | `const ZapLevel` (struct) |
|---|---|---|---|---|
| One | `0x00F2DD70` | Declared only | Declared only | `?g_ZapLevel_One@@3UZapLevel@@B` 1/1 |
| Four | `0x00F2DD7C` | — | Declared only | `?g_ZapLevel_Four@@3UZapLevel@@B` 1/1 |
| Five | `0x00F2DD80` | `?g_ZapLevel_Five@@3HA` 1/1 | `?g_ZapLevel_Five@@3VZapLevel@@A` 3/4 | `?g_ZapLevel_Five@@3UZapLevel@@B` 1/1 |
| Six | `0x00F2DD84` | `?g_ZapLevel_Six@@3HA` 1/1 | `?g_ZapLevel_Six@@3VZapLevel@@A` 3/4 | — |
| Seven | `0x00F2DD88` | `?g_ZapLevel_Seven@@3HA` 1/1 | `?g_ZapLevel_Seven@@3VZapLevel@@A` 3/4 | — |
| Eight | `0x00F2DD8C` | `?g_ZapLevel_Eight@@3HA` 1/1 | `?g_ZapLevel_Eight@@3VZapLevel@@A` 2/3 | — |

[Selector](../decomp/include/zap/ZapSelectorSpawn.h#L218) declares One as an integer. [Mood](../decomp/include/network/MoodLoadingOnlineError.h#L23) declares Five through Eight as integers and [checks a signed range through Five, then equality with Six through Eight](../decomp/src/network/mood_loading_online_error.cpp#L38). [Transition](../decomp/include/zap/ZapTransitionEnterL0.h#L132) repeats that check on a four-byte class member, [compares One inline](../decomp/include/zap/ZapTransitionEnterL0.h#L817) and [dispatches on Five through Seven](../decomp/src/zap/zap_transition_enter_l0.cpp#L52). [Visual](../decomp/include/zap/ZapVisualController.h#L11) uses a four-byte const struct for [clip-plane comparisons](../decomp/src/zap/zap_visual_controller.cpp#L6). The wrappers contain signed integers. Neither source nor these decorations show an enum.

Every base also has unproven static-member aliases of both forms, e.g. `?Five@ZapLevel@@2U1@B` and `?Five@ZapLevel@@2V1@B` ([struct](../decomp/include/zap/ZapCoreExtended.h#L47), [class](../decomp/include/zap/ZapState.h#L57)). The spacing and reads support four-byte level values. Recover the defining symbols and initialization or write sites to settle global versus static member, wrapper versus scalar, and constness.

## Strings, user ID and pending count

| Global | Source type and exact COFF references | Base and verifier status |
|---|---|---|
| `g_EmptyString` | `char[]` → `?g_EmptyString@@3PADA` 2/2 · `const char[]` → `?g_EmptyString@@3QBDB` 13/13 | `0x00EE11B8` · `.rdata` · verified |
| `g_InvalidPlatformUserId` | `int32_t` → `?g_InvalidPlatformUserId@@3HA` 2/2 · `const int32_t` → `?g_InvalidPlatformUserId@@3HB` 1/1 | `0x00DE2240` · `.rdata` · unproven |
| `g_OrbitStringEmptyBuf` | `char *` → `?g_OrbitStringEmptyBuf@@3PADA` 18/24 · `const char *` → `?g_OrbitStringEmptyBuf@@3PBDB` 1/1 | `0x00FD1610` · `.data` · unproven |
| `g_ResourceManager_PendingRefCount` | `int32_t` declared only · `uint32_t` → `?g_ResourceManager_PendingRefCount@@3IA` 16/20 | `0x0188A6B8` · `.data` · verified |

**Empty string.** [PlayerGamePlay](../decomp/include/scoring/PlayerGamePlay.h#L231) alone declares mutable elements. [Both uses](../decomp/src/scoring/player_gameplay.cpp#L285) pass the array to a `const char *` parameter. Eight headers declare const elements, including [Lua](../decomp/include/lua/LuaHost.h#L155), which [returns a const pointer](../decomp/src/lua/lua_host.cpp#L25). Another 40 string sites for `??_C@_00CNPNBAHC@?$AA@` share the base and report a NUL byte. Read-only use favors `const char[]`. A definition is needed for the bound and to distinguish a named object from a pooled literal.

**Invalid ID.** [Orbit](../decomp/include/network/OrbitStringOnlineAccess.h#L28) declares a mutable integer and [rechecks it after substituting the active user](../decomp/src/network/orbit_string_online_access.cpp#L703). [Mood](../decomp/include/network/MoodLoadingOnlineError.h#L30) declares a constant and [compares the active ID](../decomp/src/network/mood_loading_online_error.cpp#L629). These reads support a signed sentinel. All three references reach the same unregistered base, also used by [`g_InvalidUserId`](../decomp/include/scoring/FlowStatesScoring.h#L23) and [`g_InvalidUserIndex`](../decomp/include/replay/FilmDirectorUI.h#L537). Only a source comment supplies `-1` here. Confirm the owner, initializer and constness from a definition.

**Orbit buffer.** [Orbit](../decomp/include/network/OrbitStringOnlineAccess.h#L25) and [Mood](../decomp/include/network/MoodLoadingOnlineError.h#L32) differ in pointee constness. Both declare a mutable pointer. The database labels the candidate pointer slot `g_OrbitString_EmptySentinel`. Its address tells us nothing about the pointed-to bytes. [Mood compares pointers](../decomp/src/network/mood_loading_online_error.cpp#L703). [Orbit copies the sentinel](../decomp/src/network/orbit_string_online_access.cpp#L20) into [`char *m_data` and guards clearing and freeing](../decomp/include/network/OrbitStringOnlineAccess.h#L57). That assignment requires a mutable view today. Check the slot initializer and writes through the sentinel to establish whether its buffer is writable.

**Pending count.** [Mood's signed declaration](../decomp/include/network/MoodLoadingOnlineError.h#L27) has no observed use. [Graphics](../decomp/include/render/GraphicsManagerCore.h#L415) and [UI](../decomp/include/ui/MenuControllerOps.h#L69) use unsigned indices into parallel UID and pointer arrays, then increment the count ([graphics 12/16](../decomp/src/render/graphics_manager_core.cpp#L90), [UI 4/4](../decomp/src/ui/menu_controller_ops.cpp#L498)). This establishes a mutable counter. A definition or sign-sensitive bounds check is needed to establish original signedness.

## Reproduce offline

Under `build/`, filter `abi_2e99a55.json` → `findings` for `level == "confirmed"`, `code == "global-type"` and the ten names above. Check `sites` against source. In `ci_v4_integrity23/report.json`, select `unresolved` keys starting with `?` + name + `@@`, read `coverage.sites_with_target`, `coverage.sites` and `coverage.by_target`, and check `units[].coff.undefined` by file. Group `relocs/v4_local_slots_5.json` → `sites` by exact `symbol`, `base`, `section` and `status`. Inspect other symbols at those bases separately. The relocation file's SHA-256 matches the CI report's `relocation_evidence.report_sha256`.
