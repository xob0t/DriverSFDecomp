# Campaign E Stage E0 — Fresh-Context Adversarial Audit of Campaign D (Waves D1–D3)

**Audit Method:** Four independent, fresh-context adversarial reviewers (`E0-1`..`E0-4`) verified Campaign D Waves D1–D3 (`6,056` functions across 12 TU bands), `src/dsf_engine_core.c`, header edits, and full canonical DB hygiene directly against raw Ghidra decompiles (no Ghidra invoked during audit).

## Summary of Findings & Disposition

| Auditor | Scope | Bugs Fixed | Mismatches Addressed | Downgrades | Detailed Report |
|---|---|---:|---:|---:|---|
| `E0-1` | Wave D1 (`TU-07`, `TU-09`, `TU-18`) | 11 | 7 | 1 | `work/campaign_e/audit_e0_1_report.md` |
| `E0-2` | Wave D2 (`TU-11`, `TU-16`, `TU-19`, `TU-20`, `TU-25`) | 8 | 8 | 0 | `work/campaign_e/audit_e0_2_report.md` |
| `E0-3` | Wave D3 (`TU-01`, `TU-22`, `TU-24`, `TU-26`) | 6 | 8 | 0 | `work/campaign_e/audit_e0_3_report.md` |
| `E0-4` | `src/dsf_engine_core.c` + Full DB Hygiene | 12 | 6 | 0 | `work/campaign_e/audit_e0_4_report.md` |
| **Total** | **All Campaign D Deliverables** | **37** | **29** | **1** | All critical bugs fixed & regression-tested |

---

## Key Confirmed Bugs Fixed

1. **`src/dsf_engine_core.c` (`D4-01`..`D4-04`) + Regression Tests (`tests/test_reconstructions.c`):**
   - `dsf_byteswap_struct_by_format`: pre-validates total byte span with overflow-safe arithmetic BEFORE mutating `buf`, eliminating partial corruption on truncated inputs.
   - `dsf_collision_damage_curve` / `dsf_collision_damage_inverse`: unified `knee_scaled > 0.0f` behavior across forward & inverse paths so `knee_scaled == 0.0f` round-trips cleanly.
   - `dsf_lfg17_next_u32`: bounds-checks signed `rng->index` in `[0, 16]` to prevent OOB access.
2. **Headers (`types/include/UiAudioNetwork.h`, `types/include/Engine.h`):**
   - `dsf_BinkPlayer` (`D2-03`): updated `+0x4C0` -> `uint32_t localized_speech_track_id`, `+0x4E8` -> `uint64_t open_frame_counter64`, `+0x4F0` -> `int32_t current_frame_1based`.
   - `Engine.h` (`D1-12..16`, `D2-02`, `D3-01`, `D3-07`, `D4-16`, `D4-17`): typed `+0x744 localPlayerCount` as `uint32_t` (not `ptr32_t`), and landed all 16 confirmed Wave D1–D3 service names (`+0x060 bink_manager`, `+0x138 ai_manager`, `+0x200 shift_terrain_manager`, `+0x240 world_sector_pool`, `+0x25C game_sound_manager`, `+0x260 game_music_manager`, `+0x290 vehicle_passby_audio_service`, `+0x2B8 outdoor_atrd_spawner`, `+0x2F0 projected_quad_pool`, `+0x384..+0x390` GUI image/icon spoolers, `+0x708`/`+0x70C` patrolling spawner/tracker, `+0x748 movie_player`).
3. **Canonical DB Hygiene (`tools/fix_audit_campaign_e0.py`):**
   - Moved 3 `.text` functions (`0x005A2830`, `0x005A2860`, `0x005A2950`) out of `globals.jsonl` into `functions.jsonl` (`D4-08`), added missing `0x0065F470` (`LuaWrap_zapcontroller_zapFromIntoVehicle`, `D4-18`), removed 3 confirmed mid-function Ghidra splits (`0x0085903B`, `0x00845AE7`, `0x0073003C`), and fixed 3 proven misnomers (`0x00547350`, `0x0072E000`, `0x008589F0`).
   - Moved 4 mutable `.data` render-proxy structs (`0x00F08418..0x00F08430`) out of `vtables.jsonl` into `globals.jsonl` (`D1-01`), moved all remaining `.rdata` vtables out of `globals.jsonl` into `vtables.jsonl` (`D1-02`, `D4-09`), cleaned vtable `class_name` affixes (`D2-15`), and synchronized `vtables.jsonl` slot names with `functions.jsonl` (`D4-19`).
   - Resolved major struct conflations & overlaps in `symbols/fields.jsonl`: separated `dsf_ShiftPrimaryFrameOuter` (`Engine+0x78C`, `+0x410` size `0x21CE4`) from `dsf_VehicleManager` (`Engine+0x56C`) (`D3-02`, `D4-11`), separated `dsf_GameplayTelemetryDispatcher` (`Engine+0x6B8`) from `dsf_GameplayTracking` (`Engine+0x6B4`) (`D3-03`, `D4-12`), fixed `dsf_VehicleSpec+0x08` (`D3-04`), `dsf_PhysicsVehicle+0x11C8/+0x11CC/+0x1390/+0x1394` (`D3-05`), `dsf_VehicleCollisionConfigMgr+0x82A4` size `52` (`D3-06`), `dsf_PropFragmentManager` pool sizes (`D1-05`), `dsf_WorldAudioZoneService+0x20` (`D1-04`), `dsf_CivilianTrafficManager` (`D1-03`), `dsf_TrafficSpooler` (`D1-06`), and `dsf_DriftScoring+0xA5` (`D4-15`).
4. **Research Docs:** Corrected `Engine+0x658`/`+0x65C` (`SNVMgr`/`SNOMgr`) in `research/tu20-sno-snv-player-abilities.md` (`D2-01`), `dsf_QuadBatcher` (`0x88` B) & `Engine+0x334` (`cityState`) in `research/tu09-world-streaming-props-spooler.md` (`D1-07`, `D1-19`), and `dsf_ProjectedQuadPool` vs `dsf_VehicleShadowManager` + `GameSoundManager` sub-service list in `research/tu07-sim120hz-audio-characters.md` (`D1-08`, `D1-09`).
