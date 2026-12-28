# Campaign D Stage D0 — Fresh-Context Adversarial Audit of Campaign C (Bands 1–6)

**Audit Method:** Six independent, fresh-context adversarial reviewers (`D0-1` through `D0-6`) verified every struct size, field offset, field type/signedness, constant, enum value, calling convention, branch condition, C11 reconstruction, and cross-DB invariant produced in Campaign C directly against the raw Ghidra decompile dumps in `work/band1/`–`work/band6/` (no Ghidra invoked during audit).

## Summary of Findings & Disposition

| Auditor | Band Audited | Bugs Fixed | Mismatches Addressed | Downgrades Applied | Detailed Report |
|---|---|---:|---:|---:|---|
| `D0-1` | Band 1 (Scheduler, SimClock & Camera) | 5 | 14 | 3 | `work/campaign_d/audit_d0_1_report.md` |
| `D0-2` | Band 2 (`GameVehicle` Core) | 6 | 8 | 3 | `work/campaign_d/audit_d0_2_report.md` |
| `D0-3` | Band 3 (Shift / Zap Core) | 6 | 15 | 2 | `work/campaign_d/audit_d0_3_report.md` |
| `D0-4` | Band 4 (Native Replay Engine) | 5 | 10 | 0 | `work/campaign_d/audit_d0_4_report.md` |
| `D0-5` | Band 5 (Felony / Chase / Getaway) | 4 | 7 | 0 | `work/campaign_d/audit_d0_5_report.md` |
| `D0-6` | Band 6 (Profile I/O, AI BT & Cross-DB) | 15 | 6 | 1 | `work/campaign_d/audit_d0_6_report.md` |
| **Total** | **All 6 Campaign C Bands** | **41** | **60** | **9** | All fixes applied & regression-tested |

---

## Key Confirmed Bugs Fixed

### 1. Headers (`types/include/*.h`)
- **`C1-01` (`CameraAndScheduler.h`):** Fixed inverted `dsf_CameraEffectParams` layout (`effect_type` moved from `+0x00` to `+0x1C`, matching `0x005AB260`/`0x005AB310`/`0x005AB3B0`, guarded by `DSF_STATIC_ASSERT`). Also typed `dsf_Camera::handle` as `uint32_t` (`C1-07`) and filled verified `view_matrix`/`proj_matrix`/`view_proj_matrix`/`aux_vectors_188`/`proj_row3_offset` (`C1-19`).
- **`C1-11` (`FelonyAndSim.h`):** Updated `dsf_SimClock120Hz+0x00` to `float realtime_interp_alpha` (`0x005AC110` reads it as float alpha for `step_type == 1`). Also upgraded `dsf_FelonyChaseChaser` & `dsf_FelonyGetawayChaser` from Band 5B (`C5-09`).
- **`C2-10` / `C2-11` / `C2-16` (`GameVehicle.h`, `PhysicsAndInput.h`):** Updated `dsf_PhysicsVehicle+0x11D0` from `uint32_t actor_state` to `float dirt_value`; replaced stale padding/names on `dsf_GameVehicle` (`+0x014`, `+0x500`, `+0x578 spatial_road_proxy`, `+0x5DF`, `+0x5E9`, `+0x5EC`) and downgraded `+0x5ED` to `has_valid_towed_render_matrix` (unverified `is_visible` alias).
- **`C3-03` / `C3-07` / `C3-08` / `C3-09` / `C3-10` / `C3-17` (`ZapController.h`):** Renamed `dsf_ZapLevelSettings+0x1C` to `float fov_rad` (radians passed directly to `Camera_SetFov`, resolving the 3-way `fov_deg` vs `pitch_angle_rad` contradiction), added `pan_speed (+0x2C)` and `pan_damping (+0x44)`, fixed `+0xE4C target_sel_params[7]` and `+0xEB8 leave_level0_dur_eb8` from `uint32_t` to `float`, and corrected curve VA comments (`0x007C67D0`, `0x007C5A80`, `0x007C5410`) and task sizes (`0x98` B / `0xDC` B).
- **`C4-01` / `C4-02` / `C4-06` / `C4-07` / `C4-10` (`ReplayAndProfile.h`):** Fixed `dsf_ReplaySerializedShot` to exact 40-byte layout (`pos[3]`, `rot_quat[4]`, `fov @ +0x1C`, `start_time_50hz @ +0x20`, `duration_50hz @ +0x22`, `camera_mode/speed_preset/option_flag_35/pad`), fixed `dsf_ReplaySystem+0x4EA10/+0x4EA14` (`film_director_cur_state`/`next_state`), added `DSF_RCLIENT_SYNC_MARKER = 11`, and corrected `dsf_ReplayStorage` `0/1` comments (uncompressed vs compressed).
- **`C6-01` (`ReplayAndProfile.h`):** Fixed `dsf_ProfileIOState`: `0 = DSF_PROF_IO_UNINITIALIZED`, **`3 = DSF_PROF_IO_IDLE`** (`0x00505420`/`0x00505AF0`).

