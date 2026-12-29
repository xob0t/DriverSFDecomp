# Pass 418 — Zero-CI-Gate Cross-TU ABI Cleanups (`000F0789`)

Audit `000F0789` filtered all 111 remaining cross-TU ABI findings (`45` confirmed + `66` uncertain) through the strict CI `--baseline` per-TU unresolved-site gate and verified 8 zero-regression header-only fixes across 8 headers (`0` `.cpp` edits, `0` `matches.json` symbol changes):

1. **`AK::SoundEngine::RegisterGameObj` (`parameter-count`):** co-declared both official Wwise SDK overloads (`(AkGameObjectID)` and `(AkGameObjectID, const char *)`, ICF-folded at `0x00C51970`) in `AudioSubsystems.h` and `SpeechParticleCommentary.h`.
2. **`PtrHandle<T>::PtrHandle<T>` (`parameter-count`):** added unused inline default constructor in `DynamicLightPool.h`.
3. **`RenderTargetHandle::RenderTargetHandle` (`parameter-count` + `placeholder`):** renamed `MinimapMspace.h`'s 0-COFF private wrapper to `MinimapRenderTargetHandle` and added unused inline default constructor in `GraphicsResourceMgr.h`.
4. **`operator-` (`parameter-count`):** moved `DynamicLightPodIter` binary `operator-` inside `struct DynamicLightPodIter` in `DynamicLightPool.h`.
5. **`ErrorMessageManager::OpenConnectingAscii` (`parameter-type`):** co-declared the genuine `0x00744FC0` overload alongside landed `0x004A5DD0` in `OnlineDialogOverlay.h`.
6. **`IPropSmashCallback::OnDestroy` (`placeholder`):** typed param 2 & `RuntimeProp::m_smashCallbackUserData` as `AnimatedPropInstance *` in `RuntimePropFragments.h`.
7. **`FragmentPoolList<T, Capacity>.m_storage` (`wide-dependent`):** replaced `uint64_t m_storage[...]` with `uint32_t m_pad0C; __declspec(align(8)) uint8_t m_storage[...];` in `PhysicsFragmentPool.h` (eliminating the repository's last `wide-dependent` finding: `1 -> 0`).

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B).
- `python tools/audit_abi_signatures.py`: uncertain ABI drops from `419 -> 411` (**-8**, `0` added: `parameter-count` `8 -> 4`, `placeholder` `14 -> 12`, `parameter-type` `40 -> 39`, `wide-dependent` `1 -> 0`).
- `python tools/verify_relocs.py`, `ci_compile_link_diag.py` (`Gate findings: 0`), `audit_ub_false_positives.py` (`1,083 -> 1,083`), `audit_decomp_quality.py --check` (`0` errors), `generate_dashboard.py`, and `tests/run_all.ps1`: PASS with 0 regressions.
