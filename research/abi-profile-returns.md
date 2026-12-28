# Profile and related return types at `2e99a55`

Seven confirmed declaration conflicts produce **nine unresolved VC9 x86 names at ten call sites**. Five methods have a definition under a different decoration (`matched_va_mismatch`). The loader and movie opener each have two caller declarations and no saved definition (`unmatched_native`). The compiler records what the reconstructed code declared. The original C++ types remain inferential.

## Saved names and destinations

Read each suffix after `?Method@Class@@`. The return code follows `QAE` or `QBE` (const). `_N` means bool, `E` unsigned char ([bool8_t](../decomp/include/common/dsf_integer_types.h#L5)), `H` int, `I` unsigned int and `X` void. Addresses are hexadecimal. Site addresses identify relocation fields. All ten CI targets agree with v4. Nine sites are `verified` with `corroborated` target support. The asterisk marks the sole `unproven` / `address_only` site.

| Method | Destination | Caller declaration and site | Definition |
|---|---|---|---|
| `InputControlSetManager::LoadControlSetTextFile` | `005024A0` | [`QAEXHPBD@Z`](../decomp/include/profile/InputControlSets.h#L146) `005028BF` · [`QAE_NHPBD@Z`](../decomp/include/profile/ProfileExt.h#L88) `0050476E`, `005047AC` | — |
| `InputControlSetManager::SaveActionsCtrlFile` | `005034C0` | [`QAEIPBD@Z`](../decomp/include/profile/ProfileManager.h#L59) `00503D11` | [`QAE_NPBD@Z`](../decomp/src/profile/input_control_sets.cpp#L494) |
| `ProfileBlob::ValidateSentinels` | `00503B50` | [`QBE_NXZ`](../decomp/include/profile/ProfileExt.h#L75) `00505A23` | [`QBEHXZ`](../decomp/src/core/calibration_core.cpp#L6) |
| `ErrorMessageManager::HasPriority4Active` | `0072B4A0` | [`QAEEXZ`](../decomp/include/network/OnlineSessionBase.h#L123) `004A69F5` | [`QAE_NXZ`](../decomp/src/audio/dialogs_leaderboard_oneshot.cpp#L97) |
| `OnlineAccessManager::HasPendingRequestType` | `004A4210` | [`QAEEH@Z`](../decomp/include/network/OnlineSessionBase.h#L70) `004A6A51` | [`QAE_NH@Z`](../decomp/src/network/orbit_string_online_access.cpp#L532) |
| `MoviePlayer::OpenFile` | `0076C0B0` | [`QAEEPBD@Z`](../decomp/include/cutscene/CutsceneTrackTypes.h#L191) `0082A3B5` · [`QAE_NPBD@Z`](../decomp/include/fx/ParticleExplosions.h#L213) `00514AEA` | — |
| `OrbitString::GetCapacity` | `004A3420` | [`QBEHXZ`](../decomp/include/network/OrbitStringOnlineAccess.h#L59) `004A3458`* | [`QBEIXZ`](../decomp/src/network/mood_loading_online_error.cpp#L702) |

## What callers need

**Result presence and width.** A byte result promises only AL. A 32-bit result needs EAX. These are ABI expectations inferred from types. Relocations do not show register writes or reads.

- **LoadControlSetTextFile.** Prefer a success result. [LoadDefaultControlSetFile](../decomp/src/profile/input_control_sets.cpp#L401) discards it. [LoadInputControlSet](../decomp/src/profile/profile_ext.cpp#L25) forwards it as bool on three source paths (two saved sites), and [LoadAllInputControlSets](../decomp/src/profile/profile_manager.cpp#L225) accumulates it with `ok &=`. A void declaration cannot express that chain. Check success and failure exits for a defined value and its width before treating bool as original.
- **SaveActionsCtrlFile.** Prefer the [bool declaration](../decomp/include/profile/InputControlSets.h#L152). The body returns false on open failure and true after closing. [The uint32_t caller](../decomp/src/profile/profile_manager.cpp#L41) ignores it, so no upper bits are consumed here. A future full-width read could see unspecified bits. Check both exits and seek a caller that consumes the result.
- **ValidateSentinels.** Keep [int32_t](../decomp/include/profile/ProfileBlob.h#L32) as the working provider type. All ten checks produce a final 0 or 1, so [LoadProfile](../decomp/src/profile/profile_ext.cpp#L122) sees the same truth in AL. Check whether both exits define EAX and whether the branch consumes AL or EAX before changing the caller.

**Same byte width, different value guarantees.** Bool promises 0 or 1. An unsigned byte can carry other values. Both decorations still need reconciliation for linkage.

- Favor bool for [**HasPriority4Active**](../decomp/include/audio/DialogsLeaderboardOneShot.h#L371) and [**HasPendingRequestType**](../decomp/include/network/OrbitStringOnlineAccess.h#L615). Both queue searches return true or false. In `CanProceedFromTitleScreen`, [priority 4](../decomp/src/network/online_session_base.cpp#L405) is normalized with `!= 0`, while [request 13](../decomp/src/network/online_session_base.cpp#L413) is stored as a byte then negated. Check whether changing each declaration preserves those conversions. Original type metadata could settle the spelling for either method.
- **OpenFile.** [OpenMovie](../decomp/src/cutscene/cutscene_track_types.cpp#L314) accepts nonzero and [Explosion::Init](../decomp/src/fx/particle_explosions.cpp#L61) rejects false. Leave the spelling open. A provider path returning a status above 1 would favor a byte. If every path returns 0 or 1, original type metadata would distinguish the spellings.

**Signedness only.** **GetCapacity** returns the same 32 bits either way. The [uint32_t provider](../decomp/include/network/MoodLoadingOnlineError.h#L703) reads an unsigned prefix or returns zero. The [header and inline accessors](../decomp/include/network/OrbitStringOnlineAccess.h#L39) use signed capacity. [GetCharPtr](../decomp/src/network/orbit_string_online_access.cpp#L8) compares a signed index against it. Switching to unsigned changes that comparison for high-bit capacities. First corroborate the destination independently of the DB label, then establish the comparison's signedness and valid capacity range before choosing a common type.

## Reproduce offline

1. Under the saved `build/` directory, filter `abi_2e99a55.json` → `findings` by `level == "confirmed"`, `code == "return"` and the seven exact names above.
2. In `ci_v4_integrity23/report.json`, select those decorated prefixes in `units[].coff.undefined` and `units[].coff.definitions[].name`. Compare `unresolved[symbol].targets` (including `landed_symbol` when present) and `relocation_evidence.unresolved[symbol].target_support.state`.
3. Check the SHA-256 of `relocs/v4_local_slots_5.json` against `relocation_evidence.report_sha256`. Join its call `sites` by symbol, file, `function = caller` and `va = int(caller, 16) + offset` after parsing addresses as hex. Compare target and status. Count each relocation once.