### 2. Standalone C11 Reconstructions (`src/*.c`) + Regression Tests (`tests/test_reconstructions.c`)
- **`C1-02`..`C1-05` (`src/dsf_scheduler.c`):** Fixed `dsf_camera_effective_near_z` to use `fov_radians` (`(56.0f / fov_radians) * near_z`, fixing ~57.3× unit error), matched native `0x0085D820` wait clamp, stopped `dsf_sched_register_task` from clobbering `speed_scale`, and added sentinel/`qpf <= 0`/`new_period <= 0`/`effective_hz` guards.
- **`C2-01` / `C2-02` (`src/dsf_vehicle.c`):** Fixed `dsf_gv_clamp_damage` to enforce default `1.0f` upper clamp when `dirty_flags` bit 2 is clear (and clamp `NaN` to `cap`), and removed fabricated write to `+0x5ED` from `dsf_gv_set_hide_reason`.
- **`C3-01` / `C3-02` (`src/dsf_zap.c`):** In `dsf_zap_time_update_desired_speed` (`0x007BDA60`), moved `force_apply_speed = 0` pre-clear unconditionally at `(0, 0)` and added `time_control_disabled = 1` auto-disable when settled at `(0, 0)` without `force_slow_mo_at_level0`.
- **`C4-05` / `C4-10` (`src/dsf_replay.c`):** Fixed Vehicle Opcode `0x0B` (`VehicleZapFlash`) `min_payload` from `0x1E` -> **`0x20`** (`"ttvssss"` in `0x00757AE0`) and added `SyncMarker` (`11`) to `dsf_replay_client_name`.
- **`C5-01` (`src/dsf_felony.c`):** Fixed `dsf_felony_timer_is_full` (`0x007FD7F0`) to return `false` when `duration == 0.0f`, matching IEEE-754 `0.0f/0.0f = NaN -> false`.
- **`C6-02` (`src/dsf_profile.c`):** Populated Section 3 `runtime_flag = 1` (`+0x3C`, `+0x7C`) and Section 7's 4 × 10-byte Unix-epoch `dsf_ProfileDateTime` entries (`s7_data + 0x100..+0x127`) in `dsf_profile_init_defaults`.
- **`C6-16` (`src/dsf_ai_bt.c`):** Added stateful 1-child-per-tick `dsf_aibt_selector_step` mirroring `AIBTSelector_Tick` (`0x00467F40`).

### 3. Canonical Symbol Databases & Cross-Match Seeds (`tools/fix_audit_campaign_d0.py`)
- Removed **10** interior callsites / mid-function patch sites mistakenly stored as `kind: "function"` (`0x007C24E8` + 9 Band 6A patch sites).
- Disambiguated duplicate `GameVehicle_ForceOpenPanels` (`0x008D2740` -> `GameVehicle_SetAnimatedPanelState`; `0x008D5580` stays `GameVehicle_ForceOpenPanels`) and duplicate `g_ImaAdpcm*Table` globals (`C1-16`).
- Repaired signatures/notes on `0x005AC730` (`skip_transform_and_fov`), `0x0085D820` (`int64_t`), `0x0085D2E0` (`__thiscall`), `0x0085DAD0`, `0x007C1E70`, `0x007C2020`, `0x007BBC30`/`0x007BBC60`, `0x007F30F0`/`0x007F3900` (`Cap25`), `0x0080A760` (`+0x08`), `0x0080AD20` (`23 buckets + head`), `0x007F66F0`, and `0x008020D0`.
- Removed stale/overlapping field records (`dsf_ZapLevelSettings+0x2D`, `dsf_PlayerZapController+0xB74`, `dsf_IZapTransitionTask+0x08+`, `dsf_ZapVehicleListMgr` inner arrays, `dsf_CameraController` inner map fields, `dsf_ProfileManager+0xB0`, `Replay::System`, `Profile`), split `dsf_ReplayPropMap` into `dsf_ReplayPropHandleToIdMap` / `dsf_ReplayPropIdToHandleMap`, and replaced fabricated Band 6B-1 struct fields (`C6-03`..`C6-12`) with decompile-verified entries.
- Moved **40** Band 6 vtables out of `symbols/globals.jsonl` into `symbols/vtables.jsonl` (`C6-20`).
- Fixed **3** wrong-function VAs in `crossmatch/pc104-to-x360.jsonl` (`#54` `0x007C6640->0x007C67D0`, `#59` `0x007F7040->0x007F7810`, `#65` `0x0045A390->0x0045B730`) and synchronized canonical names (`C6-14`, `C6-15`, `C6-21`).

### 4. Confidence Downgrades & Remaining Uncertainties
- Downgraded **41** un-decompiled tail functions from Band 1B/1C (`maxFuncs=35` truncation) and Band 2A (`0x008D6BB0..0x008D85C0`) from `confirmed-static` (`ghidra-decompile:*`) to `hypothesis` (`capstone-disasm:*`), and noted that Campaign C's per-band "100% closure" counts reflect 100% of exported function lists while minor un-auto-analyzed `.text` gaps remain in Bands 1–3 and 6B (e.g., `AIBTSequence::Tick` gap `0x00468000..0x0046807F`).
- `dsf_GameVehicle+0x5ED` remains `hypothesis` pending decompilation of `0x008D0510`.
