# Unconfirmed imports in the reviewed v4 link report

**66 decorated names, 116 file/name pairs, 274 recorded COFF sites.** All 66 remain unresolved with unknown ownership. TU-37 and TU-36 account for 38 names, 87 pairs and 232 sites. The [CI classifier](../tools/ci_compile_link_diag.py#L574) accepts a middleware or CRT band for `category=import`. The [ownership rule](../tools/ci_compile_link_diag.py#L486) requires additional evidence and explicitly exempts `_GameAllocator` from its CRT spelling rule.

## Reproduce the partition

Use the project-local snapshots `build/ci_v4_integrity23/report.json` (R) and `build/relocs/v4_local_slots_5.json` (V). V's SHA-256 matches `R.relocation_evidence.report_sha256` (`3a1b365c5470…`) and both relocation input digests agree.

1. Keep exactly `(n, r)` in `R.unresolved.items()` where `r["ownership_reason"] == "unconfirmed_import"`. Apply the case-sensitive literal substrings below to the full key `n`. Each key matches exactly one row. TU is the reported target band.
2. Count distinct `(path, n)` from `r.referrers` and sum `r.coverage.sites`. These agree with `R.units[].coff.undefined[n]` across 52 files. Keep separate decorations even when addresses coincide.
3. Count sites with observations in `R.relocation_evidence.unresolved[n].sites`. Cross-check V's calls with `binding_scope == ""` by [COFF site key](../tools/ci_reloc_evidence.py#L52) using `(owner_file, owner_section, owner_offset + int(va,16) - int(owner_va,16), relocation, symbol)`. Each joined site has one observation agreeing with its CI target. All 116 pairs occur in V. The other 50 sites across 14 names lack both CI targets and observations.

| TU | Decorated name contains any of | Names | Pairs | Sites | Joined | Unobserved |
|---|---|---:|---:|---:|---:|---:|
| 37 | `?GameAllocator_` | 2 | 40 | 128 | 105 | 23 |
| 37 | `_GameAllocator_` | 2 | 9 | 26 | 24 | 2 |
| 37 | `Orbit_Alloc`, `Orbit_Free` | 2 | 2 | 6 | 4 | 2 |
| 36 | `AsyncTask` | 5 | 7 | 33 | 16 | 17 |
| 36 | `PhysicsBody_`, `PhysicsConstraint_` | 11 | 13 | 19 | 19 | 0 |
| 36 | `PhysicsWorld_`, `PhysicsJnr_`, `PhysicsWall_` | 10 | 10 | 12 | 11 | 1 |
| 36 | `StaticProp_`, `Jnr_ParsePayload`, `Gepm_`, `Gebi_` | 4 | 4 | 4 | 4 | 0 |
| 36 | `AnimNameHash`, `AnimEventKey` | 2 | 2 | 4 | 3 | 1 |
| 29 | `OnlineInviteSessionDesc` | 3 | 4 | 8 | 4 | 4 |
| 29 | `LaneTrackWorkerThread`, `DrawListSyncObj` | 5 | 5 | 7 | 7 | 0 |
| 34 | `Orbit_StrLen`, `Orbit_Throw` | 3 | 3 | 5 | 5 | 0 |
| 34 | `DirectoryDeleter`, `OnlineSessionService` | 4 | 4 | 4 | 4 | 0 |
| 34 | `ShiftHierarchy_` | 1 | 1 | 1 | 1 | 0 |
| 39 | `??1Gear` | 7 | 7 | 7 | 7 | 0 |
| 32 | `SpriteRes`, `TextureSlot@@`, `MenuPage` | 3 | 3 | 6 | 6 | 0 |
| 38 | `AudioVoiceStream_` | 1 | 1 | 3 | 3 | 0 |
| 12 | `LuaUpdateHook_` | 1 | 1 | 1 | 1 | 0 |
| **Total** | | **66** | **116** | **274** | **224** | **50** |

V records **139 locally verified, 82 unproven and 3 failed** calls across 56 bases. Only `_GameAllocator_Allocate` has [corroborated target support](../tools/ci_reloc_evidence.py#L152) across all its sites. Of the other names, 51 are `address_only` and 13 are `partial`. The remaining name, `AsyncTaskGroup::Release`, has partial coverage but [failure takes precedence](../tools/ci_reloc_evidence.py#L172). The offline evidence does not establish a supplying object, library or compatible ABI.

## Evidence and blockers

**Allocators (160 sites).** [C++ declarations and scalar forwarding operators](../decomp/include/world/HinfPropSystem.h#L11) and [C linkage](../decomp/include/render/GraphicsResourceMgr.h#L24) explain four GameAllocator spellings. The [registry](../symbols/functions.jsonl#L18891) names `GameAllocator_Free` at `0x00C2875A` and aliases `GameAllocator_Allocate` to `Game_OperatorNew` at `0x00C28780`. All 117 observed frees and 12 allocations verify locally, each with a shared-symbol warning. The forwarding calls themselves lack targets in R's `hinf_prop_system.cpp` sections 3 and 5. [Orbit strings](../decomp/include/network/OrbitStringOnlineAccess.h#L39) allocate a prefixed buffer. [Text-reader records](../symbols/functions.jsonl#L2132) suggest array operators at `0x00C27A03` and `0x00C296F2`, while V's `binding_conflicts` shows [scalar operators reaching both families](../docs/VERIFICATION_BACKLOG.md#L77). Those operator symbols are outside this count. Distinguish scalar, array and game wrappers before assigning CRT ownership.

**Async tasks (33 sites).** The [engine task registry](../symbols/functions.jsonl#L18886) supports a reusable group pool within the [Havok-labelled band](../builds/tu-atlas.jsonl#L36). Ten of 20 waits verify. [AsyncTaskManager::Acquire](../decomp/src/fx/particle_explosions.cpp#L168) remains unproven because the registry names `AsyncTaskGroup_Acquire`. [Destroy](../decomp/include/ui/GarageFrontend.h#L569), [Destruct](../decomp/include/render/GraphicsResourceMgr.h#L347) and [Release](../decomp/src/fx/particle_explosions.cpp#L155) all reach `0x00BC8850` where observed. All three observed Release calls [fail](reloc-verification-audit.md#L99) because the [registered Release](../symbols/functions.jsonl#L18865) is at `0x00BC7D20`. Separate group destruction from pool release before unifying declarations.

**Physics and resources (35 sites).** [Constraint callers](../symbols/functions.jsonl#L6096) describe Havok operations. [GEPM parsing and world registration](../decomp/src/world/chunk_providers_async.cpp#L491) also handle game chunk versions and dispatch. All 34 observations are unproven. Three body cleanup names share `0x00BCFBE0`. At `0x00BCFC90`, [matrix return and explicit output](../decomp/include/world/SkyDomeAnimatedProp.h#L242) require ABI reconciliation. Direct library entry points and game adapters remain indistinguishable. Separately, [PIP](../symbols/functions.jsonl#L11858) and [cutscene](../symbols/functions.jsonl#L14644) callers support animation hashing at `0x00BC9380`.

**Other bands.** [Hermes invitation code](../symbols/functions.jsonl#L3149) constructs and copies a [32-byte descriptor](../decomp/include/network/OrbitStringOnlineAccess.h#L162), but the [destructor record](../symbols/functions.jsonl#L2229) leaves its class ambiguous. [Lane workers](../symbols/functions.jsonl#L17527) and [Bink shutdown](../symbols/functions.jsonl#L15398) suggest shared threading code. [Gear wrappers](../decomp/src/core/gear_core.cpp#L193) delegate to unnamed destructors with [uncertain subclass identity](../symbols/functions.jsonl#L5). TU-34 combines [provisional Orbit names](../symbols/functions.jsonl#L2231), [renderer culling](../decomp/src/render/renderer_math_params.cpp#L88) and a direct conflict at `0x00B8A670` between [stdcall with a path](../decomp/include/profile/ProfileManager.h#L187) and [cdecl with no arguments](../decomp/include/ui/SingleplayerHudOnline.h#L76).

The [MmDk sprite getter](../symbols/functions.jsonl#L18072) has a recorded fastcall signature that differs from the [sprite member declaration](../decomp/include/zap/ZapCoreExtended.h#L252). [Wwise AudioInput](../symbols/functions.jsonl#L10962) fits the callback usage, but the [declaration](../decomp/include/audio/SpeechParticleCommentary.h#L56) uses three `void *` parameters. [StepLua](../decomp/src/lua/lua_host.cpp#L36) establishes update order only. Its hook lacks a Lua API identity.
