# Audio return types at `2e99a55`

The four [confirmed declaration conflicts](../docs/ABI_SIGNATURE_AUDIT.md#return-29) involve seven unresolved VC9 x86 names across 11 REL32 sites, including one separate receiver mismatch. CI classifies two names as `unmatched_native` and five as `matched_va_mismatch`. The relocation report marks ten sites `verified` and one `unproven`. These statuses concern destinations. The COFF names describe the reconstructed objects. None of the four methods has a recorded ABI stack check.

## AudioEmitter::PostEventSimple → `0x0084CDC0`

| Undefined COFF name | Relocation field VAs and caller use |
| --- | --- |
| `?PostEventSimple@AudioEmitter@@QAEII@Z` | `0x0072FB61` [Start](../decomp/src/audio/speech_particle_commentary.cpp#L389) saves the ID and tests for zero. `0x0072DCCB`, `0x0072DCE0`, `0x0072DD1C` [PostStopEvent](../decomp/src/audio/dialogs_leaderboard_oneshot.cpp#L487) discards it. |
| `?PostEventSimple@AudioEmitter@@QAEXI@Z` | `0x0053B79E` [BeginZoneTransition](../decomp/src/audio/sim120hz_audio_bridge.cpp#L248) and `0x0053BE8C` [Init](../decomp/src/audio/sim120hz_audio_bridge.cpp#L386) ignore the result. |

[Speech](../decomp/include/audio/SpeechParticleCommentary.h#L98) and [one-shot](../decomp/include/audio/DialogsLeaderboardOneShot.h#L560) declare [32-bit AkPlayingID](../decomp/include/audio/SpeechParticleCommentary.h#L23). The [bridge](../decomp/include/audio/Sim120HzAudioBridge.h#L331) declares `void`. [Stop](../decomp/src/audio/speech_particle_commentary.cpp#L403) passes the saved ID to `StopPlayingID`, strong evidence for a value return. Both names are `unmatched_native`. Confirm that the callee supplies a defined 32-bit ID in EAX on all paths, including failure.

## AudioManager::CreateEmitter → `0x0084AA20`

| VC9 COFF name | Evidence |
| --- | --- |
| `?CreateEmitter@AudioManager@@QAE?AUAudioEmitterHandle@@PBD@Z` | `0x0053BE67` [Init](../decomp/src/audio/sim120hz_audio_bridge.cpp#L382) takes `CreateEmitter("Ambient").ptr`. |
| `?CreateEmitter@AudioManager@@QAE?AUAudioEmitterPtr@@PBD@Z` | `0x0072F915` [Initialize](../decomp/src/audio/speech_particle_commentary.cpp#L361) takes `CreateEmitter("particleSystem").m_ptr`. |
| `?CreateEmitter@AudioManager@@QAE?AUAudioEmitterPtr@@I@Z` | [Definition](../decomp/src/audio/audio_manager.cpp#L346) wraps the pool entry or null and forwards `uint32_t param` to `Register`. |

The confirmed split is between the two `const char*` declarations. [Handle](../decomp/include/audio/Sim120HzAudioBridge.h#L336) and both Ptr views ([speech](../decomp/include/audio/SpeechParticleCommentary.h#L102), [manager](../decomp/include/audio/AudioManager.h#L215)) each hold one 4-byte pointer and define a copy constructor. The [audit model](../tools/audit_abi_signatures.py#L146) predicts a hidden 4-byte result pointer plus one 4-byte argument. Verify caller storage, callee writes and cleanup before unifying them.

The definition's integer parameter is a separate uncertainty. At `0x0084AA66`, `?Register@AudioEmitter@@QAEXI@Z` targets `0x0084C2F0`, whose [definition](../decomp/src/audio/audio_subsystems.cpp#L449) `?Register@AudioEmitter@@QAEXPBD@Z` ignores the debug name. The literals favor a string argument. A typed use or original prototype would settle it.

## CommentaryCharacterBank::GetEnabledEvent → `0x00730D90`

- `0x00732315` references `?GetEnabledEvent@CommentaryCharacterBank@@QAEPAUCommentaryEventExtern@@H@Z`. [SelectGenericBankByName](../decomp/src/audio/commentary_manager_core.cpp#L394) null-checks and stores the pointer.
- The [definition](../decomp/src/audio/speech_particle_commentary.cpp#L611) has COFF name `?GetEnabledEvent@CommentaryCharacterBank@@QAEPAUCommentaryEvent@@H@Z` and returns `&m_events[index]` or null.

Both returns are 4-byte pointers. The [speech bank](../decomp/include/audio/SpeechParticleCommentary.h#L555) and [manager bank](../decomp/include/audio/CommentaryManagerCore.h#L259) place 210 events before offset `0x348`, a 4-byte stride. Each event view starts with `m_data`. [CommentaryEventExtern](../decomp/include/audio/CommentaryManagerCore.h#L211) deliberately isolates calls from VC9 intra-unit optimization. Check the full data layouts, object lifetime and generated callers across that boundary before treating the types as interchangeable.

## CommentaryEvent::GetEffectivePriority → `0x007312A0`

| VC9 COFF name | Evidence |
| --- | --- |
| `?GetEffectivePriority@CommentaryEvent@@QBE_NXZ` | `0x00730DA3` [GetEnabledEvent](../decomp/src/audio/speech_particle_commentary.cpp#L612) uses [bool](../decomp/include/audio/SpeechParticleCommentary.h#L561) as a condition. |
| `?GetEffectivePriority@CommentaryEvent@@QBEEXZ` | [Definition](../decomp/src/audio/commentary_manager_core.cpp#L152) returns 1 when forced, otherwise [the priority byte at +0x85](../decomp/include/audio/CommentaryManagerCore.h#L199). |
| `?GetEffectivePriority@CommentaryEventExtern@@QBEEXZ` | `0x00731B52` [ExpireNonCriticalQueueEntries](../decomp/src/audio/commentary_manager_core.cpp#L323) compares with 1. The receiver name differs. This site is **unproven** despite the observed destination. |

VC9 x86 `bool` and `uint8_t` each occupy one byte. Only the latter preserves priorities above 1. The [setter](../decomp/src/audio/commentary_manager_core.cpp#L65) stores a byte without normalization. Check reachable priority values, AL normalization and the queue site's receiver binding before relying on Boolean semantics.

## Reproduce offline

Under `build/`, filter `abi_2e99a55.json` → `findings` by `level == "confirmed"`, `code == "return"` and the four qualified names above. Check `stack_checks` by name. In `ci_v4_integrity23/report.json`, compare `relocation_evidence.report_sha256` with SHA-256 of `relocs/v4_local_slots_5.json` and compare the relocation input digests. Both agree. Filter relocation `sites` by the four target VAs, group by `symbol` and read `va`, `owner` and `status`. All have `relocation == 20` and zero addend. For each `owner_file`, check CI `units[].coff.undefined` and `sections[matching index].key` against the symbol and owner. Compare `unresolved[symbol].coverage.by_target` and `targets[].landed_symbol` where present with `coff.definitions[].name`.
