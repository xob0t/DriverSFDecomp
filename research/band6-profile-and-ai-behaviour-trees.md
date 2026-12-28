# Campaign C Band 6 — Exhaustive Closure: Profile/Save I/O & Native AI Behaviour Trees (913 / 913 = 100%)

Combines verified 100% static closures of `0x00503B40–0x0050B200` (ProfileManager 12-state Save I/O FSM, all 9 `0x4CF8`-byte `ProfileBlob` sections, `PlatformUserService`, New Game+ bonus IDs, 7-term 100% Game Completion formula — 177/177) and `0x00442900–0x00480000` (ActiveLife Behaviour Tree engine, 5 composites, 9 decorators, 23 leaves, two-stage SF/Marin Bridge A*, Dynamic Lattice Path Planner, 13-mode Control Solver, and packed 16-bit `AIRoadHandle` — 736/736).

---

# Campaign C Band 6A Report — ProfileManager & Save Serialization (`0x00503B40–0x0050B200`)

**Target:** `Driver.exe` (Driver: San Francisco PC 1.04)  
**Decompiled Sources:** `work/band6/profile_part1.c` (88 functions) & `work/band6/profile_part2.c` (89 functions)  
**Structured Output:** `work/band6/b6a_findings.json`  
**Coverage:** **177 / 177 functions (100% closure)** — `174` profile/platform-user/STL functions + `3` non-profile neighbors (`0x00503B40` CRT `thunk_strchr`, `0x0050B1F0` adjustor thunk, `0x0050B200` `VehicleLightFlareRenderer_GetFlareMatrixData`).  
**Structured Records:** `177` functions, `78` newly documented struct fields, `15` globals.

---

## 1. Executive Discoveries

1. **Complete `dsf_ProfileManager` (`Engine+0x36C`, `>= 0x9BF4` B) & 12-State Async Save I/O FSM (`0x00505AF0`):**
   - Recovered the entire header (`+0x0000..+0x00A3`: vtable `0x00DE2114`, `profile_name_buf[68]`, `profile_name_len`, `active_profile_index`, `save_root_dir` `std::string`, `active_profile_dir` `std::string`, `profile_list` `std::vector<dsf_FixedString68>`, `is_ready`, `profile_list_enumerated`) and footer (`+0x9A98..+0x9BF0`: QPC saving-icon timer, 3 UTF-16 save metadata buffers, `io_state` `0..11`, `io_status`, `last_secondary_op_result`, and 5 state flags).
   - Mapped the full vtable (`vt+0x04..+0x58`) of the `ClassFactory(0x1B)` platform save backend stored at **`Engine+0x06C`** (initialized with `0x4CF8`-byte profile size and `0x2800000` = 40 MiB save quota).
2. **`PlatformUserService` (`Engine+0x370`, vtable `0x00DE2244`, `0x00507010..0x00507320`, `0x0050B190`):**
   - Identified `Engine+0x370` as the platform user / sign-in listener registry backed by a 10-node (`0x78`-byte) inline pool and circular doubly-linked list (`+0x88/+0x8C`), mapping `active_user_id` (`+0x90`) to pad indices `0..1` via `InputMgr` `0x00850810`. `ProfileManager` registers in `0x00505420`, ticks `vt+0x04()` every frame in `0x00505AF0`, and unregisters in `0x00504D40`.
3. **All 9 `dsf_ProfileBlob` Sections (`0x4CF8` = 19,704 B, 0 Unaccounted Bytes):**
   - **Section 0 (`+0x0004`, `0x0C` B):** Display/locale settings (`s0[0]`, `s0[1]`, `flags`) synced with `Engine+0x1C` (`0x0050B070` / `0x0050B100` / `0x005048C0`); bit 0 tracks `vt+0x44()==0`, bit 1 tracks `{6,7,9,10,11,17}`.
   - **Section 3 (`+0x0024`, `2 x 0x40` B):** Every byte of `dsf_ProfileControllerConfig` proven — `+0x06/+0x08` (`mgr+0xCE/+0xD0`) are **`wheel_usb_vid` / `wheel_usb_pid`** checked in `0x005058D0` to detect hardware swaps; all 26 `ForceFeedback.ini` / deadzone `uint16_t` defaults proven in `0x00506C90`.
   - **Section 4 (`+0x00A8`, `0x1A58` B):** Recovered `story_mode_complete` (`prog+0x1A54` = `blob+0x1AFC`) governing **New Game+ vs Full Wipe** in `0x00508F50`, plus the exact **9 bonus/Uplay challenge IDs** preserved on story reset (`0x00508AE0`: `{76, 110, 118, 150, 168, 169, 170, 171, 172}`).
   - **Section 5 (`+0x1B04`, `0x2C60` B):** Closed every sub-block — 4×320-bit vehicle bitsets (`+0x4E0..+0x57F`), 304 vehicle usage counters (`+0x580`), `split_screen_coop_high_scores[18][3][2]` (`+0x10E8`), willpower earned/spent totals (`+0x1398..+0x13A8`), `unlocked_ability_keys[30]` (`+0x13B0`), 512-bit challenge leaderboard upload-sync bitset (`+0x1578`), `activity_entries[40]` (`+0x2558`), `challenge_entries[50]` (`+0x2738`), `achievements[50]` (`+0x2990`), `completed_dare_ids[80]` (`+0x2B20`), and the exact **7-term 100% Game Completion Formula** (`0x0050A020`).
   - **Section 6 (`+0x4768`, `0x404` B):** `uint8_t data[0x400]` + `uint32_t count_or_state` (`0x0050B040`).
   - **Section 7 (`+0x4B70`, `0x130` B):** Two 64-wchar UTF-16 strings (`0x00507360`/`0x00507380`, written by online sync `0x004D1430`), **4 × 10-byte `dsf_ProfileDateTime` structs** defaulting to Unix epoch **1970-01-01 Thu 00:00:00.000** (`0x07B2, 1, 1, 4, 0, 0, 0, 0`), plus `flags[4] = {1,1,1,1}` and `flag_12c = 0` (`0x005073A0`).
   - **Section 8 (`+0x4CA4`, `0x48` B):** Story-run telemetry counters (willpower earned cat0/1/2 at `+0x14/+0x10/+0x0C`, willpower spent at `+0x18`, `owned_vehicle_counter` at `+0x27`, `owned_ability_counter` at `+0x28`), zeroed on defaults (`0x0050AF60`) and story reset (`0x0050AFC0`).
4. **Boundary Honesty:** `0x00503B40` is CRT `thunk_strchr`; `0x0050B1F0` (`add ecx, 0xE8; jmp 0x00867680`) and `0x0050B200` (`VehicleLightFlareRenderer_GetFlareMatrixData`, backing `DumpEmergencyFlareData` / `DumpDRLFlareData`) are non-profile neighbors.

---

## 2. `dsf_ProfileManager` Layout & Async Save I/O State Machine

### 2.1 `dsf_ProfileManager` (`Engine+0x36C`, vtable `0x00DE2114`)

| Offset | Size | Type | Field | Notes |
|---|---:|---|---|---|
| `+0x0000` | 4 | `void **` | `vftable` | `0x00DE2114` (slot 0: `0x00506A40` scalar deleting dtor; slot 1: platform user listener callback) |
| `+0x0004` | 68 | `char[68]` | `profile_name_buf` | Active profile name (`Profile_GetName` `0x00503C60`) |
| `+0x0048` | 4 | `uint32_t` | `profile_name_len` | Active profile name length |
| `+0x004C` | 4 | `int32_t` | `active_profile_index` | Index into `profile_list` (`-1` if none) |
| `+0x0050` | 28 | `std::string` | `save_root_dir` | `<SavedGames|Documents>\Ubisoft\Driver San Francisco` (`0x00505020`) |
| `+0x006C` | 28 | `std::string` | `active_profile_dir` | `<save_root_dir>\<sanitized_name>` (`0x00504EB0` / `0x00505D80`) |
| `+0x0088` | 24 | `std::vector<FixedString68>` | `profile_list` | Proxy `+0x88`, first `+0x94`, last `+0x98`, end `+0x9C` (stride `0x48` B) |
| `+0x00A0` | 1 | `bool8_t` | `is_ready` | Set to `1` in `0x00505A10` (load) and `0x00505D80` (create) |
| `+0x00A1` | 1 | `bool8_t` | `profile_list_enumerated` | Set to `1` by `0x005052A0` |
| `+0x00A4` | `0x4CF8` | `dsf_ProfileBlob` | `active_blob` | Live runtime profile blob (19,704 B) |
| `+0x4D9C` | `0x4CF8` | `dsf_ProfileBlob` | `staging_blob` | Async I/O staging buffer (`profile_version` at `mgr+0x9A8C`) |
| `+0x9A98` | 8 | `int64_t` | `saving_icon_start_qpc` | QPC start tick for >= 3.0 s HUD saving icon hold (`0x00504370` / `0x00505AF0`) |
| `+0x9AA0` | 64 | `wchar_t[32]` | `save_title_wide` | `L"DRIVER San Francisco"` (`0x00504690`) |
| `+0x9AE0` | 64 | `wchar_t[32]` | `save_subtitle_wide` | Localized `"ID:235423"` (`0x00504690`) |
| `+0x9B20` | 192 | `wchar_t[96]` | `save_description_wide` | Per-save UTF-16 description (`0x00504690`) |
| `+0x9BE0` | 4 | `int32_t` | `io_state` | Async save/load FSM state (`0..11`) |
| `+0x9BE4` | 4 | `int32_t` | `io_status` | Backend `vt+0x14()` status (`0x0C` init, `0`=OK, `1`=BUSY, `3`=ERR, `10`=CORRUPT) |
| `+0x9BE8` | 4 | `uint32_t` | `last_secondary_op_result` | Result from `Engine_GetSlot(0x1B)->vt+0x44()` after states `8/9/10` |
| `+0x9BEC` | 1 | `bool8_t` | `has_save_device` | Init `1`; gates disk commit in `0x00504090` |
| `+0x9BED` | 1 | `bool8_t` | `saving_icon_visible` | Toggled by `0x00504370`; auto-cleared in state `0`/`3` after `> 3.0s` |
| `+0x9BEE` | 1 | `bool8_t` | `is_loaded_from_disk` | Set `1` on load/save, cleared `0` in `0x00504C60` |
| `+0x9BEF` | 1 | `bool8_t` | `io_disabled_or_readonly` | Suppresses disk I/O operations when non-zero |
| `+0x9BF0` | 1 | `bool8_t` | `pending_flag` | Set `1` when state `2` completes; cleared `0` in `0x00504C60` |

### 2.2 Async Save/Load FSM (`ProfileManager_Update` `0x00505AF0`) & `Engine+0x06C` (`ClassFactory 0x1B`) Backend

| State | Name | Entry Trigger | `Engine+0x06C` VCall | Completion Behavior |
|---:|---|---|---|---|
| `0` | `UNINITIALIZED` | Ctor `0x00505420` | — | If `saving_icon_visible` && QPC elapsed `> 3.0s`, calls `0x00504370(0)` |
| `1` | `SELECTING_SAVE_DEVICE` | `0x00503FB0(user)` | `vt+0x20(user)` | When `status != 1` -> State `3` (`IDLE`) |
| `2` | `CHECKING_DEVICE` | `0x005042A0(p1,p2)` | `vt+0x38(p1,p2)` | When `status != 1` -> `pending_flag = 1`, State `3` |
| `3` | `IDLE` | Steady state | `vt+0x08()` + `vt+0x14()` | Accepts load/save/enum/delete; hides saving icon after `> 3.0s` |
| `4` | `LOAD_PROFILE_PENDING` | `0x00503FF0()` | `vt+0x1C()`, then `vt+0x28(&staging_blob)` | Kicks off async read -> State `5` |
| `5` | `LOADING_PROFILE` | From State `4` | On failure: `vt+0x18(10)` | Transitions to `3`; if `status==0` runs `0x00505A10`; corrupt -> error `10` |
| `6` | `SAVE_PROFILE_PENDING` | `0x00503CD0` / `0x00504090` | `vt+0x2C(&staging_blob, title, sub, desc)` | Checks `Engine_GetSlot(0xDC)+0x90 != -1`, shows saving icon (`0x00504370(1)`) -> State `7` |
| `7` | `SAVING_PROFILE` | From State `6` | — | Transitions to `3`, refreshes `profile_list` (`0x005052A0`) & `active_profile_index` (`0x00503ED0`) |
| `8` | `ENUMERATING_SECONDARY` | `0x00504130()` | `vt+0x34()`, `vt+0x40()` | Reads `Engine_GetSlot(0x1B)->vt+0x44()` -> `+0x9BE8`, State `3` |
| `9` | `LOADING_SECONDARY` | `0x005041A0` / `0x005042F0` | `vt+0x4C` / `vt+0x48` | Reads `vt+0x44()` -> `+0x9BE8`, State `3` |
| `10` | `SAVING_SECONDARY` | `0x00504AE0` / `0x00504BA0` | `vt+0x54` / `vt+0x50` | Formats metadata (`0x00504690`), optional saving icon; reads `vt+0x44()` -> `+0x9BE8`, State `3` |
| `11` | `DELETING_SECONDARY` | `0x00504220(id)` | `vt+0x58(id)` | Transitions to `3`, refreshes `profile_list` (`0x005052A0`) & `active_profile_index` |

---

## 3. Complete `dsf_ProfileBlob` (`0x4CF8` = 19,704 Bytes) — All 9 Sections

Every section is bracketed by sentinel magic `0x278A106F` (10 total, verified by `0x00503B50`).

| Blob Range | Active `Mgr` | Size | Section | Complete Layout & Proven Defaults |
|---|---|---:|---|---|
| `0x0000..0x0003` | `+0x00A4` | `0x0004` | Sentinel 0 | `0x278A106F` |
| `0x0004..0x000F` | `+0x00A8` | `0x000C` | **Section 0: Display & Locale** | `u32 primary` (`vt+0x54`/`0x58`/`0x60`/`0x7C`), `u32 secondary` (`vt+0x64`/`0x50`/`0x68`/`0x48`), `u32 flags` (bit 0: `vt+0x44()==0`, bit 1: `{6,7,9,10,11,17}`). Init `0x0050B070`, refresh `0x0050B100`. |
| `0x0010..0x0013` | `+0x00B4` | `0x0004` | Sentinel 1 | `0x278A106F` |
| `0x0014..0x0017` | `+0x00B8` | `0x0004` | **Section 1: Audio Volumes** | `int8_t volumes[4]` all default `0x46` (70%, `0x00506C80`); applied `*0.01f` to audio channels `0, 2, 1, 3` (`0x005048C0`). |
| `0x0018..0x001B` | `+0x00BC` | `0x0004` | Sentinel 2 | `0x278A106F` |
| `0x001C..0x001F` | `+0x00C0` | `0x0004` | **Section 2: Misc Byte** | `uint8_t val = 0x46` (70, `0x00507000`) + 3 B pad. |
| `0x0020..0x0023` | `+0x00C4` | `0x0004` | Sentinel 3 | `0x278A106F` |
| `0x0024..0x00A3` | `+0x00C8` | `0x0080` | **Section 3: Controllers (`2x 0x40` B)** | Per slot (`0x00506C90`): `+0x00 u32 device_type`, `+0x04 u8 rumble`, `+0x05 u8 runtime_flag=1`, **`+0x06 u16 wheel_usb_vid=0`**, **`+0x08 u16 wheel_usb_pid=0`**, `+0x0A u16 ffb_params[22]`, `+0x36 u16 tuning[4] {100,100,0,0}`, `+0x3E u16 pad`. |
| `0x00A4..0x00A7` | `+0x0148` | `0x0004` | Sentinel 4 | `0x278A106F` |
| `0x00A8..0x1AFF` | `+0x014C` | `0x1A58` | **Section 4: Progression** | Header (`0x38` B: `willpower`, `earned_by_source[4]`, `active_mission_id=-1`, `current_chapter=1`, `flags`), 7 `{id,flags}` tables (`vehicles[304]`, `garages[10]`, `abilities[30]` key=`id*3+lvl`, `missions[180]`, `dares[80]`, `challenges[100]`, `collectables[130]`), Tail (`0x10` B: `+0x1A50=-1`, `+0x1A54=story_mode_complete`). Init `0x00508760`, NG+ reset `0x00508F50`. |
| `0x1B00..0x1B03` | `+0x1BA4` | `0x0004` | Sentinel 5 | `0x278A106F` |
| `0x1B04..0x4763` | `+0x1BA8` | `0x2C60` | **Section 5: Statistics** | Complete map below (§3.1): `num_props_smashed`, `vehicle_stat_a[304]`, `dist_sp/alt`, `4x 320-bit vehicle bitsets`, `vehicle_usage[304]`, felony/zap/action scalars, `usage_count_id[40]` + `recorded_vehicles[304]`, jump/drift dist, `coop_scores[18][3][2]`, `sub_1298`, willpower totals, `unlocked_abilities[30]`, `completed_missions[84]`, `512-bit challenge sync bitset`, `challenge_times[500]`, `activities[40]` (12 B), `challenges50[50]` (12 B), `achievements[50]` (8 B), `completed_dares[80]`. Init `0x0050A790`. |
| `0x4764..0x4767` | `+0x4808` | `0x0004` | Sentinel 6 | `0x278A106F` |
| `0x4768..0x4B6B` | `+0x480C` | `0x0404` | **Section 6: Data Block** | `uint8_t data[0x400]` (zeroed) + `uint32_t count_or_state = 0` (`0x0050B040`). |
| `0x4B6C..0x4B6F` | `+0x4C10` | `0x0004` | Sentinel 7 | `0x278A106F` |
| `0x4B70..0x4C9F` | `+0x4C14` | `0x0130` | **Section 7: Account Strings & Timestamps** | `wchar_t str0[64]` (`0x00507360`), `wchar_t str1[64]` (`0x00507380`), `dsf_ProfileDateTime timestamps[4]` (10 B each, default `1970-01-01 Thu 00:00:00.000`), `uint8_t flags[4]={1,1,1,1}`, `uint8_t flag_12c=0` + 3 B pad (`0x005073A0`). |
| `0x4CA0..0x4CA3` | `+0x4D44` | `0x0004` | Sentinel 8 | `0x278A106F` |
| `0x4CA4..0x4CEB` | `+0x4D48` | `0x0048` | **Section 8: Telemetry / Story-Run** | 18 DWORDs (`0x0050AF60`/`0x0050AFC0`): `+0x0C/+0x10/+0x14` willpower earned cat2/1/0, `+0x18` willpower spent, `+0x27` `owned_vehicle_counter`, `+0x28` `owned_ability_counter`. |
| `0x4CEC..0x4CEF` | `+0x4D90` | `0x0004` | Sentinel 9 | `0x278A106F` |
| `0x4CF0..0x4CF3` | `+0x4D94` | `0x0004` | **Version** | `uint32_t profile_version = 1` (checked at staging `mgr+0x9A8C` in `0x00505A10`) |
| `0x4CF4..0x4CF7` | `+0x4D98` | `0x0004` | **Trailer** | `float trailer_float = 0.5f` (`0x3F000000`) |

### 3.1 Section 5 Statistics Exact Sub-Block Map (`blob+0x1B04`, `0x2C60` Bytes)

| Stat Off | Blob Off | Size | Field / Sub-Block | Initializer / Key Functions |
|---|---:|---:|---|---|
| `+0x0000` | `0x1B04` | `0x000C` | `u32[0..1]`, `num_props_smashed` (`+0x08`) | `0x0050A790`, `0x005095A0` |
| `+0x000C` | `0x1B10` | `0x0A34` | `vehicle_stat_a[304]` (`+0x10`), `dist_sp/alt` (`+0x4D0/+0x4D4`), `4x 320b bitsets` (`+0x4E0..+0x57F`), `vehicle_usage[304]` (`+0x580`) | `0x0050A580`, `0x00509590`, `0x00509C00`, `0x0050A1A0`, `0x0050AC60`, `0x0050ACA0` |
| `+0x0A40` | `0x2544` | `0x005C` | 23 scalars: `action_stat` (`+0xA64`), `num_zaps` (`+0xA70`), `felony_stat` (`+0xA80`), `chases_escaped` (`+0xA88`), `chase_wrecks` (`+0xA8C`), `getaway_wrecks` (`+0xA98`) | `0x0050A790`, `0x00509720`, `0x0050AEB0`, `0x0050AF30` |
| `+0x0A9C` | `0x25A0` | `0x0600` | `usage_count_id[40]` (`+0xA9C`, `{count=0,id=-1}`) + `recorded_vehicle_ids[304]` (`+0xBDC`, `-1`) | `0x00509160`, `0x005099E0`, `0x00509B30`, `0x00509BA0`, `0x00509E20` |
| `+0x109C` | `0x2BA0` | `0x004C` | 19 scalars incl. `total_jump_distance` (`+0x10A0`), `total_drift_distance` (`+0x10C4`) | `0x0050A790`, `0x0050AD70`, `0x0050ADD0` |
| `+0x10E8` | `0x2BEC` | `0x01B0` | `split_screen_coop_high_scores[18][3][2]` (108 DWORDs) | `0x00509540`, `0x00509570` |
| `+0x1298` | `0x2D9C` | `0x00FC` | 41 zeroed DWORDs, 20 `int32=-1`, `u32=0`, `uint8=1` (`+0x1390`) | `0x00509270` |
| `+0x1394` | `0x2E98` | `0x01E4` | `willpower_totals[5]` (`+0x1398..+0x13A8`), `unlocked_ability_keys[30]` (`+0x13B0`), `completed_mission_ids[84]` (`+0x1428`) | `0x005093A0`, `0x005088F0`, `0x0050AEF0`, `0x00509C60`, `0x00509CB0`, `0x00509D30`, `0x00509D60` |
| `+0x1578` | `0x307C` | `0x0040` | `challenge_sync_bitset` (512 bits for `challenge_times[500]`) | `0x0050A280`, `0x0050A2B0` |
| `+0x15B8` | `0x30BC` | `0x0FA0` | `challenge_times[500]` (`{int32 stat_id=-1, float seconds=0.0f}`) | `0x005096C0`, `0x00509700`, `0x00509710` |
| `+0x2558` | `0x405C` | `0x01E0` | `activity_entries[40]` (12 B `{id=-1, count=0, flag_a=0, flag_b=0}`) | `0x00509440`, `0x00509730`, `0x005097B0`, `0x0050A720` |
| `+0x2738` | `0x423C` | `0x0258` | `challenge_entries[50]` (12 B `{id=-1, count=0, completed=0}`) | `0x005094A0`, `0x00509840`, `0x00509920` |
| `+0x2990` | `0x4494` | `0x0190` | `achievements[50]` (8 B `{achievement_id=-1, value=-1}`) | `0x0050A400`, `0x0050A440`, `0x0050A470` |
| `+0x2B20` | `0x4624` | `0x0140` | `completed_dare_ids[80]` (`-1`) | `0x00509E80`, `0x0050A790` |

---

## 4. Exhaustive 177-Function Index (`0x00503B40–0x0050B200`)

| # | VA | RVA | Size | Subsystem | Name | Summary |
|---:|---|---|---:|---|---|---|
| 1 | `0x00503B40` | `0x103B40` | 5 | `crt` | `thunk_strchr` | 5-byte jump thunk directly to CRT word-wise strchr (0x00C2CCD0) |
| 2 | `0x00503B50` | `0x103B50` | 81 | `profile` | `ProfileBlob_ValidateSentinels` | Pure in-memory validator checking all 10 sentinel magic DWORDs (0x278A106F) across the 0x4CF8-byte profile blob at offsets 0x0000, 0... |
| 3 | `0x00503BB0` | `0x103BB0` | 57 | `profile` | `ProfilePath_SanitizeTrailingDot` | Copies/normalizes a profile or path name via 0x00903B70(dst, cap, src), then replaces a trailing '.' character with '@' so Windows d... |
| 4 | `0x00503C20` | `0x103C20` | 40 | `profile` | `ProfileManager_GetIOStateOrStatus` | Queries async save/load I/O status: returns 0 if io_state (+0x9BE0) == 0; returns 1 (busy) if io_state != 3; when io_state == 3 (IDL... |
| 5 | `0x00503C60` | `0x103C60` | 4 | `profile` | `Profile_GetName` | 4-byte inline getter (lea eax, [ecx+4]; ret) returning pointer to ProfileManager::profile_name_buf (+0x04, 68-byte inline char buffer) |
| 6 | `0x00503CB0` | `0x103CB0` | 30 | `profile` | `ProfileManager_GetProfileCount` | Returns number of enumerated local profile directories in ProfileManager::profile_list (+0x88, std::vector<dsf_FixedString68>, eleme... |
| 7 | `0x00503CD0` | `0x103CD0` | 129 | `profile` | `ProfileManager_SaveControlsAndQueueProfileWrite` | Saves current working directory, chdirs into active_profile_dir (+0x6C std::string), serializes 'actions.ctrl' (0x00F04CF0) via 0x00... |
| 8 | `0x00503D80` | `0x103D80` | 200 | `profile` | `ProfileManager_CreateProfileDirectory` | Chdirs to save_root_dir (+0x50 std::string), sanitizes profile_name via 0x00903B70 (trailing '.' -> '@'), calls CreateDirectoryA, an... |
| 9 | `0x00503E50` | `0x103E50` | 115 | `profile` | `ProfileManager_GetProfileNameByIndex` | Bounds-checked accessor for profile_list[index] (+0x94, stride 0x48) |
| 10 | `0x00503ED0` | `0x103ED0` | 224 | `profile` | `ProfileManager_FindProfileIndexByName` | Sanitizes profile_name (0x00903B70 + trailing '.' -> '@') and performs case-insensitive _strnicmp(name, entry, 0x40) scan across pro... |
| 11 | `0x00503FB0` | `0x103FB0` | 64 | `profile` | `ProfileManager_SelectSaveDevice` | Invokes Engine->engine_slot_0x06C->vt+0x20(param_1) on the ClassFactory(0x1B) save-game I/O backend, sets has_save_device (+0x9BEC) ... |
| 12 | `0x00503FF0` | `0x103FF0` | 154 | `profile` | `ProfileManager_BeginAsyncLoadProfile` | Requires io_state (+0x9BE0) == 3 (IDLE) |
| 13 | `0x00504090` | `0x104090` | 153 | `profile` | `ProfileManager_BeginAsyncSaveProfile` | Requires io_state (+0x9BE0) == 3 (IDLE) |
| 14 | `0x00504130` | `0x104130` | 98 | `profile` | `ProfileManager_BeginEnumerateSecondaryFiles` | Requires io_state (+0x9BE0) == 3 (IDLE) |
| 15 | `0x005041A0` | `0x1041A0` | 125 | `profile` | `ProfileManager_BeginLoadSecondaryDataB` | Requires io_state == 3 (IDLE) and io_disabled == 0 |
| 16 | `0x00504220` | `0x104220` | 118 | `profile` | `ProfileManager_BeginDeleteSecondaryData` | Requires io_state == 3 (IDLE) and io_disabled == 0 |
| 17 | `0x005042A0` | `0x1042A0` | 73 | `profile` | `ProfileManager_BeginMountOrCheckDevice` | Invokes Engine+0x6C->vt+0x38(param_1, param_2), sets has_save_device (+0x9BEC) = 1, transitions io_state (+0x9BE0) = 2 (CHECKING_DEV... |
| 18 | `0x005042F0` | `0x1042F0` | 125 | `profile` | `ProfileManager_BeginLoadSecondaryDataA` | Requires io_state == 3 (IDLE) and io_disabled == 0 |
| 19 | `0x00504370` | `0x104370` | 195 | `profile` | `ProfileManager_SetSavingIconVisible` | Toggles the HUD saving indicator: calls Engine->gamer_tag_manager (+0x718)->vt+0x21C('Loading', 'iSaving', visible != 0), updates sa... |
| 20 | `0x00504530` | `0x104530` | 77 | `profile` | `ProfileManager_ResetBonusContentAndOnlineFlags` | Calls 0x004D4A50() on Engine->bonus_content_sku_manager (+0x5DC) and clears byte *(Engine->engine_slot_0x5E8 + 0x1FC) = 0 |
| 21 | `0x00504690` | `0x104690` | 102 | `profile` | `ProfileManager_FormatSaveMetadataStrings` | Populates the three wide-string savegame metadata buffers on ProfileManager via 0x00903CF0: save_title_wide (+0x9AA0, 0x20 wchars) =... |
| 22 | `0x00504700` | `0x104700` | 185 | `profile` | `ProfileManager_LoadInputControlSet` | Loads an input control set binding file via 0x005024A0 |
| 23 | `0x005047C0` | `0x1047C0` | 38 | `profile` | `ProfileManager_LoadAllInputControlSets` | Calls ProfileManager_LoadInputControlSet (0x00504700) for control sets 0, 1, and 2, returning the bitwise AND of all three results |
| 24 | `0x005047F0` | `0x1047F0` | 101 | `profile` | `ProfileManager_ResolveInputDeviceType` | Validates a saved controller device_type against connected hardware counts on Engine->inputMgr (+0x68): type 1 (XInput) requires inp... |
| 25 | `0x005048C0` | `0x1048C0` | 538 | `profile` | `ProfileManager_ApplySettingsToEngine` | Applies active_blob (+0xA4) settings to all engine subsystems: rumble toggle (+0xCC -> Engine+0x1C->vt+0x8C and Engine+0x2A0 0x00588... |
| 26 | `0x00504AE0` | `0x104AE0` | 178 | `profile` | `ProfileManager_BeginSaveSecondaryData2Arg` | Requires io_state == 3 (IDLE) and io_disabled == 0 |
| 27 | `0x00504BA0` | `0x104BA0` | 183 | `profile` | `ProfileManager_BeginSaveSecondaryData3Arg` | 3-arg variant of 0x00504AE0: invokes Engine+0x6C->vt+0x50(param_1, param_2, param_3, title, subtitle, desc), transitions io_state = ... |
| 28 | `0x00504C60` | `0x104C60` | 115 | `profile` | `ProfileManager_InitDefaultProfile` | Resets active profile to factory defaults: calls Engine+0x1C->vt+0x74(), populates active_blob (+0xA4, 0x4CF8 B) via ProfileDefaults... |
| 29 | `0x00504CE0` | `0x104CE0` | 57 | `profile` | `ProfileManager_ClearProgressionAndResetOnline` | Constructs a fresh default Section 4 progression sub-blob (0x1A58 bytes) via ProfileSettings_ClearProgression (0x00508760), copies i... |
| 30 | `0x00504D20` | `0x104D20` | 22 | `profile` | `ProfileManager_ResetStoryModeAndOnline` | Calls ProfileProgression_ResetStoryMode (0x00508F50) on &this->active_blob.s4_progression (this+0x14C), then calls ProfileManager_Re... |
| 31 | `0x00504D40` | `0x104D40` | 214 | `profile` | `ProfileManager_Destruct` | Non-virtual destructor for ProfileManager (vtable 0x00DE2114) |
| 32 | `0x00504E20` | `0x104E20` | 137 | `profile` | `ProfileManager_GetActiveProfileNameWString` | Null-terminates profile_name_buf (+0x04) at profile_name_len (+0x48), converts ANSI to UTF-16 via MultiByteToWideChar(CP_ACP, ...), ... |
| 33 | `0x00504EB0` | `0x104EB0` | 360 | `profile` | `ProfileManager_SelectProfileByIndex` | Selects profile_list[profile_index]: stores active_profile_index (+0x4C), copies name+len into +0x04/+0x48, builds active_profile_di... |
| 34 | `0x00505020` | `0x105020` | 576 | `profile` | `ProfileManager_ResolveSaveDir` | Resolves base PC save directory into save_root_dir (+0x50): on Windows Vista+ (dwMajorVersion > 5) dynamically calls shell32!SHGetKn... |
| 35 | `0x00505270` | `0x105270` | 36 | `profile` | `ProfileManager_SelectProfileByName` | Looks up profile_name via ProfileManager_FindProfileIndexByName (0x00503ED0); returns 0 (low byte) if not found, else delegates to P... |
| 36 | `0x005052A0` | `0x1052A0` | 375 | `profile` | `ProfileManager_EnumerateProfileDirs` | Clears profile_list (+0x88) via VectorFixedString68_EraseRange (0x00506630), chdirs to save_root_dir (+0x50), enumerates subdirector... |
| 37 | `0x00505420` | `0x105420` | 365 | `profile` | `ProfileManager_Construct` | Constructor for ProfileManager (Engine+0x36C, vtable 0x00DE2114) |
| 38 | `0x00505590` | `0x105590` | 200 | `profile` | `ProfileManager_DeleteProfileByIndex` | Refuses to delete the currently active profile (returns 0 if active_profile_index == profile_index) |
| 39 | `0x00505660` | `0x105660` | 611 | `profile` | `ProfileManager_LoadForceFeedbackIni` | Queries connected DirectInput USB VID/PID via InputMgr 0x008509E0(3)/0x00850A20(3), opens 'Input\0x%04x\0x%04x\ForceFeedback.ini' wi... |
| 40 | `0x005058D0` | `0x1058D0` | 316 | `profile` | `ProfileManager_LoadOrResetControlsAndFFB` | Loads 'actions.ctrl' from active_profile_dir (+0x6C) via 0x00503420 |
| 41 | `0x00505A10` | `0x105A10` | 215 | `profile` | `ProfileManager_LoadProfile` | Commits staging_blob (+0x4D9C) after async read completes: validates all 10 sentinels via ProfileBlob_ValidateSentinels (0x00503B50)... |
| 42 | `0x00505AF0` | `0x105AF0` | 605 | `profile` | `ProfileManager_Update` | Per-frame ProfileManager & Save I/O state-machine tick (states 0..11 at +0x9BE0) |
| 43 | `0x00505D80` | `0x105D80` | 355 | `profile` | `ProfileManager_CreateProfile` | Creates a new local profile if name is not already in profile_list (0x00503ED0 == -1) |
| 44 | `0x00505EF0` | `0x105EF0` | 16 | `profile` | `ProfileManager_OnInputDeviceHotPlug` | 16-byte hot-plug refresh hook called from DirectInput re-enumeration (0x00852D00): calls ProfileManager_LoadOrResetControlsAndFFB (0... |
| 45 | `0x00505F00` | `0x105F00` | 112 | `profile` | `VectorFixedString68_Allocate` | MSVC9 std::_Allocate<dsf_FixedString68> (element size 0x48): checks overflow (0xFFFFFFFF / count < 0x48 -> raises stdext::bad_alloc ... |
| 46 | `0x00505F70` | `0x105F70` | 108 | `profile` | `WString_FillChars` | MSVC9 std::wstring char-fill helper writing count copies of UTF-16 code unit ch at SSO (+0x04 when cap < 8) or heap buffer + offset*2 |
| 47 | `0x00505FE0` | `0x105FE0` | 121 | `profile` | `WString_Allocate` | MSVC9 std::_Allocate<wchar_t> (element size 2): checks overflow (0xFFFFFFFF / count < 2 -> raises stdext::bad_alloc) and allocates c... |
| 48 | `0x00506060` | `0x106060` | 51 | `profile` | `VectorFixedString68_Fill` | MSVC9 std::fill for 0x48-byte FixedString68 range [first, last): copies payload (_memcpy_s of len bytes) and length field (+0x44) fr... |
| 49 | `0x005060A0` | `0x1060A0` | 178 | `profile` | `WString_Copy` | MSVC9 std::wstring::_Copy: computes grown capacity (aligned to |7, 1.5x heuristic), allocates via WString_Allocate (0x00505FE0), cop... |
| 50 | `0x00506160` | `0x106160` | 63 | `profile` | `VectorFixedString68_CopyForward` | MSVC9 std::copy forward loop for 0x48-byte FixedString68 elements (payload + length at +0x44) |
| 51 | `0x005061A0` | `0x1061A0` | 63 | `profile` | `VectorFixedString68_CopyBackward` | MSVC9 std::copy_backward loop for 0x48-byte FixedString68 elements |
| 52 | `0x005061E0` | `0x1061E0` | 64 | `profile` | `VectorFixedString68_UninitializedCopy` | MSVC9 std::_Uninit_copy for 0x48-byte FixedString68 elements with null-dst placement guard |
| 53 | `0x00506220` | `0x106220` | 53 | `profile` | `VectorFixedString68_UninitializedFillN` | MSVC9 std::_Uninit_fill_n constructing count copies of a 0x48-byte FixedString68 at dst |
| 54 | `0x00506260` | `0x106260` | 201 | `profile` | `WString_Grow` | MSVC9 std::wstring::_Grow: throws length_error (0x00C27A0E) if new_size > 0x7FFFFFFE; grows via WString_Copy (0x005060A0) if cap < n... |
| 55 | `0x00506330` | `0x106330` | 95 | `profile` | `VectorFixedString68_CheckedCopyBackward` | MSVC9 checked copy_backward adapter calling 0x005061A0 and returning dst_end - ((last - first) / 0x48) * 0x48 |
| 56 | `0x00506390` | `0x106390` | 218 | `profile` | `String_EraseRange` | MSVC9 checked std::string::erase(first, last): validates iterator bounds (calling _invalid_parameter 0x00C29685 on violation), erase... |
| 57 | `0x00506470` | `0x106470` | 86 | `profile` | `VectorFixedString68_CheckedCopy` | MSVC9 checked copy adapter calling 0x00506160 and returning dst + ((last - first) / 0x48) * 0x48 |
| 58 | `0x005064D0` | `0x1064D0` | 177 | `profile` | `WString_AppendChars` | MSVC9 std::wstring::append(count, ch): checks length overflow, grows via WString_Copy (0x005060A0) if needed, fills via WString_Fill... |
| 59 | `0x00506590` | `0x106590` | 151 | `profile` | `String_ClearViaEraseRange` | MSVC9 std::string::clear implemented via checked begin()/end() iterator validation and String_EraseRange (0x00506390) |
| 60 | `0x00506630` | `0x106630` | 121 | `profile` | `VectorFixedString68_EraseRange` | MSVC9 std::vector<dsf_FixedString68>::erase(first, last): validates iterators against [first (+0x0C), last (+0x10)], shifts tail ele... |
| 61 | `0x005066B0` | `0x1066B0` | 57 | `profile` | `VectorFixedString68_UfillWrapper` | MSVC9 std::vector::_Ufill wrapper invoking 0x00506220 and returning dst + count * 0x48 |
| 62 | `0x005066F0` | `0x1066F0` | 43 | `profile` | `VectorFixedString68_MoveBackwardWrapper` | Thin adapter forwarding directly to VectorFixedString68_CheckedCopyBackward (0x00506330) |
| 63 | `0x00506720` | `0x106720` | 98 | `profile` | `WString_AppendRange` | MSVC9 std::wstring::append(const wchar_t *first, const wchar_t *last): pre-reserves via WString_Grow (0x00506260) and appends each U... |
| 64 | `0x00506790` | `0x106790` | 44 | `profile` | `VectorFixedString68_UcopyWrapper` | MSVC9 std::vector::_Ucopy wrapper forwarding to VectorFixedString68_UninitializedCopy (0x005061E0) |
| 65 | `0x005067C0` | `0x1067C0` | 632 | `profile` | `VectorFixedString68_InsertN` | MSVC9 std::vector<dsf_FixedString68>::_Insert_n: enforces max_size = 0x038E38E3 (calling _Xlen 0x009A6040 on overflow), reallocates ... |
| 66 | `0x00506A40` | `0x106A40` | 30 | `profile` | `ProfileManager_ScalarDeletingDestructor` | Virtual scalar deleting destructor (vtable 0x00DE2114 slot 0): calls ProfileManager_Destruct (0x00504D40) and frees this via GameAll... |
| 67 | `0x00506A60` | `0x106A60` | 115 | `profile` | `Ifstream_Close` | MSVC9 std::basic_ifstream<char>::close: flushes/closes embedded basic_filebuf FILE* (+0x54) via 0x004B0A70 and _fclose, resets fileb... |
| 68 | `0x00506AE0` | `0x106AE0` | 203 | `profile` | `VectorFixedString68_InsertOne` | MSVC9 std::vector<dsf_FixedString68>::insert(pos, value): validates iterator, calls VectorFixedString68_InsertN (0x005067C0) with co... |
| 69 | `0x00506BB0` | `0x106BB0` | 149 | `profile` | `VectorFixedString68_PushBack` | MSVC9 std::vector<dsf_FixedString68>::push_back(value): fast-path placement copy when size < capacity, else delegates to VectorFixed... |
| 70 | `0x00506C80` | `0x106C80` | 16 | `profile` | `ProfileSection1_AudioDefaults_Init` | Initializes Section 1 (blob+0x0014..+0x0017, 4 bytes): sets all 4 signed-int8 audio channel volumes to 0x46 (70%) |
| 71 | `0x00506C90` | `0x106C90` | 330 | `profile` | `ProfileSection3_ControllerDefaults_Init` | Initializes one 0x40-byte dsf_ProfileControllerConfig slot (Section 3, blob+0x0024 and +0x0064): probes Engine->inputMgr xiCount (+0... |
| 72 | `0x00506DE0` | `0x106DE0` | 67 | `profile` | `InputBinding_CopyActionSlot` | Looks up two action binding slots via 0x00501BB0 and copies one DWORD (*dst = *src) |
| 73 | `0x00506E30` | `0x106E30` | 460 | `profile` | `ProfileManager_InitDefaultControlSets` | Initializes all 3 input control sets (0, 1, 2) at ProfileManager construction (0x00505420): registers 4 action ranges (4..0x47, 0x48... |
| 74 | `0x00507000` | `0x107000` | 6 | `profile` | `ProfileSection2_MiscDefaults_Init` | 6-byte initializer for Section 2 (blob+0x001C..+0x001F): sets byte +0x00 = 0x46 (70) and returns this |
| 75 | `0x00507010` | `0x107010` | 81 | `profile` | `PlatformUserService_BroadcastEvent` | Iterates the intrusive circular listener list rooted at this+0x88/+0x8C and invokes listener->vt+0x04(event_type, pad_index, user_id... |
| 76 | `0x00507070` | `0x107070` | 139 | `profile` | `PlatformUserService_BroadcastEventBatch` | Iterates event_batch->count (DWORD at batch+0x140 = batch[0x50]) 20-byte (5-DWORD) user/signin event records and dispatches each to ... |
| 77 | `0x00507100` | `0x107100` | 35 | `profile` | `PlatformUserService_Destruct` | Non-virtual destructor for PlatformUserService (Engine+0x370, vtable 0x00DE2244): resets fixed inline node pool (+0x04 = this+0x10, ... |
| 78 | `0x00507130` | `0x107130` | 16 | `profile` | `PlatformUserService_UnregisterListener` | 16-byte wrapper passing &listener and (this + 4) to PlatformUserListenerList_Remove (0x005072B0) |
| 79 | `0x00507140` | `0x107140` | 43 | `profile` | `PlatformUserService_Construct` | Constructor for PlatformUserService (Engine+0x370, vtable 0x00DE2244): initializes 10-node inline pool at +0x10..+0x87 (head +0x04, ... |
| 80 | `0x00507170` | `0x107170` | 91 | `profile` | `PlatformUserService_FindPadForUser` | Queries Engine->inputMgr (+0x68) via 0x00850810(pad_idx, &pad_info) for pad_idx in 0..1; returns the pad index whose associated user... |
| 81 | `0x005071D0` | `0x1071D0` | 155 | `profile` | `PlatformUserService_RegisterListener` | Registers a listener onto Engine+0x370 (PlatformUserService): pops or bump-allocates a 12-byte node from the inline pool (+0x04..+0x... |
| 82 | `0x00507270` | `0x107270` | 58 | `profile` | `PlatformUserService_SetActiveUser` | Updates this->active_user_id (+0x90) = user_id, queries platform user state via vt+0x10/vt+0x0C, resolves pad index via 0x00507170, ... |
| 83 | `0x005072B0` | `0x1072B0` | 67 | `profile` | `PlatformUserListenerList_Remove` | Walks the circular doubly-linked listener list (sentinel at list_subobj+0x84, i.e., service+0x88), unlinks every node where node->li... |
| 84 | `0x00507310` | `0x107310` | 8 | `profile` | `ReturnTrue_Stdcall1` | 8-byte shared virtual stub (mov eax, 1; ret 4) reused across multiple unrelated vtables (including COM/Wwise/engine interface defaul... |
| 85 | `0x00507320` | `0x107320` | 59 | `profile` | `PlatformUserService_ScalarDeletingDestructor` | Inline scalar deleting destructor for PlatformUserService (vtable 0x00DE2244): resets pool/list state and calls GameAllocator_Free(t... |
| 86 | `0x00507360` | `0x107360` | 19 | `profile` | `ProfileSection7_SetWideString0` | Copies up to 64 (0x40) UTF-16 wchars (0x80 bytes) into Section 7 +0x00 (blob+0x4B70) via 0x00903CF0(this, 0x40, src) |
| 87 | `0x00507380` | `0x107380` | 22 | `profile` | `ProfileSection7_SetWideString1` | Copies up to 64 (0x40) UTF-16 wchars (0x80 bytes) into Section 7 +0x80 (blob+0x4BF0) via 0x00903CF0(this+0x80, 0x40, src) |
| 88 | `0x005073A0` | `0x1073A0` | 341 | `profile` | `ProfileSection7_InitDefaults` | Initializes Section 7 (blob+0x4B70..+0x4C9F, 0x130 bytes): zeroes two 64-wchar strings (+0x00..+0x7F and +0x80..+0xFF), initializes ... |
| 89 | `0x00507500` | `0x107500` | 466 | `profile` | `ProfileDefaults_Init` | Master constructor/initializer for the entire 0x4CF8-byte dsf_ProfileBlob: writes all 10 sentinel magic DWORDs (0x278A106F), constru... |
| 90 | `0x00507710` | `0x107710` | 132 | `profile` | `ProfileProgression_ClearGaragesAndLastGarageId` | Resets all 10 garage {id=-1, flags=0} entries at prog+0x9B8..+0xA07 (blob+0xA60..+0xAAF) and tail scalar prog+0x1A50 (blob+0x1AF8) = -1 |
| 91 | `0x005077C0` | `0x1077C0` | 14 | `profile` | `ProfileProgression_GetMissionFlagsBySlot` | Direct indexed getter returning missions[slot_index].flags at prog+0xAFC + slot_index*8 (blob+0xBA4 + slot*8) |
| 92 | `0x005077D0` | `0x1077D0` | 14 | `profile` | `ProfileProgression_GetChallengeFlagsBySlot` | Direct indexed getter returning challenges[slot_index].flags at prog+0x131C + slot_index*8 (blob+0x13C4 + slot*8) |
| 93 | `0x005077E0` | `0x1077E0` | 14 | `profile` | `ProfileProgression_GetDareFlagsBySlot` | Direct indexed getter returning dares[slot_index].flags at prog+0x109C + slot_index*8 (blob+0x1144 + slot*8) |
| 94 | `0x00507810` | `0x107810` | 14 | `profile` | `ProfileProgression_GetDareIdBySlot` | Direct indexed getter returning dares[slot_index].id at prog+0x1098 + slot_index*8 (blob+0x1140 + slot*8) |
| 95 | `0x00507820` | `0x107820` | 14 | `profile` | `ProfileProgression_GetChallengeIdBySlot` | Direct indexed getter returning challenges[slot_index].id at prog+0x1318 + slot_index*8 (blob+0x13C0 + slot*8) |
| 96 | `0x00507830` | `0x107830` | 14 | `profile` | `ProfileProgression_GetMissionIdBySlot` | Direct indexed getter returning missions[slot_index].id at prog+0xAF8 + slot_index*8 (blob+0xBA0 + slot*8) |
| 97 | `0x005078A0` | `0x1078A0` | 14 | `profile` | `Profile_MakeAbilityKey` | Computes the packed ability lookup key: ability_id * 3 + ability_level |
| 98 | `0x00507CF0` | `0x107CF0` | 54 | `profile` | `Profile_GetVehicleFlagSlot` | Find-or-insert lookup across all 304 (0x130) slots of prog.vehicles (+0x38, blob+0xE0): scans the entire table for an existing vehic... |
| 99 | `0x00507D30` | `0x107D30` | 67 | `profile` | `Profile_TestVehicleFlag` | Full 304-slot linear scan of prog.vehicles (+0x38, blob+0xE0) testing (flags & (1u << (bit_index & 31))) != 0 |
| 100 | `0x00507D80` | `0x107D80` | 68 | `profile` | `ProfileProgression_CountVehiclesWithFlagMask` | 4x-unrolled scan (76 iterations = 304 entries) of prog.vehicles (+0x38, blob+0xE0) counting entries where (flags & flag_mask) == fla... |
| 101 | `0x00507E40` | `0x107E40` | 58 | `profile` | `Profile_TestGarageFlag` | Full 10-slot linear scan of prog.garages (+0x9B8, blob+0xA60) testing (flags & (1u << (bit_index & 31))) != 0 |
| 102 | `0x00507E80` | `0x107E80` | 80 | `profile` | `Profile_SetGarageFlag` | Full 10-slot find-or-insert into prog.garages (+0x9B8, blob+0xA60), setting or clearing bit (1u << (bit_index & 31)) |
| 103 | `0x00507ED0` | `0x107ED0` | 145 | `profile` | `ProfileProgression_CountGaragesWithFlagMask` | Fully unrolled 10-entry scan of prog.garages (+0x9B8..+0xA07) counting entries where (flags & flag_mask) == flag_mask |
| 104 | `0x00507FE0` | `0x107FE0` | 71 | `profile` | `Profile_TestAbilityFlag` | Full 30-slot (0x1E) linear scan of prog.abilities (+0xA08, blob+0xAB0) matching packed key (ability_id*3 + ability_level) and testin... |
| 105 | `0x00508030` | `0x108030` | 89 | `profile` | `ProfileProgression_CountAbilitiesWithFlagMask` | 6x-unrolled scan (5 iterations = 30 entries) of prog.abilities (+0xA08, blob+0xAB0) counting entries where (flags & flag_mask) == fl... |
| 106 | `0x00508100` | `0x108100` | 67 | `profile` | `Profile_TestMissionFlag` | Full 180-slot (0xB4) linear scan of prog.missions (+0xAF8, blob+0xBA0) testing bit (bit_index & 31) |
| 107 | `0x00508250` | `0x108250` | 65 | `profile` | `Profile_TestDareFlag` | Full 80-slot (0x50) linear scan of prog.dares (+0x1098, blob+0x1140) testing bit (bit_index & 31) |
| 108 | `0x005082F0` | `0x1082F0` | 79 | `profile` | `ProfileProgression_CountDaresWithFlagMask` | 5x-unrolled scan (16 iterations = 80 entries) of prog.dares (+0x1098, blob+0x1140) counting entries where (flags & flag_mask) == fla... |
| 109 | `0x005083B0` | `0x1083B0` | 65 | `profile` | `Profile_TestChallengeFlag` | Full 100-slot linear scan of prog.challenges (+0x1318, blob+0x13C0) testing bit (bit_index & 31) |
| 110 | `0x00508400` | `0x108400` | 80 | `profile` | `Profile_SetChallengeFlag` | Full 100-slot find-or-insert into prog.challenges (+0x1318, blob+0x13C0), setting or clearing bit (1u << (bit_index & 31)) |
| 111 | `0x00508450` | `0x108450` | 79 | `profile` | `ProfileProgression_CountChallengesWithFlagMask` | 5x-unrolled scan (20 iterations = 100 entries) of prog.challenges (+0x1318, blob+0x13C0) counting entries where (flags & flag_mask) ... |
| 112 | `0x00508590` | `0x108590` | 79 | `profile` | `ProfileProgression_CountCollectablesWithFlagMask` | 5x-unrolled scan (26 iterations = 130 entries) of prog.collectables (+0x1638, blob+0x16E0) counting entries where (flags & flag_mask... |
| 113 | `0x005085E0` | `0x1085E0` | 92 | `profile` | `ProfileProgression_ResetHeaderScalars` | Resets the 14-DWORD (0x38-byte) Section 4 header at prog+0x00..+0x37 (blob+0xA8..+0xDF) to defaults: willpower=0, earned[4]=0, u32[5... |
| 114 | `0x00508640` | `0x108640` | 24 | `profile` | `ProfileProgression_CountVehiclesWithFlagBit` | Converts bit_index to single-bit mask (1u << bit_index) and forwards to ProfileProgression_CountVehiclesWithFlagMask (0x00507D80) |
| 115 | `0x00508660` | `0x108660` | 24 | `profile` | `ProfileProgression_CountGaragesWithFlagBit` | Converts bit_index to single-bit mask (1u << bit_index) and forwards to ProfileProgression_CountGaragesWithFlagMask (0x00507ED0) |
| 116 | `0x00508680` | `0x108680` | 24 | `profile` | `ProfileProgression_CountAbilitiesWithFlagBit` | Converts bit_index to single-bit mask (1u << bit_index) and forwards to ProfileProgression_CountAbilitiesWithFlagMask (0x00508030) |
| 117 | `0x005086C0` | `0x1086C0` | 24 | `profile` | `ProfileProgression_CountDaresWithFlagBit` | Converts bit_index to single-bit mask (1u << bit_index) and forwards to ProfileProgression_CountDaresWithFlagMask (0x005082F0) |
| 118 | `0x00508700` | `0x108700` | 54 | `profile` | `ProfileProgression_CountChallengesWithFlagBits` | ORs (1u << bit_indices[i]) for i in 0..bit_count-1 into a combined bitmask and calls ProfileProgression_CountChallengesWithFlagMask ... |
| 119 | `0x00508740` | `0x108740` | 24 | `profile` | `ProfileProgression_CountCollectablesWithFlagBit` | Converts bit_index to single-bit mask (1u << bit_index) and forwards to ProfileProgression_CountCollectablesWithFlagMask (0x00508590) |
| 120 | `0x00508760` | `0x108760` | 398 | `profile` | `ProfileSettings_ClearProgression` | Full Section 4 (0x1A58 B, blob+0x00A8..+0x1AFF) reset: initializes header scalars (u32[5]=-1, u32[6]=1, u32[9]=-1), clears all 7 ID/... |
| 121 | `0x005088F0` | `0x1088F0` | 160 | `profile` | `ProfileSettings_SetWillpower` | Updates willpower (prog+0x00, blob+0xA8) and tracks earned/spent deltas: if delta <= 0 adds -delta to stats.willpower_spent (+0x1398... |
| 122 | `0x00508990` | `0x108990` | 119 | `profile` | `Profile_SetVehicleFlag` | Find-or-insert vehicle slot via Profile_GetVehicleFlagSlot (0x00507CF0) and sets/clears bit_index |
| 123 | `0x00508A10` | `0x108A10` | 132 | `profile` | `Profile_SetAbilityFlag` | Find-or-insert packed key (ability_id*3 + ability_level) in prog.abilities[30] (+0xA08) and sets/clears bit_index |
| 124 | `0x00508AE0` | `0x108AE0` | 1136 | `profile` | `ProfileProgression_ClearNonBonusChallenges` | Builds a stack KeyedMap16 whitelist (via 0x007D7270) of 9 preserved bonus/Uplay challenge IDs {0x4C (76), 0x6E (110), 0x76 (118), 0x... |
| 125 | `0x00508F50` | `0x108F50` | 340 | `profile` | `ProfileProgression_ResetStoryMode` | Story reset / New Game+ handler branching on story_mode_complete flag at prog+0x1A54 (blob+0x1AFC) |
| 126 | `0x00509160` | `0x109160` | 93 | `profile` | `ProfileStats_SubBlock0A9C_Init` | Initializes Section 5 sub-block at stats+0x0A9C (0x180 DWORDs = 0x600 bytes, blob+0x25A0..+0x2B9F): 40 (0x28) {count=0, id=-1} pairs... |
| 127 | `0x00509270` | `0x109270` | 290 | `profile` | `ProfileStats_SubBlock1298_Init` | Initializes Section 5 sub-block at stats+0x1298 (0x3F DWORDs = 0xFC bytes, blob+0x2D9C..+0x2E97): zeroes u32[0..40] (+0x00..+0xA3), ... |
| 128 | `0x005093A0` | `0x1093A0` | 152 | `profile` | `ProfileStats_SubBlock1394_Init` | Initializes Section 5 sub-block at stats+0x1394 (0x79 DWORDs = 0x1E4 bytes, blob+0x2E98..+0x307B): zeroes 7 willpower/scalar DWORDs ... |
| 129 | `0x00509440` | `0x109440` | 86 | `profile` | `ProfileStats_SubBlock2558_Init` | Initializes Section 5 sub-block at stats+0x2558 (0x78 DWORDs = 0x1E0 bytes, blob+0x405C..+0x423B): 40 (0x28) 12-byte entries {int32 ... |
| 130 | `0x005094A0` | `0x1094A0` | 83 | `profile` | `ProfileStats_SubBlock2738_Init` | Initializes Section 5 sub-block at stats+0x2738 (0x96 DWORDs = 0x258 bytes, blob+0x423C..+0x4493): 50 (0x32) 12-byte entries {int32 ... |
| 131 | `0x00509540` | `0x109540` | 34 | `profile` | `ProfileSettings_SetSplitScreenCoopHighScore` | Writes split-screen co-op high score into stats+0x10E8[mission_idx][difficulty][slot] (108-DWORD 3D table uint32_t[18][3][2], blob+0... |
| 132 | `0x00509570` | `0x109570` | 30 | `profile` | `ProfileSettings_GetSplitScreenCoopHighScore` | Reads split-screen co-op high score from stats+0x10E8[mission_idx][difficulty][slot] (uint32_t[18][3][2], blob+0x2BEC..+0x2D9B) |
| 133 | `0x00509590` | `0x109590` | 13 | `profile` | `ProfileStatistics_GetCombinedDistanceTravelled` | Returns *(float*)(stats+0x4D0) + *(float*)(stats+0x4D4) (sum of SP distance_travelled set by 0x0050AC60 and secondary/MP distance_tr... |
| 134 | `0x005095A0` | `0x1095A0` | 10 | `profile` | `ProfileSettings_SetNumberPropsSmashed` | Sets stats->num_props_smashed at stats+0x08 (blob+0x1B0C, mgr+0x1BB0) |
| 135 | `0x005096C0` | `0x1096C0` | 55 | `profile` | `Profile_GetChallengeTimeStat` | Full 500-slot linear scan of stats.challenge_times (+0x15B8, blob+0x30BC) matching stat_id; returns seconds (float) or 0.0f when absent |
| 136 | `0x00509700` | `0x109700` | 14 | `profile` | `ProfileStatistics_GetChallengeTimeBySlot` | Direct indexed getter returning stats.challenge_times[slot_index].seconds at stats+0x15BC + slot_index*8 |
| 137 | `0x00509710` | `0x109710` | 14 | `profile` | `ProfileStatistics_GetChallengeStatIdBySlot` | Direct indexed getter returning stats.challenge_times[slot_index].stat_id at stats+0x15B8 + slot_index*8 |
| 138 | `0x00509720` | `0x109720` | 13 | `profile` | `ProfileStatistics_SetFelonyStat0A80` | Sets stats+0x0A80 (blob+0x2584, mgr+0x2628, felony counter/stat) |
| 139 | `0x00509730` | `0x109730` | 126 | `profile` | `ProfileStatistics_GetMostPlayedEntry2558` | 5x-unrolled scan (8 iterations = 40 entries) of stats+0x2558 (12-byte structs {id, count, b0, b1}) returning the id with the highest... |
| 140 | `0x005097B0` | `0x1097B0` | 142 | `profile` | `ProfileStatistics_CountEntries2558` | 5x-unrolled scan (8 iterations = 40 entries) of stats+0x2558 counting entries where id != -1 && flag_a (+0x08) != 0 && (!require_fla... |
| 141 | `0x00509840` | `0x109840` | 126 | `profile` | `ProfileStatistics_GetMostPlayedEntry2738` | 5x-unrolled scan (10 iterations = 50 entries) of stats+0x2738 (12-byte structs {id, count, completed}) returning the id with the hig... |
| 142 | `0x00509920` | `0x109920` | 85 | `profile` | `ProfileStatistics_CountCompletedEntries2738` | 5x-unrolled scan (10 iterations = 50 entries) of stats+0x2738 counting entries where id != -1 && completed (+0x08) != 0 |
| 143 | `0x005099E0` | `0x1099E0` | 255 | `profile` | `ProfileStatistics_GetMostUsedSlot0A9C` | Unrolled scan of the first 10 {count, id} pairs at stats+0x0A9C..+0x0AEB (blob+0x25A0..+0x25EF, matching 10 garages/districts), retu... |
| 144 | `0x00509B30` | `0x109B30` | 98 | `profile` | `ProfileStatistics_CountPopulatedSlots0A9C` | Unrolled count of non-empty (id != -1) slots in the first 10 entries of stats+0x0A9C..+0x0AEB |
| 145 | `0x00509BA0` | `0x109BA0` | 90 | `profile` | `ProfileStatistics_IncrementUsageCounter0A9C` | Find-or-insert across all 40 (0x28) {count, id} pairs at stats+0x0A9C..+0x0BDB (blob+0x25A0..+0x26DF) and increments count by 1 |
| 146 | `0x00509C00` | `0x109C00` | 82 | `profile` | `ProfileStatistics_GetMostUsedVehicleIndex` | 4x-unrolled scan across all 304 (0x130) per-vehicle int32 usage counters at stats+0x0580..+0x0A3F (blob+0x2084..+0x2543), returning ... |
| 147 | `0x00509C60` | `0x109C60` | 80 | `profile` | `ProfileStatistics_RecordAbilityUnlocked` | Computes key = Profile_MakeAbilityKey(ability_id, ability_level) (0x005078A0) and inserts it (if not already present) into the first... |
| 148 | `0x00509CB0` | `0x109CB0` | 61 | `profile` | `ProfileStatistics_CountUnlockedAbilities` | 6x-unrolled scan (5 iterations = 30 entries) of stats.unlocked_ability_keys[30] (+0x13B0, blob+0x2EB4) counting entries != -1 |
| 149 | `0x00509D30` | `0x109D30` | 39 | `profile` | `ProfileStatistics_HasCompletedMissionId` | Linear scan of all 84 (0x54) entries in stats.completed_mission_ids (+0x1428, blob+0x2F2C) returning 1 if mission_id is present, else 0 |
| 150 | `0x00509D60` | `0x109D60` | 32 | `profile` | `Profile_GetTotalMissionsCompleted` | Counts populated entries in stats.completed_mission_ids[84] (+0x1428, blob+0x2F2C), breaking immediately at the first -1 sentinel |
| 151 | `0x00509E20` | `0x109E20` | 49 | `profile` | `ProfileStatistics_CountRecordedVehicles0BDC` | 4x-unrolled scan (76 iterations = 304 entries) of stats+0x0BDC..+0x109B (blob+0x26E0..+0x2B9F) counting entries != -1 |
| 152 | `0x00509E80` | `0x109E80` | 55 | `profile` | `ProfileStatistics_CountCompletedDares2B20` | 5x-unrolled scan (16 iterations = 80 entries) of stats+0x2B20..+0x2C5F (blob+0x4624..+0x4763) counting entries != -1 |
| 153 | `0x0050A020` | `0x10A020` | 251 | `profile` | `ProfileStatistics_GetGameCompletionPercent` | Computes total game completion percentage clamped to [0.0f, 100.0f] from 7 weighted Section 5 tables: completed_missions (+0x1428, *... |
| 154 | `0x0050A1A0` | `0x10A1A0` | 74 | `profile` | `Profile_SetVehicleUnlockedEver` | Sets bit vehicle_uid in stats.vehicles_unlocked_ever_bitset (+0x04E0..+0x0507, 10 DWORDs = 320 bits, mgr+0x2088) |
| 155 | `0x0050A280` | `0x10A280` | 39 | `profile` | `ProfileStatistics_TestChallengeSyncBit` | Tests bit slot_index in the 512-bit (0x40-byte) bitset at stats+0x1578..+0x15B7 (blob+0x307C..+0x30BB) immediately preceding challen... |
| 156 | `0x0050A2B0` | `0x10A2B0` | 35 | `profile` | `ProfileStatistics_ClearChallengeSyncBit` | Clears bit slot_index in the 512-bit (0x40-byte) bitset at stats+0x1578..+0x15B7 (blob+0x307C..+0x30BB) |
| 157 | `0x0050A400` | `0x10A400` | 56 | `profile` | `ProfileStatistics_FindOrInsertAchievementSlot` | Full 50-slot (0x32) find-or-insert scan over stats.achievements[50] (+0x2990, blob+0x4494, 8-byte {id, value} pairs) |
| 158 | `0x0050A440` | `0x10A440` | 41 | `profile` | `Achievements_IsAchievementUnlocked` | Full 50-slot (0x32) linear scan of stats.achievements[50] (+0x2990, blob+0x4494) returning true if achievement_id is present |
| 159 | `0x0050A470` | `0x10A470` | 26 | `profile` | `ProfileStatistics_RecordAchievementUnlocked` | Finds or inserts achievement_id via 0x0050A400 and writes slot->value (+0x04) = value |
| 160 | `0x0050A580` | `0x10A580` | 319 | `profile` | `ProfileStats_SubBlock000C_Init` | Zeroes the 0x28D-DWORD (0xA34-byte) vehicle/distance statistics sub-block at stats+0x000C..+0x0A3F (blob+0x1B10..+0x2543): scalar +0... |
| 161 | `0x0050A720` | `0x10A720` | 49 | `profile` | `ProfileStatistics_HasEntry2558FlagA` | Full 40-slot (0x28) scan of stats+0x2558 (12-byte entries) returning 1 if entry_id is present and flag_a (+0x08) != 0, else 0 |
| 162 | `0x0050A790` | `0x10A790` | 1213 | `profile` | `ProfileSettings_ClearStatistics` | Full Section 5 (0x2C60 B = 11,360 B, blob+0x1B04..+0x4763) initializer/reset: invokes all 6 sub-block initializers (0x0050A580, 0x00... |
| 163 | `0x0050AC60` | `0x10AC60` | 51 | `profile` | `ProfileSettings_SetDistanceTravelled` | Writes stats->distance_travelled_sp (+0x4D0, blob+0x1FD4) when *(char*)Engine->unique_session_id_manager (+0x3B0) == 0 |
| 164 | `0x0050ACA0` | `0x10ACA0` | 51 | `profile` | `ProfileStatistics_SetDistanceTravelledAlt` | Writes stats->distance_travelled_alt (+0x4D4, blob+0x1FD8) when *(char*)Engine->unique_session_id_manager (+0x3B0) == 0 |
| 165 | `0x0050AD70` | `0x10AD70` | 81 | `profile` | `ProfileSettings_SetTotalDriftDistance` | Reports delta (new_total_drift - old) * 0.0025f to Engine->player_analysis_manager (+0x6EC) via 0x007F5540(0, scaled_delta) and stor... |
| 166 | `0x0050ADD0` | `0x10ADD0` | 81 | `profile` | `ProfileSettings_SetTotalJumpDistance` | Reports delta (new_total_jump - old) * 0.0025f to Engine->player_analysis_manager (+0x6EC) via 0x007F5540(1, scaled_delta) and store... |
| 167 | `0x0050AEB0` | `0x10AEB0` | 59 | `profile` | `ProfileStatistics_SetActionStat0A64` | Reports constant +0.05f (0x3D4CCCCD) to Engine->player_analysis_manager (+0x6EC) via 0x007F5540(4, 0.05f) and writes stats+0x0A64 (b... |
| 168 | `0x0050AEF0` | `0x10AEF0` | 54 | `profile` | `ProfileStatistics_SetWillpowerSpent` | Updates stats->willpower_spent (+0x1398, blob+0x2E9C) and adds (new_spent - old_spent) into active_blob Section 8 willpower_spent_te... |
| 169 | `0x0050AF30` | `0x10AF30` | 47 | `profile` | `ProfileSettings_SetNumZaps` | Writes stats->num_zaps (+0x0A70, blob+0x2574) when *(char*)Engine->unique_session_id_manager (+0x3B0) == 0 |
| 170 | `0x0050AF60` | `0x10AF60` | 87 | `profile` | `ProfileSection8_TelemetryDefaults_Init` | Initializes Section 8 (blob+0x4CA4..+0x4CEB, 0x48 bytes = 18 DWORDs): zeroes u32[0..8] (+0x00..+0x23, incl |
| 171 | `0x0050AFC0` | `0x10AFC0` | 85 | `profile` | `ProfileSection8_Telemetry_Reset` | Resets all fields of Section 8 (blob+0x4CA4..+0x4CEB, 0x48 bytes) identically to 0x0050AF60 |
| 172 | `0x0050B040` | `0x10B040` | 33 | `profile` | `ProfileSection6_InitDefaults` | Initializes Section 6 (blob+0x4768..+0x4B6B, 0x404 bytes = 0x101 DWORDs): zeroes 0x400-byte data buffer (+0x00..+0x3FF) via _memset ... |
| 173 | `0x0050B070` | `0x10B070` | 101 | `profile` | `ProfileSection0_DisplayLocaleDefaults_Init` | Initializes Section 0 (blob+0x0004..+0x000F, 0x0C bytes = 3 DWORDs): queries primary setting (+0x00) from Engine+0x1C->vt+0x54(), se... |
| 174 | `0x0050B100` | `0x10B100` | 135 | `profile` | `ProfileSection0_ValidateAndRefresh` | Validates and refreshes Section 0 (blob+0x0004..+0x000F) against Engine+0x1C: if vt+0x84() overrides primary setting (+0x00) with vt... |
| 175 | `0x0050B190` | `0x10B190` | 30 | `profile` | `PlatformUserService_ScalarDeletingDestructor_Wrapper` | Scalar deleting destructor calling PlatformUserService_Destruct (0x00507100) and freeing this via GameAllocator_Free if (flags & 1) ... |
| 176 | `0x0050B1F0` | `0x10B1F0` | 11 | `rendering/vehicles` | `NonProfile_Thunk_AddECX0xE8_0x00867680` | 11-byte adjustor thunk (add ecx, 0xE8; jmp 0x00867680) called by 0x005101C0 |
| 177 | `0x0050B200` | `0x10B200` | 246 | `rendering/vehicles` | `VehicleLightFlareRenderer_GetFlareMatrixData` | NON-PROFILE NEIGHBOR (VehicleLightFlareRenderer TU start, adjacent to 0x0050BE10 VehicleLightFlareRenderer_SubmitBillboard) |


---

# Campaign C — Band 6B-1 Analysis Report (`0x00442900–0x00466CF0`)

**Target:** `Driver.exe` (PC 1.04, image base `0x00400000`)  
**Scope:** First half of Band 6b Native AI Behaviour Trees & Driving Controllers (`work/band6/aibt_part1.c` .. `aibt_part4.c`)  
**Coverage:** **368 / 368 functions (100% exhaustive closure)**, **146 recovered struct fields**, **32 globals/vtables**.  
**Canonical preservation:** `0x00463990` preserved as `ActiveLifeBT_FormatNodeName`.

---

## 1. Architectural Overview & Module Breakdown

Band 6B-1 spans the core Reflections native AI driving, prediction, routing, ramp-jump, and ActiveLife Behaviour Tree stack. Core game classes were compiled with `/GR-` (no RTTI), so class hierarchies and interfaces are recovered from constructor/destructor vtable writes, `ClassFactory` IDs, debug CSV formatters, and cross-referenced callers.

| Module | Functions | Key Classes / Responsibilities |
|---|---:|---|
| `HighLevelAIRoute` | 91 | `dsf_HighLevelAIRoute` (CF `0x1F`), `dsf_HighLevelAIRouteManager`, `dsf_AStarRouteSearch` (two-stage SF/Marin bridge A*), `dsf_AStarRoadCostEvaluator`, `dsf_RouteSearchEndpoint` |
| `AIRoute` | 65 | `dsf_AIRoute` (CF `0x1A`), `dsf_AIRouteNode` (CF `0x18`), `dsf_AIRouteTransition` (CF `0x19`), cubic Bezier smoothing, IEEE CRC-32 caching |
| `ActiveLifeBT` | 55 | `dsf_ActiveLifeBehaviour` base + 8 concrete behaviours (`Master`, `Chase`, `FollowRoute`, `Getaway`, `GetPastTarget`, `Get To`, `Stop At`, `Wander`) + `ActiveLifeBTComposite` |
| `AIVehiclePrediction` | 35 | `dsf_AIVehicleKinematics` (`0x9C`), `dsf_AIVehiclePredictionManager` (inline 4-slot `0xBF4` pool + CF `0x1E` async tasks), 76-step `dt=0.05s` trajectory & road projection |
| `AIRoadGraph` | 27 | Road segment queries (`g_RoadSegmentTable` `0x016DA800`, stride `0x34`), junction adjacency, carriageway splitting, spatial road snapping |
| `AIMath` | 20 | SIMD `acos` (Abramowitz & Stegun deg-7), Bezier/spline evaluation, polyline/segment projection, angle & quaternion utilities |
| `AIManoeuvres` | 17 | Combat & pursuit manoeuvre library: relative geometry classifier (`0x004439C0`), box-in/escort, chase ram, swerve evade, reverse-and-ram, tail, PIT/side-swipe, J-turn, stop-at |
| `LowLevelAIDynamic` | 15 | `dsf_LowLevelAIDynamic` (CF `0x1D`, `~0x1554` bytes, 32 ground probes) & `dsf_LowLevelAIDynamicManager` async worker |
| `AIUtilities` | 11 | Shared MSVC STL `std::_Sort` introsort (`0x0045A0C0`, 3-way partition, heap sort), fixed strings, pool allocators |
| `AITarget` | 10 | `IATarget` implementations: `dsf_TrafficSplineTarget` (type 2, `0x00DD7B80`) & `dsf_VehicleTarget` (type 1, auto-registers prediction) |
| `AIRampJump` | 9 | `dsf_AIRampCollector` (40x `0x50`-byte `dsf_AIRampQuad` within 150m), launch-edge raycasts, quadratic ballistic jump solver (`g=9.8 m/s^2`) |
| `AIDrivingControl` | 7 | 13-mode `AIControlSolver_SolveControls` (`0x00447310`, 5195 bytes), throttle/brake & steering solvers, rollout simulator (`0x00448E00`/`0x00448ED0`) |
| `AIRouteGoal` | 5 | `dsf_AIRouteGoal` (`0x00DD7AF4`, goal types `0..7`) bridging AI, Felony Chase/Getaway, and Zap |
| `AIPlanner` | 1 | `dsf_AIPlannerSystem` (`0x139C4` bytes, vtable `0x00DD794C`) |
| **Total** | **368** | **100% of `b6b_1_vas.txt..b6b_4_vas.txt`** |

### ClassFactory IDs Confirmed in Band 6B-1

| ClassFactory ID | Struct | Approx Size | Description |
|---|---|---:|---|
| `0x18` | `dsf_AIRouteNode` | `~0x20` | Single road segment entry in an `AIRoute` |
| `0x19` | `dsf_AIRouteTransition` | `0x70` | 1–5 delta-encoded cubic Bezier corner segments + widths/speed in cm |
| `0x1A` | `dsf_AIRoute` | `~0x234` | Up to 128 `AIRouteNode*`, traversal cursor, loop index, cached CRC-32 |
| `0x1D` | `dsf_LowLevelAIDynamic` | `~0x1554` | Async dynamic trajectory request + 32 ground probes |
| `0x1E` | `dsf_AIVehiclePredictionTask` | — | Async vehicle trajectory prediction worker task |
| `0x1F` | `dsf_HighLevelAIRoute` | `~0x360` | Async high-level A* route request + `0xD4`-byte `dsf_AIDrivingParams` |
| `0x5B` | *(heap-allocated fallback)* | — | Handled via `GameAllocator_Free` when `ClassFactory_ClassOf == 0x5B` |

---

## 2. Three-Tier Async AI Architecture & ActiveLife BT Hierarchy

```mermaid
flowchart TD
    CTRL["dsf_AIVehicleController"] --> MASTER["ActiveLifeMasterBehaviour (0x00DD7C9C)"]
    MASTER --> BASE["dsf_ActiveLifeBehaviour (0x00DD7C44 / abstract 0x00EA5C30)"]
    BASE --> B1["Chase (0x00DD7CF8) - Green"]
    BASE --> B2["FollowRoute (0x00DD7E38) - Blue"]
    BASE --> B3["Getaway - Cyan"]
    BASE --> B4["GetPastTarget (0x00DD7F04) - Green"]
    BASE --> B5["Get To (0x00DD7F70) - Blue"]
    BASE --> B6["Stop At (0x00DD7FD8) - Blue"]
    BASE --> B7["Wander (0x00DD803C) - Cyan"]
    BASE --> BTNODE["dsf_ActiveLifeBTNode / BTComposite (7 inline children)"]
    CTRL --> HLM["HighLevelAIRouteManager (0x00DD7894/B8)"]
    HLM --> ASTAR["Two-Stage Bridge A* (300 open / 800 closed / 1121 pool)"]
    ASTAR --> ROUTE["dsf_AIRoute (CF 0x1A, <=128 nodes)"]
    CTRL --> PRED["AIVehiclePredictionManager (0x00DD7670/94)"]
    PRED --> ROLL["76-step dt=0.05s Rollout + 8-Road Projection"]
    CTRL --> LLD["LowLevelAIDynamicManager (0x00DD74BC/E0)"]
    LLD --> MAN["Pursuit Manoeuvres & 13-Mode AIControlSolver (0x00447310)"]
```

### Key Subsystem Highlights

1. **Three Async Havok-Task Managers (Identical Intrusive/Sorted-Array Pattern):**
   - `LowLevelAIDynamicManager` (`0x00DD74BC`/`0x00DD74E0`), `AIVehiclePredictionManager` (`0x00DD7670`/`0x00DD7694`), and `HighLevelAIRouteManager` (`0x00DD7894`/`0x00DD78B8`) all hold up to 24 active requests at `+0x04` (count `+0x64`), store an async worker handle at `+0x70` in their derived subclasses, and share the MSVC STL `std::_Sort` introsort (`0x0045A0C0`, 3-way partition `0x004430A0`, `make_heap` `0x0044C1F0`, `sort_heap` `0x0044C590`).
2. **Two-Stage San Francisco / Marin Bridge A* (`0x0045A390`..`0x0045BCE0`):**
   - `dsf_AStarRouteSearch` uses a fixed 300-node open min-heap, 800-node closed array, and 1121-node (`0x461`) pool with a 35ms QPC async timeout.
   - When start and goal road segments sit on opposite sides of the region mask (`flags & 0xC000`, `0x0045A390`), `0x0045A580` selects the optimal bridge crossing (with a 1.25x directional bias) and `0x0045AC00`/`0x0045B680` execute a two-stage search while blocking the alternate bridge (`+0x80E0`).
   - Also serves `ZapTransitionTask_EnterLevel0_Init` (`0x007C8870`) via `0x004594E0`, `0x00459560`, and `0x004595E0`.
3. **Pursuit Manoeuvres & 13-Mode Control Solver (`0x00443440`..`0x00449290`):**
   - `0x004439C0` classifies target relative zone (`0=behind, 1=ahead, 2=aligned, 3=right flank, 4=left flank`) and heading (`0=same >=cos45, 1=opposite <=-cos45, 2/3=perpendicular`).
   - 40 Hz (`dt=0.025s`) manoeuvre steppers output `0x40`-byte `dsf_AIDrivingCommand` for box-in/escort (`0x00444740`), chase ram (`0x00444E50`), swerve evade (`0x00445520`), reverse-and-ram (`0x00445950`), gentle tail (`0x00445AE0`), side-swipe/PIT (`0x00445D20`), handbrake J-turn (`0x00446A20`), and stop-at (`0x00446AA0`).
   - `AIControlSolver_SolveControls` (`0x00447310`, 5195 bytes) dispatches 13 vehicle control modes (`0..12`) tuned by `g_AIControlSolverTuning` (`0x00F01B04..0x00F01B80`).
4. **ActiveLife Behaviour Tree (`0x00463450`..`0x00466CF0`):**
   - Base `dsf_ActiveLifeBehaviour` (`0x00DD7C44`, abstract root `0x00EA5C30`) owns `owner_controller` (`+0x04`), `root_node` (`+0x08`), `active_leaf` (`+0x0C`), and `is_initialised` (`+0x10`).
   - Eight concrete behaviour classes (`Master`, `Chase`, `FollowRoute`, `Getaway`, `GetPastTarget`, `Get To`, `Stop At`, `Wander`) build subtrees using `ActiveLifeBTComposite` (up to 7 inline child pointers at `+0x10`, count `+0x2C`) and shared subtree builders in Band 6B-2 (`0x0046C200..0x0046DC50`).
   - `FollowRoute` mirrors 4 hint slots (`+0x14`) into `controller+0xEA8` and dispatches preset hooks through `g_FollowRoutePresetCallbacks` (`0x00F02048`) indexed by `controller+0xF58`.

---

## 3. Recovered Vtables & Globals

| VA | RVA | Section | Name | Type | Notes |
|---|---|---|---|---|---|
| `0x00DD74BC` | `0x9D74BC` | `.rdata` | `g_LowLevelAIDynamicManager_vftable` | `void *[]` | Base vtable for dsf_LowLevelAIDynamicManager installed by 0x00443000. |
| `0x00DD74E0` | `0x9D74E0` | `.rdata` | `g_LowLevelAIDynamicManagerAsync_vftable` | `void *[]` | Derived async worker vtable for dsf_LowLevelAIDynamicManager installed by 0x00443050. |
| `0x00DD7670` | `0x9D7670` | `.rdata` | `g_AIVehiclePredictionManager_vftable` | `void *[]` | Base vtable for dsf_AIVehiclePredictionManager installed by 0x0044C2E0. |
| `0x00DD7694` | `0x9D7694` | `.rdata` | `g_AIVehiclePredictionManagerAsync_vftable` | `void *[]` | Derived async worker vtable for dsf_AIVehiclePredictionManager installed by 0x0044C330. |
| `0x00DD7894` | `0x9D7894` | `.rdata` | `g_HighLevelAIRouteManager_vftable` | `void *[]` | Base vtable for dsf_HighLevelAIRouteManager installed by 0x00459160. |
| `0x00DD78B8` | `0x9D78B8` | `.rdata` | `g_HighLevelAIRouteManagerAsync_vftable` | `void *[]` | Derived async worker vtable for dsf_HighLevelAIRouteManager installed by 0x00459210. |
| `0x00DD794C` | `0x9D794C` | `.rdata` | `g_AIPlannerSystem_vftable` | `void *[]` | Vtable for 0x139C4-byte dsf_AIPlannerSystem installed by 0x0045C280. |
| `0x00DD7AF4` | `0x9D7AF4` | `.rdata` | `g_AIRouteGoal_vftable` | `void *[]` | Vtable for dsf_AIRouteGoal installed by 0x004601F0 and 0x00460260. |
| `0x00DD7B80` | `0x9D7B80` | `.rdata` | `g_TrafficSplineTarget_vftable` | `void *[]` | Vtable for dsf_TrafficSplineTarget (IATarget type 2) installed by 0x00462C00. |
| `0x00DD7C44` | `0x9D7C44` | `.rdata` | `g_ActiveLifeBehaviour_vftable` | `void *[]` | Base vtable for dsf_ActiveLifeBehaviour installed by ctor/dtor 0x00463590/0x00463640. |
| `0x00DD7C9C` | `0x9D7C9C` | `.rdata` | `g_ActiveLifeMasterBehaviour_vftable` | `void *[]` | Vtable for dsf_ActiveLifeMasterBehaviour (top-level agent wrapper) installed by 0x00463950. |
| `0x00DD7CF8` | `0x9D7CF8` | `.rdata` | `g_ActiveLifeChaseBehaviour_vftable` | `void *[]` | Vtable for dsf_ActiveLifeChaseBehaviour ('Chase', green RGBA 0,1,0,0.7). |
| `0x00DD7E38` | `0x9D7E38` | `.rdata` | `g_ActiveLifeFollowRouteBehaviour_vftable` | `void *[]` | Vtable for dsf_ActiveLifeFollowRouteBehaviour ('FollowRoute', blue RGBA 0,0,1,0.7). |
| `0x00DD7F04` | `0x9D7F04` | `.rdata` | `g_ActiveLifeGetPastTargetBehaviour_vftable` | `void *[]` | Vtable for dsf_ActiveLifeGetPastTargetBehaviour ('GetPastTarget', green RGBA 0,1,0,0.7). |
| `0x00DD7F70` | `0x9D7F70` | `.rdata` | `g_ActiveLifeGetToBehaviour_vftable` | `void *[]` | Vtable for dsf_ActiveLifeGetToBehaviour ('Get To', blue RGBA 0,0,1,0.7). |
| `0x00DD7FD8` | `0x9D7FD8` | `.rdata` | `g_ActiveLifeStopAtBehaviour_vftable` | `void *[]` | Vtable for dsf_ActiveLifeStopAtBehaviour ('Stop At', blue RGBA 0,0,1,0.7). |
| `0x00DD803C` | `0x9D803C` | `.rdata` | `g_ActiveLifeWanderBehaviour_vftable` | `void *[]` | Vtable for dsf_ActiveLifeWanderBehaviour ('Wander', cyan RGBA 0,1,1,0.7). |
| `0x00EA5C30` | `0xAA5C30` | `.rdata` | `g_IActiveLifeBehaviour_pure_vftable` | `void *[]` | Abstract purecall base interface vtable restored at the end of ~dsf_ActiveLifeBehaviour (0x00463640/0x00463670). |
| `0x00E3755C` | `0xA3755C` | `.rdata` | `g_SurfaceGripTable` | `dsf_SurfaceGripEntry[]` | Surface friction/grip lookup table (stride 0x20 bytes) queried by AIVehicleKinematics_InitFromVehicle (0x00449300). |
| `0x00EE162C` | `0xAE162C` | `.rdata` | `g_DebugCsvNewlineChar` | `char` | Single-byte terminator appended to LowLevelAIDynamic (0x00442900) and HighLevelAIRoute (0x004542E0) debug CSV rows. |
| `0x00F01B04` | `0xB01B04` | `.data` | `g_AIControlSolverTuning` | `float[32]` | Tuning block (0x00F01B04..0x00F01B80) of speed, steering gain, braking, and slip thresholds consumed by AIControlSolver_SolveControls (0x00447310) and steering/throttle helpers. |
| `0x00F01C74` | `0xB01C74` | `.data` | `g_AIRouteLookaheadBaseDist` | `float` | Base lookahead distance constant referenced by AIRoute curvature/lookahead sampling functions. |
| `0x00F02048` | `0xB02048` | `.data` | `g_FollowRoutePresetCallbacks` | `void (*[])(dsf_ActiveLifeFollowRouteBehaviour *)` | Function pointer dispatch table indexed by owner_controller+0xF58 in ActiveLifeFollowRouteBehaviour (0x00464800/0x00464840). |
| `0x00FD24F8` | `0xBD24F8` | `.data` | `g_AIVehiclePredSimdMasks` | `uint32_t[28]` | SIMD/bit-shift lookup constants (0x00FD24F8..0x00FD2564) shifted by >>0x1A in AIVehiclePrediction rollout integrators (0x00449C60..0x0044A9E0). |
| `0x00FE7AC4` | `0xBE7AC4` | `.bss` | `g_HighLevelRoadGraphData` | `void *` | Pointer to loaded road-graph binary/nav data used by HighLevelAIRoute/A* search. |
| `0x00FE7AC8` | `0xBE7AC8` | `.bss` | `g_HighLevelRoadGraphSize` | `uint32_t` | Size/count metadata for g_HighLevelRoadGraphData. |
| `0x00FE7AD4` | `0xBE7AD4` | `.bss` | `g_HighLevelRoadGraphIgnoreForbidden` | `bool8_t` | Global override flag permitting A* route search to traverse forbidden road links. |
| `0x00FEA160` | `0xBEA160` | `.bss` | `g_AIRouteCrc32Table` | `uint32_t[256]` | 256-entry IEEE 802.3 CRC-32 lookup table lazily initialized on first call to AIRoute_ComputeHash (0x004523D0). |
| `0x00FEA560` | `0xBEA560` | `.bss` | `g_AIRouteCrc32InitGuard` | `uint32_t` | MSVC local static initialization guard bitmask for g_AIRouteCrc32Table (0x00FEA160). |
| `0x00FEA89C` | `0xBEA89C` | `.bss` | `g_HighLevelRouteScratchHandle` | `uint32_t` | Static scratch/lock object passed to 0x00417750 during HighLevelAIRoute path post-processing (0x004577E0). |
| `0x00FEAEA8` | `0xBEAEA8` | `.bss` | `g_ActiveLifeBT_NameBuf` | `char[256]` | Static 256-byte scratch formatting buffer returned by ActiveLifeBT_FormatNodeName (0x00463990). |
| `0x016DA800` | `0x12DA800` | `.bss` | `g_RoadSegmentTable` | `dsf_RoadSegment *` | Global base pointer to road segment array (stride 0x34 bytes, indexed by road_id & 0x3FFF; 70 references across Band 6B-1). |

---

## 4. Recovered Struct Layouts

### `dsf_LowLevelAIDynamic`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `ground_probe_handle` | `void *` | `0x00442A70` | Ground-probe query handle allocated via 0x008F43E0 and freed via 0x008F4350. |
| `0x0010` | 5088 | `planner_workspace` | `uint8_t[0x13E0]` | `0x00442A70` | Embedded dynamic planner workspace initialized via 0x004156E0; includes 32 trajectory probe samples (stride 0x44 starting at +0x68) and spatial query center at +0x1340. |
| `0x13F0` | 336 | `trajectory_subobj` | `uint8_t[0x150]` | `0x00442A70` | Secondary embedded trajectory subobject constructed via 0x00422840. |
| `0x1540` | 4 | `owner_controller` | `dsf_AIVehicleController *` | `0x00442AD0` | Owning AI vehicle controller (ID read from owner+0x10E0 in LowLevelAIDynamic_FormatDebugCsv). |
| `0x1544` | 4 | `completion_callback` | `void *` | `0x00442AD0` | Callback object/fn bound on InitRequest. |
| `0x1548` | 4 | `request_id` | `int32_t` | `0x00442900` | Monotonic/slot request identifier (-1 when unassigned), formatted in debug CSV. |
| `0x154C` | 4 | `state` | `int32_t` | `0x00442900` | Async request state enum: 0=UNINITIALISED, 1=INITIALISED, 2=GENERATING, 3=COMPLETED, 4=FAILED. |
| `0x1550` | 1 | `enable_ground_probes` | `bool8_t` | `0x00442D40` | When nonzero, state 2->3 transition runs SampleGroundProbes (0x00442BA0). |
| `0x1551` | 1 | `is_active` | `bool8_t` | `0x00442B50` | Active flag cleared by Deactivate/Dtor. |

### `dsf_LowLevelAIDynamicManager`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `vftable` | `void **` | `0x00443000` | Base vtable 0x00DD74BC, derived async worker vtable 0x00DD74E0. |
| `0x0004` | 96 | `active_requests` | `dsf_LowLevelAIDynamic *[24]` | `0x00442F10` | Fixed inline array of up to 24 active LowLevelAIDynamic* pointers. |
| `0x0064` | 4 | `active_count` | `uint32_t` | `0x00442F10` | Number of active entries in active_requests. |
| `0x0068` | 4 | `last_updated_req` | `dsf_LowLevelAIDynamic *` | `0x00443000` | Pointer to most recently processed request. |
| `0x006C` | 1 | `async_pending_flag` | `bool8_t` | `0x00443000` | Async dispatch status flag. |
| `0x0070` | 4 | `async_task_handle` | `void *` | `0x00443050` | Havok/engine async worker task handle allocated in derived manager ctor 0x00443050. |

### `dsf_AIDrivingCommand`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `throttle` | `float` | `0x00446BE0` | Normalized throttle command [0..1] (or reverse magnitude depending on mode). |
| `0x0004` | 4 | `brake` | `float` | `0x00446BE0` | Normalized brake command [0..1]. |
| `0x0008` | 4 | `steer` | `float` | `0x00446DF0` | Steering input [-1..1]. |
| `0x000C` | 4 | `handbrake` | `float` | `0x00447310` | Handbrake / e-brake engagement [0..1]. |
| `0x0010` | 4 | `boost_or_nitro` | `float` | `0x00447310` | Boost / secondary longitudinal control output. |
| `0x0028` | 4 | `desired_speed` | `float` | `0x00447310` | Target speed in m/s passed to throttle/brake solver. |
| `0x0030` | 4 | `control_mode` | `int32_t` | `0x00447310` | 13-mode vehicle control solver mode enum (0..12) dispatched by AIControlSolver_SolveControls. |

### `dsf_AIVehicleKinematics`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 16 | `position` | `float[4]` | `0x00449300` | World-space vehicle position (x,y,z,w). |
| `0x0010` | 16 | `forward_dir` | `float[4]` | `0x00449300` | World-space unit forward vector. |
| `0x0020` | 16 | `right_dir` | `float[4]` | `0x00449300` | World-space unit right vector. |
| `0x0030` | 16 | `up_dir` | `float[4]` | `0x00449300` | World-space unit up vector. |
| `0x0040` | 16 | `velocity` | `float[4]` | `0x00449300` | World-space linear velocity vector (m/s). |
| `0x0050` | 4 | `speed` | `float` | `0x00449300` | Scalar speed (m/s). |
| `0x0054` | 4 | `yaw_rate` | `float` | `0x00449300` | Angular yaw rate (rad/s). |
| `0x0058` | 4 | `steer_angle` | `float` | `0x00449300` | Current front wheel steering angle (rad). |
| `0x005C` | 4 | `max_steer_angle` | `float` | `0x00449300` | Vehicle maximum steering angle (rad). |
| `0x0060` | 4 | `wheelbase` | `float` | `0x00449300` | Vehicle wheelbase length (m). |
| `0x0064` | 4 | `half_width` | `float` | `0x00449300` | Vehicle half-width (m). |
| `0x0068` | 4 | `half_length` | `float` | `0x00449300` | Vehicle half-length (m). |
| `0x006C` | 4 | `surface_grip_scale` | `float` | `0x00449300` | Surface friction multiplier fetched from g_SurfaceGripTable (0x00E3755C, stride 0x20). |
| `0x0088` | 4 | `source_vehicle` | `dsf_GameVehicle *` | `0x00449300` | Back-pointer to source GameVehicle. |

### `dsf_AIVehiclePredictionData`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `vehicle` | `dsf_GameVehicle *` | `0x00449910` | Tracked GameVehicle pointer. |
| `0x0004` | 4 | `ref_count` | `int32_t` | `0x0044C620` | Reference count incremented on register/add and decremented on unregister. |
| `0x0008` | 2432 | `trajectory_samples` | `dsf_AIPredictionSample[76]` | `0x00449C60` | 76 (0x4C) predicted trajectory samples at dt=0.05s (3.8s horizon), stride 0x20 bytes each. |
| `0x0988` | 4 | `sample_count` | `uint32_t` | `0x00449C60` | Number of valid trajectory samples (up to 76). |
| `0x0A00` | 480 | `predicted_road_segments` | `dsf_AIPredictedRoadSeg[8]` | `0x0044B530` | Up to 8 projected future road segments built by AIVehiclePredictionTask_ProjectOntoRoads. |
| `0x0BE0` | 4 | `predicted_road_count` | `uint32_t` | `0x0044B530` | Count of valid projected road segments (<= 8). |
| `0x0BEC` | 4 | `timestamp` | `uint32_t` | `0x00449910` | Last prediction simulation timestamp. |

### `dsf_AIVehiclePredictionManager`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `vftable` | `void **` | `0x0044C2E0` | Base vtable 0x00DD7670, derived async worker vtable 0x00DD7694. |
| `0x0004` | 96 | `pending_tasks` | `dsf_AIVehiclePredictionTask *[24]` | `0x0044C2E0` | Array of pending async ClassFactory 0x1E prediction tasks. |
| `0x0064` | 4 | `pending_task_count` | `uint32_t` | `0x0044C2E0` | Active pending task count. |
| `0x0078` | 12240 | `inline_prediction_pool` | `dsf_AIVehiclePredictionData[4]` | `0x0044C620` | Inline pool of 4 prediction data slots (stride 0xBF4 bytes each, ending at +0x3048). |
| `0x3050` | 4 | `pool_end_sentinel` | `uint32_t` | `0x0044C620` | Sentinel marking end of the 4-slot inline prediction pool. |

### `dsf_AIRouteNode`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 16 | `entry_pos` | `float[4]` | `0x0044CBE0` | World-space node entry position / tangent metadata. |
| `0x0010` | 4 | `transition` | `dsf_AIRouteTransition *` | `0x0044CBE0` | Optional cubic Bezier corner transition linking this node to the next road segment (ClassFactory 0x19). |
| `0x0014` | 4 | `route_index` | `int32_t` | `0x0044CBE0` | Zero-based index of this node within its owning dsf_AIRoute. |
| `0x0018` | 2 | `road_id` | `uint16_t` | `0x0044CBE0` | Encoded RoadId: low 14 bits = road index into g_RoadSegmentTable (0x3FFF invalid), top 2 bits = carriageway side. |
| `0x001A` | 1 | `flags` | `uint8_t` | `0x0044CBE0` | Node flags: bit 0 = reverse traversal direction along road, bits 1-2 = corner smoothing state. |
| `0x001C` | 4 | `cumulative_dist` | `float` | `0x0044D4D0` | Cumulative route arc-length distance at this node (m). |

### `dsf_AIRouteTransition`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 80 | `bezier_segments` | `dsf_AIRouteBezierSeg[5]` | `0x0044DE40` | Up to 5 compact delta-encoded cubic Bezier curve segments (16 bytes each). |
| `0x0050` | 4 | `segment_count` | `uint32_t` | `0x0044DE40` | Number of active Bezier segments (1..5). |
| `0x0054` | 16 | `start_pos` | `float[4]` | `0x0044DE40` | World-space anchor position for the first Bezier segment. |
| `0x0064` | 2 | `start_width_cm` | `uint16_t` | `0x0044DE40` | Entry corridor width in centimeters. |
| `0x0066` | 2 | `mid_width_cm` | `uint16_t` | `0x0044DE40` | Apex corridor width in centimeters. |
| `0x0068` | 2 | `end_width_cm` | `uint16_t` | `0x0044DE40` | Exit corridor width in centimeters. |
| `0x006A` | 2 | `length_cm` | `uint16_t` | `0x0044DE40` | Total transition arc length in centimeters. |
| `0x006C` | 2 | `corner_speed_cmps` | `uint16_t` | `0x0044DE40` | Recommended safe cornering speed in cm/s. |

### `dsf_AIRoute`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 512 | `nodes` | `dsf_AIRouteNode *[128]` | `0x0044EB20` | Fixed array of up to 128 ClassFactory 0x18 AIRouteNode pointers. |
| `0x0200` | 4 | `node_count` | `uint32_t` | `0x0044EB20` | Number of valid nodes in nodes[] (0..128). |
| `0x0204` | 16 | `start_anchor_pos` | `float[4]` | `0x0044EB20` | World-space start anchor / query origin. |
| `0x0214` | 4 | `start_node_offset` | `float` | `0x0044EB20` | Distance offset along node[0] where the route begins (m). |
| `0x0218` | 4 | `end_node_offset` | `float` | `0x0044EB20` | Distance offset along last node where the route terminates (m). |
| `0x021C` | 4 | `active_node_index` | `int32_t` | `0x0044EB20` | Current traversal cursor index along nodes[]. |
| `0x0220` | 4 | `active_dist_along_node` | `float` | `0x0044EB20` | Current distance along active_node_index (m). |
| `0x0224` | 4 | `total_length` | `float` | `0x0044F000` | Total route length in meters. |
| `0x0228` | 4 | `loop_node_index` | `int32_t` | `0x0044EB20` | Node index to loop back to for cyclic routes (-1 if non-looping). |
| `0x022C` | 4 | `crc32_hash_and_dirty` | `uint32_t` | `0x004523D0` | Low 31 bits = cached CRC-32 of node road_ids via g_AIRouteCrc32Table (0x00FEA160); bit 31 (0x80000000) = dirty flag. |
| `0x0230` | 1 | `is_complete` | `bool8_t` | `0x0044EB20` | Route completeness / finalized flag. |

### `dsf_RouteSearchEndpoint`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 16 | `world_pos` | `float[4]` | `0x00453C90` | World-space endpoint coordinates. |
| `0x0010` | 16 | `heading_dir` | `float[4]` | `0x00453C90` | Preferred heading direction vector. |
| `0x0020` | 4 | `road_index` | `uint32_t` | `0x00453C90` | Resolved road index into g_RoadSegmentTable. |
| `0x0024` | 4 | `dist_along_road` | `float` | `0x00453C90` | Distance along road segment (m). |
| `0x0028` | 4 | `direction` | `int32_t` | `0x00453C90` | Traversal direction (+1 forward, -1 reverse). |
| `0x002C` | 2 | `road_id` | `uint16_t` | `0x00453C90` | Encoded 16-bit RoadId. |
| `0x0030` | 4 | `initial_cost` | `float` | `0x00453C90` | Turnaround / entry cost penalty (m). |

### `dsf_HighLevelAIRoute`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 240 | `start_endpoints` | `dsf_RouteSearchEndpoint[4]` | `0x00454580` | Up to 4 candidate start road endpoints (stride 0x3C). |
| `0x00F0` | 4 | `start_count` | `uint32_t` | `0x00454580` | Number of populated start_endpoints. |
| `0x00F4` | 240 | `goal_endpoints` | `dsf_RouteSearchEndpoint[4]` | `0x00454580` | Up to 4 candidate goal road endpoints (stride 0x3C). |
| `0x01E4` | 4 | `goal_count` | `uint32_t` | `0x00454580` | Number of populated goal_endpoints. |
| `0x0240` | 1 | `allow_u_turn` | `bool8_t` | `0x00454580` | Permits turnaround start/goal candidates. |
| `0x0243` | 1 | `clip_to_goal_dist` | `bool8_t` | `0x00454D90` | Whether final route node trims to exact goal distance. |
| `0x0250` | 4 | `result_route` | `dsf_AIRoute *` | `0x00454580` | Output ClassFactory 0x1A AIRoute built upon search completion. |
| `0x0254` | 4 | `owner_controller` | `dsf_AIVehicleController *` | `0x004542E0` | Requesting AI vehicle controller (ID at +0x10E0 logged in debug CSV). |
| `0x0258` | 4 | `completion_callback` | `void *` | `0x00454580` | Completion callback pointer. |
| `0x025C` | 4 | `request_id` | `int32_t` | `0x004542E0` | Request identifier logged in HighLevelAIRoute CSV. |
| `0x0260` | 4 | `goal_type` | `int32_t` | `0x00459AC0` | Route request goal type (0..7) dispatched by HighLevelAIRouteManager_DispatchGoal. |
| `0x0264` | 4 | `state` | `int32_t` | `0x004542E0` | Async search state enum: 0=Initialised, 1=Failed, 2=Searching, 3=Search_Completed. |
| `0x0268` | 212 | `driving_params` | `dsf_AIDrivingParams` | `0x004557F0` | Embedded 0xD4-byte AI driving/routing cost parameters (avoid highways, alleys, wrong-way penalties, etc.). |
| `0x033C` | 4 | `search_start_qpc` | `int64_t` | `0x00459AC0` | QueryPerformanceCounter start timestamp enforcing 35ms async search budget. |

### `dsf_HighLevelAIRouteManager`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `vftable` | `void **` | `0x00459160` | Base vtable 0x00DD7894, derived async worker vtable 0x00DD78B8. |
| `0x0004` | 96 | `active_requests` | `dsf_HighLevelAIRoute *[24]` | `0x00459160` | Inline array of up to 24 active HighLevelAIRoute* requests. |
| `0x0064` | 4 | `active_count` | `uint32_t` | `0x00459160` | Number of active route requests. |
| `0x0070` | 4 | `async_task_handle` | `void *` | `0x00459210` | Havok/engine async worker handle initialized in derived ctor 0x00459210. |

### `dsf_AStarRouteSearch`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `open_heap_ptr` | `dsf_AStarNode **` | `0x0045A260` | Binary min-heap open list (capacity 300 nodes). |
| `0x0004` | 4 | `open_count` | `uint32_t` | `0x0045A260` | Current size of open min-heap. |
| `0x04B4` | 4 | `closed_count` | `uint32_t` | `0x0045A260` | Current size of closed node array (capacity 800). |
| `0x1140` | 4 | `node_pool_allocated` | `uint32_t` | `0x0045A260` | Bump-allocated count from 1121 (0x461) A* node pool. |
| `0x80E0` | 4 | `blocked_bridge_road_id` | `uint16_t` | `0x0045AC00` | Alternate San Francisco/Marin bridge road blocked during two-stage cross-region A* to prevent oscillation. |

### `dsf_AIPlannerSystem`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `vftable` | `void **` | `0x0045C280` | Vtable 0x00DD794C installed by AIPlannerSystem_Ctor. |
| `0x0004` | 4 | `inline_pool_head` | `void *` | `0x0045C280` | Pointer initialized to inline buffer at +0x0010. |
| `0x0490` | 12 | `intrusive_list_sentinel` | `dsf_IntrusiveListHead` | `0x0045C280` | Self-referential sentinel node (+0x490/+0x494) and 16-bit count (+0x498). |
| `0x139AC` | 23 | `feature_debug_flags` | `uint8_t[23]` | `0x0045C280` | 23-byte array of AI planner feature/debug flags zeroed at +0x139AC..+0x139C2. |

### `dsf_AIRouteGoal`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `vftable` | `void **` | `0x004601F0` | Vtable 0x00DD7AF4. |
| `0x0064` | 36 | `target_pos_and_bounds` | `float[9]` | `0x00460390` | Target world position / radius fields zeroed by AIRouteGoal_InitFields. |
| `0x008E` | 1 | `is_valid_flag` | `bool8_t` | `0x00460390` | Initialized to 1 by AIRouteGoal_InitFields. |
| `0x0090` | 4 | `goal_road_handle` | `uint32_t` | `0x00460390` | Encoded road handle initialized invalid via 0x0047E2B0. |
| `0x0094` | 4 | `goal_type` | `int32_t` | `0x00460260` | Goal type enum 0..7 (0=None, 1=Point, 2=Target, 3=Wander, 4=Flee, 5=FollowRoute, 6=Road, 7=ExtendRoad). |

### `dsf_AIRampQuad`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 16 | `corner_bl` | `float[4]` | `0x00460420` | Ramp quad bottom-left corner in world space. |
| `0x0010` | 16 | `corner_br` | `float[4]` | `0x00460420` | Ramp quad bottom-right corner in world space. |
| `0x0020` | 16 | `corner_tl` | `float[4]` | `0x00460420` | Ramp quad launch-lip top-left corner. |
| `0x0030` | 16 | `corner_tr` | `float[4]` | `0x00460420` | Ramp quad launch-lip top-right corner. |
| `0x0040` | 16 | `launch_normal_and_pitch` | `float[4]` | `0x00460420` | Ramp surface normal and launch slope metadata. |

### `dsf_AIRampCollector`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 3200 | `ramps` | `dsf_AIRampQuad[40]` | `0x00460420` | Array of up to 40 collected jump ramp quads within 150m search radius. |
| `0x0C80` | 4 | `ramp_count` | `uint32_t` | `0x00460420` | Number of collected ramp quads (<= 40). |

### `dsf_TrafficSplineTarget`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `vftable` | `void **` | `0x00462C00` | IATarget vtable 0x00DD7B80 (target type 2). |
| `0x0004` | 4 | `spline_ptr` | `void *` | `0x00462C00` | Pointer to active traffic spline segment. |
| `0x0008` | 4 | `spline_distance` | `float` | `0x00462C00` | Current distance along traffic spline (m). |

### `dsf_VehicleTarget`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0004` | 4 | `target_vehicle` | `dsf_GameVehicle *` | `0x00463260` | Tracked target GameVehicle (target type 1); auto-registered with AIVehiclePredictionManager. |

### `dsf_ActiveLifeBehaviour`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `vftable` | `void **` | `0x00463590` | Behaviour vtable (base 0x00DD7C44; concrete subclasses 0x00DD7C9C..0x00DD803C). |
| `0x0004` | 4 | `owner_controller` | `dsf_AIVehicleController *` | `0x00463450` | Owning AI vehicle controller bound in ActiveLifeBehaviour_InitBase. |
| `0x0008` | 4 | `root_node` | `dsf_ActiveLifeBTNode *` | `0x004635D0` | Root behaviour tree node owned by this behaviour. |
| `0x000C` | 4 | `active_leaf` | `dsf_ActiveLifeBTNode *` | `0x004635D0` | Currently executing leaf BT node. |
| `0x0010` | 1 | `is_initialised` | `bool8_t` | `0x00463450` | Set to 1 on InitBase, cleared on shutdown. |

### `dsf_ActiveLifeFollowRouteBehaviour`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0014` | 16 | `route_hint_slots` | `uint32_t[4]` | `0x00464800` | Four route-hint slots mirrored into owner_controller+0xEA8 on activation. |
| `0x001C` | 1 | `hints_dirty_or_active` | `bool8_t` | `0x00464800` | Set to 1 after copying hint slots and invoking g_FollowRoutePresetCallbacks[controller+0xF58]. |

### `dsf_ActiveLifeBTNode`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 4 | `vftable` | `void **` | `0x00466C90` | Behaviour tree node vtable. |
| `0x0004` | 4 | `parent_node` | `dsf_ActiveLifeBTNode *` | `0x00466CF0` | Parent BT node pointer set by ActiveLifeBTComposite_AddChild. |
| `0x0008` | 4 | `owner_behaviour` | `dsf_ActiveLifeBehaviour *` | `0x00466C90` | Owning ActiveLifeBehaviour pointer. |

### `dsf_ActiveLifeBTComposite`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0010` | 28 | `children` | `dsf_ActiveLifeBTNode *[7]` | `0x00466CF0` | Fixed inline array of up to 7 child BT node pointers. |
| `0x002C` | 4 | `child_count` | `uint32_t` | `0x00466CF0` | Number of populated child nodes (0..7). |

### `dsf_RoadSegment`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0000` | 16 | `start_node_pos` | `float[4]` | `0x0044F980` | Start junction world coordinates (stride 0x34 table entry at DAT_016DA800 + (road_id & 0x3FFF)*0x34). |
| `0x0010` | 4 | `length` | `float` | `0x0044F980` | Road segment arc length (m). |
| `0x0014` | 2 | `junction_start_id` | `uint16_t` | `0x0045A390` | Start junction index. |
| `0x0016` | 2 | `junction_end_id` | `uint16_t` | `0x0045A390` | End junction index. |
| `0x0028` | 2 | `region_and_road_flags` | `uint16_t` | `0x0045A390` | Bitflags including San Francisco vs Marin/Island region mask (bits 14-15: & 0xC000) used by two-stage bridge A*. |
| `0x002A` | 1 | `lane_count_and_type` | `uint8_t` | `0x0045A390` | Road class / carriageway / lane layout byte. |

### `dsf_AIVehicleController`

| Offset | Size | Field | Type | Evidence VA | Notes |
|---|---:|---|---|---|---|
| `0x0B60` | 4 | `dynamic_planner_input` | `void *` | `0x00442AD0` | Dynamic planner input block consumed by LowLevelAIDynamic_InitRequest via 0x004418C0. |
| `0x0B80` | 4 | `current_route` | `dsf_AIRoute *` | `0x00454D90` | Active ClassFactory 0x1A AIRoute followed by this vehicle controller. |
| `0x0EA8` | 16 | `follow_route_hint_slots` | `uint32_t[4]` | `0x00464800` | Four route-hint slots synchronized by ActiveLifeFollowRouteBehaviour. |
| `0x0F58` | 4 | `follow_route_preset_index` | `int32_t` | `0x00464800` | Index into g_FollowRoutePresetCallbacks (0x00F02048) invoked on FollowRoute activation/update. |
| `0x10E0` | 4 | `debug_controller_id` | `int32_t` | `0x00442900` | Controller debug ID formatted into both LowLevelAIDynamic and HighLevelAIRoute CSV rows. |

---

## 5. Exhaustive 368-Function Inventory

| # | VA | RVA | Size | CC | Module | Name | Class | Notes |
|---:|---|---|---:|---|---|---|---|---|
| 1 | `0x00442900` | `0x042900` | 347 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamic_FormatDebugCsv` | `dsf_LowLevelAIDynamic` | Formats diagnostic CSV row into FixedString<0x204> (length at +0x204): prefix 'LowLevelAIDynamic,', request_id (+0x1548), optional owner controller ID (*(owner+0x10E0) via +0x1540), and state enum (+0x154C: 0=UNINITIALISED, 1=INITIALISED, 2=GENERATING, 3=COMPLETED, 4=FAILED). |
| 2 | `0x00442A70` | `0x042A70` | 87 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamic_Ctor` | `dsf_LowLevelAIDynamic` | Constructs LowLevelAIDynamic (ClassFactory 0x1D): nulls terrain query handle (+0x00), constructs subobjects at +0x10 (0x004156E0) and +0x13F0 (0x00422840), resets owner (+0x1540), callback (+0x1544), request_id (+0x1548=-1), state (+0x154C=0), enable_probes (+0x1550=1), is_active (+0x1551=0). |
| 3 | `0x00442AD0` | `0x042AD0` | 113 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamic_InitRequest` | `dsf_LowLevelAIDynamic` | Binds owner controller (+0x1540) and callback (+0x1544), initializes planner input from controller+0xB60 via 0x004418C0, sets state=1 (INITIALISED), enable_probes=1, is_active=1, and allocates a ground-probe query handle (+0x00) via 0x008F43E0. |
| 4 | `0x00442B50` | `0x042B50` | 73 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamic_Deactivate` | `dsf_LowLevelAIDynamic` | Marks request inactive (+0x1551=0, +0x1540=0) and releases ground-probe query handle (+0x00) via 0x008F4350 if non-null. |
| 5 | `0x00442BA0` | `0x042BA0` | 327 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamic_SampleGroundProbes` | `dsf_LowLevelAIDynamic` | Populates the ground-probe query block (*this) with pulse timestamp (Engine->network_quazal_pulse_manager+0x0C), step dt=0.05f (0x3D4CCCCD), range=20.0f (0x41A00000), and submits 32 (0x20) trajectory sample probes (stride 0x44 from +0x68..+0x78) via 0x008F4560 and 0x008F3400. |
| 6 | `0x00442CF0` | `0x042CF0` | 73 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamic_Dtor` | `dsf_LowLevelAIDynamic` | Destructor for LowLevelAIDynamic (identical body to LowLevelAIDynamic_Deactivate 0x00442B50, called prior to pool/heap free in 0x00442F10 and 0x004431E0): clears active flag/owner and releases handle at +0x00 via 0x008F4350. |
| 7 | `0x00442D40` | `0x042D40` | 329 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamic_StepState` | `dsf_LowLevelAIDynamic` | Advances LowLevelAIDynamic state (+0x154C): from 1 (INITIALISED) transitions to 2 (GENERATING), builds spatial query bounds around +0x1340 via 0x00916C30/0x00440340/0x00440360 and dispatches async path generation (0x00442880); from 2 runs SampleGroundProbes (0x00442BA0) if +0x1550!=0 and marks 3 (COMPLETED). |
| 8 | `0x00442F10` | `0x042F10` | 220 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamicManager_Update` | `dsf_LowLevelAIDynamicManager` | Polls async worker readiness (0x00BC7DA0); iterates active requests array (+0x04, count +0x64), calls vtable+0x0C StepState; removes and frees COMPLETED (3) or FAILED (4) requests via ClassFactory_ClassOf (0x5B -> GameAllocator_Free, else ClassFactory_FreeObject). |
| 9 | `0x00443000` | `0x043000` | 43 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamicManager_Ctor` | `dsf_LowLevelAIDynamicManager` | Constructs LowLevelAIDynamicManager: zeroes count (+0x64), next_id (+0x68), active_cursor (+0x6C), installs derived vtable 0x00DD74E0, and initializes async worker slot (+0x70) via 0x00BC8500. |
| 10 | `0x00443030` | `0x043030` | 47 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamicManager_Dtor` | `dsf_LowLevelAIDynamicManager` | Destroys LowLevelAIDynamicManager: installs vtable 0x00DD74E0, tears down async worker (0x00BC8030 x2, 0x00BC7D20), reverts to base vtable 0x00DD74BC, and drains all queued requests via 0x004431E0. |
| 11 | `0x00443060` | `0x043060` | 62 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamicManager_QueueRequest` | `dsf_LowLevelAIDynamicManager` | Allocates a LowLevelAIDynamic instance via ClassFactory_MakeObject(0x1D), initializes it with LowLevelAIDynamic_InitRequest (0x00442AD0), and enqueues it via LowLevelAIDynamicManager_InsertSorted (0x00443340). |
| 12 | `0x004430A0` | `0x0430A0` | 309 | `__cdecl` | `AIUtilities` | `AIPlannerQueue_Partition3Way` | — | MSVC STL std::_Unguarded_partition (3-way Dutch-flag quicksort partition on 4-byte pointer ranges) used by AIPlannerQueue_IntroSort (0x0045A0C0) for sorting pending AI planner request arrays. |
| 13 | `0x004431E0` | `0x0431E0` | 124 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamicManager_ClearAll` | `dsf_LowLevelAIDynamicManager` | Deactivates and destroys every LowLevelAIDynamic request in +0x04..+0x04+count*4, freeing via GameAllocator_Free (class 0x5B) or ClassFactory_FreeObject, and resets count (+0x64) and active_cursor (+0x6C) to 0. |
| 14 | `0x004432C0` | `0x0432C0` | 36 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamicManagerBase_ScalarDeletingDtor` | `dsf_LowLevelAIDynamicManager` | Scalar deleting destructor for base vtable 0x00DD74BC: clears requests via 0x004431E0 and frees this when (flags & 1) != 0. |
| 15 | `0x004432F0` | `0x0432F0` | 68 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamicManager_ScalarDeletingDtor` | `dsf_LowLevelAIDynamicManager` | Scalar deleting destructor for derived vtable 0x00DD74E0: releases async worker (0x00BC8030/0x00BC7D20), switches to base vtable 0x00DD74BC, clears requests (0x004431E0), and frees this if (flags & 1) != 0. |
| 16 | `0x00443340` | `0x043340` | 95 | `__thiscall` | `LowLevelAIDynamic` | `LowLevelAIDynamicManager_InsertSorted` | `dsf_LowLevelAIDynamicManager` | Assigns monotonic request_id (+0x68, wrapping -1->0) into req+0x1548, appends req to +0x04 array, increments count (+0x64), and sorts queue via AIPlannerQueue_IntroSort (0x0045A0C0). |
| 17 | `0x00443440` | `0x043440` | 187 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_IsTimedOutOrLostAhead` | — | Termination predicate for pursuit manoeuvre: returns 1 if state->elapsed_time (+0x0C) >= 15.0s; otherwise classifies relative geometry via 0x004439C0 and returns 0 only while target_speed (+0x74) >= 5.0, dist_sq <= (target_radius+10)^2, and rel_zone == 1 (ahead). |
| 18 | `0x004438C0` | `0x0438C0` | 242 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_StepApproachAndWait` | — | Manoeuvre stepper (dt=0.025s): steers directly toward target_pos - self_pos; sets target_speed=0.0f if dist_sq <= 100.0 (10m), else 10.0 m/s, response_time=0.1s, reverse=0. |
| 19 | `0x004439C0` | `0x0439C0` | 3042 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_ClassifyRelativeGeometry` | — | Core pursuit geometry classifier (7 manoeuvre callers): classifies self relative to target box into out_zone (0=behind, 1=ahead, 2=center-aligned, 3=right flank, 4=left flank), classifies heading dot product into out_heading_class (0=same dir >=cos45, 1=opposite <=-cos45, 2/3=perpendicular), and outputs squared horizontal distance. |
| 20 | `0x004445B0` | `0x0445B0` | 179 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_CanExecutePursuitTakedown` | — | Entry predicate for chase/flank takedown: returns 1 iff target_speed (+0x74) >= 5.0, self_speed (+0x68) >= 8.0, dist_sq < 225.0 (15m), rel_zone in {0 (behind), 3 (right), 4 (left)}, and heading_class == 0 (same direction). |
| 21 | `0x00444730` | `0x044730` | 6 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_AlwaysTrue` | — | Trivial 6-byte constant stub returning 1 (called from 0x00472C40 manoeuvre table/dispatch). |
| 22 | `0x00444740` | `0x044740` | 1256 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_StepBoxInOrEscort` | — | Multi-slot tactical positioning stepper (state->manoeuvre_type +0x04: 2=left-flank, 3=right-flank, 4=front-block, 5=rear-tail, default=rear-offset). Computes slot offset around target using half-dimensions (+0x60..+0x70); in approach state (*state==0) drives at 200 m/s toward slot; once aligned (*state==1) matches target heading & speed (+0x74) with tau=0.025s. |
| 23 | `0x00444CC0` | `0x044CC0` | 173 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_CanExecuteTBonOrFlankRam` | — | Entry predicate: returns 1 iff target_speed > 5.0, dist_sq < 225.0 (15m), and either (zone==0 behind && same heading) or (zone in {3,4} flank && heading_class==2 perpendicular). |
| 24 | `0x00444E50` | `0x044E50` | 175 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_StepChaseRam` | — | Direct ram stepper (dt=0.025s): aims along target_pos - self_pos with target_speed = self_max_or_ref_speed (+0x68) + 5.0 m/s, response_time=0.1s, forward gear. |
| 25 | `0x00445380` | `0x045380` | 188 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_CanExecuteHeadOnOrBrakeCheck` | — | Entry predicate: returns 1 iff self_speed (+0x68) > 13.4112 m/s (30 mph), dist_sq < (target_len + 15.0)^2, and either (behind & opposite heading) or (ahead & same heading). |
| 26 | `0x00445520` | `0x045520` | 787 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_StepSwerveEvade` | — | Lateral swerve/evasion stepper (manoeuvre_type 0x0F flips perpendicular side): projects self onto target forward axis; if lateral clearance < target_width+1.0 blends perpendicular evasion vector with self_fwd; drives at (+0x68)+10.0 m/s. |
| 27 | `0x00445950` | `0x045950` | 329 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_StepReverseAndRam` | — | Two-phase reverse-then-ram stepper: reverses away (reverse_flag=1, negated direction) until dist_sq >= 225.0 (15m) or elapsed >= 3.0s, then transitions *state=1 and rams forward at (+0x68)+5.0 m/s. |
| 28 | `0x00445AD0` | `0x045AD0` | 3 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_AlwaysFalse` | — | Trivial 3-byte constant stub returning 0 (called from 0x00472C40 manoeuvre table/dispatch). |
| 29 | `0x00445AE0` | `0x045AE0` | 175 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_StepGentleTailOrSlowChase` | — | Gentle follow stepper (dt=0.025s): aims at target_pos - self_pos with target_speed = (+0x68) - 1.0 m/s and relaxed response_time=0.5s. |
| 30 | `0x00445D20` | `0x045D20` | 1154 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_StepSideSwipeOrPit` | — | PIT/side-swipe stepper: pulls alongside target at lateral offset (self_width + target_width) at target_speed+10 m/s; once in flank zone 3 or 4 enters 2.0s lunge phase (*state=1/2) steering into target_pos + 0.5*target_len*target_fwd at 200 m/s. |
| 31 | `0x004461B0` | `0x0461B0` | 207 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_CanExecuteSideSwipe` | — | Entry predicate for side-swipe/PIT: returns 1 iff self_speed > 13.4112 m/s (30 mph), dist_sq < (0.5*(self_width+target_width)+3.0)^2, rel_zone in {3,4} (flank), and heading_class == 0 (parallel). |
| 32 | `0x00446A20` | `0x046A20` | 115 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_StepHandbrakeJTurn` | — | Direct-control J-turn/spinout stepper: sets use_direct_controls (+0x3B)=1, full throttle (+0x24=1.0), zero brake (+0x28=0), full steer (+1.0 if manoeuvre_type==0x13 else -1.0), and engages handbrake (+0x2C=1) after 0.2s. |
| 33 | `0x00446AA0` | `0x046AA0` | 301 | `__cdecl` | `AIManoeuvres` | `AIManoeuvre_StepStopAtTarget` | — | Braking-to-stop approach stepper: computes distance to target_pos; sets target_speed = 0.0f if dist < target_len (+0x6C) or sqrt(dist*30.0) < 1.0, else sqrt(dist*30.0) (constant ~15 m/s^2 decel curve), normalized direction via 0x004154A0. |
| 34 | `0x00446BD0` | `0x046BD0` | 1 | `__cdecl` | `AIDrivingControl` | `AISimVehicleRollout_PostInitNoOp` | `dsf_AISimVehicleRollout` | 1-byte empty no-op stub (ret) called at end of AISimVehicleRollout_Init (0x00449180). |
| 35 | `0x00446BE0` | `0x046BE0` | 402 | `__cdecl` | `AIDrivingControl` | `AIControlSolver_ComputeThrottleBrake` | — | Longitudinal PID/feedforward solver: projects velocity (+0x10) onto forward (+0x20), computes required accel (target_speed - v_fwd)/response_time minus drag (-spec[7]*v_fwd*25*spec[1]), queries max engine accel (0x008B2D90) or brake decel (0x008B2DE0), and outputs clamped throttle/brake in [0,1]. |
| 36 | `0x00446D80` | `0x046D80` | 105 | `__cdecl` | `AIMath` | `Vec4_RotateY` | — | Rotates a 3D/4D vector around the Y axis by yaw_rad using sin/cos (0x0040B110) and Mat4*Vec4 multiply (0x00408F70). |
| 37 | `0x00446DF0` | `0x046DF0` | 1310 | `__cdecl` | `AIDrivingControl` | `AIControlSolver_ComputeSteering` | — | Lateral steering solver: predicts heading = yaw (+0x70) + yaw_rate (+0x74) * lookahead_time, computes signed angle error against desired_dir via SIMD acos (0x00448970), clamps to [-max_steer, +max_steer] (spec+0x30), flips sign when reversing, scales by gain/max_steer, clamps output to [-1,1]. |
| 38 | `0x00447310` | `0x047310` | 5195 | `__cdecl` | `AIDrivingControl` | `AIControlSolver_SolveControls` | — | Core 5195-byte 13-mode AI vehicle driving controller (returns mode 0..12): handles direct control bypass (12), standstill brake (0), reverse gear (1), normal cruise (2), low-speed/recovery turn (3), oversteer brake/handbrake (4), standard cornering (6), handbrake drift initiation (7), full-throttle drift sustain (8), spinout counter-steer recovery (9), high-slip coast (10), and coast (11) using front/rear axle slip velocities and tuning globals 0x00F01B04..0x00F01B80. |
| 39 | `0x00448760` | `0x048760` | 519 | `__cdecl` | `AIMath` | `SimdVec4_SqrtRefine` | — | 4-lane SIMD square root with one Newton-Raphson refinement step and zero-mask guard (0x0040F470/0x004085D0), called by SimdVec4_Acos (0x00448970). |
| 40 | `0x00448970` | `0x048970` | 1083 | `__cdecl` | `AIMath` | `SimdVec4_Acos` | — | 4-lane SIMD arccosine approximation using Abramowitz & Stegun degree-7 minimax polynomial (-0.0012624911 .. +1.5707963) * sqrt(1 - \|x\|) with sign reflection against PI constants at 0x00FD2548..0x00FD2554. |
| 41 | `0x00448DB0` | `0x048DB0` | 75 | `__thiscall` | `AIMath` | `Mat4_SetRotationY` | — | Initializes identity 4x4 matrix (0x0040A4F0) and writes Y-axis rotation entries (cos at [0],[10], sin at [8], -sin at [2]) via 0x0040B110. |
| 42 | `0x00448E00` | `0x048E00` | 195 | `__thiscall` | `AIDrivingControl` | `AISimVehicleRollout_Step` | `dsf_AISimVehicleRollout` | Runs AIControlSolver_SolveControls (0x00447310) on embedded kinematics (+0x20), stores mode (+0x0C) and outputs (+0x10..+0x1F), and advances simulated vehicle state by dt (*this) via 0x008B3340. |
| 43 | `0x00448ED0` | `0x048ED0` | 682 | `__thiscall` | `AIDrivingControl` | `AISimVehicleRollout_StepWithJumpCheck` | `dsf_AISimVehicleRollout` | Advances simulated vehicle rollout (0x00447310 -> 0x008B3340) while tracking remaining airborne/jump distance (+0x04): decrements by step displacement when airborne, else checks ramp launches via AIRampCollector_PredictJumpDistance (0x00461FB0). |
| 44 | `0x00449180` | `0x049180` | 86 | `__thiscall` | `AIDrivingControl` | `AISimVehicleRollout_Init` | `dsf_AISimVehicleRollout` | Initializes rollout predictor: stores dt (*this), vehicle_spec (+0x08), zeroes jump_dist (+0x04) and last_ctrl (+0x10..+0x1F), copies 0x9C-byte (0x27 dwords) initial kinematics into +0x20, calls 0x004156E0 and 0x00446BD0. |
| 45 | `0x004491E0` | `0x0491E0` | 170 | `__thiscall` | `AIMath` | `FloatArrayIter_SubSplatVec4` | — | Computes scalar difference (this->arr[this->idx] - other->arr[other->idx]) and splats the result across all 4 floats of out_vec4. |
| 46 | `0x00449290` | `0x049290` | 100 | `__thiscall` | `AIMath` | `GroundProbeResult_Reset` | — | Resets 0x24-byte ground probe/raycast result struct: normal=(0,1,0,0), hit_y/dist=-500.0f (0xC3FA0000) at +0x14/+0x18, surface_id/flags=0 at +0x1C/+0x20. |
| 47 | `0x00449300` | `0x049300` | 1140 | `__thiscall` | `AIVehiclePrediction` | `AIVehicleKinematics_CaptureFromGameVehicle` | `dsf_AIVehicleKinematics` | Captures 0x9C-byte kinematic snapshot from live GameVehicle: world pos (+0x00), velocity (+0x10), horizontal forward (+0x20), front/rear axle velocities (+0x30/+0x40), linear accel (+0x50/+0x60), heading (+0x70), yaw rate (+0x74), negated steer angle (+0x78), wheel params (+0x7C/+0x80), ground probe normal/surface/grip (+0x84..+0x98 via ShiftSceneTracking_ScanB & surface table 0x00E3755C). |
| 48 | `0x00449780` | `0x049780` | 968 | `__thiscall` | `AIVehiclePrediction` | `AIVehicleKinematics_CaptureFromTransformQuery` | `dsf_AIVehicleKinematics` | Captures 0x9C-byte kinematic snapshot from an abstract transform/velocity source (0x0040F930) instead of a live GameVehicle, performing ground surface lookup (ShiftSceneTracking_ScanB + 0x00E3755C) and computing front/rear axle velocities. |
| 49 | `0x00449B50` | `0x049B50` | 19 | `__thiscall` | `AIVehiclePrediction` | `AIVehicleKinematics_CaptureFromController` | `dsf_AIVehicleKinematics` | Thin wrapper extracting controller->game_vehicle (+0xF98) and forwarding to AIVehicleKinematics_CaptureFromGameVehicle (0x00449300). |
| 50 | `0x00449B70` | `0x049B70` | 222 | `__thiscall` | `AIVehiclePrediction` | `AIVehicleDynamicsModel_BuildFromGameVehicle` | `dsf_AIVehicleDynamicsModel` | Populates 0x1D0-byte (0x74 dwords) AI physics/dynamics model for a GameVehicle: stores half-extents/radius (+0x1C0..+0x1CF via 0x0045E6A0), copies vehicle physics spec (+0x5B4 via 0x008B6580), and adds trailer mass/length contribution (+0x00, +0xA8) when GameVehicle_IsTowing() is true. |
| 51 | `0x00449C60` | `0x049C60` | 1106 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePrediction_SampleSplineVehicle` | `dsf_AIVehiclePredictionData` | Predicts 76 (0x4C) future samples (dt=0.05s, 3.8s horizon, stride 0x20) for a spline/traffic vehicle (gv+0x554 == 2) via 0x008CE630 and GameVehicle_GetVelocityAtTime, packing pos/fwd/vel into +0x000..+0x97F and copying metadata (+0x9E4..+0x9F1). |
| 52 | `0x0044A0C0` | `0x04A0C0` | 1138 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePrediction_SampleTowedVehicle` | `dsf_AIVehiclePredictionData` | Predicts 76 (0x4C) future samples (dt=0.05s, stride 0x20) for a towed vehicle (GameVehicle_IsBeingTowed) via 0x008CD4E0/0x008D0860 and GameVehicle_GetVelocityAtTime. |
| 53 | `0x0044A540` | `0x04A540` | 501 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionInput_Capture` | `dsf_AIVehiclePredictionTask` | Prepares async prediction job input: captures kinematics at +0x314 (0x00449300), copies 0x1D0-byte dynamics model to +0x144, records pulse timestamp (+0x3B4), vehicle Y (+0x3B0), smoothed throttle/steer (+0x3B8/+0x3BC), current road handle/dist (+0x3C0/+0x3C4/+0x3C6 via 0x0047B1C0 or 0x0047B2D0), and spatial query box. |
| 54 | `0x0044A740` | `0x04A740` | 670 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionData_FillStationary` | `dsf_AIVehiclePredictionData` | Initializes all 76 (0x4C) prediction samples with the vehicle's current static pose/forward/velocity, sets timestamp (+0x9E8), height (+0x9E4), and invalid road handle (+0x9F0 \|= 0x3FFF). |
| 55 | `0x0044A9E0` | `0x04A9E0` | 2270 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePrediction_SimulatePhysicsRollout` | `dsf_AIVehiclePredictionData` | Worker routine (called from async job 0x00429AF0) that simulates 76 steps (0.05s each = 3.8s) of vehicle dynamics (0x008B3340) with decaying throttle/steer inputs and terrain/obstacle projection (0x00419210), outputting 76 packed pose+velocity samples. |
| 56 | `0x0044B2D0` | `0x04B2D0` | 62 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_FindEntryIter` | `dsf_AIVehiclePredictionManager` | Searches intrusive doubly-linked list rooted at +0x3050 (head +0x3054) for an active entry (+0xBED!=0) matching game_vehicle (+0xBD0 == gv); returns sentinel +0x3050 if not found. |
| 57 | `0x0044B310` | `0x04B310` | 55 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_GetPredictionData` | `dsf_AIVehiclePredictionManager` | Returns pointer to the dsf_AIVehiclePredictionData payload (node+0x08) for tracked vehicle gv, or NULL if not tracked/inactive. |
| 58 | `0x0044B360` | `0x04B360` | 453 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_SampleDriverInputs` | `dsf_AIVehiclePredictionManager` | Per-tick driver input tracker: for each active dynamic tracked vehicle (gv+0x554 == 1), rate-limits smoothed throttle (+0xBD4) and steer (+0xBD8) toward live inputs (0x008AD6D0/0x008AD700), and flags dirty (+0xBEF=1) if throttle/steer jumps >0.25 or handbrake (+0xBEC) toggles. |
| 59 | `0x0044B530` | `0x04B530` | 2163 | `__cdecl` | `AIVehiclePrediction` | `AIVehiclePredictionData_ProjectOntoRoads` | `dsf_AIVehiclePredictionData` | Maps the 76 predicted trajectory points (sampling every 4th step up to 0x3D) onto up to 8 unique consecutive road segments (+0x980, stride 0x0C, count +0x9E0) using 0x0047EB60, 0x0047BE80, and 0x004588C0. |
| 60 | `0x0044BDB0` | `0x04BDB0` | 47 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_Dtor` | `dsf_AIVehiclePredictionManager` | Destroys AIVehiclePredictionManager: sets vtable 0x00DD7694, releases async worker (0x00BC8030 x2, 0x00BC7D20), reverts to base vtable 0x00DD7670, and clears pending tasks via 0x0044C2F0. |
| 61 | `0x0044BDE0` | `0x04BDE0` | 94 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_ReleaseVehicle` | `dsf_AIVehiclePredictionManager` | Decrements refcount (+0xBE8) for tracked vehicle gv (called on GameVehicle_Deactivate 0x008D4B50). When refcount reaches 0, defers removal (+0xBED=0) if an async job is in flight (+0xBEE!=0), else unlinks and returns node to pool free-list (+0x74/+0x78/+0x7C). |
| 62 | `0x0044BE40` | `0x04BE40` | 74 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_Ctor` | `dsf_AIVehiclePredictionManager` | Constructs AIVehiclePredictionManager: installs vtable 0x00DD7694, initializes async worker (+0x70 via 0x00BC8500), initializes inline 4-slot 0xBF4-byte pool free-list (+0x74 = this+0x80) and intrusive circular list sentinel at +0x3050. |
| 63 | `0x0044BE90` | `0x04BE90` | 82 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_AddRefVehicle` | `dsf_AIVehiclePredictionManager` | Finds or allocates a tracked entry for gv (via 0x0044C8E0 + 0x0044C650) and increments its reference count (+0xBE8). |
| 64 | `0x0044BEF0` | `0x04BEF0` | 443 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_Update` | `dsf_AIVehiclePredictionManager` | Core per-frame update: samples driver inputs (0x0044B360), schedules ClassFactory 0x1E async prediction jobs for entries older than 500ms or marked dirty (+0xBEF), polls async completions (0x00BC7DA0), runs ProjectOntoRoads (0x0044B530), recycles released entries, and frees completed jobs. |
| 65 | `0x0044C0C0` | `0x04C0C0` | 80 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_PeekNextPendingTask` | `dsf_AIVehiclePredictionManager` | Returns first queued task in +0x04..+0x04+count*4 that is not equal to active_task (+0x6C), or NULL if none. |
| 66 | `0x0044C110` | `0x04C110` | 67 | `__cdecl` | `AIVehiclePrediction` | `AIVehiclePredictionTask_Delete` | `dsf_AIVehiclePredictionTask` | Destroys and frees a prediction task via ClassFactory_ClassOf (0x5B -> GameAllocator_Free, else ClassFactory_FreeObject) after invoking 0x0044C9F0. |
| 67 | `0x0044C160` | `0x04C160` | 139 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_CancelRequest` | `dsf_AIVehiclePredictionManager` | Searches active task array for task->request_id (+0xDE4) == *req_id; if currently running (+0x6C) clears valid flag (+0xDEC=0) and returns 0, else erases and deletes it and returns 1. |
| 68 | `0x0044C1F0` | `0x04C1F0` | 116 | `__cdecl` | `AIUtilities` | `AIPlannerQueue_MakeHeap` | — | MSVC STL std::_Make_heap helper for pointer arrays, invoked as heapsort fallback by AIPlannerQueue_IntroSort (0x0045A0C0). |
| 69 | `0x0044C270` | `0x04C270` | 121 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionData_Copy` | `dsf_AIVehiclePredictionData` | Copies 0x980 bytes (76 samples), road-segment array (+0x980, count +0x9E0, stride 0x0C), and trailing height/timestamp/dist/road_id fields (+0x9E4..+0x9F1). |
| 70 | `0x0044C2F0` | `0x04C2F0` | 124 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_ClearAll` | `dsf_AIVehiclePredictionManager` | Deactivates and frees all queued AIVehiclePredictionTask instances (+0x04..+0x04+count*4) and zeroes count (+0x64) and active_task (+0x6C). |
| 71 | `0x0044C490` | `0x04C490` | 204 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionEntry_Copy` | `dsf_AIVehiclePredictionEntry` | Copies full 0xBEC-byte prediction entry payload: AIVehiclePredictionData (+0x000 via 0x0044C270), 0x1D0-byte dynamics model (+0x9F4), vehicle/input/timestamp fields (+0xBC4..+0xBE0), and 5 state flags (+0xBE4..+0xBE8). |
| 72 | `0x0044C560` | `0x04C560` | 36 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManagerBase_ScalarDeletingDtor` | `dsf_AIVehiclePredictionManager` | Scalar deleting destructor for base vtable 0x00DD7670: clears tasks (0x0044C2F0) and frees this if (flags & 1) != 0. |
| 73 | `0x0044C590` | `0x04C590` | 112 | `__cdecl` | `AIUtilities` | `AIPlannerQueue_SortHeap` | — | MSVC STL std::_Sort_heap helper for pointer arrays, invoked as heapsort fallback by AIPlannerQueue_IntroSort (0x0045A0C0). |
| 74 | `0x0044C600` | `0x04C600` | 68 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_ScalarDeletingDtor` | `dsf_AIVehiclePredictionManager` | Scalar deleting destructor for derived vtable 0x00DD7694: tears down async worker (0x00BC8030/0x00BC7D20), switches to base vtable 0x00DD7670, clears tasks (0x0044C2F0), and frees this if (flags & 1) != 0. |
| 75 | `0x0044C650` | `0x04C650` | 92 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionPool_AllocAndPushBack` | `dsf_AIVehiclePredictionManager` | Allocates a 0xBF4-byte intrusive list node from the inline pool/free-list, copy-constructs its payload via 0x0044C490, and links it at the tail of sentinel +0x2FDC (manager+0x3050). |
| 76 | `0x0044C6B0` | `0x04C6B0` | 95 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionManager_InsertSorted` | `dsf_AIVehiclePredictionManager` | Assigns monotonic request_id (+0x68, wrapping -1->0) into task+0xDE4, appends task to +0x04 array, increments count (+0x64), and sorts queue via AIPlannerQueue_IntroSort (0x0045A0C0). |
| 77 | `0x0044C710` | `0x04C710` | 17 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionTask_Deactivate` | `dsf_AIVehiclePredictionTask` | Clears task active flag (+0xDED = 0) if currently set. |
| 78 | `0x0044C760` | `0x04C760` | 378 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionTask_StepState` | `dsf_AIVehiclePredictionTask` | Advances prediction task (+0xDE8): spline vehicles (gv+0x554==2) run synchronous 0x00449C60 -> state 3; towed vehicles run 0x0044A0C0 -> state 3; dynamic vehicles transition 1->2 submitting async rollout job (0x0044CB30 -> 0x00429AF0), and on 2->3 copy 0x9F4 bytes (+0x3D0) into tracked entry+0x08. |
| 79 | `0x0044C8E0` | `0x04C8E0` | 265 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionEntry_Init` | `dsf_AIVehiclePredictionEntry` | Initializes a newly tracked vehicle entry: binds gv (+0xBC8), builds dynamics model (0x00449B70), snapshots initial throttle/steer/handbrake (0x008AD6D0/0x008AD700), and fills stationary baseline prediction (0x0044A740). |
| 80 | `0x0044C9F0` | `0x04C9F0` | 17 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionTask_Dtor` | `dsf_AIVehiclePredictionTask` | Destructor for AIVehiclePredictionTask (identical to Deactivate 0x0044C710): clears active flag at +0xDED. |
| 81 | `0x0044CA10` | `0x04CA10` | 174 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionTask_Init` | `dsf_AIVehiclePredictionTask` | Binds tracked entry node (+0xDD0), copies vehicle world position (+0xDD4..+0xDE0), captures physics/road input (0x0044A540), updates entry's last_predict_time (+0xBCC), and sets state=1, valid=1, active=1. |
| 82 | `0x0044CAC0` | `0x04CAC0` | 103 | `__thiscall` | `AIVehiclePrediction` | `AIVehiclePredictionTask_Ctor` | `dsf_AIVehiclePredictionTask` | Constructs AIVehiclePredictionTask (ClassFactory 0x1E): initializes input/output subobjects (0x00422840/0x004156E0/0x0047E2B0), resets request_id (+0xDE4=-1), state (+0xDE8=0), valid (+0xDEC=1), active (+0xDED=0). |
| 83 | `0x0044CB30` | `0x04CB30` | 120 | `__cdecl` | `AIVehiclePrediction` | `AIVehiclePredictionTask_SubmitAsyncJob` | `dsf_AIVehiclePredictionTask` | Allocates a Havok/AsyncTask descriptor via 0x00BC7D30, packs 4 spatial bound pairs and output buffer pointer, and submits worker entry FUN_00429AF0 via 0x00BC7EC0. |
| 84 | `0x0044CBE0` | `0x04CBE0` | 176 | `__thiscall` | `AIMath` | `Vec4_Normalize` | — | Normalizes a 4-component vector by 1.0f / sqrt(x^2+y^2+z^2+w^2) and writes result to out_vec4. |
| 85 | `0x0044CC90` | `0x04CC90` | 235 | `__thiscall` | `AIUtilities` | `Crc32Table_Init` | — | Generates a 256-entry IEEE 802.3 CRC-32 lookup table using reflected polynomial 0xEDB88320 (used to initialize g_AIRouteCrc32Table at 0x00FEA160). |
| 86 | `0x0044CDC0` | `0x04CDC0` | 7 | `__thiscall` | `AIRoute` | `AIRoute_GetNodeCount` | `dsf_AIRoute` | Returns the number of AIRouteNode entries in the route (*(int32_t*)(this + 0x200)). |
| 87 | `0x0044CDD0` | `0x04CDD0` | 59 | `__cdecl` | `AIRoute` | `AIRouteNode_IsConnectedTo` | `dsf_AIRouteNode` | Checks road-graph connectivity from the exit end of from_node to the entry end of to_node via 0x0047F780. |
| 88 | `0x0044CE10` | `0x04CE10` | 296 | `__cdecl` | `AIRoute` | `AIRouteNode_LerpEdgeWidths` | `dsf_AIRouteNode` | Queries left/right road half-widths at the exit of node_a and entry of node_b (0x0047E6D0, accounting for reverse flag bit 0 at +0x1A) and linearly interpolates them by t. |
| 89 | `0x0044CF70` | `0x04CF70` | 796 | `__cdecl` | `AIRoute` | `AIRoute_BuildBlendedFrame` | `dsf_AIRoute` | Builds an orthonormal 4x4 road frame (right, up=(0,1,0), fwd, pos) at parameter t in [0,1] between two road matrices by piecewise-linearly blending forward vectors through their normalized chord and interpolating position. |
| 90 | `0x0044D290` | `0x04D290` | 245 | `__thiscall` | `AIRoute` | `AIRoute_ComputeCornerSpeeds` | `dsf_AIRoute` | Iterates all route nodes (+0x000, count +0x200); for each node with a junction transition (+0x10 != NULL), evaluates exit/entry frames (0x00453250) and updates transition max cornering speed via 0x00450FF0. |
| 91 | `0x0044D390` | `0x04D390` | 1540 | `__thiscall` | `AIRoute` | `AIRoute_SampleAtDistance` | `dsf_AIRoute` | Core route sampler: wraps looped routes if endpoints connect (0x0044CDD0), locates the road segment or junction transition (+0x10) containing arc-length dist, evaluates transform & widths via AIRouteNode_SampleFrame (0x00453250) or AIRouteTransition_SampleFrame (0x00450C50), and outputs node and local distance. |
| 92 | `0x0044D9A0` | `0x04D9A0` | 167 | `__thiscall` | `AIRoute` | `AIRoute_GetDistanceToRoad` | `dsf_AIRoute` | Sums road segment lengths (DAT_016DA800) and junction transition lengths (0x00412260) from the start of the route up to the first node matching road_id (0x00412180). |
| 93 | `0x0044DA50` | `0x04DA50` | 366 | `__thiscall` | `AIRoute` | `AIRoute_FindIteratorAtDistance` | `dsf_AIRoute` | Returns a 3-dword AIRouteIter {route, index, loop_flag} for the node at arc-length dist, setting *out_in_transition=1 if dist falls inside a junction transition (+0x10) and advancing past midpoint (>0.5). |
| 94 | `0x0044DBD0` | `0x04DBD0` | 4253 | `__thiscall` | `AIRoute` | `AIRoute_QueryDetailedAtDistance` | `dsf_AIRoute` | Comprehensive 4253-byte route query (called by 0x00473FD0): samples transform, road_id, local distance, left/right widths, junction curvature/turn-direction/traffic flags, speed limit (+0x6C * 0.01f), and applies corner-smoothing frame blends (0x0044CF70) near flagged node transitions (bits 1 & 2 of node+0x1A). |
| 95 | `0x0044EC70` | `0x04EC70` | 163 | `__thiscall` | `AIRoute` | `AIRoute_ComputeHash` | `dsf_AIRoute` | Hashes the array of RoadSegment* pointers for all nodes in the route using IEEE CRC-32 (g_AIRouteCrc32Table at 0x00FEA160, lazy-initialized via 0x0044CC90) and stores the 31-bit hash at +0x22C (clearing dirty bit 31). |
| 96 | `0x0044ED20` | `0x04ED20` | 31 | `__thiscall` | `AIRoute` | `AIRoute_GetHash` | `dsf_AIRoute` | Returns cached 31-bit route CRC-32 hash (+0x22C), lazily recomputing via AIRoute_ComputeHash (0x0044EC70) whenever bit 31 is set. |
| 97 | `0x0044ED40` | `0x04ED40` | 478 | `__thiscall` | `AIRoute` | `AIRoute_ResolveDualCarriagewaySides` | `dsf_AIRoute` | Resolves ambiguous side-bits (0x8000 in node->road_id +0x18) on divided/two-way roads: projects start_pos onto node 0 (0x0047F6D0) to pick side 0 vs 1, then propagates consistent carriageway side across subsequent nodes using 0x00922BD0. |
| 98 | `0x0044EF30` | `0x04EF30` | 157 | `__thiscall` | `AIRoute` | `AIRoute_Ctor` | `dsf_AIRoute` | Constructs dsf_AIRoute (ClassFactory 0x1A, size ~0x234): zeroes node_count (+0x200), anchor_pos (+0x204..+0x210), anchor_iter (+0x214=this, +0x218=-1, +0x21C=0), anchor_local_dist (+0x220), total_length (+0x224), loop_index (+0x228=-1), hash (+0x22C=0x80000000 dirty), and flags (+0x230/+0x231=0). |
| 99 | `0x0044EFD0` | `0x04EFD0` | 150 | `__thiscall` | `AIRoute` | `AIRoute_AppendClonedNode` | `dsf_AIRoute` | Allocates a new AIRouteNode (ClassFactory 0x18), copies road_id/flags/index from src_node, clones the junction transition from prev_src_node+0x10 into the previous node via 0x00453B10, and appends to +0x000 array. |
| 100 | `0x0044F070` | `0x04F070` | 1154 | `__thiscall` | `AIRoute` | `AIRoute_ProjectPoint` | `dsf_AIRoute` | Projects a 3D world point onto all road segments (0x0047F620) and junction transitions (0x004515E0) in the route, returning the closest AIRouteIter, arc-length distance along route, local segment distance, signed lateral offset, squared distance, and speed limit. |
| 101 | `0x0044F500` | `0x04F500` | 87 | `__thiscall` | `AIRoute` | `AIRoute_SampleFrameSimple` | `dsf_AIRoute` | Convenience wrapper around AIRoute_SampleAtDistance (0x0044D390) discarding output node/local_dist/widths. |
| 102 | `0x0044F5B0` | `0x04F5B0` | 87 | `__thiscall` | `AIRoute` | `AIRoute_SampleFrameWithNode` | `dsf_AIRoute` | Convenience wrapper around AIRoute_SampleAtDistance (0x0044D390) returning out_mat4, out_node, and out_local_dist while discarding road widths. |
| 103 | `0x0044F610` | `0x04F610` | 213 | `__thiscall` | `AIRoute` | `AIRoute_FindNodeByRoad` | `dsf_AIRoute` | Searches route nodes for road_id (ignoring direction when dir_filter==2 via 0x00450750, else matching direction via 0x004507A0) and returns an AIRouteIter via 0x00420190 (or end iterator -1). |
| 104 | `0x0044F6F0` | `0x04F6F0` | 255 | `__thiscall` | `AIRoute` | `AIRoute_Clear` | `dsf_AIRoute` | Destroys and frees all AIRouteNode entries (calling thunk_AIRouteNode_Destroy 0x00453B00 and freeing via GameAllocator_Free/ClassFactory_FreeObject), resets anchor fields (+0x204..+0x21C), marks hash dirty (+0x22C \|= 0x80000000), and clears flag +0x230. |
| 105 | `0x0044F7F0` | `0x04F7F0` | 63 | `__thiscall` | `AIRoute` | `AIRoute_ProjectController` | `dsf_AIRoute` | Projects controller->game_vehicle world position (*(controller+0xF98)+0x74) onto route via AIRoute_ProjectPoint (0x0044F070) with use_node_hint=1. |
| 106 | `0x0044F830` | `0x04F830` | 54 | `__thiscall` | `AIRoute` | `AIRoute_ProjectPos` | `dsf_AIRoute` | Projects a world position onto route via AIRoute_ProjectPoint (0x0044F070) with use_node_hint=0. |
| 107 | `0x0044F870` | `0x04F870` | 139 | `__thiscall` | `AIRoute` | `AIRoute_FindClosestNodeForController` | `dsf_AIRoute` | Projects controller->game_vehicle onto route (0x0044F070, use_node_hint=1) and dereferences the resulting iterator into *out_node (or NULL). |
| 108 | `0x0044F900` | `0x04F900` | 130 | `__thiscall` | `AIRoute` | `AIRoute_FindClosestNodeForPos` | `dsf_AIRoute` | Projects world_pos onto route (0x0044F070, use_node_hint=0) and dereferences the resulting iterator into *out_node (or NULL). |
| 109 | `0x0044F990` | `0x04F990` | 141 | `__thiscall` | `AIRoute` | `AIRoute_SampleClosestFrameToPos` | `dsf_AIRoute` | Projects world_pos to find closest node and arc-length (0x0044F900) and immediately samples the road frame at that distance (0x0044D390). |
| 110 | `0x0044FA20` | `0x04FA20` | 117 | `__thiscall` | `AIRoute` | `AIRoute_ProjectPosGetRoadId` | `dsf_AIRoute` | Projects world_pos onto route (0x0044F070) and writes the closest node's RoadId (+0x18) into *out_road_id. |
| 111 | `0x0044FAA0` | `0x04FAA0` | 165 | `__thiscall` | `AIRoute` | `AIRoute_SetAnchorPos` | `dsf_AIRoute` | Stores 4-float anchor position at +0x204..+0x210 and projects it onto the route (0x0044F070) to cache anchor iterator (+0x214..+0x21C) and local distance (+0x220). |
| 112 | `0x0044FB50` | `0x04FB50` | 146 | `__cdecl` | `AIRoute` | `AIRoute_PickFallbackNextRoad` | — | Selects the straightest continuation road (mode 4) from cur_road/cur_dir using AIRoadGraph_SelectNextRoad (0x00458280) and returns 1 on success. |
| 113 | `0x0044FBF0` | `0x04FBF0` | 127 | `__cdecl` | `AIRoute` | `AIRoute_PickNextRoadFromPrediction` | — | Attempts to choose the next road matching a tracked vehicle's predicted road list (0x00456850); falls back to AIRoute_PickFallbackNextRoad (0x0044FB50) if none match. |
| 114 | `0x0044FC70` | `0x04FC70` | 299 | `__cdecl` | `AIRoute` | `AIRoute_PickNextRoadFromSplineTarget` | — | Queries spline_target's next road (+0x8A via 0x00462B30) and checks outgoing connections of cur_road (0x0047BE80); falls back to AIRoute_PickFallbackNextRoad (0x0044FB50). |
| 115 | `0x0044FDB0` | `0x04FDB0` | 5 | `__thiscall` | `AIRoute` | `thunk_AIRoute_Clear` | `dsf_AIRoute` | 5-byte jump thunk to AIRoute_Clear (0x0044F6F0); called by AIVehicleAgent_ClearBehaviour (0x00413580) and ZapTransitionTask_EnterLevel0_ReleasePathResources (0x007C8770) to destroy route resources. |
| 116 | `0x0044FDC0` | `0x04FDC0` | 110 | `__thiscall` | `AIRoute` | `AIRoute_SampleClosestWithWidths` | `dsf_AIRoute` | Projects world_pos onto route (0x0044FA20) and samples the road frame and left/right widths at the projected distance (0x0044D390). |
| 117 | `0x0044FE30` | `0x04FE30` | 542 | `__thiscall` | `AIRoute` | `AIRoute_RebuildMetadata` | `dsf_AIRoute` | Recomputes node indices (+0x14), total route arc-length (+0x224), first self-repeat loop index (+0x228), junction corner-smoothing flags (bits 1 & 2 of node+0x1A via 0x0047F020), closed-loop flag (+0x231 via 0x0047BE80/0x00450710), and refreshes anchor projection (0x0044FAA0). |
| 118 | `0x00450050` | `0x050050` | 234 | `__thiscall` | `AIRoute` | `AIRoute_Clone` | `dsf_AIRoute` | Allocates a new dsf_AIRoute (ClassFactory 0x1A), clones nodes (up to loop_index+1 if cyclic, else all nodes) via 0x0044EFD0, rebuilds metadata (0x0044FE30), and copies anchor position/iterator (+0x204..+0x220). |
| 119 | `0x00450140` | `0x050140` | 201 | `__cdecl` | `AIRoute` | `AIRoute_PickNextRoadForTarget` | — | Dispatches next-road selection by target_iface vtable+0x40 type: 1 (VehicleTarget) looks up AIVehiclePredictionManager (0x0044B310 -> 0x0044FBF0); 2 (TrafficSplineTarget) calls 0x0044FC70; default calls 0x0044FB50. |
| 120 | `0x00450210` | `0x050210` | 336 | `__thiscall` | `AIRoute` | `AIRoute_InsertNode` | `dsf_AIRoute` | Allocates an AIRouteNode (ClassFactory 0x18), initializes it (0x004531C0), builds junction transitions (0x004537C0) to neighboring nodes, appends or inserts at insert_idx (0x00450690), optionally calls AIRoute_RebuildMetadata (0x0044FE30), and marks CRC dirty. |
| 121 | `0x00450360` | `0x050360` | 139 | `__thiscall` | `AIRoute` | `AIRoute_PopFrontNode` | `dsf_AIRoute` | Removes and destroys node[0], shifts remaining node pointers down, calls AIRoute_RebuildMetadata (0x0044FE30), marks hash dirty, and clears +0x230 if route becomes empty. |
| 122 | `0x004503F0` | `0x0503F0` | 138 | `__thiscall` | `AIRoute` | `AIRoute_PopBackNode` | `dsf_AIRoute` | Removes and destroys the last node, clears the new tail node's outgoing transition (0x004537C0(NULL)), calls AIRoute_RebuildMetadata (0x0044FE30), marks hash dirty, and clears +0x230. |
| 123 | `0x00450480` | `0x050480` | 71 | `__thiscall` | `AIRoute` | `AIRoute_SampleClosestSimple` | `dsf_AIRoute` | Thin wrapper around AIRoute_SampleClosestWithWidths (0x0044FDC0) discarding road widths. |
| 124 | `0x004504D0` | `0x0504D0` | 74 | `__thiscall` | `AIRoute` | `AIRoute_PushBackNode` | `dsf_AIRoute` | Appends a road node at the back of the route by calling AIRoute_InsertNode (0x00450210) with insert_idx=-1. |
| 125 | `0x00450520` | `0x050520` | 150 | `__thiscall` | `AIRoute` | `AIRoute_ExtendTowardTarget` | `dsf_AIRoute` | Picks one continuation road from the route's tail node using AIRoute_PickNextRoadForTarget (0x00450140) and appends it via AIRoute_InsertNode (0x00450210). |
| 126 | `0x004505C0` | `0x0505C0` | 120 | `__thiscall` | `AIRoute` | `AIRoute_AppendRoute` | `dsf_AIRoute` | Appends every node from another dsf_AIRoute onto this route via AIRoute_InsertNode (0x00450210) and marks route CRC hash dirty. |
| 127 | `0x00450640` | `0x050640` | 75 | `__cdecl` | `AIUtilities` | `AIRoute_EnsureCrc32TableInit` | — | Lazy-initializes g_AIRouteCrc32Table (0x00FEA160 via 0x0044CC90 guarded by _DAT_00FEA560 & 1) and loops count times (optimized-out CRC or stub helper called from 0x0076C0B0/0x0065A4E0). |
| 128 | `0x00450690` | `0x050690` | 117 | `__thiscall` | `AIRoute` | `AIRoute_VectorInsertNodePtr` | `dsf_AIRoute` | Fixed-capacity vector insertion helper for the inline AIRouteNode* array at +0x000 (count at +0x200): shifts elements right from insert_pos and writes *node_ptr. |
| 129 | `0x00450710` | `0x050710` | 62 | `__cdecl` | `AIRoute` | `AIRoadConnArray_FindByRoadAndDir` | — | Linearly scans 16-byte road connection records (returned by 0x0047BE80) for an entry matching road_id (0x00412180) and direction (*(int*)(entry+8) == dir). |
| 130 | `0x00450750` | `0x050750` | 75 | `__cdecl` | `AIRoute` | `AIRouteNodeArray_FindByRoad` | `dsf_AIRoute` | Linearly scans AIRouteNode* array for a node matching road_id (using 0x00412180 if exact-side byte != 0, else 0x0047EA80 ignoring carriageway side). |
| 131 | `0x004507A0` | `0x0507A0` | 117 | `__cdecl` | `AIRoute` | `AIRouteNodeArray_FindByRoadAndDir` | `dsf_AIRoute` | Linearly scans AIRouteNode* array for a node matching both road_id (0x00412180/0x0047EA80) and travel direction ((node->flags & 1) == dir). |
| 132 | `0x00450820` | `0x050820` | 483 | `__cdecl` | `AIMath` | `Segment_ClosestPoint` | — | Projects query_pt onto line segment [seg_a, seg_b], clamps t to [0,1] via 0x00419A00, splats t into out_t_vec4, and writes closest point to out_closest. |
| 133 | `0x00450A40` | `0x050A40` | 506 | `__cdecl` | `AIRoute` | `AIRouteTransition_IsNeeded` | `dsf_AIRouteTransition` | Decides whether a junction transition polyline should be generated between road_from and road_to based on road flag bit 6 (+0x2A), endpoint proximity (<0.05m), heading dot product, and lateral offset alignment (<=0.97). |
| 134 | `0x00450C50` | `0x050C50` | 918 | `__thiscall` | `AIRoute` | `AIRouteTransition_SampleFrame` | `dsf_AIRouteTransition` | Samples an orthonormal 4x4 frame along an AIRouteTransition at arc-length dist: uses SLERP/matrix interpolation (0x00BA86E0) for 1-segment straight transitions, or walks up to 5 polyline segments (+0x00..+0x4F) starting at start_pos (+0x54) and builds tangent frame via 0x00BA8240. |
| 135 | `0x00450FF0` | `0x050FF0` | 343 | `__thiscall` | `AIRoute` | `AIRouteTransition_UpdateCornerSpeed` | `dsf_AIRouteTransition` | Computes max cornering speed between mat_from and mat_to via AICornerSpeed_Compute (0x0045E760) and stores it in cm/s as uint16_t at +0x6C. |
| 136 | `0x00451150` | `0x051150` | 1145 | `__thiscall` | `AIRoute` | `AIRouteTransition_BuildPolyline` | `dsf_AIRouteTransition` | Builds junction transition geometry (size 0x70): encodes start/end widths in cm (+0x64..+0x6A), sets default speed 7000 cm/s (+0x6C); when curved_bezier!=0 solves tangent handle length (0x0045C5A0) and samples 5 cubic Bezier delta segments (0x0042A2A0, t=0.2..1.0), else emits 1 straight delta segment. |
| 137 | `0x004515E0` | `0x0515E0` | 2023 | `__thiscall` | `AIRoute` | `AIRouteTransition_ProjectPoint` | `dsf_AIRouteTransition` | Projects a 3D world position onto the 1..5 polyline segments of an AIRouteTransition (0x00450820), outputting arc-length distance, signed lateral offset, interpolated left/right road widths, clamped squared distance to road surface, and speed limit (+0x6C * 0.01f). |
| 138 | `0x00451DD0` | `0x051DD0` | 1582 | `__thiscall` | `AIRoute` | `AIRouteTransition_IntersectsSegmentXZ` | `dsf_AIRouteTransition` | Tests whether a 2D XZ line segment [seg_a, seg_b] intersects any of the 1..5 polyline segments of the AIRouteTransition using parallel-check 0x00419DD0 and Segment2D_IntersectXZ (0x0045CD00). |
| 139 | `0x00452410` | `0x052410` | 101 | `__thiscall` | `AIRoute` | `AIRouteTransition_Ctor` | `dsf_AIRouteTransition` | Constructs 0x70-byte AIRouteTransition (ClassFactory 0x19): zeroes segment_count (+0x50), start_pos (+0x54..+0x60 w=1.0), widths (+0x64..+0x6A), and speed_limit (+0x6C). |
| 140 | `0x00452480` | `0x052480` | 8 | `__thiscall` | `AIRoute` | `AIRouteTransition_Reset` | `dsf_AIRouteTransition` | Clears AIRouteTransition segment_count (+0x50 = 0). |
| 141 | `0x004524C0` | `0x0524C0` | 97 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_Init` | `dsf_AStarRoadCostEvaluator` | Configures the A* road-graph edge-cost evaluator with road graph (+0x1F4), dynamic cost context (+0x1F8), route request (+0x1FC), penalty weights (+0x1E8/+0x1EC/+0x1F0), forbidden road ID (+0x200), and prefer_straight flag (+0x204). |
| 142 | `0x00452530` | `0x052530` | 21 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_ClearContext` | `dsf_AStarRoadCostEvaluator` | Nulls graph_data (+0x1F4), dynamic_cost_ctx (+0x1F8), and route_req (+0x1FC) pointers. |
| 143 | `0x00452590` | `0x052590` | 135 | `__cdecl` | `HighLevelAIRoute` | `AStarEndpoint_HeuristicDist2D` | — | Computes 2D Euclidean distance sqrt((x2-x1)^2 + (z2-z1)^2) between two packed RouteSearchEndpoint XZ coordinates via SIMD sqrt (0x0040F6C0). |
| 144 | `0x00452620` | `0x052620` | 65 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_Dtor` | `dsf_AStarRoadCostEvaluator` | Clears context pointers (+0x1F4..+0x1FC) and runs trivial element cleanup (0x004560D0) over goal entries (+0x000, stride 0x30, count +0x1E0). |
| 145 | `0x00452670` | `0x052670` | 24 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_ResetGoals` | `dsf_AStarRoadCostEvaluator` | Clears goal entries via 0x00453090 and resets allow_dynamic_bypass (+0x202) and allow_forbidden_road (+0x203) flags to 0. |
| 146 | `0x00452690` | `0x052690` | 266 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_CollectDeadEndCluster` | `dsf_AStarRoadCostEvaluator` | Checks if all neighbors at end_idx of graph_road are flagged alley/offroad (bits 0 or 4 of +0x1E); if so, appends up to 20 unique neighbor edge pointers into the local BFS queue. |
| 147 | `0x004527B0` | `0x0527B0` | 88 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_IsGoalAlleyExempt` | `dsf_AStarRoadCostEvaluator` | Checks whether ep->road_id (+0x08) belongs to any goal entry's precomputed connected alley/dead-end cluster (stride 0x30, cluster IDs at +0x18, count +0x2C), exempting it from the 1000*offroad_penalty. |
| 148 | `0x00452810` | `0x052810` | 452 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_EvaluateEdgeCost` | `dsf_AStarRoadCostEvaluator` | Computes A* g-cost delta from from_ep to to_ep: road traversal length + wrong-way/side-mismatch penalty (+250) + offroad/alley penalty (1000*+0x1E8 unless goal-exempt) + avoided-road list penalty (1000*+0x1F0) + non-straight turn penalty (+200 if +0x204) + road-width mismatch penalty (up to +100). |
| 149 | `0x004529E0` | `0x0529E0` | 75 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_Ctor` | `dsf_AStarRoadCostEvaluator` | Constructs AStarRoadCostEvaluator: zeroes goal count (+0x1E0), penalties (+0x1E8/+0x1EC), pointers (+0x1F4..+0x1FC), forbidden_road (+0x200), and flags (+0x202..+0x204). |
| 150 | `0x00452A30` | `0x052A30` | 340 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_BuildGoalAlleyCluster` | `dsf_AStarRoadCostEvaluator` | Performs bounded BFS (up to 10 road IDs stored in goal_entry+0x18, count +0x2C) from an alley/offroad goal road via 0x00452690 so the vehicle can enter the goal's alley network without penalty. |
| 151 | `0x00452B90` | `0x052B90` | 215 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_AddGoal` | `dsf_AStarRoadCostEvaluator` | Registers a goal endpoint in the evaluator (+0x000, stride 0x30, count +0x1E0): builds alley cluster if bit 0 of road flags is set (0x00452A30), sets dynamic-bypass (+0x202) if goal is outside allowed region (0x00494F10), and sets forbidden-road override (+0x203) if goal is on forbidden_road (+0x200). |
| 152 | `0x00452C70` | `0x052C70` | 190 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_EmitSuccessor` | `dsf_AStarRoadCostEvaluator` | Constructs successor RouteSearchEndpoint at road start/end position (0x0056CF70 / 0x00452FC0), computes cumulative g = parent_g + EvaluateEdgeCost (0x00452810), and appends to search's successor scratch list (0x00453140). |
| 153 | `0x00452D30` | `0x052D30` | 649 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_ExpandNode` | `dsf_AStarRoadCostEvaluator` | Expands all valid outgoing graph edges from cur_ep (including U-turn on same segment if not one-way/restricted, identifying straightest exit angle when prefer_straight +0x204 is set, skipping forbidden road unless +0x203, and filtering by dynamic region 0x00494F10) via EmitSuccessor (0x00452C70). |
| 154 | `0x00452FC0` | `0x052FC0` | 112 | `__thiscall` | `HighLevelAIRoute` | `GraphRoad_GetEndPosVec4` | — | Packs high-level road graph node's end XZ position (*(float*)(this+0x08), 0.0f, *(float*)(this+0x0C), 1.0f) into out_vec4. |
| 155 | `0x00453030` | `0x053030` | 87 | `__thiscall` | `HighLevelAIRoute` | `AStarNodePool_AllocNode` | `dsf_AStarNodePool` | Allocates a 0x38-byte intrusive doubly-linked node (payload 0x30 bytes at +0x08) from the fixed pool/free-list (1121 max nodes, sentinel at +0xF548) and links it at tail. |
| 156 | `0x00453090` | `0x053090` | 60 | `__thiscall` | `HighLevelAIRoute` | `AStarRoadCostEvaluator_ClearGoalArray` | `dsf_AStarRoadCostEvaluator` | Runs trivial cleanup (0x004560D0) over goal entries (+0x000, stride 0x30) and resets goal count (+0x1E0 = 0). |
| 157 | `0x004530D0` | `0x0530D0` | 112 | `__thiscall` | `HighLevelAIRoute` | `AStarRouteSearch_AllocSearchNode` | `dsf_AStarRouteSearch` | Checks pool capacity (< 0x461 = 1121 nodes at *(pool+0x08)), allocates a zeroed A* search node via AStarNodePool_AllocNode (0x00453030), and returns payload pointer (node+0x08) or NULL if exhausted. |
| 158 | `0x00453140` | `0x053140` | 117 | `__thiscall` | `HighLevelAIRoute` | `AStarRouteSearch_PushSuccessor` | `dsf_AStarRouteSearch` | Appends a successor node (up to 11 per expansion at +0x1138, count +0x1164) allocated via 0x004530D0 with endpoint payload (+0x18..+0x2F) and g_cost (+0x08); returns 0 if pool exhausted. |
| 159 | `0x004531C0` | `0x0531C0` | 69 | `__thiscall` | `AIRoute` | `AIRouteNode_Init` | `dsf_AIRouteNode` | Initializes AIRouteNode: stores road_id (+0x18), builds flags (+0x1A: bit 0=is_reverse \| extra_flags \| optional 0x4000), and zeroes +0x00 and +0x08. |
| 160 | `0x00453220` | `0x053220` | 44 | `__thiscall` | `AIRoute` | `AIRouteNode_Ctor` | `dsf_AIRouteNode` | Constructs 0x1C-byte AIRouteNode (ClassFactory 0x18): zeroes +0x00..+0x10, sets route_index (+0x14 = -1), initializes invalid road_id (+0x18 via 0x0047E2B0), and zeroes flags (+0x1A). |
| 161 | `0x00453250` | `0x053250` | 910 | `__thiscall` | `AIRoute` | `AIRouteNode_SampleFrame` | `dsf_AIRouteNode` | Evaluates 4x4 road frame and left/right half-widths along a route node at local_dist (flipping distance, right/forward vectors, and left/right widths when reverse bit 0 of +0x1A is set), shifting lateral position by lane_offset * road_width. |
| 162 | `0x004535E0` | `0x0535E0` | 298 | `__thiscall` | `AIRoute` | `AIRouteNode_BuildOffsetTransition` | `dsf_AIRouteNode` | Builds a temporary lane-offset AIRouteTransition between this node's exit and next_node's entry using AIRouteNode_SampleFrame (0x00453250), connectivity test 0x0047F780, and AIRouteTransition_BuildPolyline (0x00451150). |
| 163 | `0x00453710` | `0x053710` | 69 | `__thiscall` | `AIRoute` | `AIRouteNode_SampleFrameSimple` | `dsf_AIRouteNode` | Thin wrapper around AIRouteNode_SampleFrame (0x00453250) discarding left/right width outputs. |
| 164 | `0x00453760` | `0x053760` | 91 | `__thiscall` | `AIRoute` | `AIRouteNode_Destroy` | `dsf_AIRouteNode` | Releases owned AIRouteTransition (+0x10) via ClassFactory_ClassOf (0x5B -> GameAllocator_Free, else ClassFactory_FreeObject), clears flags (+0x1A=0), and resets route_index (+0x14=-1). |
| 165 | `0x004537C0` | `0x0537C0` | 831 | `__thiscall` | `AIRoute` | `AIRouteNode_LinkTransitionTo` | `dsf_AIRouteNode` | Destroys any existing transition (+0x10); if next_node != NULL and AIRouteTransition_IsNeeded (0x00450A40) returns true, allocates a new AIRouteTransition (ClassFactory 0x19) and builds its straight or Bezier polyline via 0x00451150. |
| 166 | `0x00453B00` | `0x053B00` | 5 | `__thiscall` | `AIRoute` | `thunk_AIRouteNode_Destroy` | `dsf_AIRouteNode` | 5-byte jump thunk to AIRouteNode_Destroy (0x00453760). |
| 167 | `0x00453B10` | `0x053B10` | 59 | `__thiscall` | `AIRoute` | `AIRouteNode_CloneTransition` | `dsf_AIRouteNode` | Allocates a new AIRouteTransition (ClassFactory 0x19), stores it at +0x10, and deep-copies src_trans via AIRouteTransition_Copy (0x00453BA0). |
| 168 | `0x00453BA0` | `0x053BA0` | 121 | `__thiscall` | `AIRoute` | `AIRouteTransition_Copy` | `dsf_AIRouteTransition` | Deep-copies segment vectors (+0x00..+0x4F), segment_count (+0x50), start_pos (+0x54..+0x60), widths (+0x64..+0x6A), and speed_limit (+0x6C). |
| 169 | `0x00453C20` | `0x053C20` | 55 | `__cdecl` | `AIUtilities` | `Qpc_TicksToSeconds` | — | Converts QPC tick delta to seconds using lazily cached QueryPerformanceFrequency float (_g_QpcFreqFloat guarded by _g_QpcFreqInitGuard). |
| 170 | `0x00453C60` | `0x053C60` | 33 | `__cdecl` | `AIUtilities` | `Qpc_ReadCounter` | — | Reads 64-bit QueryPerformanceCounter into out_ticks64[0..1]. |
| 171 | `0x00453C90` | `0x053C90` | 50 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_BindContext` | `dsf_HighLevelAIRoute` | Binds shared A* workspace (+0x260), owner controller (+0x254), completion callback (+0x258), optional splice route (+0x25C), and sets active flag (+0x240=1). |
| 172 | `0x00453CD0` | `0x053CD0` | 404 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_Ctor` | `dsf_HighLevelAIRoute` | Constructs HighLevelAIRoute (ClassFactory 0x1F): resets search request arrays (0x00455EC0), sets flags (+0x240..+0x243), request_id (+0x250=-1), state (+0x264=0 Initialised), and initializes embedded 0xD4-byte default AIDrivingParams (+0x268) via AIDrivingParams_Init (0x00416AD0). |
| 173 | `0x00453E70` | `0x053E70` | 465 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_AddStartEndpoint` | `dsf_HighLevelAIRoute` | Computes initial g-cost penalty for a candidate start direction (speed-proportional turnaround cost up to 20.0 or 10000.0 if no-uturn flag controller+0xCF2, plus wrong-way penalty 1000*controller+0xCE8 via 0x0040FF30), samples road position (0x0047E4C0), and appends a 0x18-byte RouteSearchEndpoint into dst_req+0x38 (count +0x128). |
| 174 | `0x00454050` | `0x054050` | 431 | `__cdecl` | `HighLevelAIRoute` | `HighLevelAIRoute_BuildEndpointFromTarget` | `dsf_HighLevelAIRoute` | Builds a 0x18-byte RouteSearchEndpoint for an abstract IATarget* by querying road_id (vt+0x1C), dist (vt+0x20), and reverse flag (vt+0x44); if target is at road endpoint, advances to the next road via AIRoute_PickNextRoadForTarget (0x00450140). |
| 175 | `0x00454200` | `0x054200` | 214 | `__cdecl` | `HighLevelAIRoute` | `HighLevelAIRoute_BuildEndpointFromPos` | `dsf_HighLevelAIRoute` | Projects world_pos onto the nearest road segment (0x00458490), samples its world position (0x0047E4C0), and packs a 0x18-byte RouteSearchEndpoint. |
| 176 | `0x004542E0` | `0x0542E0` | 337 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_FormatDebugCsv` | `dsf_HighLevelAIRoute` | Formats diagnostic CSV row into FixedString<0x204>: prefix 'HighLevelAIRoute,', request_id (+0x250), optional owner controller ID (*(owner+0x10E0) via +0x254), and state enum (+0x264: 0=Initialised, 1=Failed, 2=Searching, 3=Search_Completed). |
| 177 | `0x00454450` | `0x054450` | 68 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_Deactivate` | `dsf_HighLevelAIRoute` | Releases optional splice route (+0x25C via 0x00415F30), nulls callback/controller/workspace pointers (+0x254..+0x260), and clears active flag (+0x240=0). |
| 178 | `0x004544A0` | `0x0544A0` | 681 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_StepState` | `dsf_HighLevelAIRoute` | Advances async A* route search (+0x264): from 0 (Initialised) copies driving cost weights from controller (+0xCE4..+0xD69) or embedded default params (+0x2A4..+0x329), submits async job LAB_0045B9C0 (-> 0x0045B730) via AsyncTaskGroup_Submit, records QPC timestamp (+0x248), and sets state=2 (Searching); from 2 waits up to 35ms (0.035s) before calling AsyncTaskGroup_Wait and setting state 3 (Search_Completed) or 1 (Failed). |
| 179 | `0x00454750` | `0x054750` | 384 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_BuildResultRoute` | `dsf_HighLevelAIRoute` | Constructs (ClassFactory 0x1A) or reuses (+0x25C) a dsf_AIRoute and populates it with AIRouteNode entries converted from the async A* search result array (workspace+0xF560, count workspace+0x10160) via AIRoute_InsertNode (0x00450210). |
| 180 | `0x004548E0` | `0x0548E0` | 323 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_AddStartEndpointsAtJunction` | `dsf_HighLevelAIRoute` | Adds start endpoint on road_id at its junction end plus all connected roads at that junction (queried via 0x0047BE80) using HighLevelAIRoute_AddStartEndpoint (0x00453E70). |
| 181 | `0x00454A30` | `0x054A30` | 222 | `__cdecl` | `HighLevelAIRoute` | `HighLevelAIRoute_AddGoalEndpointBothDirs` | `dsf_HighLevelAIRoute` | Appends ep to dst_req's goal array (+0x130, count +0x220); always appends a second entry, flipping direction bit 16 and reversing distance along the road if flip_second_dir != 0. |
| 182 | `0x00454B10` | `0x054B10` | 226 | `__cdecl` | `HighLevelAIRoute` | `HighLevelAIRoute_AddGoalEndpoint` | `dsf_HighLevelAIRoute` | Appends ep to dst_req's goal array (+0x130, count +0x220); if also_add_reverse != 0, flips direction bit 16, reverses road distance, and appends a second goal entry. |
| 183 | `0x00454C00` | `0x054C00` | 74 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_Dtor` | `dsf_HighLevelAIRoute` | Deactivates request (identical to 0x00454450) and clears embedded start/goal/avoid endpoint arrays via 0x00455E50. |
| 184 | `0x00454C50` | `0x054C50` | 305 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_SetupToPosition` | `dsf_HighLevelAIRoute` | Configures route request from owner controller's current vehicle road (0x0047B1C0 -> 0x00453E70/0x004548E0) to world position target_pos (0x00454200 -> 0x00454B10 bidirectional). |
| 185 | `0x00454D90` | `0x054D90` | 349 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_SetupExtendToRoad` | `dsf_HighLevelAIRoute` | Configures route request (goal type 7) starting from the tail node of controller->current_route (+0xB80) and terminating at goal_road_id/goal_dir; clears flag +0x243. |
| 186 | `0x00454EF0` | `0x054EF0` | 1525 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_SetupSpliceOntoRoad` | `dsf_HighLevelAIRoute` | Configures route request from controller's vehicle to a specific road segment/distance on a predefined route (called by 0x00459650), expanding both carriageway sides when road_id has ambiguous side bits 0x8000 on a divided road (0x0047EA00). |
| 187 | `0x004554F0` | `0x0554F0` | 613 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_SetupBetweenRoadIndices` | `dsf_HighLevelAIRoute` | Configures route request directly between two raw road indices resolved via 0x00905D90/0x0047E340, adding both forward and turnaround start candidates and bidirectional goal candidates. |
| 188 | `0x00455760` | `0x055760` | 65 | `__cdecl` | `HighLevelAIRoute` | `HighLevelAIRoute_AppendGoalFromTarget` | `dsf_HighLevelAIRoute` | Builds goal endpoint from IATarget* (0x00454050) and appends it to dst_req via 0x00454A30. |
| 189 | `0x004557B0` | `0x0557B0` | 63 | `__cdecl` | `HighLevelAIRoute` | `HighLevelAIRoute_AppendGoalFromPos` | `dsf_HighLevelAIRoute` | Builds goal endpoint from world_pos (0x00454200) and appends bidirectional goals to dst_req via 0x00454A30. |
| 190 | `0x004557F0` | `0x0557F0` | 175 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_SetupRoadToTarget` | `dsf_HighLevelAIRoute` | Optionally copies 0xD4-byte AIDrivingParams into +0x268, adds both forward/reverse starts on start_road at start_dist, and adds target_iface as goal. |
| 191 | `0x004558A0` | `0x0558A0` | 220 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_SetupPosToTarget` | `dsf_HighLevelAIRoute` | Optionally copies AIDrivingParams into +0x268, snaps start_pos to road (0x00458490), adds forward/reverse starts, and sets target_iface as goal (used by Zap EnterLevel0 0x004594E0). |
| 192 | `0x00455980` | `0x055980` | 320 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_SetupVehicleToTarget` | `dsf_HighLevelAIRoute` | Optionally copies AIDrivingParams into +0x268, queries start_gv's road (0x0047B1C0 -> 0x00453E70/0x004548E0), and sets target_iface as goal (used by Zap EnterLevel0 0x00459560). |
| 193 | `0x00455AC0` | `0x055AC0` | 218 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_SetupPosToPos` | `dsf_HighLevelAIRoute` | Optionally copies AIDrivingParams into +0x268, snaps start_pos and goal_pos to nearest roads (0x00458490 / 0x00454200), and populates bidirectional start/goal endpoints (used by Zap EnterLevel0 0x004595E0). |
| 194 | `0x00455BA0` | `0x055BA0` | 76 | `__cdecl` | `HighLevelAIRoute` | `HighLevelAIRoute_AppendTargetGoalBidirectional` | `dsf_HighLevelAIRoute` | Queries 0x008CE490, builds goal endpoint from target_iface (0x00454050), and appends bidirectional goal via 0x00454A30. |
| 195 | `0x00455BF0` | `0x055BF0` | 323 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_SetupControllerToTarget` | `dsf_HighLevelAIRoute` | Configures route request from owner controller's vehicle (+0x254->+0xF98) to dynamic target_iface (goal types 3 & 4), optionally allowing reverse start direction. |
| 196 | `0x00455D40` | `0x055D40` | 65 | `__thiscall` | `HighLevelAIRoute` | `RouteSearchEndpointArray_PushBack` | — | Appends a 0x18-byte RouteSearchEndpoint to a fixed inline array (max 10 entries, count at +0xF0). |
| 197 | `0x00455DC0` | `0x055DC0` | 80 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_HasDynamicRoadRegionFilter` | — | Returns 1 iff this+0xA84 != 0 and Engine scene-model/region provider slots 0x1D0 and 0x1D4 contain active region data (passed as filter flag into async A* worker 0x0045B730). |
| 198 | `0x00455E10` | `0x055E10` | 53 | `__thiscall` | `HighLevelAIRoute` | `RouteSearchEndpointArray_Clear` | — | Runs trivial element cleanup (0x004560D0) over a 0x18-stride RouteSearchEndpoint array and resets count (+0xF0 = 0). |
| 199 | `0x00455E50` | `0x055E50` | 101 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_ClearEndpointArrays` | `dsf_HighLevelAIRoute` | Clears avoided-road count (+0x34=0), start endpoint array (+0x38), and goal endpoint array (+0x130). |
| 200 | `0x00455EC0` | `0x055EC0` | 62 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRoute_ResetRequestData` | `dsf_HighLevelAIRoute` | Zeroes avoided/start/goal counts (+0x34/+0x128/+0x220), cost penalties (+0x228..+0x230), forbidden_road (+0x234), and prefer_straight (+0x236). |
| 201 | `0x00455F00` | `0x055F00` | 46 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteWorkspace_AcquireTaskGroup` | `dsf_HighLevelAIRouteWorkspace` | Allocates a 4-byte handle slot via GameAllocator_Allocate and initializes an AsyncTaskGroup via AsyncTaskGroup_Acquire (0x00BC8BF0). |
| 202 | `0x00455F30` | `0x055F30` | 55 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteWorkspace_ReleaseTaskGroup` | `dsf_HighLevelAIRouteWorkspace` | Waits on pending async A* search tasks via AsyncTaskGroup_Wait (0x00BC8B20), destroys the task group (0x00BC8850), frees the handle, and nulls *this_ws. |
| 203 | `0x00455F70` | `0x055F70` | 29 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteWorkspace_Ctor` | `dsf_HighLevelAIRouteWorkspace` | Zeroes AsyncTaskGroup pointer (*this_ws = 0) and output endpoint array count (+0x10160 = 0). |
| 204 | `0x00455F90` | `0x055F90` | 97 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteWorkspace_Dtor` | `dsf_HighLevelAIRouteWorkspace` | Waits on and releases AsyncTaskGroup (*this_ws) and runs trivial cleanup (0x004560D0) over output endpoints (+0xF560, count +0x10160). |
| 205 | `0x00456000` | `0x056000` | 23 | `__thiscall` | `HighLevelAIRoute` | `RouteSearchEndpoint_Ctor` | `dsf_RouteSearchEndpoint` | Zeroes packed road_id/dir/side (+0x08), road_dist (+0x0C), and extra_cost (+0x10). |
| 206 | `0x00456020` | `0x056020` | 74 | `__thiscall` | `HighLevelAIRoute` | `RouteSearchEndpoint_DominatesOrMatches` | `dsf_RouteSearchEndpoint` | Returns 1 iff this and other share the same road index (low 16 bits of +0x08), direction bit (0x10000), and carriageway side bits (0xC0000), and this->dist (+0x0C) <= other->dist. |
| 207 | `0x00456070` | `0x056070` | 74 | `__thiscall` | `HighLevelAIRoute` | `RouteSearchEndpoint_MatchesGoal` | `dsf_RouteSearchEndpoint` | Goal-check predicate (identical logic to 0x00456020, used in AStarRouteSearch_CheckGoalReached 0x0045A2A0): matches road index, direction, side bits, and this->dist <= goal->dist. |
| 208 | `0x004560D0` | `0x0560D0` | 1 | `__cdecl` | `HighLevelAIRoute` | `RouteSearchEndpoint_DtorNoOp` | `dsf_RouteSearchEndpoint` | 1-byte trivial empty destructor (ret) for POD-like RouteSearchEndpoint/goal entries (24 call sites). |
| 209 | `0x004560E0` | `0x0560E0` | 98 | `__thiscall` | `HighLevelAIRoute` | `RouteSearchEndpoint_Set` | `dsf_RouteSearchEndpoint` | Packs a 0x18-byte RouteSearchEndpoint: xz coords (+0x00=x, +0x04=z), bitfield (+0x08 = road_idx \| (dir<<16) \| (side<<18)), road_dist (+0x0C), extra_cost (+0x10). |
| 210 | `0x00456150` | `0x056150` | 33 | `__thiscall` | `AIRoute` | `AIRoute_GetAnchorIter` | `dsf_AIRoute` | Copies cached 3-dword anchor iterator (this+0x214..+0x21C) into out_iter. |
| 211 | `0x00456180` | `0x056180` | 23 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_InitAsync` | `dsf_HighLevelAIRouteManager` | Acquires the workspace AsyncTaskGroup (0x00455F00) and sets async_initialized (+0x101F8 = 1). |
| 212 | `0x004561A0` | `0x0561A0` | 41 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_ShutdownAsync` | `dsf_HighLevelAIRouteManager` | If async_initialized (+0x101F8) != 0, releases AsyncTaskGroup (0x00455F30), calls vtable+0x08 Clear, and clears +0x101F8. |
| 213 | `0x004561D0` | `0x0561D0` | 109 | `__cdecl` | `AIRoadGraph` | `AIRoadConnArray_PickStraightest` | — | Scans 16-byte connection candidates (count at +0xA0) for minimum \|turn_angle\| (*(float*)(entry+0x04)); if smallest \|angle\| > 0.6 rad returns the last entry as fallback. |
| 214 | `0x00456240` | `0x056240` | 1548 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_TestRayCrossesRoadGate` | — | Constructs the road width gate segment at end_idx of road_id (0x0047E3A0/0x0047E6D0) and tests XZ ray-segment intersection via 0x0045CD70, updating out_road_id/out_end_idx when closer to center (0.5). |
| 215 | `0x00456850` | `0x056850` | 491 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_PickBestPredictedConnection` | — | Queries outgoing connections of cur_road (0x0047BE80) and picks the candidate appearing furthest along the tracked vehicle's predicted road array (pred+0x980, count +0x9E0). |
| 216 | `0x00456A40` | `0x056A40` | 400 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_FindBestRoadAndDirection` | — | Snaps world_pos to nearest road (0x0047B250), chooses travel direction matching heading_dir; if at a junction endpoint, evaluates connected roads via 0x0045E570 and 0x0045F940 to pick the best-aligned road. |
| 217 | `0x00456BD0` | `0x056BD0` | 4523 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_FilterCandidateConnections` | — | Massive 4523-byte road-continuation filter: eliminates illegal turns, one-way/side-bit violations, highway/alley restrictions (road+0x2A flags via 0x00459CD0/0x00459D50/0x00459D90), already-visited route segments (0x0044F610), and avoided road lists; falls back to copying all candidates via 0x00459DD0 if none pass. |
| 218 | `0x00457D80` | `0x057D80` | 323 | `__cdecl` | `AIRoadGraph` | `AIRoute_DfsEscapeToAllowedRoad` | `dsf_AIRoute` | Iterative-deepening DFS (up to max_depth) extending route along non-repeating outgoing connections (0x0047BE80) until reaching a road passing 0x0047F890 (valid/unlocked city zone road), backtracking via AIRoute_PopBackNode (0x004503F0). |
| 219 | `0x00457ED0` | `0x057ED0` | 278 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_FindCrossedConnection` | — | Tests ray (origin, dir) against cur_road's gate and all connected roads at end_idx (0x0047BE80) via AIRoadGraph_TestRayCrossesRoadGate (0x00456240). |
| 220 | `0x00457FF0` | `0x057FF0` | 647 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_SnapPointToRoad` | — | Snaps a 3D point to nearest road segment via 0x0047B250; if projected past a road endpoint, searches connected roads (0x0047BE80 + 0x0047F6D0) for a closer valid road segment. |
| 221 | `0x00458280` | `0x058280` | 498 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_SelectNextRoad` | — | Selects the next road node from cur_road/cur_dir: gathers outgoing connections (0x0047C610/0x0047BE80), filters via 0x00456BD0, and chooses by selection_mode (1=first, 2=last, 3/4=straightest via 0x004561D0, default=uniform random via AIRng_RandRangeInt 0x0045C520). |
| 222 | `0x00458490` | `0x058490` | 193 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_SnapPointWithDirection` | — | Snaps world_pos to road via 0x00457FF0 and sets *out_dir=0 if projected distance < 0.5*road_length else 1. |
| 223 | `0x00458560` | `0x058560` | 220 | `__cdecl` | `AIRoadGraph` | `AIRoute_ExtendWanderTo4Nodes` | `dsf_AIRoute` | Extends a wander route until it has at least 4 nodes by repeatedly selecting continuations via AIRoadGraph_SelectNextRoad (0x00458280) and appending via 0x004504D0. |
| 224 | `0x00458650` | `0x058650` | 492 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_CheckForwardReverseContinuations` | — | Checks whether a controller (when +0xCF0 != 0 and zone active via 0x007CEA80) has valid forward and/or reverse road continuations from its current vehicle road via 0x00458280. |
| 225 | `0x00458840` | `0x058840` | 116 | `__cdecl` | `AIRoadGraph` | `AIRoute_CreateEscapeRoute` | `dsf_AIRoute` | Allocates a new dsf_AIRoute (ClassFactory 0x1A) starting at start_road/start_dir and runs iterative-deepening DFS (depth 1..10 via 0x00457D80) to escape back onto an allowed city road. |
| 226 | `0x004588C0` | `0x0588C0` | 338 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_AdvanceAcrossJunction` | — | Checks if distance along cur_road has crossed past 0 or road_length; if so, raycasts across connected road gates (0x00457ED0) and returns the entered road, direction, and clamped distance. |
| 227 | `0x00458A20` | `0x058A20` | 55 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_Ctor` | `dsf_HighLevelAIRouteManager` | Constructs HighLevelAIRouteManager: installs derived vtable 0x00DD78B8, zeroes request count/next_id/cursor (+0x68/+0x6C/+0x70), initializes workspace (0x00455F70), and zeroes trailing state (+0x101F0..+0x101F8). |
| 228 | `0x00458A60` | `0x058A60` | 70 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_Dtor` | `dsf_HighLevelAIRouteManager` | Destroys HighLevelAIRouteManager: sets vtable 0x00DD78B8, shuts down async task group if active (0x00455F30), destroys workspace (0x00455F90), reverts to base vtable 0x00DD7894, and clears requests (0x00459E90). |
| 229 | `0x00458AB0` | `0x058AB0` | 222 | `__cdecl` | `AIRoadGraph` | `AIRoute_AppendWanderNode` | `dsf_AIRoute` | Selects one next road from route's tail node using controller's driving flags (+0xCE4, +0xCF0) via 0x00458280, appends it via 0x004504D0, and optionally sets route+0x230 = 1. |
| 230 | `0x00458BD0` | `0x058BD0` | 273 | `__cdecl` | `AIRoadGraph` | `AIRoute_AdvanceWanderWindow` | `dsf_AIRoute` | Maintains a sliding 4-node wander window: if count==4 appends one new road (0x00458280) and pops front (0x00450360); if dead-ended, resets route to node[1] and rebuilds 4 nodes via 0x00458560. |
| 231 | `0x00458E60` | `0x058E60` | 390 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_AdvanceTargetAcrossJunction` | — | Extracts velocity (vt+0x30) or forward vector/position (vt+0x18) from target_iface and delegates junction crossing to AIRoadGraph_AdvanceAcrossJunction (0x004588C0). |
| 232 | `0x00458FF0` | `0x058FF0` | 89 | `__cdecl` | `AIRoadGraph` | `AIRoute_OnPassedFrontNode` | `dsf_AIRoute` | Called when AI passes node 0 (0x004136B0): for wander goals (goal->type +0x94 == 0) advances the 4-node sliding window (0x00458BD0); for all other goals simply pops front node (0x00450360). |
| 233 | `0x00459050` | `0x059050` | 131 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_AdvanceTargetPairAcrossJunction` | — | Queries road_id (vt+0x1C), dist (vt+0x20), lat (vt+0x24), and reverse flag (vt+0x44) from target interfaces and calls AIRoadGraph_AdvanceTargetAcrossJunction (0x00458E60). |
| 234 | `0x004590E0` | `0x0590E0` | 163 | `__cdecl` | `AIRoadGraph` | `AIRoute_CreateWanderRoute` | `dsf_AIRoute` | Allocates a new dsf_AIRoute (ClassFactory 0x1A), pushes start_road/start_dir, and extends to 4 nodes via 0x00458560; retries with reversed start_dir if initial direction dead-ends. |
| 235 | `0x00459190` | `0x059190` | 588 | `__cdecl` | `HighLevelAIRoute` | `HighLevelAIRouteManager_BuildImmediateWander` | `dsf_HighLevelAIRouteManager` | Handles goal type 0 (Wander) synchronously: snaps vehicle to road (0x00456A40), checks forward/reverse validity (0x00458650), builds either a wander route (0x004590E0) or shorter escape route (0x00458840 + 0x00458560), invokes callback vt+0x04, and notifies controller (0x00413C70). |
| 236 | `0x004594E0` | `0x0594E0` | 115 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_RequestPosToGoal` | `dsf_HighLevelAIRouteManager` | Queues an async HighLevelAIRoute (ClassFactory 0x1F) from start_pos to goal->target_iface (+0x7C) via 0x004558A0; called by ZapTransitionTask_EnterLevel0_Init (0x007C8870). |
| 237 | `0x00459560` | `0x059560` | 115 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_RequestVehicleToGoal` | `dsf_HighLevelAIRouteManager` | Queues an async HighLevelAIRoute (ClassFactory 0x1F) from start_gv to goal->target_iface (+0x7C) via 0x00455980; called by ZapTransitionTask_EnterLevel0_Init (0x007C8870). |
| 238 | `0x004595E0` | `0x0595E0` | 107 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_RequestPosToPos` | `dsf_HighLevelAIRouteManager` | Queues an async HighLevelAIRoute (ClassFactory 0x1F) between two world positions via 0x00455AC0; called by ZapTransitionTask_EnterLevel0_Init (0x007C8870) and 0x005C4910. |
| 239 | `0x00459650` | `0x059650` | 1130 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_RequestPredefinedRoute` | `dsf_HighLevelAIRouteManager` | Handles goal types 5 & 6 (Follow predefined route): clones goal->predefined_route (0x00450050); if vehicle is already on the route (0x00410D60), trims passed nodes, resolves carriageway sides (0x0044ED40), and delivers synchronously (returns -1); else queues an async HighLevelAIRoute splice (0x00454EF0). |
| 240 | `0x00459AC0` | `0x059AC0` | 514 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_RequestRoute` | `dsf_HighLevelAIRouteManager` | Main route-request dispatcher switching on goal->type (+0x94): 0=immediate wander (0x00459190), 5/6=predefined route splice (0x00459650), 3=async to dynamic target (allow reverse), 4=async to dynamic target (forward-only, +0x242=1), 7=async extend to road (0x00454D90), default (1/2)=async to world pos (0x00460200 -> 0x00454C50). |
| 241 | `0x00459CD0` | `0x059CD0` | 55 | `__thiscall` | `AIRoadGraph` | `RoadHandle_HasFlagBit1` | — | Returns bit 1 of road flags (*(uint16_t*)(g_RoadSegmentTable + (id & 0x3FFF)*0x34 + 0x2A) >> 1 & 1). |
| 242 | `0x00459D10` | `0x059D10` | 57 | `__thiscall` | `AIRoadGraph` | `RoadHandle_HasFlagBit8` | — | Returns bit 8 of road flags (*(uint16_t*)(g_RoadSegmentTable + (id & 0x3FFF)*0x34 + 0x2A) >> 8 & 1). |
| 243 | `0x00459D50` | `0x059D50` | 57 | `__thiscall` | `AIRoadGraph` | `RoadHandle_HasFlagBit10` | — | Returns bit 10 of road flags (*(uint16_t*)(g_RoadSegmentTable + (id & 0x3FFF)*0x34 + 0x2A) >> 10 & 1). |
| 244 | `0x00459D90` | `0x059D90` | 57 | `__thiscall` | `AIRoadGraph` | `RoadHandle_HasFlagBit2` | — | Returns bit 2 of road flags (*(uint16_t*)(g_RoadSegmentTable + (id & 0x3FFF)*0x34 + 0x2A) >> 2 & 1). |
| 245 | `0x00459DD0` | `0x059DD0` | 102 | `__cdecl` | `AIRoadGraph` | `AIRoadConnArray_AppendRange` | — | Copies a range of 16-byte road connection records into dst_array (+0x00, count at +0xA0) as fallback when strict filtering leaves 0 candidates. |
| 246 | `0x00459E40` | `0x059E40` | 80 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_PeekNextPending` | `dsf_HighLevelAIRouteManager` | Returns the first queued HighLevelAIRoute in +0x04..+0x04+count*4 (count at +0x68) that is not the currently active request (+0x70), or NULL. |
| 247 | `0x00459E90` | `0x059E90` | 124 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_ClearAll` | `dsf_HighLevelAIRouteManager` | Deactivates and destroys all queued HighLevelAIRoute requests (+0x04, count +0x68), freeing via GameAllocator_Free (class 0x5B) or ClassFactory_FreeObject, and resets count and active cursor (+0x70). |
| 248 | `0x0045A030` | `0x05A030` | 36 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManagerBase_ScalarDeletingDtor` | `dsf_HighLevelAIRouteManager` | Scalar deleting destructor for base vtable 0x00DD7894: clears requests (0x00459E90) and frees this if (flags & 1) != 0. |
| 249 | `0x0045A060` | `0x05A060` | 91 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_ScalarDeletingDtor` | `dsf_HighLevelAIRouteManager` | Scalar deleting destructor for derived vtable 0x00DD78B8: shuts down async group (0x00455F30), destroys workspace (0x00455F90), switches to base vtable 0x00DD7894, clears requests (0x00459E90), and frees this if (flags & 1) != 0. |
| 250 | `0x0045A0C0` | `0x05A0C0` | 284 | `__cdecl` | `AIUtilities` | `AIPlannerQueue_IntroSort` | — | MSVC STL std::_Sort (introsort on 4-byte pointer arrays shared by LowLevelAIDynamicManager, AIVehiclePredictionManager, and HighLevelAIRouteManager): uses 3-way partition (0x004430A0) with depth limit 1.5x, heapsort fallback (0x0044C1F0 + 0x0044C590), and threshold 32. |
| 251 | `0x0045A1E0` | `0x05A1E0` | 95 | `__thiscall` | `HighLevelAIRoute` | `HighLevelAIRouteManager_InsertSorted` | `dsf_HighLevelAIRouteManager` | Assigns monotonic request_id (+0x6C, wrapping -1->0) into req+0x250, appends req to +0x04 array, increments count (+0x68), and sorts queue via AIPlannerQueue_IntroSort (0x0045A0C0). |
| 252 | `0x0045A240` | `0x05A240` | 83 | `__thiscall` | `HighLevelAIRoute` | `AStarRouteSearch_ReconstructPath` | `dsf_AStarRouteSearch` | Walks parent pointers (*node) backward from goal_node to start, wiring forward child links (node+0x04) and counting nodes (+0x11B9, cap 255 -> state 4 Failed; success -> state 3 Succeeded, start_node at +0x119C). |
| 253 | `0x0045A2A0` | `0x05A2A0` | 111 | `__thiscall` | `HighLevelAIRoute` | `AStarRouteSearch_CheckGoalReached` | `dsf_AStarRouteSearch` | Scans goal node pointers (+0x1168, count +0x1190) using RouteSearchEndpoint_MatchesGoal (0x00456070); if matched, overwrites cur_ep with the exact goal endpoint and returns matching iterator. |
| 254 | `0x0045A310` | `0x05A310` | 115 | `__thiscall` | `HighLevelAIRoute` | `AStarRouteSearch_ComputeHeuristic` | `dsf_AStarRouteSearch` | Computes minimum 2D Euclidean distance (0x00452590) from ep to any registered goal endpoint (+0x1168, count +0x1190), initialized to 1e9. |
| 255 | `0x0045A390` | `0x05A390` | 113 | `__cdecl` | `HighLevelAIRoute` | `AStarRouteSearch_ClassifyEndpointRegions` | `dsf_AStarRouteSearch` | Checks bits 14..15 of graph road flags (*(uint16_t*)(road+0x1E) & 0xC000) across all endpoints in endpoint_array to determine if all endpoints lie exclusively in San Francisco mainland (0x0000) or bridge-separated island/Marin region (0x4000). |
| 256 | `0x0045A410` | `0x05A410` | 99 | `__cdecl` | `HighLevelAIRoute` | `AStarOpenHeap_SiftUp` | `dsf_AStarRouteSearch` | Min-heap sift-up ordering AStarRouteNode* by f-score (*(float*)(node + 0x10)). |
| 257 | `0x0045A480` | `0x05A480` | 108 | `__cdecl` | `HighLevelAIRoute` | `AStarOpenHeap_SiftDown` | `dsf_AStarRouteSearch` | Min-heap sift-down ordering AStarRouteNode* by f-score (+0x10), finishing via AStarOpenHeap_SiftUp (0x0045A410). |
| 258 | `0x0045A4F0` | `0x05A4F0` | 53 | `__thiscall` | `HighLevelAIRoute` | `AStarOutputArray_Clear` | `dsf_HighLevelAIRouteWorkspace` | Clears output RouteSearchEndpoint array (capacity 128, count at +0xC00). |
| 259 | `0x0045A530` | `0x05A530` | 63 | `__cdecl` | `HighLevelAIRoute` | `AStarOpenHeap_MakeHeap` | `dsf_AStarRouteSearch` | Re-heapifies the A* open-set min-heap in-place via AStarOpenHeap_SiftDown (0x0045A480) after erasing a superseded node. |
| 260 | `0x0045A580` | `0x05A580` | 1307 | `__cdecl` | `HighLevelAIRoute` | `AStarRouteSearch_SelectBridgeCrossing` | `dsf_AStarRouteSearch` | Computes centroids of start and goal endpoints, measures total distance through the two major bridge portals in graph_header (+0x00/+0x10, road IDs at +0x2C/+0x2E) with a 1.25x directional bias, and returns the chosen bridge road and the other bridge road to block. |
| 261 | `0x0045AAC0` | `0x05AAC0` | 156 | `__cdecl` | `HighLevelAIRoute` | `AStarRouteSearch_RunAndExtract` | `dsf_AStarRouteSearch` | Steps AStarRouteSearch_Step (0x0045BCE0) until state != 2 (Searching); if state == 3 (Succeeded), walks reconstructed path from start_node (+0x119C) via child links (+0x04) and appends endpoints into out_endpoint_array (count +0xC00). |
| 262 | `0x0045AB60` | `0x05AB60` | 159 | `__cdecl` | `HighLevelAIRoute` | `AStarRouteSearch_SetupSingleStage` | `dsf_AStarRouteSearch` | Resets A* search and cost evaluator, pushes all start endpoints into open-set (0x0045BA60), and registers all goal endpoints (0x00452B90 + 0x0045BB10). |
| 263 | `0x0045AC00` | `0x05AC00` | 2680 | `__cdecl` | `HighLevelAIRoute` | `AStarRouteSearch_SetupBridgeStage1` | `dsf_AStarRouteSearch` | Two-stage cross-region routing (Stage 1): picks optimal bridge via 0x0045A580, sets chosen bridge road endpoints as Stage 1 goals, and pre-inserts the alternate bridge road endpoints into the closed list (+0x4B4, count +0x1134) so A* routes cleanly across the chosen bridge. |
| 264 | `0x0045B680` | `0x05B680` | 172 | `__cdecl` | `HighLevelAIRoute` | `AStarRouteSearch_SetupBridgeStage2` | `dsf_AStarRouteSearch` | Two-stage cross-region routing (Stage 2): pops the final bridge-exit endpoint from Stage 1's output array to seed Stage 2's start open-set, and loads the original destination goal_eps. |
| 265 | `0x0045B730` | `0x05B730` | 642 | `__cdecl` | `HighLevelAIRoute` | `HighLevelAIRoute_ExecuteAsyncAStar` | `dsf_HighLevelAIRoute` | Async worker entry (called from LAB_0045B9C0): initializes stack A* search (0x11C8B) and cost evaluator (0x208B) over workspace node pool; checks start/goal regions (0x0045A390) to run either direct single-stage A* (0x0045AB60) or two-stage bridge A* (0x0045AC00 -> 0x0045B680); clears output array on failure. |
| 266 | `0x0045B9F0` | `0x05B9F0` | 97 | `__thiscall` | `HighLevelAIRoute` | `AStarRouteSearch_FreeSearchNode` | `dsf_AStarRouteSearch` | Finds node in pool's active intrusive list (pool+0xF548), unlinks it, and pushes it back onto pool's free-list. |
| 267 | `0x0045BA60` | `0x05BA60` | 165 | `__thiscall` | `HighLevelAIRoute` | `AStarRouteSearch_AddStartEndpoint` | `dsf_AStarRouteSearch` | Allocates an AStarRouteNode, sets g=ep->extra_cost (+0x08), h=1e9 (+0x0C), parent=NULL, pushes onto open min-heap (+0x000, count +0x4B0) via 0x0045A410, and records best_node (+0x11B4). |
| 268 | `0x0045BB10` | `0x05BB10` | 244 | `__thiscall` | `HighLevelAIRoute` | `AStarRouteSearch_AddGoalEndpoint` | `dsf_AStarRouteSearch` | Allocates a goal AStarRouteNode, appends to goals array (+0x1168, count +0x1190), updates h-scores of existing open-set start nodes (0x00452590), re-sifts open heap, and sets state=2 (Searching). |
| 269 | `0x0045BC10` | `0x05BC10` | 201 | `__thiscall` | `HighLevelAIRoute` | `AStarRouteSearch_Reset` | `dsf_AStarRouteSearch` | Frees all nodes in open (+0x000), closed (+0x4B4), and goal (+0x1168) arrays back to the node pool (0x0045B9F0) and resets state (+0x11A8 = 1). |
| 270 | `0x0045BCE0` | `0x05BCE0` | 976 | `__thiscall` | `HighLevelAIRoute` | `AStarRouteSearch_Step` | `dsf_AStarRouteSearch` | Single A* iteration: pops lowest-f node from open heap (max 300), checks goal (0x0045A2A0 -> 0x0045A240), expands successors (0x00452D30), deduplicates against open and closed (max 800) lists with 0.005f hysteresis, computes f=g+h (0x0045A310), and returns state (2=Searching, 3=Succeeded, 4=Failed, 5=OutOfMemory). |
| 271 | `0x0045C280` | `0x05C280` | 499 | `__thiscall` | `AIPlanner` | `AIPlannerSystem_Ctor` | `dsf_AIPlannerSystem` | Constructs 0x139C4-byte AI planner/controller system: installs vtable 0x00DD794C, initializes inline pool/list (+0x004..+0x494), subobjects (0x00422E60, 0x00422840 x2, 0x00415C70, 0x00473F90), and clears 22-byte feature/debug flag table at +0x139AC..+0x139C2. |
| 272 | `0x0045C4B0` | `0x05C4B0` | 112 | `__cdecl` | `AIUtilities` | `AIRng_SeedFromQpc` | — | Reads QueryPerformanceCounter and seeds global framework RNG via framework_seed(val \| 1) (0x00866370). |
| 273 | `0x0045C520` | `0x05C520` | 104 | `__cdecl` | `AIUtilities` | `AIRng_RandRangeInt` | — | Combines 4 samples from 0x008662E0 into a 32-bit unsigned integer and returns uniform random integer in [min_val, max_val]. |
| 274 | `0x0045C590` | `0x05C590` | 10 | `__cdecl` | `AIUtilities` | `AIRng_RandFloat` | — | 10-byte wrapper delegating directly to framework RNG float generator 0x00866320. |
| 275 | `0x0045C5A0` | `0x05C5A0` | 562 | `__cdecl` | `AIMath` | `BezierJunction_SolveTangentLength` | — | Solves quadratic equation ((dt_x^2 + dt_z^2 - 1)*L^2 + 2*(dp.dt)*L + dp^2 = 0) for symmetric cubic Bezier handle length L in XZ plane; falls back to 0.65 * dist(p0, p1) if discriminant < 0 or roots negative. |
| 276 | `0x0045C7E0` | `0x05C7E0` | 1309 | `__cdecl` | `AIMath` | `Segment2D_IntersectXZ_Mask` | — | SIMD 2D XZ line-segment intersection (p0+t*d0 vs p1+u*d1): checks \|cross(d0,d1)\| > epsilon (0x00FD2558), computes intersection point out_hit_pos, and sets out_mask4 = 0xFFFFFFFF iff both t, u in [0, 1]. |
| 277 | `0x0045CD00` | `0x05CD00` | 102 | `__cdecl` | `AIMath` | `Segment2D_IntersectXZ` | — | Boolean wrapper around Segment2D_IntersectXZ_Mask (0x0045C7E0), returning 1 iff all 4 SIMD mask lanes are non-zero. |
| 278 | `0x0045CD70` | `0x05CD70` | 875 | `__cdecl` | `AIMath` | `Segment2D_IntersectXZ_ParamsMask` | — | Computes 2D XZ intersection parameters t, u via 0x0045E0F0, outputs hit_pos = p0 + t*d0, and builds 4-lane mask for t in [0,1] && u in [0,1]. |
| 279 | `0x0045D0E0` | `0x05D0E0` | 112 | `__cdecl` | `AIMath` | `Segment2D_IntersectXZ_Params` | — | Boolean wrapper around Segment2D_IntersectXZ_ParamsMask (0x0045CD70) returning 1 iff segments intersect within [0,1]. |
| 280 | `0x0045DC30` | `0x05DC30` | 1203 | `__cdecl` | `AIMath` | `CatmullRom_EvaluateVec4` | — | Evaluates uniform Catmull-Rom cubic spline at parameter t using standard basis matrix (0.5 * [-1,3,-3,1; 2,-5,4,-1; -1,0,1,0; 0,2,0,0]) via 0x00412E10 and 0x00408F70. |
| 281 | `0x0045E0F0` | `0x05E0F0` | 758 | `__cdecl` | `AIMath` | `Line2D_SolveIntersectionParamsXZ` | — | Solves 2x2 linear system in XZ for line intersection parameters (t, u) with determinant epsilon guard (0x00FD2558..0x00FD2564). |
| 282 | `0x0045E3F0` | `0x05E3F0` | 110 | `__cdecl` | `AIMath` | `FastMath_Acos` | — | Fast scalar arccosine using Abramowitz & Stegun degree-3 minimax polynomial ((-0.0187293*x + 0.074261)*x - 0.2121144)*x + 1.5707288 times sqrt(1 - \|x\|) (20 callers across AI/Zap/Physics). |
| 283 | `0x0045E570` | `0x05E570` | 294 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_HeadingAlignmentCost` | — | Computes 1.0 - dot(heading_dir, normalize(road_end_pos - origin_pos)) in [0, 2] to score alignment with a road endpoint. |
| 284 | `0x0045E6A0` | `0x05E6A0` | 185 | `__cdecl` | `AIMath` | `AIVehicle_GetHalfExtentsAndRadius` | — | Computes 4-float vehicle footprint vector: {half_length, front_axle_z (0x004155F0), half_width, bounding_radius = hypot(half_len, half_width)} using GameVehicle_GetLength and GameVehicleResource_width. |
| 285 | `0x0045E760` | `0x05E760` | 276 | `__cdecl` | `AIMath` | `AICornerSpeed_Compute` | — | Computes cornering speed limit (clamped to [10.0, 70.0] m/s) from turning angle theta = FastMath_Acos(dot(fwd_a, fwd_b)) and chord length (clamped >= 5.0m): (1.5 - corner_factor) * sqrt((chord / sin(theta/2)) * 0.5 * lateral_grip). |
| 286 | `0x0045E880` | `0x05E880` | 394 | `__fastcall` | `AIMath` | `Obb_ComputeSeparatingGap` | — | Computes 1D separating-axis gap \|dot(delta_pos, axis)\| - extent_a - extent_b (splatted to 4 floats) for OBB-sphere/circle collision queries in 0x0045FA80. |
| 287 | `0x0045F490` | `0x05F490` | 1187 | `__cdecl` | `AIRoute` | `AIRoute_EnsureLookaheadCoverage` | `dsf_AIRoute` | Ensures route covers vehicle_pos both behind (prepending connecting road if vehicle is <=0.1m before node 0) and ahead (extending route until remaining length >= 2.6 * g_AIRouteLookaheadBaseDist 0x00F01C74, looping predefined cyclic routes for goal types 5/6 or extending toward target via 0x00450520). |
| 288 | `0x0045F940` | `0x05F940` | 226 | `__cdecl` | `AIRoadGraph` | `AIRoadGraph_FindBestAlignedConnection` | — | Iterates outgoing connections of cur_road (0x0047BE80) and returns the minimum HeadingAlignmentCost (0x0045E570) along with the best-aligned road and direction. |
| 289 | `0x0045FA80` | `0x05FA80` | 1889 | `__cdecl` | `AIMath` | `Obb2D_SignedDistanceToCircle` | — | Computes signed separating distance between a 2D circle and an oriented bounding box (OBB) using SAT gap tests (0x0045E880) along both axes plus corner distance refinement (0x0041A130). |
| 290 | `0x004601F0` | `0x0601F0` | 7 | `__thiscall` | `AIRouteGoal` | `AIRouteGoal_Dtor` | `dsf_AIRouteGoal` | Restores vtable 0x00DD7AF4 on destruction (14 callers across AI, Felony Chase/Getaway, and Zap). |
| 291 | `0x00460200` | `0x060200` | 162 | `__thiscall` | `AIRouteGoal` | `AIRouteGoal_GetTargetPosition` | `dsf_AIRouteGoal` | Returns goal world position: for types 1/2 copies inline pos (+0x6C..+0x78); for types 3/4 queries IATarget->GetMatrix() (vt+0x0C) row3 (+0x30..+0x3C); otherwise zeroes out_pos4. |
| 292 | `0x004602C0` | `0x0602C0` | 31 | `__thiscall` | `AIRouteGoal` | `AIRouteGoal_Ctor` | `dsf_AIRouteGoal` | Constructs AIRouteGoal: installs vtable 0x00DD7AF4, initializes fields via 0x00460390, and sets goal_type (+0x94 = 0 Wander). |
| 293 | `0x004602E0` | `0x0602E0` | 120 | `__thiscall` | `AIRouteGoal` | `AIRouteGoal_Reset` | `dsf_AIRouteGoal` | Releases owned resources by goal_type (+0x94): for types 3/4 invokes target_iface vt+0x04 Release and frees (+0x7C via 0x0040F2A0); for types 5/6 releases predefined route (+0x80 via 0x00415F30); resets goal_type = 0. |
| 294 | `0x00460390` | `0x060390` | 119 | `__thiscall` | `AIRouteGoal` | `AIRouteGoal_InitFields` | `dsf_AIRouteGoal` | Zeroes target fields (+0x64..+0x88), initializes invalid road handle (+0x90 via 0x0047E2B0), and sets flag +0x8E = 1. |
| 295 | `0x00460420` | `0x060420` | 2128 | `__thiscall` | `AIRampJump` | `AIRampCollector_GatherRoadRamps` | `dsf_AIRampCollector` | Iterates ramp quads attached to road_id (count at road+0x2E, base index via 0x00460FA0, geometry via 0x00907230), skips already-visited IDs, filters within 150m of origin_pos, and appends 0x50-byte dsf_AIRampQuad entries into +0x000 (max 40, count at +0xC80). |
| 296 | `0x00460C80` | `0x060C80` | 283 | `__thiscall` | `AIRampJump` | `AIRampCollector_GatherConnectedRamps` | `dsf_AIRampCollector` | Recursively walks connected roads (0x0047BE80) up to 150m arc-length, gathering ramp quads along each road via AIRampCollector_GatherRoadRamps (0x00460420). |
| 297 | `0x00460EB0` | `0x060EB0` | 240 | `__thiscall` | `AIRampJump` | `AIRampCollector_BuildAroundController` | `dsf_AIRampCollector` | Resets collected ramp count (+0xC80 = 0), resolves controller->game_vehicle's current road (0x0047BAA0), and gathers all nearby ramp quads within 150m in both directions via 0x00460420 and 0x00460C80. |
| 298 | `0x00460FA0` | `0x060FA0` | 45 | `__thiscall` | `AIRampJump` | `RoadHandle_GetFirstRampIndex` | — | Reads uint16_t first_ramp_index from g_RoadSegmentTable + (id & 0x3FFF)*0x34 + 0x2C. |
| 299 | `0x00460FD0` | `0x060FD0` | 116 | `__thiscall` | `AIRampJump` | `AIRampQuad_GetNormalVec4` | `dsf_AIRampQuad` | Copies ramp surface normal (+0x40..+0x48) into out_vec4 with w=1.0f. |
| 300 | `0x00461050` | `0x061050` | 657 | `__thiscall` | `AIRampJump` | `AIRampCollector_FindNearestRamp` | `dsf_AIRampCollector` | Finds the closest ramp quad (within max_dist) in +0x000 (count +0xC80), optionally restricting to ramp type 2 or 3 (+0x4C). |
| 301 | `0x004612F0` | `0x0612F0` | 1305 | `__thiscall` | `AIRampJump` | `AIRampQuad_ClassifyVehicleApproach` | `dsf_AIRampQuad` | Evaluates vehicle position and heading against a ramp quad's entry/exit edges and left/right lateral boundaries to guide AI ramp alignment. |
| 302 | `0x00461810` | `0x061810` | 1947 | `__thiscall` | `AIRampJump` | `AIRampCollector_RaycastEdge` | `dsf_AIRampCollector` | Tests 2D XZ movement segment (pos, move_vec) against all collected ramp quad launch edges (0x0045D0E0), returning 1 and the closest hit position, normalized launch direction, and ramp normal. |
| 303 | `0x00461FB0` | `0x061FB0` | 2454 | `__thiscall` | `AIRampJump` | `AIRampCollector_PredictJumpDistance` | `dsf_AIRampCollector` | Detects ramp edge crossing (0x00461810), interpolates launch speed, and solves ballistic projectile quadratic (g=9.8 m/s^2) along ramp normal/launch vector to return predicted airborne jump distance remaining. |
| 304 | `0x00462950` | `0x062950` | 131 | `__thiscall` | `AITarget` | `TrafficSplineIter_AdvanceSegment` | `dsf_TrafficSplineTarget` | Advances a 4-dword traffic spline iterator via 0x007691C0/0x00769BE0, wrapping to the next linked spline segment (+0x164) if end reached. |
| 305 | `0x004629E0` | `0x0629E0` | 47 | `__thiscall` | `AITarget` | `TrafficSplineIter_GetSegmentStartDist` | `dsf_TrafficSplineTarget` | Returns starting arc-length distance of the current traffic spline segment via 0x007691C0 (+0x04 or +0x08 via 0x0090E330). |
| 306 | `0x00462A20` | `0x062A20` | 21 | `__thiscall` | `AITarget` | `TrafficSplineTarget_SetTransform` | `dsf_TrafficSplineTarget` | Copies a 4x4 transform matrix (16 floats) into this+0x38..+0x77. |
| 307 | `0x00462B30` | `0x062B30` | 17 | `__thiscall` | `AITarget` | `TrafficSplineTarget_GetNextRoadId` | `dsf_TrafficSplineTarget` | Writes cached next road handle (*(uint16_t*)(this + 0x8A)) into *out_road_id. |
| 308 | `0x00462B50` | `0x062B50` | 91 | `__cdecl` | `AITarget` | `TrafficSpline_ResolveRoadSide` | `dsf_TrafficSplineTarget` | Checks road lane entries (0x0090B7B0/0x00906E10/0x00910000) to map spline_seg+0x23 low nibble to carriageway side (0, 1, or 2=both). |
| 309 | `0x00462BB0` | `0x062BB0` | 217 | `__thiscall` | `AITarget` | `TrafficSplineTarget_Ctor` | `dsf_TrafficSplineTarget` | Constructs TrafficSplineTarget (IATarget type 2): installs vtable 0x00DD7B80, zeroes spline iterators (+0x04..+0x34), sets identity transform (+0x38 via 0x0040A4F0), zeroes velocity (+0x78), invalidates current/next road IDs (+0x88/+0x8A via 0x0047E2B0), and clears speed/distance/active fields (+0x8C..+0xA8). |
| 310 | `0x00462CA0` | `0x062CA0` | 632 | `__thiscall` | `AITarget` | `TrafficSplineTarget_UpdateAtDistance` | `dsf_TrafficSplineTarget` | Samples traffic spline transform (0x0076ABD0 -> +0x38), computes velocity = fwd * speed (+0x78), updates spline iterator (0x0076A510 -> +0x28), and caches current road_id (+0x88), local road_dist (+0x90), and lookahead next road_id (+0x8A via 0x00462950). |
| 311 | `0x00462F20` | `0x062F20` | 77 | `__thiscall` | `AITarget` | `TrafficSplineTarget_Init` | `dsf_TrafficSplineTarget` | Stores metadata (+0x8C/+0xA0/+0xA4), samples initial spline state via 0x00462CA0, and clears updated flag (+0xA8 = 0). |
| 312 | `0x00463330` | `0x063330` | 83 | `__thiscall` | `AITarget` | `VehicleTarget_GetCurrentRoadId` | `dsf_VehicleTarget` | Queries current road handle for this->game_vehicle (+0x04) via 0x0047BAA0. |
| 313 | `0x004633C0` | `0x0633C0` | 51 | `__thiscall` | `AITarget` | `VehicleTarget_BindVehicle` | `dsf_VehicleTarget` | Stores target GameVehicle* at +0x04 and registers it with AIVehiclePredictionManager (0x0044BE90) so its future trajectory is continuously predicted. |
| 314 | `0x00463450` | `0x063450` | 15 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBehaviour_InitBase` | `dsf_ActiveLifeBehaviour` | Base initialization for all ActiveLifeBehaviour subclasses: binds owner_controller (+0x04) and sets is_initialised (+0x10 = 1). |
| 315 | `0x00463480` | `0x063480` | 23 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBehaviour_Ctor` | `dsf_ActiveLifeBehaviour` | Base constructor: installs vtable 0x00DD7C44, nulls owner_controller (+0x04), root_node (+0x08), active_leaf (+0x0C), and sets is_initialised (+0x10 = 0). |
| 316 | `0x004634A0` | `0x0634A0` | 63 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBehaviour_Update` | `dsf_ActiveLifeBehaviour` | Ticks root_node (+0x08) via vt+0x18(dt); returns 2 (Fail) if root_node is NULL; if tick returns non-zero (1=Success or 2=Fail), calls root_node->Stop() (vt+0x10) and clears active_leaf (+0x0C). |
| 317 | `0x004634E0` | `0x0634E0` | 24 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBehaviour_Start` | `dsf_ActiveLifeBehaviour` | Starts the behaviour tree if root_node (+0x08) != NULL and not already running (root_node->is_running +0x0D == 0), invoking root_node->Enter() (vt+0x0C) and returning 1. |
| 318 | `0x00463520` | `0x063520` | 36 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBehaviour_Restart` | `dsf_ActiveLifeBehaviour` | If root_node (+0x08) is currently running (+0x0D != 0), stops it (vt+0x10) and immediately restarts it (vt+0x0C). |
| 319 | `0x00463550` | `0x063550` | 22 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBehaviour_IsRunning` | `dsf_ActiveLifeBehaviour` | Returns 1 iff root_node (+0x08) != NULL and root_node->is_running (+0x0D) != 0. |
| 320 | `0x004635D0` | `0x0635D0` | 77 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBehaviour_Shutdown` | `dsf_ActiveLifeBehaviour` | If is_initialised (+0x10) != 0, clears active_leaf (+0x0C), stops root_node if running (vt+0x10), shuts down root_node (vt+0x08), destroys/frees root_node (0x0040F2A0), nulls owner_controller (+0x04), and clears +0x10. |
| 321 | `0x00463620` | `0x063620` | 22 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBehaviour_Dtor` | `dsf_ActiveLifeBehaviour` | Destroys ActiveLifeBehaviour: installs vtable 0x00DD7C44, calls Shutdown (0x004635D0), and resets vtable to abstract root 0x00EA5C30. |
| 322 | `0x00463640` | `0x063640` | 42 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBehaviour_ScalarDeletingDtor` | `dsf_ActiveLifeBehaviour` | Scalar deleting destructor for ActiveLifeBehaviour (vtable 0x00DD7C44 -> 0x00EA5C30): calls Shutdown (0x004635D0) and frees this if (flags & 1) != 0. |
| 323 | `0x00463670` | `0x063670` | 25 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeMasterBehaviour_Ctor` | `dsf_ActiveLifeMasterBehaviour` | Constructs top-level agent wrapper behaviour (vtable 0x00DD7C9C, called from 0x004101C0): calls ActiveLifeBehaviour_Ctor and zeroes sub-node pointer at +0x14. |
| 324 | `0x00463690` | `0x063690` | 13 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeMasterBehaviour_Shutdown` | `dsf_ActiveLifeMasterBehaviour` | Nulls stored action/sub-behaviour pointers at +0x14 and +0x18 and calls ActiveLifeBehaviour_Shutdown (0x004635D0). |
| 325 | `0x004636C0` | `0x0636C0` | 453 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeMasterBehaviour_BuildTree` | `dsf_ActiveLifeMasterBehaviour` | Constructs top-level ActiveLife BT: Decorator(0x57) -> Selector(0x21) -> [ Parallel(0x23)[Cond(0x37, Flag0x4F(0x32)), Action(0x36 -> +0x14)], ExecuteBehaviour(0x39, SubBehaviour 0x66 -> +0x18) ]. |
| 326 | `0x00463950` | `0x063950` | 55 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeMasterBehaviour_FactoryCreate` | `dsf_ActiveLifeMasterBehaviour` | ClassFactory creator (registered at 0x00D18CA0): allocates 0x14+ bytes from ObjectPool_Alloc(0x14), runs ActiveLifeBehaviour_Ctor, installs vtable 0x00DD7C9C, and zeroes +0x14. |
| 327 | `0x00463990` | `0x063990` | 34 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeBT_FormatNodeName` | — | Canonical confirmed-static variadic __vsnprintf formatter writing up to 0x100 bytes into static buffer g_ActiveLifeBT_NameBuf (0x00FEAEA8); called by all BT node/behaviour debug name formatters (18 callers). |
| 328 | `0x004639C0` | `0x0639C0` | 25 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeChaseBehaviour_Ctor` | `dsf_ActiveLifeChaseBehaviour` | Constructs 'Chase' ActiveLifeBehaviour: calls ActiveLifeBehaviour_Ctor, installs vtable 0x00DD7CF8, and zeroes +0x14. |
| 329 | `0x00463DE0` | `0x063DE0` | 52 | `__thiscall` | `ActiveLifeBT` | `FixedString132_Assign` | `dsf_FixedString132` | Copies a null-terminated C string into a FixedString<0x84> buffer via _memcpy_s and stores its byte length at +0x84. |
| 330 | `0x00463E20` | `0x063E20` | 30 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeDerivedBehaviour_ScalarDeletingDtor` | `dsf_ActiveLifeBehaviour` | Shared scalar deleting destructor for derived ActiveLifeBehaviour subclasses: calls ActiveLifeBehaviour_Dtor (0x00463620) and frees this if (flags & 1) != 0. |
| 331 | `0x00463E70` | `0x063E70` | 601 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeChaseBehaviour_BuildFallbackRouteBranch` | `dsf_ActiveLifeChaseBehaviour` | Builds Chase route-recovery Selector(0x21): Branch 1 = Sequence(0x22)[Condition(0x42, CompositePred 0x49(Pred0x48(0), Pred0x4B(0))), Action(0x27), Action(0x30), Subtree(0x0046DC10)]; Branch 2 = Sequence(0x22)[Subtree(0x0046DC50), Subtree(0x0046DC10)]. |
| 332 | `0x00464190` | `0x064190` | 138 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeChaseBehaviour_FormatDebugInfo` | `dsf_ActiveLifeChaseBehaviour` | Writes 'Chase' into FixedString<0x84> via ActiveLifeBT_FormatNodeName and sets debug visualizer color RGBA = (0.0, 1.0, 0.0, 0.7) (green). |
| 333 | `0x00464250` | `0x064250` | 217 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeChaseBehaviour_BuildPursuitLoopBranch` | `dsf_ActiveLifeChaseBehaviour` | Builds Chase active-pursuit loop: ConditionalLoop(0x59, Pred0x50(controller), stop_on_fail=0) wrapping Sequence(0x22)[Subtree(0x0046DC50), Subtree(0x0046DC10)]. |
| 334 | `0x00464330` | `0x064330` | 453 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeChaseBehaviour_BuildOffRouteRecoveryBranch` | `dsf_ActiveLifeChaseBehaviour` | Builds Chase off-route/recovery Sequence(0x22): Condition(0x42, Flag0x4F(4)), Action(0x31), and ConditionalLoop(0x59, Pred0x51(controller)) wrapping Sequence(0x22)[Subtree(0x0046DC50), Action(0x26)]. |
| 335 | `0x00464500` | `0x064500` | 275 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeChaseBehaviour_BuildTargetInitBranch` | `dsf_ActiveLifeChaseBehaviour` | Builds Sequence(0x22) containing Condition(0x42, Pred0x47(controller)), Action(0x27), and Action(0x26). |
| 336 | `0x00464620` | `0x064620` | 147 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeChaseBehaviour_BuildInitialRouteBranch` | `dsf_ActiveLifeChaseBehaviour` | Builds Chase entry Sequence(0x22) containing Action(0x27) and Subtree(0x0046DC10). |
| 337 | `0x004646C0` | `0x0646C0` | 305 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeChaseBehaviour_BuildTree` | `dsf_ActiveLifeChaseBehaviour` | Root BT builder for 'Chase': Decorator(0x5A) -> ConditionalLoop(0x59, Flag0x4F(4)) -> Sequence(0x22)[InitialRoute(0x00464620), PursuitLoop(0x00464250), OffRouteRecovery(0x00464330)]. |
| 338 | `0x00464800` | `0x064800` | 138 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeFollowRouteBehaviour_FormatDebugInfo` | `dsf_ActiveLifeFollowRouteBehaviour` | Writes 'FollowRoute' into FixedString<0x84> via ActiveLifeBT_FormatNodeName and sets debug color RGBA = (0.0, 0.0, 1.0, 0.7) (blue). |
| 339 | `0x00464890` | `0x064890` | 37 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeFollowRouteBehaviour_Ctor` | `dsf_ActiveLifeFollowRouteBehaviour` | Constructs 'FollowRoute' ActiveLifeBehaviour: installs vtable 0x00DD7E38, zeroes sub-behaviour node (+0x14) and +0x18, and sets needs_preset_sync (+0x1C = 1). |
| 340 | `0x004648D0` | `0x0648D0` | 52 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeFollowRouteBehaviour_SetHintSlot` | `dsf_ActiveLifeFollowRouteBehaviour` | Forwards hint update to embedded sub-behaviour node (*(this+0x14)+0x10)->vt+0x20 and mirrors hint_val into controller->follow_route_hints (+0xEA8 + slot_idx*4). |
| 341 | `0x00464910` | `0x064910` | 55 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeFollowRouteBehaviour_ResetHints` | `dsf_ActiveLifeFollowRouteBehaviour` | Resets all 4 hint slots (0..3) to value 2 via vt+0x20, sets +0x1C = 1, and invokes preset callback g_FollowRoutePresetCallbacks[controller->route_preset (+0xF58)] (table at 0x00F02048). |
| 342 | `0x00464990` | `0x064990` | 74 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeFollowRouteBehaviour_Start` | `dsf_ActiveLifeFollowRouteBehaviour` | Applies saved controller->follow_route_hints[0..3] (+0xEA8) via vt+0x20, invokes preset callback g_FollowRoutePresetCallbacks[controller+0xF58] (0x00F02048), and calls ActiveLifeBehaviour_Start (0x004634E0). |
| 343 | `0x00464A80` | `0x064A80` | 709 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeFollowRouteBehaviour_BuildRouteSyncBranch` | `dsf_ActiveLifeFollowRouteBehaviour` | Builds FollowRoute synchronization Sequence(0x22): Selector(0x21)[Sequence[Cond(0x42, Pred0x47), Action(0x28)], Cond(0x42, Pred0x55(4))], Action(0x3A, mask=0x140000), ConditionalLoop(0x59, Pred0x55(4), Decorator0x5B), and Subtree(0x0046DC10). |
| 344 | `0x00464D50` | `0x064D50` | 973 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeFollowRouteBehaviour_BuildMainLoopBranch` | `dsf_ActiveLifeFollowRouteBehaviour` | Builds FollowRoute main driving loop wrapped in Decorator(0x56): Sequence(0x22)[Cond(0x42, Pred0x49(Pred0x43, Flag0x4F(0x40000))), Selector(0x21)[Sequence[Cond(Flag0x4F(0x40000)), Action(0x3B), Action(0x3A, 0x40000)], Action(0x32)], ConditionalLoop(0x59, Pred0x55(4), ExecuteBehaviour(0x39 -> +0x14, SubBehaviour 0x69)), Action(0x3E)]. |
| 345 | `0x00465290` | `0x065290` | 138 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeGetawayBehaviour_FormatDebugInfo` | `dsf_ActiveLifeGetawayBehaviour` | Writes 'Getaway' into FixedString<0x84> via ActiveLifeBT_FormatNodeName and sets debug color RGBA = (0.0, 1.0, 1.0, 0.7) (cyan). |
| 346 | `0x004653A0` | `0x0653A0` | 303 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeGetawayBehaviour_BuildReplanBranch` | `dsf_ActiveLifeGetawayBehaviour` | Builds Getaway route-replan Sequence(0x22): Condition(0x42, Pred0x48(controller, 1)), Action(0x27), Action(0x30), and Subtree(0x0046DC10). |
| 347 | `0x004654D0` | `0x0654D0` | 344 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeGetawayBehaviour_BuildMainLoop` | `dsf_ActiveLifeGetawayBehaviour` | Builds Getaway main ConditionalLoop(0x59, NegatedPred 0x4A(Pred0x4B(controller, 1))) wrapping Selector(0x21)[ReplanBranch(0x004653A0), Sequence(0x22)[Subtree(0x0046DC50), Subtree(0x0046DC10)]]. |
| 348 | `0x00465630` | `0x065630` | 138 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeGetPastTargetBehaviour_FormatDebugInfo` | `dsf_ActiveLifeGetPastTargetBehaviour` | Writes 'GetPastTarget' into FixedString<0x84> via ActiveLifeBT_FormatNodeName and sets debug color RGBA = (0.0, 1.0, 0.0, 0.7) (green). |
| 349 | `0x00465760` | `0x065760` | 48 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeGetPastTargetBehaviour_FactoryCreate` | `dsf_ActiveLifeGetPastTargetBehaviour` | ClassFactory creator (registered at 0x00D1A140): allocates 0x14 bytes via ObjectPool_Alloc, calls ActiveLifeBehaviour_Ctor, and installs vtable 0x00DD7F04. |
| 350 | `0x00465790` | `0x065790` | 458 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeGetPastTargetBehaviour_BuildOvertakeLoop` | `dsf_ActiveLifeGetPastTargetBehaviour` | Builds GetPastTarget overtake ConditionalLoop(0x59, Pred0x44(controller)) wrapping Selector(0x21)[Sequence[Cond(0x42, Pred0x46), Subtree(0x0046DAB0)], Sequence[Subtree(0x0046DC50), Subtree(0x0046DC10)]]. |
| 351 | `0x00465960` | `0x065960` | 136 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeGetPastTargetBehaviour_BuildTree` | `dsf_ActiveLifeGetPastTargetBehaviour` | Root BT builder for 'GetPastTarget': Sequence(0x22)[InitRouteSubtree(0x0046DAB0), OvertakeLoop(0x00465790)] stored into root_node (+0x08). |
| 352 | `0x004659F0` | `0x0659F0` | 138 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeGetToBehaviour_FormatDebugInfo` | `dsf_ActiveLifeGetToBehaviour` | Writes 'Get To' into FixedString<0x84> via ActiveLifeBT_FormatNodeName and sets debug color RGBA = (0.0, 0.0, 1.0, 0.7) (blue). |
| 353 | `0x00465A80` | `0x065A80` | 25 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeGetToBehaviour_Ctor` | `dsf_ActiveLifeGetToBehaviour` | Constructs 'Get To' ActiveLifeBehaviour: installs vtable 0x00DD7F70 and zeroes +0x14. |
| 354 | `0x00465AB0` | `0x065AB0` | 1384 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeGetToBehaviour_BuildApproachBranch` | `dsf_ActiveLifeGetToBehaviour` | Builds 1384-byte 'Get To' approach/arrival Sequence(0x22) (cached at +0x14): checks Flag0x4F(0x20), Action(0x30), Action(0x3F), Parallel(0x23)[Negated(0x5A, FailIfCond 0x37(Pred0x49(Flag0x4F(0x200), DistPred 0x53(0.75*veh_len)))), TimedLoop(0x5D, 5.0s, Subtree 0x0046DC10)], Action(0x3F), Parallel(0x23)[Action(0x3D), ConditionalLoop(0x59, Negated Pred0x54, Subtree 0x0046DC10), Timer(0x25, 2.0s)], and completion Sequence[Action(0x3A, 0x20), Action(0x40), Action(0x3F), Action(0x3E)]. |
| 355 | `0x00466020` | `0x066020` | 578 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeGetToBehaviour_BuildRecoveryBranch` | `dsf_ActiveLifeGetToBehaviour` | Builds 'Get To' recovery Sequence(0x22): IgnoreFailure(0x56, CondExec 0x5E(Flag0x4F(0x10), Sequence[Action(0x30)])), IgnoreFailure(0x56, CondExec 0x5E(Flag0x4F(2), Action(0x34))), and Action(0x3A, mask=0x10). |
| 356 | `0x004663B0` | `0x0663B0` | 9 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBehaviour_HasNoRootNode` | `dsf_ActiveLifeBehaviour` | Returns true iff *(int*)(this + 0x08) == 0 (9-byte getter called from 0x0077C050). |
| 357 | `0x00466400` | `0x066400` | 48 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeStopAtBehaviour_FactoryCreate` | `dsf_ActiveLifeStopAtBehaviour` | ClassFactory creator (registered at 0x00D1A820): allocates 0x14 bytes via ObjectPool_Alloc, calls ActiveLifeBehaviour_Ctor, and installs vtable 0x00DD7FD8. |
| 358 | `0x00466430` | `0x066430` | 307 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeStopAtBehaviour_BuildBrakingMonitor` | `dsf_ActiveLifeStopAtBehaviour` | Builds StopAt braking-completion monitor: Decorator(0x57) -> Negate(0x5A) -> Sequence(0x22)[Condition(0x42, Pred0x52(controller)), Action(0x3C, param=0x14)]. |
| 359 | `0x00466570` | `0x066570` | 431 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeStopAtBehaviour_BuildDriveToStopBranch` | `dsf_ActiveLifeStopAtBehaviour` | Builds StopAt approach loop: Decorator(0x57) -> Selector(0x21)[Sequence(0x22)[Cond(0x42, Pred0x4B(controller, 0)), Action(0x27)], Sequence(0x22)[Subtree(0x0046DC50), Subtree(0x0046DC10)]]. |
| 360 | `0x00466720` | `0x066720` | 170 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeStopAtBehaviour_BuildParallelBody` | `dsf_ActiveLifeStopAtBehaviour` | Builds StopAt core ParallelExecution(0x23): [BrakingMonitor(0x00466430), ControlSpeedToStop Action(0x3D), DriveToStopBranch(0x00466570)]. |
| 361 | `0x004667D0` | `0x0667D0` | 138 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeStopAtBehaviour_FormatDebugInfo` | `dsf_ActiveLifeStopAtBehaviour` | Writes 'Stop At' into FixedString<0x84> via ActiveLifeBT_FormatNodeName and sets debug color RGBA = (0.0, 0.0, 1.0, 0.7) (blue). |
| 362 | `0x00466860` | `0x066860` | 136 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeStopAtBehaviour_BuildTree` | `dsf_ActiveLifeStopAtBehaviour` | Root BT builder for 'Stop At': Sequence(0x22)[InitRouteSubtree(0x0046DAB0), ParallelBody(0x00466720)] stored into root_node (+0x08). |
| 363 | `0x004668F0` | `0x0668F0` | 48 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeWanderBehaviour_FactoryCreate` | `dsf_ActiveLifeWanderBehaviour` | ClassFactory creator (registered at 0x00D1AB90): allocates 0x14 bytes via ObjectPool_Alloc, calls ActiveLifeBehaviour_Ctor, and installs vtable 0x00DD803C. |
| 364 | `0x00466920` | `0x066920` | 193 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeWanderBehaviour_BuildRouteExtendBranch` | `dsf_ActiveLifeWanderBehaviour` | Builds Wander route-extension branch: IgnoreFailure(0x56) -> ConditionalExecution(0x5E, Pred0x43(controller), AddWanderNodeAction 0x29). |
| 365 | `0x004669F0` | `0x0669F0` | 523 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeWanderBehaviour_BuildTree` | `dsf_ActiveLifeWanderBehaviour` | Root BT builder for 'Wander': Sequence(0x22)[Selector(0x21)[Sequence[Cond(0x42, Pred0x47), InitRoute(0x0046DAB0)], Subtree(0x0046DC10)], Decorator(0x57, Sequence[RouteExtend(0x00466920), Subtree(0x0046DC10)])] stored into root_node (+0x08). |
| 366 | `0x00466C00` | `0x066C00` | 138 | `__cdecl` | `ActiveLifeBT` | `ActiveLifeWanderBehaviour_FormatDebugInfo` | `dsf_ActiveLifeWanderBehaviour` | Writes 'Wander' into FixedString<0x84> via ActiveLifeBT_FormatNodeName and sets debug color RGBA = (0.0, 1.0, 1.0, 0.7) (cyan). |
| 367 | `0x00466C90` | `0x066C90` | 26 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBTComposite_Shutdown` | `dsf_ActiveLifeBTNode` | Shuts down a composite BT node when is_initialised (+0x0C) != 0: invokes vt+0x24 ClearChildren() then base ActiveLifeBTNode_Shutdown (0x00466E40). |
| 368 | `0x00466CF0` | `0x066CF0` | 30 | `__thiscall` | `ActiveLifeBT` | `ActiveLifeBTComposite_AddChild` | `dsf_ActiveLifeBTComposite` | Sets child->parent (+0x08 = this), appends child pointer into inline child array at +0x10 (max 7 children), and increments child_count (+0x2C). |


---

# Campaign C — Band 6B-2 Exhaustive Analysis Report

**Target:** `Driver.exe` (PC 1.04, image base `0x00400000`)  
**Scope:** Second half of Band 6b (`work/band6/aibt_part5.c` .. `aibt_part8.c`, VA `0x00466E10` – `0x0047FEB0`, tail of TU-02 Native AI & Behaviour Trees)  
**Closure:** **368 / 368 functions (100%)**, **111 recovered struct fields**, **42 globals & vtables** (all `confirmed-static`).

---

## 1. High-Level Subsystem Breakdown

| Address Range | Source File(s) | Functional Domain | Key Anchor Functions |
|---|---|---|---|
| `0x00466E10` – `0x0046BAD0` | `aibt_part5.c`, `aibt_part6.c` | ActiveLife Behaviour Tree Node Hierarchy (`dsf_AIBTNode`, Composites, Decorators, Leaf Actions, Condition Nodes) + STL sort/shuffle helpers | `AIBTNode_Ctor` (`0x00466E20`), `AIBTHintedSelector_RebuildChildOrder` (`0x00467100`), `ActiveLifeBehaviour_OnComplete` (`0x00469000`), `AIBTBehaviourDispatcher_Tick` (`0x00469180`) |
| `0x0046BB00` – `0x0046DC50` | `aibt_part6.c` | ActiveLife BT Condition Evaluators (`ClassFactory` `0x43..0x55`) & Tree Builder Helpers | `AIBTCond_IsOffRouteOrWrongWay_Evaluate` (`0x0046C690`), `AIBTCond_TargetPastRouteTail_Evaluate` (`0x0046D2E0`), `AIBTBuilder_MakeOnRouteRecoveryBranch` (`0x0046DC50`) |
| `0x0046DF40` – `0x0046F530` | `aibt_part6.c` | BT Debug Draw/Text Visitors & Route-Hinted Wander Behaviour Controller | `AIBTDebugDrawVisitor_VisitComposite` (`0x0046E390`), `AIBTDebugTextVisitor_FormatNodeLine` (`0x0046E760`), `ActiveLifeBehaviour_RouteHintedWander_BuildTree` (`0x0046ED90`), `ActiveLifeRouteHints_UpdateRoadTypePreference` (`0x0046F530`) |
| `0x0046F8E0` – `0x00473350` | `aibt_part6.c`, `aibt_part7.c` | AI Vehicle Group (`dsf_AIVehicleGroup`), Group Takedown Coordinator, Follow Spacing & 3-Mode Rubber-Banding | `AIVehicleAgent_SetGroupTakedownParams` (`0x0046F8F0`), `AIVehicleGroup_UpdateRubberBanding` (`0x00470D90`), `AIGroupTakedownController_AssignManeuvers` (`0x00472C40`), `AIGroupFollowController_Update` (`0x00472380`) |
| `0x004733D0` – `0x0047B020` | `aibt_part7.c`, `aibt_part8.c` | Dynamic Lattice Path Planner (`dsf_AIDynamicPathPlanner`), 8-Slice Corridor Builder, Swept OBB Vehicle Avoidance & Best-First Search | `AIDynamicPathPlanner_BuildCorridorSlices` (`0x00473FD0`), `AIDynamicPathPlanner_SweepDynamicVehicleObstacles` (`0x00476AD0`), `AIDynamicPathPlanner_ExpandBestNode` (`0x00478330`), `AIDynamicPathPlanner_SearchBestPaths` (`0x004794F0`) |
| `0x0047B120` – `0x0047FAC0` | `aibt_part8.c` | AI Road Network (`dsf_AIRoadNetwork`, 4 road-type buckets + 4 special SF roads) & 16-bit Packed `dsf_AIRoadHandle` Suite | `AIRoadNetwork_BuildRoadTypeBuckets` (`0x0047B3D0`), `AIRoadNetwork_GetConnectedRoads` (`0x0047BE80`), `AIRoadHandle_ProjectPoint` (`0x0047EB60`), `AIRoadHandle_CheckJunctionAdjacency` (`0x0047F020`) |
| `0x0047FB60` – `0x0047FEB0` | `aibt_part8.c` | End-of-TU-02 Road Atlas Query, AI Session Service Factory, SIMD Helper & NetSync Unpacker | `RoadAtlas_QueryClosestRoadForVehicleOrMatrix` (`0x0047FB60`), `AISessionService_Create` (`0x0047FD00`), `Vector4_BroadcastMulIndexedFloats` (`0x0047FDF0`), `NetSync_UnpackByteAndTwoDwords` (`0x0047FEB0`) |

## 2. ActiveLife Behaviour Tree Hierarchy & Vtable Dispatch

### 2.1 `dsf_AIBTNode` Vtable Interface & Status Codes

- **Return status (`dsf_BTStatus`)**: `0 = RUNNING`, `1 = SUCCESS`, `2 = FAILURE` (confirmed across `AIBTSelector_Tick`, `AIBTConditionalExecution_Tick`, `AIBTConditionalLoop_Tick`, `AIBTTimedLoop_Tick`).
- **Base vtable (`0x00DD8078`) virtual slots**:
  - `vt+0x00`: `ScalarDeletingDtor(uint8_t flags)` (`0x00466ED0`, `0x00467C20`, `0x00469AF0`)
  - `vt+0x04`: `Init(dsf_AIBTTree *tree)` (`0x00466E10`)
  - `vt+0x08`: `Shutdown()` (`0x00466E40` / `0x004687D0` thunk)
  - `vt+0x0C`: `Start()` (`0x00466E70`)
  - `vt+0x10`: `Stop()` (`0x00466E80`)
  - `vt+0x14`: `AddChild(dsf_AIBTNode *child)` (composite nodes)
  - `vt+0x18`: `Tick(float dt) -> dsf_BTStatus`
  - `vt+0x1C`: `GetDebugName(dsf_FixedString132 *out) -> dsf_FixedString132*` (invoked by `AIBTDebugTextVisitor_FormatNodeLine` `0x0046E760` -> `ActiveLifeBT_FormatNodeName` `0x00463990`)
  - `vt+0x20`: `AcceptVisitor(dsf_AIBTVisitor *visitor)` (invoked by `AIBTDebugDrawVisitor` `0x0046E180..0x0046E5D0`); on `HintedSelector` also `SetChildPriority(uint8_t idx, int32_t priority)` (`0x004672E0`)
  - `vt+0x24`: `Decorator::Init(tree, child)` (`0x00468C00`)

### 2.2 Complete ActiveLife BT Node Class Catalog

| Category | Node Class Name | Vtable VA | Key Methods in Band 6B-2 |
|---|---|---|---|
| Base | `AIBTNode` | `0x00DD8078` | Ctor `0x00466E20`, Init `0x00466E10`, Shutdown `0x00466E40`, Start `0x00466E70`, Stop `0x00466E80`, Dtor `0x00466E90`/`0x00466ED0` |
| Composite | `Selector` | — | Start `0x00467F10`, Tick `0x00467F40`, GetName `0x00467B00` |
| Composite | `HintedSelector` (`ClassFactory 0x24`) | `0x00DD80FC` | Ctor `0x004670D0`, Shutdown `0x00467070`, RebuildOrder `0x00467100`, Start `0x004672B0`, SetPriority `0x004672E0`, GetName `0x00467BF0` |
| Composite | `ParallelExecution` | — | Start `0x00467DE0`, GetName `0x00467EA0` |
| Composite | `Sequence` (`ClassFactory 0x22`) | — | Start `0x00467FE0`, GetName `0x00468080` |
| Composite/Leaf | `Timer` | — | Start `0x004680F0`, GetName `0x004681B0` |
| Decorator Base | `AIBTDecoratorNode` | `0x00DD83B4` | Ctor `0x00468B80`, Start `0x00468BA0`, Stop `0x00468BD0`, Init `0x00468C00`, Shutdown `0x00468C20` |
| Decorator | `ConditionalExecution` (`ClassFactory 0x5E`) | `0x00DD81E4` | Start `0x00468210`, Tick `0x00468230`, Shutdown `0x00468270`, PoolCreate `0x004682A0`, GetName `0x004682D0` |
| Decorator | `ConditionalLoop` | `0x00DD8228` | Ctor `0x00468320`, Tick `0x00468350`, Start `0x004683D0`, Shutdown `0x00468400`, PoolCreate `0x00468460`, GetName `0x004684B0` |
| Decorator | `ForLoop` | `0x00DD8264` | Start `0x00468500`, Ctor `0x00468510`, PoolCreate `0x00468590`, GetName `0x004685D0` |
| Decorator | `IgnoreFailure` (`ClassFactory 0x56`) | — | GetName `0x00468650` |
| Decorator | `Loop` (`DAT_00DD82F8`) | — | GetName `0x00468710` |
| Decorator | `Negate` | `0x00DD8300` | PoolCreate `0x00468770`, GetName `0x004687A0` |
| Decorator | `Reference` (`0x00DD8358`) | `0x00DD8330` | PoolCreate `0x00468820`, ShutdownThunk `0x004687D0` |
| Decorator | `SequenceWithFallback` | `0x00DD8370` | Ctor `0x00468920`, Start `0x00468950`, Stop `0x00468980`, Tick `0x004689C0`, Shutdown `0x00468A50`, PoolCreate `0x00468B00`, GetName `0x00468B50` |
| Decorator | `TimedLoop` | `0x00DD83DC` | Start `0x00468C70`, Tick `0x00468CD0`, PoolCreate `0x00468D30`, GetName `0x00468D60` |
| Leaf Action | `AddWanderNodeToRoute` | — | GetName `0x00468DE0` |
| Leaf Action | `ClearFlag` (`0x00DD84C4`) | `0x00DD84A0` | Ctor `0x00468E60` |
| Leaf Action | `ClearHints` | — | GetName `0x00468FB0` |
| Leaf Action | `BehaviourDispatcher` (ActiveLife controller) | `0x00DD8554` | Ctor `0x00468FE0`, `ActiveLifeBehaviour_OnComplete` `0x00469000`, Shutdown `0x004690A0`, Tick `0x00469180` |
| Leaf Action | `ControlSpeedToStop` | — | Tick `0x00469420`, GetName `0x004695F0` |
| Leaf Action | `CreateOneNodeRoute` | — | GetName `0x004697D0` |
| Leaf Action (Async) | `CreatePath` | `0x00DD86A8` / `+0x10: 0x00DD86A0` | Ctor `0x00469820`, Start `0x00469850`, Stop `0x00469890`, Tick `0x004698D0`, GetName `0x00469980` |
| Leaf Action (Async) | `CreateRoute` | `0x00DD8708` / `+0x10: 0x00DD8700` | Ctor `0x004699B0`, Start `0x004699E0`, Stop `0x00469A20`, Tick `0x00469A60`, Dtor `0x00469AF0`, GetName `0x00469B70` |
| Leaf Action | `ExecuteBehaviour` | `0x00DD8738` | Ctor `0x00469BC0`, Start `0x00469BE0`, Stop `0x00469C00`, Shutdown `0x00469C40`, GetName `0x00469D00` |
| Leaf Action | `FailIfCondition` | `0x00DD8774` | Ctor `0x00469D50`, Shutdown `0x00469D90`, GetName `0x00469E50` |
| Leaf Action | `GetawayRouteUpdated` | — | GetName `0x00469F30` |
| Leaf Action | `InvalidatePath` (`ClassFactory 0x26`) | `0x00DD8834` | Ctor `0x00469F60`, Tick `0x00469F80`, GetName `0x0046A030` |
| Leaf Action | `InvalidateRoute` (`ClassFactory 0x27`) | — | GetName `0x0046A0D0` |
| Leaf Action | `LoopRoute` | — | Tick `0x0046A120`, GetName `0x0046A1F0` |
| Leaf Action | `RemoveRouteFrontNode` | — | GetName `0x0046A290` |
| Leaf Action | `SetIndicators` (`0x00DD89CC`) | `0x00DD89A8` | Ctor `0x0046A2C0` |
| Leaf Action | `SetOverrideMode` | `0x00DD8A10` | Ctor `0x0046A3C0`, GetName `0x0046A460` |
| Leaf Action | `SetRecalculatePath` | — | GetName `0x0046A500` |
| Leaf Action (Async) | `UpdateDynamicPath` | `0x00DD8AD4` / `+0x10: 0x00DD8ACC` | Start `0x0046A530`, Ctor `0x0046A550`, Stop `0x0046A580`, Tick `0x0046A5C0`, GetName `0x0046A6B0` |
| Leaf Action | `UpdateRoute` / `Fallback` / `MatchMetadata` / `ToRoadType` / `Wander` / `ZigZag` | — | GetName `0x0046A760..0x0046B320`, Filter `0x0046A8F0`, ZigZagFlip `0x0046B350` |
| Leaf Action | `UpdateTimeSinceLastRecovery` | — | GetName `0x0046B750` |
| Leaf Condition | `Condition` | `0x00DD8DD0` | Ctor `0x0046B9E0`, Start `0x0046BA00`, GetName `0x0046BAD0` |
| Condition Combinator | `CompositeCondition` (`ClassFactory 0x49`) | `0x00DD8DC0` | Clear `0x0046B8D0`, Dtor `0x0046B940`/`0x0046B990` |
| Condition Combinator | `NegatedCondition` (`ClassFactory 0x4A`) | `0x00DD8F5C` | Dtor `0x0046C580`/`0x0046C620` |
| Condition Evaluator | `IsOffRouteOrWrongWay` (`ClassFactory 0x47`) | `0x00DD8F9C` | Init `0x0046C640`, Ctor `0x0046C660`, Dtor `0x0046C680`, Evaluate `0x0046C690` |
| Debug Visitor | `AIBTDebugDrawVisitor` | `0x00DD9240` | Ctor `0x0046DF40`, VisitSeqFallback `0x0046E180`, VisitComposite `0x0046E390`, VisitDecorator `0x0046E5D0` |

### 2.3 Behaviour Dispatcher Mode Switch (`0x00469180`)

`AIBTBehaviourDispatcher_Tick` reads `controller->driving_mode` (`+0xE88`) and instantiates the corresponding ActiveLife sub-behaviour via `ClassFactory_MakeObjectAndGetInfo` (`0x00469390`), wrapping it inside a `ClassFactory 0x68` host:
- `mode 1 -> ClassFactory 0x60`
- `mode 2 -> ClassFactory 0x62`
- `mode 3 -> ClassFactory 0x63`
- `mode 4 -> ClassFactory 0x64`
- `mode 5 -> ClassFactory 0x65`
- `mode 6 -> ClassFactory 0x67`
- `mode 8 -> ClassFactory 0x61`
- On completion (`Tick() == 1` or `vt+0x2C() != 0`), calls `ActiveLifeBehaviour_OnComplete` (`0x00469000`) which resets `AIVehicleNavState`, clears agent behaviour, and triggers Lua `vehicleManager.activeLifeBehaviourCompleteCallback(gameVehicle)`.

## 3. Key Driving Controllers & Algorithms

### 3.1 `dsf_AIVehicleGroup` — Takedown, Follow Spacing & Rubber-Banding (`0x0046F8E0` – `0x00473350`)
- **Master tick (`0x004711C0`)**: runs `AIGroupTakedownController_Update` (`0x00473350`), `AIGroupFollowController_Update` (`0x00472380`), and `AIVehicleGroup_UpdateRubberBanding` (`0x00470D90`).
- **Takedown Coordinator (`0x004725F0` / `0x00472C40`)**: schedules 13 distinct takedown maneuvers (`0..12`) at 30 Hz (`0x3D088889`), using three 13-entry function-pointer tables (`DAT_00F01A00` eligibility, `DAT_00F01A58` abort, `DAT_00F01AB0` slot category `0..3`) and weighted random profile matrix `DAT_00F02098[profile][13]`. Exclusive occupancy flags at `+0x2C..+0x2E` prevent duplicate simultaneous maneuvers 1, 2, or 3; vehicles stuck > 0.5s (`controller+0xE58`) are forced into maneuver `0xB`.
- **Follow Spacing (`0x00472380`)**: sorts role-1 members every 2.0s by distance to target and assigns staggered `controller+0x10E8` follow distances spaced by `GameVehicle_GetLength() + 1.0f`.
- **Rubber-Banding (`0x00470D90`)**: dispatches across Race spline progress, Chase/Follow 2s predicted poses, and Felony pursuit world distance to compute `controller+0xE68` (target speed), `+0xE6C` (player delta), `+0xE70` (group delta), `+0xE74` (catchup performance tweak with late-race fairness damping), and `+0xE78` (max speed).

### 3.2 `dsf_AIDynamicPathPlanner` — Real-Time Lattice Path Planner (`0x004733D0` – `0x0047B020`)
- **Corridor Lattice (`0x00473FD0`, 3778B)**: generates up to 8 cross-section slices (`0x130` bytes each) ahead of the vehicle at 0.65s steps (min 10m apart) using a 40-step integrated speed/distance LUT (`0x00473590`, 20Hz). Populates up to 20 `(lateral_offset, lane_cost)` candidates per slice from road lanes, shoulders, and `Atlas_AverageRoadWidth`.
- **Obstacle Pruning & Best-First Search (`0x00477910`, `0x004794F0`, `0x00478330`, 4532B)**: prunes blocked outer candidates via `0x0043F3C0`, then runs a min-heap best-first search (`181`-node stack open heap) with depth-dependent branching factors `[5,3,3,2,2,1,1,1]` (narrowed to `[3,3,3,3,2,1,1,1]` above 35 m/s) to collect the top 10 lowest-cost paths (`0x48` bytes each).
- **Multi-Term Cost (`0x00477430`)**: evaluates swept 20Hz dynamic vehicle OBB collisions across near (frames 0..51) and far (52..79) traffic prediction buffers (`0x00476AD0`, 2387B), oncoming hazard proximity (`0x004760C0`), moving/static target intercept (`0x00476710` + `0x00479A90`), cornering speed caps (`0x0045E760`), lane preference, and static collision raycasts (`0x00920E40`).
- **Trajectory Reconstruction (`0x00473DF0`)**: converts winning candidate to world waypoints (`0x18` bytes each) and runs a backward braking-limit pass (`0x004733D0`, 15 m/s^2 decel).

### 3.3 `dsf_AIRoadNetwork` & Packed `dsf_AIRoadHandle` (`0x0047B120` – `0x0047FAC0`)
- **`dsf_AIRoadHandle` (`uint16_t`)**: bits `0..13` (`& 0x3FFF`) index `0x34`-byte road records in `DAT_016DA800` (`0x3FFF` = null sentinel); bits `14..15` (`>> 14`) encode carriageway (`0` = side 0, `1` = side 1, `2` = undivided full road).
- **`dsf_AIRoadNetwork` (`0x834` bytes, `0x0047D8E0` / `0x0047B3D0`)**: classifies all city roads into 4 searchable buckets (capacities 360, 120, 300, 256 — searched by 4 template instantiations `0x0047C8A0..0x0047D4D0`) and caches 4 hardcoded San Francisco landmark/shortcut roads: `lombard_street AI Road 0` (`+0x828`), `mt_shortcut_02b AI Road 0` (`+0x82A`), `mt_shortcut_02a AI Road 0` (`+0x82C`, gated by `DAT_00FE7AD4`), and `dt__8l_west_01 AI Road 3` (`+0x830`).

## 4. Recovered Struct Layouts

### `dsf_AIBTAsyncPathNode`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x10` | 4 | `callback_vftable` | `void **` | `0x00469820` | Secondary interface vtable (0x00DD86A0 CreatePath, 0x00DD8700 CreateRoute, 0x00DD8ACC UpdateDynamicPath). |
| `0x14` | 4 | `async_status` | `dsf_BTStatus` | `0x00469850` | Async job completion status returned by Tick (0=RUNNING, 1=SUCCESS, 2=FAILURE). |
| `0x18` | 4 | `job_handle` | `int32_t` | `0x00469850` | Active async path/route job handle (-1 when none). |
| `0x1C` | 1 | `request_flag` | `bool8_t` | `0x00469820` | CreatePath-specific request flag passed to 0x00413A80. |

### `dsf_AIBTCompositeNode`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x10` | 28 | `children` | `dsf_AIBTNode *[7]` | `0x00467F10` | Fixed inline array of up to 7 active child node pointers. |
| `0x2C` | 4 | `child_count` | `uint32_t` | `0x00467DE0` | Number of active children in children[0..6]. |
| `0x30` | 4 | `current_child_ptr` | `dsf_AIBTNode **` | `0x00467F40` | Iterator cursor pointing to the currently executing slot in children[]. |

### `dsf_AIBTConditionalLoopNode`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x14` | 4 | `condition` | `dsf_AIBTCondition *` | `0x00468320` | Loop continuation condition evaluated via vt+0x04. |
| `0x18` | 1 | `check_before_first` | `bool8_t` | `0x00468350` | Initialized to 1; controls whether condition gates initial entry. |
| `0x19` | 1 | `force_once` | `bool8_t` | `0x00468350` | Bypasses pre-check when set; cleared after first child restart. |
| `0x1A` | 1 | `has_executed` | `bool8_t` | `0x00468350` | Cleared on Start (0x004683D0); set to 1 after first Tick. |
| `0x1B` | 1 | `precheck_first_only` | `bool8_t` | `0x00468350` | When set with check_before_first, evaluates pre-check only before first iteration. |

### `dsf_AIBTDebugDrawVisitor`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x04` | 16 | `cursor_pos` | `dsf_vec4f` | `0x0046DF40` | Current normalized screen-space layout cursor (init 0.5, 0.3, 0, 0). |
| `0x14` | 16 | `parent_pos` | `dsf_vec4f` | `0x0046DF40` | Parent node screen-space position for debug edge drawing. |
| `0x24` | 4 | `depth` | `int32_t` | `0x0046DF40` | Current tree traversal depth (used in (7 - depth) horizontal spacing). |

### `dsf_AIBTDecoratorNode`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x10` | 4 | `child` | `dsf_AIBTNode *` | `0x00468B80` | Single decorated child node. |

### `dsf_AIBTHintedSelector`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x34` | 28 | `source_children` | `dsf_AIBTNode *[7]` | `0x00467100` | Unordered source child list before priority bucketing/sorting into children (+0x10). |
| `0x50` | 4 | `source_child_count` | `uint32_t` | `0x004670D0` | Number of registered source children. |
| `0x54` | 28 | `child_priorities` | `int32_t[7]` | `0x004672E0` | Per-child hint priority levels (0=Negative, 1=Semi-negative, 2=Neutral, 3=Semi-positive, 4=Positive). |
| `0x74` | 4 | `rebuild_condition` | `dsf_AIBTCondition *` | `0x00467070` | Optional condition evaluated on Start (0x004672B0) to trigger child order rebuild. |
| `0x78` | 4 | `aux_condition` | `dsf_AIBTCondition *` | `0x00467070` | Secondary owned condition freed on Shutdown (0x00467070). |
| `0x7C` | 4 | `on_rebuild_callback` | `void (*)(dsf_AIBTTree *)` | `0x00467100` | Optional callback invoked after rebuilding prioritized child order. |
| `0x80` | 1 | `shuffle_equal_priority` | `bool8_t` | `0x00467100` | When non-zero, Fisher-Yates shuffles each priority bucket before weighted sort. |

### `dsf_AIBTNode`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x00` | 4 | `vftable` | `void **` | `0x00466E20` | Primary vtable (base 0x00DD8078): +0x00 dtor, +0x04 Init, +0x08 Shutdown, +0x0C Start, +0x10 Stop, +0x14 AddChild, +0x18 Tick, +0x1C GetDebugName, +0x20 AcceptVisitor. |
| `0x04` | 4 | `owner_tree` | `dsf_AIBTTree *` | `0x00466E10` | Owning behaviour/tree object (owner_tree+0x04 = dsf_AIVehicleController*, owner_tree+0x0C = active node cursor). |
| `0x08` | 4 | `parent` | `dsf_AIBTNode *` | `0x00466E80` | Parent BT node pointer; restored into owner_tree+0x0C on Stop. |
| `0x0C` | 1 | `is_initialized` | `bool8_t` | `0x00466E10` | Set to 1 by AIBTNode_Init (0x00466E10); cleared by AIBTNode_Shutdown (0x00466E40). |
| `0x0D` | 1 | `is_active` | `bool8_t` | `0x00466E70` | Set to 1 by AIBTNode_Start (0x00466E70); cleared by AIBTNode_Stop (0x00466E80). |

### `dsf_AIBTSequenceWithFallback`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x14` | 4 | `entry_condition` | `dsf_AIBTCondition *` | `0x00468920` | Condition that must evaluate true before primary child (+0x10) starts. |
| `0x18` | 4 | `continue_condition` | `dsf_AIBTCondition *` | `0x00468920` | Condition checked while primary runs; when false switches to fallback (+0x1C). |
| `0x1C` | 4 | `fallback_child` | `dsf_AIBTNode *` | `0x00468920` | Fallback BT node executed when continue_condition becomes false. |
| `0x20` | 1 | `primary_started` | `bool8_t` | `0x00468920` | True once entry_condition passed and primary child started. |
| `0x21` | 1 | `fallback_active` | `bool8_t` | `0x00468920` | True once execution has switched to fallback_child. |

### `dsf_AIDynamicPathCandidate`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x00` | 64 | `steps` | `dsf_AIDynamicPathStep[8]` | `0x00478330` | Up to 8 packed steps (float arrival_time +0x00, uint16 quant_steer +0x04, uint8 speed_cap +0x06, uint8 slice_lane_nibbles +0x07). |
| `0x40` | 4 | `step_count` | `uint32_t` | `0x00478330` | Number of steps in candidate (0..8). |
| `0x44` | 4 | `total_cost` | `float` | `0x00478330` | Accumulated path cost (sort key). |

### `dsf_AIDynamicPathPlanner`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x000` | 2432 | `slices` | `dsf_AIDynamicPathSlice[8]` | `0x00473FD0` | 8 forward corridor cross-section slices (stride 0x130 bytes each). |
| `0x980` | 4 | `slice_count` | `uint32_t` | `0x00473FD0` | Number of populated corridor slices (0..8). |
| `0x984` | 720 | `top_candidates` | `dsf_AIDynamicPathCandidate[10]` | `0x00478200` | Top-10 completed path candidates sorted by ascending total cost (stride 0x48). |
| `0xC54` | 4 | `candidate_count` | `uint32_t` | `0x00478200` | Number of completed path candidates stored (0..10). |
| `0xC58` | 16 | `start_pos` | `dsf_vec4f` | `0x00474EA0` | Vehicle starting world position. |
| `0xC68` | 16 | `start_fwd` | `dsf_vec4f` | `0x00474EA0` | Vehicle starting forward vector. |
| `0xC78` | 16 | `static_target_pos` | `dsf_vec4f` | `0x00474EA0` | Static target world position (used when track_moving_target==0). |
| `0xC88` | 4 | `start_route_dist` | `float` | `0x00473FD0` | Initial longitudinal distance along route. |
| `0xC90` | 160 | `speed_lut` | `float[40]` | `0x00473590` | Predicted vehicle speed lookup table at 0.05s intervals (0..1.95s). |
| `0xD30` | 160 | `dist_lut` | `float[40]` | `0x00473590` | Integrated cumulative distance lookup table at 0.05s intervals. |
| `0xDD0` | 4 | `hazard_weight` | `float` | `0x004760C0` | Blend weight for oncoming traffic hazard penalty (from driving_params+0x20). |
| `0xDDC` | 4 | `total_corridor_time` | `float` | `0x004794F0` | Estimated time to traverse entire corridor (normalizer for segment travel-time cost). |
| `0xDE8` | 4 | `last_reachable_slice` | `uint32_t` | `0x00477910` | Highest slice index with at least one unblocked candidate after pruning. |
| `0xDEC` | 4 | `preferred_lane_offset` | `float` | `0x00478330` | Preferred lateral lane offset (999999.9f = none). |
| `0xDF0` | 4 | `min_speed` | `float` | `0x00475840` | Minimum predicted speed floor. |
| `0xDF4` | 1 | `track_moving_target` | `bool8_t` | `0x00476710` | Non-zero when pursuing/intercepting a moving target vehicle. |
| `0xDF5` | 1 | `ignore_dynamic_obstacles` | `bool8_t` | `0x00477430` | Copied from driving_params+0x2C; skips swept OBB dynamic vehicle check when set. |

### `dsf_AIDynamicPathSlice`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x000` | 64 | `world_matrix` | `dsf_mat4x4` | `0x004755A0` | Cross-section world transform (row0=right, row2=fwd, row3=center pos). |
| `0x080` | 160 | `candidates` | `float[20][2]` | `0x004755A0` | Up to 20 candidate (lateral_offset, lane_cost) pairs. |
| `0x120` | 4 | `candidate_count` | `uint32_t` | `0x004755A0` | Number of lateral candidates in this slice. |
| `0x124` | 4 | `centerline_offset` | `float` | `0x004755A0` | Carriageway centerline lateral offset. |
| `0x128` | 4 | `speed_limit` | `float` | `0x004755A0` | Road/slice speed cap. |
| `0x12C` | 2 | `spatial_id` | `uint16_t` | `0x004755A0` | Road spatial/nav region ID (from AIRoadHandle_GetSpatialId). |
| `0x12E` | 1 | `center_blocked` | `bool8_t` | `0x00477910` | Set to 1 if slice center failed obstacle clearance. |

### `dsf_AIGroupTakedownController`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x00` | 4 | `owner_group` | `dsf_AIVehicleGroup *` | `0x00472480` | Back-pointer to owning dsf_AIVehicleGroup. |
| `0x04` | 4 | `attack_cooldown_duration` | `float` | `0x00472C40` | Cooldown (default 20.0s) applied after a category-1 takedown maneuver is assigned. |
| `0x08` | 4 | `idle_follow_distance` | `float` | `0x00472C40` | Follow distance assigned to controllers not currently executing a takedown maneuver. |
| `0x0C` | 4 | `aggression_scale` | `float` | `0x00472520` | Default 1.0f; used in GameVehicle_SetPerformance(aggression*0.25 + 1.0). |
| `0x10` | 12 | `max_slots_by_category` | `uint32_t[3]` | `0x00472C40` | Concurrent attacker caps for maneuver categories 1, 2, 3 (defaults: 1, 1, 3). |
| `0x1C` | 4 | `allowed_maneuver_mask` | `uint32_t` | `0x00472C40` | 13-bit mask of enabled takedown maneuvers (default 0xFFFFFFFF). |
| `0x20` | 4 | `maneuver_profile_idx` | `int32_t` | `0x00472C40` | Row index into DAT_00F02098[profile][13] weight table (default 1). |
| `0x24` | 4 | `eval_timer` | `float` | `0x00472C40` | Re-evaluation interval timer (reloaded to 1/30s = 0x3D088889). |
| `0x28` | 4 | `attack_cooldown_timer` | `float` | `0x00472C40` | Remaining cooldown before next category-1 takedown assignment. |
| `0x2C` | 3 | `exclusive_slot_active` | `bool8_t[3]` | `0x00472590` | Occupancy flags preventing duplicate simultaneous maneuvers ID 1, 2, or 3. |

### `dsf_AIRoadNetwork`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x000` | 720 | `bucket0_roads` | `uint16_t[360]` | `0x0047B3D0` | Road indices with flag bit 1 set (road+0x2A >> 1 & 1). |
| `0x2D0` | 4 | `bucket0_count` | `uint32_t` | `0x0047B3D0` | Number of road indices in bucket 0. |
| `0x2D4` | 240 | `bucket1_connectors` | `uint16_t[120]` | `0x0047B3D0` | Non-bit-10 roads adjacent to bit-10 roads (e.g. freeway connectors/on-ramps). |
| `0x3C4` | 4 | `bucket1_count` | `uint32_t` | `0x0047B3D0` | Number of road indices in bucket 1. |
| `0x3C8` | 600 | `bucket2_freeways` | `uint16_t[300]` | `0x0047B3D0` | Road indices with flag bit 10 set (road+0x2A >> 10 & 1). |
| `0x620` | 4 | `bucket2_count` | `uint32_t` | `0x0047B3D0` | Number of road indices in bucket 2. |
| `0x624` | 512 | `bucket3_special` | `uint16_t[256]` | `0x0047B3D0` | Road indices with flag bit 9 set (road+0x2A >> 9 & 1). |
| `0x824` | 4 | `bucket3_count` | `uint32_t` | `0x0047B3D0` | Number of road indices in bucket 3. |
| `0x828` | 2 | `lombard_street_handle` | `dsf_AIRoadHandle` | `0x0047B3D0` | Special road handle for "lombard_street AI Road 0" (idx | 0x8000). |
| `0x82A` | 2 | `mt_shortcut_02b_handle` | `dsf_AIRoadHandle` | `0x0047B3D0` | Special road handle for "mt_shortcut_02b AI Road 0" (gated by DAT_00FE7AD4). |
| `0x82C` | 2 | `mt_shortcut_02a_handle` | `dsf_AIRoadHandle` | `0x0047B3D0` | Special road handle for "mt_shortcut_02a AI Road 0" (gated by DAT_00FE7AD4). |
| `0x830` | 4 | `dt_8l_west_01_idx` | `int32_t` | `0x0047B3D0` | Special road index for "dt__8l_west_01 AI Road 3" (-1 if absent). |

### `dsf_AIVehicleController`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0xB64` | 4 | `takedown_active` | `int32_t` | `0x00472590` | 1 when a group takedown maneuver is active on this controller (also checked in 0x00469180 and 0x0046A5C0). |
| `0xB6C` | 4 | `takedown_maneuver_id` | `uint32_t` | `0x00472C40` | Active takedown maneuver index (0..12; 0xB = stuck/ram recovery maneuver). |
| `0xB80` | 4 | `active_route` | `dsf_AIRoute *` | `0x0046A120` | Current active AI route object. |
| `0xB8C` | 1 | `path_valid_a` | `bool8_t` | `0x00469F80` | Cleared by AIBTInvalidatePath (0x00469F80) and TakedownAbort (0x00472590). |
| `0xB90` | 1 | `path_valid_b` | `bool8_t` | `0x00469F80` | Cleared alongside path_valid_a on path invalidation. |
| `0xDE8` | 16 | `stop_target_pos` | `dsf_vec4f` | `0x00469420` | World target position for StopAt / GetTo behaviours. |
| `0xDF8` | 4 | `target_interface` | `void *` | `0x0046FB60` | Polymorphic chase/getaway target accessor interface (vt+0x10 predict, vt+0x18 get_mat, vt+0x28 get_veh, vt+0x30 get_vel, vt+0x38 get_speed). |
| `0xE00` | 4 | `stop_target_radius` | `float` | `0x0046D990` | Arrival/braking radius around stop_target_pos (+0xDE8). |
| `0xE10` | 4 | `objective_mode` | `int32_t` | `0x0046FB60` | AI objective/task mode (2=StopAt, 3/4=Chase/Target, 5/6=Race/FollowRoute). |
| `0xE34` | 4 | `stop_speed_cap` | `float` | `0x00469420` | Computed deceleration speed limit written by ControlSpeedToStop (0x00469420). |
| `0xE68` | 4 | `rubber_band_target_speed` | `float` | `0x00470D90` | Effective desired speed after group + player rubber-banding. |
| `0xE6C` | 4 | `rubber_band_player_delta` | `float` | `0x00470D90` | Signed speed offset from player rubber-banding. |
| `0xE70` | 4 | `rubber_band_group_delta` | `float` | `0x00470D90` | Signed speed offset from group convoy rubber-banding. |
| `0xE74` | 4 | `rubber_band_perf_tweak` | `float` | `0x00470D90` | Computed catchup performance multiplier [0..1]. |
| `0xE78` | 4 | `rubber_band_max_speed` | `float` | `0x00470D90` | Effective upper speed cap for rubber-banding. |
| `0xE8C` | 4 | `group_role` | `int32_t` | `0x0046FC00` | Role within dsf_AIVehicleGroup (0=takedown attacker, 1=follow-spacing). |
| `0xEC0` | 4 | `preferred_road_type_mask` | `uint32_t` | `0x0046F180` | Active 4-bit road-type preference mask used by UpdateRouteMatchMetadata (0x0046A8F0). |
| `0xF9C` | 4 | `vehicle_group` | `dsf_AIVehicleGroup *` | `0x0046FCD0` | Owning dsf_AIVehicleGroup pointer (zeroed by AIVehicleGroup_Clear 0x0046FCD0). |
| `0x10E8` | 4 | `assigned_follow_distance` | `float` | `0x00472380` | Staggered follow distance written by FollowController (0x00472380) and TakedownController (0x00472C40). |
| `0x10F4` | 4 | `player_target_override` | `dsf_GameVehicle *` | `0x00470330` | Optional explicit player/target GameVehicle override for rubber-banding. |

### `dsf_AIVehicleGroup`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x00` | 4 | `node_pool_head` | `void *` | `0x0046FEF0` | Free-list head or bump pointer into inline 12B member node pool (+0x0C..+0xFB). |
| `0x04` | 4 | `node_pool_free_count` | `uint32_t` | `0x0046FEF0` | Number of recycled nodes currently on the free list. |
| `0x08` | 4 | `member_count` | `uint32_t` | `0x0046FEF0` | Active number of dsf_AIVehicleController* members in the group. |
| `0xFC` | 8 | `member_list_sentinel` | `void *[2]` | `0x0046FEF0` | Circular doubly-linked list sentinel (+0xFC prev/tail, +0x100 next/head). |
| `0x104` | 48 | `takedown_controller` | `dsf_AIGroupTakedownController` | `0x0046FEF0` | Embedded group takedown coordinator (owner ptr +0x104, params +0x108..+0x133). |
| `0x134` | 12 | `follow_controller` | `dsf_AIGroupFollowController` | `0x0046FEF0` | Embedded group follow-spacing coordinator (owner ptr +0x134, base_dist +0x138=5.0f, timer +0x13C). |
| `0x140` | 4 | `group_id` | `uint32_t` | `0x0046FEF0` | Monotonically assigned group ID from DAT_00FED3C4++. |

### `dsf_FixedString132`

| Offset | Size | Field | Type | Anchor VA | Notes |
|---|---:|---|---|---|---|
| `0x00` | 132 | `chars` | `char[132]` | `0x00467AC0` | Inline character buffer (null-terminated on demand by debug printers). |
| `0x84` | 4 | `length` | `uint32_t` | `0x00467AC0` | Active string byte length. |

## 5. Recovered Globals & Vtables

| VA | RVA | Section | Name | Type | Notes |
|---|---|---|---|---|---|
| `0x00DD8078` | `0x9D8078` | `.rdata` | `AIBTNode_vftable` | `void *[]` | Base ActiveLife BT node vtable (installed by 0x00466E20/0x00466E90/0x00466ED0). |
| `0x00DD80FC` | `0x9D80FC` | `.rdata` | `AIBTHintedSelector_vftable` | `void *[]` | Vtable for AIBTHintedSelector (installed by 0x004670D0). |
| `0x00DD81E4` | `0x9D81E4` | `.rdata` | `AIBTConditionalExecution_vftable` | `void *[]` | Vtable for AIBTConditionalExecution decorator (installed by 0x004682A0). |
| `0x00DD8228` | `0x9D8228` | `.rdata` | `AIBTConditionalLoop_vftable` | `void *[]` | Vtable for AIBTConditionalLoop decorator (installed by 0x00468320/0x00468460). |
| `0x00DD8264` | `0x9D8264` | `.rdata` | `AIBTForLoop_vftable` | `void *[]` | Vtable for AIBTForLoop decorator (installed by 0x00468510/0x00468590). |
| `0x00DD8300` | `0x9D8300` | `.rdata` | `AIBTNegate_vftable` | `void *[]` | Vtable for AIBTNegate decorator (installed by 0x00468770). |
| `0x00DD8330` | `0x9D8330` | `.rdata` | `AIBTReference_vftable` | `void *[]` | Vtable for AIBTReference decorator (installed by 0x00468820). |
| `0x00DD8370` | `0x9D8370` | `.rdata` | `AIBTSequenceWithFallback_vftable` | `void *[]` | Vtable for AIBTSequenceWithFallback decorator (installed by 0x00468920/0x00468B00). |
| `0x00DD83B4` | `0x9D83B4` | `.rdata` | `AIBTDecorator_vftable` | `void *[]` | Base vtable for single-child BT decorators (installed by 0x00468B80). |
| `0x00DD83DC` | `0x9D83DC` | `.rdata` | `AIBTTimedLoop_vftable` | `void *[]` | Vtable for AIBTTimedLoop decorator (installed by 0x00468D30). |
| `0x00DD84A0` | `0x9D84A0` | `.rdata` | `AIBTClearFlag_vftable` | `void *[]` | Vtable for AIBTClearFlag leaf action (installed by 0x00468E60). |
| `0x00DD8554` | `0x9D8554` | `.rdata` | `AIBTBehaviourDispatcher_vftable` | `void *[]` | Vtable for top-level ActiveLife sub-behaviour dispatcher node (installed by 0x00468FE0). |
| `0x00DD86A0` | `0x9D86A0` | `.rdata` | `AIBTCreatePath_AsyncCallback_vftable` | `void *[]` | Secondary async-callback interface vtable at CreatePath+0x10 (installed by 0x00469820). |
| `0x00DD86A8` | `0x9D86A8` | `.rdata` | `AIBTCreatePath_vftable` | `void *[]` | Primary vtable for AIBTCreatePath leaf action (installed by 0x00469820). |
| `0x00DD8700` | `0x9D8700` | `.rdata` | `AIBTCreateRoute_AsyncCallback_vftable` | `void *[]` | Secondary async-callback interface vtable at CreateRoute+0x10 (installed by 0x004699B0). |
| `0x00DD8708` | `0x9D8708` | `.rdata` | `AIBTCreateRoute_vftable` | `void *[]` | Primary vtable for AIBTCreateRoute leaf action (installed by 0x004699B0). |
| `0x00DD8738` | `0x9D8738` | `.rdata` | `AIBTExecuteBehaviour_vftable` | `void *[]` | Vtable for AIBTExecuteBehaviour leaf action (installed by 0x00469BC0). |
| `0x00DD8774` | `0x9D8774` | `.rdata` | `AIBTFailIfCondition_vftable` | `void *[]` | Vtable for AIBTFailIfCondition leaf action (installed by 0x00469D50). |
| `0x00DD8834` | `0x9D8834` | `.rdata` | `AIBTInvalidatePath_vftable` | `void *[]` | Vtable for AIBTInvalidatePath leaf action (installed by 0x00469F60). |
| `0x00DD89A8` | `0x9D89A8` | `.rdata` | `AIBTSetIndicators_vftable` | `void *[]` | Vtable for AIBTSetIndicators leaf action (installed by 0x0046A2C0). |
| `0x00DD8A10` | `0x9D8A10` | `.rdata` | `AIBTSetOverrideMode_vftable` | `void *[]` | Vtable for AIBTSetOverrideMode leaf action (installed by 0x0046A3C0). |
| `0x00DD8ACC` | `0x9D8ACC` | `.rdata` | `AIBTUpdateDynamicPath_AsyncCallback_vftable` | `void *[]` | Secondary async-callback interface vtable at UpdateDynamicPath+0x10 (installed by 0x0046A550). |
| `0x00DD8AD4` | `0x9D8AD4` | `.rdata` | `AIBTUpdateDynamicPath_vftable` | `void *[]` | Primary vtable for AIBTUpdateDynamicPath leaf action (installed by 0x0046A550). |
| `0x00DD8DC0` | `0x9D8DC0` | `.rdata` | `AIBTCompositeCondition_vftable` | `void *[]` | Vtable for AIBTCompositeCondition (installed by 0x0046B940/0x0046B990). |
| `0x00DD8DD0` | `0x9D8DD0` | `.rdata` | `AIBTConditionNode_vftable` | `void *[]` | Vtable for AIBTConditionNode leaf (installed by 0x0046B9E0). |
| `0x00DD8F5C` | `0x9D8F5C` | `.rdata` | `AIBTNegatedCondition_vftable` | `void *[]` | Vtable for AIBTNegatedCondition wrapper (installed by 0x0046C580). |
| `0x00DD8F9C` | `0x9D8F9C` | `.rdata` | `AIBTCond_IsOffRouteOrWrongWay_vftable` | `void *[]` | Vtable for AIBTCond_IsOffRouteOrWrongWay (installed by 0x0046C660). |
| `0x00DD9240` | `0x9D9240` | `.rdata` | `AIBTDebugDrawVisitor_vftable` | `void *[]` | Vtable for AIBTDebugDrawVisitor (installed by 0x0046DF40). |
| `0x00F01A00` | `0xB01A00` | `.rdata` | `g_AIGroupTakedown_CanStartPredicates` | `bool (*[13])(const void *)` | 13-entry function pointer table of maneuver eligibility predicates queried by AIGroupTakedownController_AssignManeuvers (0x00472C40). |
| `0x00F01A58` | `0xB01A58` | `.rdata` | `g_AIGroupTakedown_ShouldAbortPredicates` | `bool (*[13])(void *, const void *)` | 13-entry function pointer table of maneuver abort predicates queried by AIGroupTakedownController_ValidateActiveManeuvers (0x004725F0). |
| `0x00F01AB0` | `0xB01AB0` | `.rdata` | `g_AIGroupTakedown_GetCategoryFuncs` | `int32_t (*[13])(void)` | 13-entry function pointer table returning slot category (0..3) for each takedown maneuver (0x00472C40). |
| `0x00F01D5C` | `0xB01D5C` | `.rdata` | `g_AIBTHintedSelector_BucketWeights` | `int32_t[5]` | 5-element priority bucket weight scale table (scaled *100 for random priority jitter in AIBTHintedSelector_RebuildChildOrder 0x00467100). |
| `0x00F01F90` | `0xB01F90` | `.rdata` | `g_AIBTCond_TargetMovedSpeedScale` | `float` | Speed-squared multiplier in AIBTCond_TargetMoved_Evaluate (0x0046CE00). |
| `0x00F02098` | `0xB02098` | `.rdata` | `g_AIGroupTakedown_ProfileWeights` | `float[][13]` | 2D table of takedown maneuver selection weights indexed by [maneuver_profile_idx][0..12] in 0x00472C40. |
| `0x00FE7AD4` | `0xBE7AD4` | `.data` | `g_AIRoadNetwork_AllowMtShortcuts` | `bool8_t` | When 0, AIRoadNetwork_GetConnectedRoads (0x0047BE80) excludes mt_shortcut_02a and mt_shortcut_02b. |
| `0x00FED1B0` | `0xBED1B0` | `.data` | `g_AIBTDebugDraw_StepOffsetVec` | `dsf_vec4f` | Screen-space vertical/child step offset vector used by AIBTDebugDrawVisitor (0x0046E180/0x0046E390/0x0046E5D0). |
| `0x00FED1C0` | `0xBED1C0` | `.data` | `g_AIBTDebugDraw_SiblingSpanVec` | `dsf_vec4f` | Screen-space horizontal sibling spacing vector scaled by (7 - depth) in AIBTDebugDrawVisitor (0x0046E180/0x0046E390). |
| `0x00FED3B4` | `0xBED3B4` | `.data` | `g_AIRouteHints_MaxRoadSearchDistSq` | `dsf_vec4f` | SIMD broadcast max squared distance threshold for nearby preferred road search in 0x0046F2E0. |
| `0x00FED3C4` | `0xBED3C4` | `.data` | `g_AIVehicleGroup_NextId` | `uint32_t` | Monotonic counter incremented in AIVehicleGroup_Ctor (0x0046FEF0) to assign unique group IDs. |
| `0x00FED6EC` | `0xBED6EC` | `.data` | `g_AIDynamicPath_ObstacleBroadphasePad` | `float` | Extra broadphase radius padding added in AIDynamicPathPlanner_SweepDynamicVehicleObstacles (0x00476AD0). |
| `0x00FED6FC` | `0xBED6FC` | `.data` | `g_AIDynamicPath_StaticHitPenalty` | `dsf_vec4f` | Cost penalty added on static collision raycast hit in AIDynamicPathPlanner_EvaluateSegmentCost (0x00477430). |
| `0x016DA800` | `0x12DA800` | `.bss` | `g_RoadAtlas_RoadArrayBase` | `void *` | Base pointer to contiguous 0x34-byte road descriptor records indexed by 14-bit dsf_AIRoadHandle index. |

## 6. Exhaustive 368-Function Inventory

### Part 5 (`aibt_part5.c`: `0x00466E10` – `0x00469A20`, 92 functions)

| # | VA | RVA | Size | CC | Name | Summary |
|---:|---|---|---:|---|---|---|
| 1 | `0x00466E10` | `0x066E10` | 15 | `__thiscall` | `AIBTNode_Init` | Base ActiveLife BT node Init (vt+0x04). Stores owner tree/behaviour pointer at this+0x04 and sets is_initialized (+0x0C) = 1. |
| 2 | `0x00466E20` | `0x066E20` | 23 | `__thiscall` | `AIBTNode_Ctor` | Base ActiveLife BT node constructor. Installs vtable 0x00DD8078, zeroes tree (+0x04), parent (+0x08), is_initialized (+0x0C), and is_active (+0x0D). Called by 13 BT node subclass ctors. |
| 3 | `0x00466E40` | `0x066E40` | 46 | `__thiscall` | `AIBTNode_Shutdown` | Base ActiveLife BT node Shutdown/Deinit (vt+0x08). If initialized (+0x0C): invokes Stop (vt+0x10) if active (+0x0D), clears tree->current_node (+0x0C) if pointing to this, zeroes parent/tree/is_initialized. |
| 4 | `0x00466E70` | `0x066E70` | 12 | `__thiscall` | `AIBTNode_Start` | Base ActiveLife BT node Start/Enter (vt+0x0C). Sets is_active (+0x0D) = 1 and records this as tree->current_node (tree+0x0C). |
| 5 | `0x00466E80` | `0x066E80` | 16 | `__thiscall` | `AIBTNode_Stop` | Base ActiveLife BT node Stop/Exit (vt+0x10). Clears is_active (+0x0D) = 0, restores tree->current_node (tree+0x0C) = this->parent (+0x08), and returns true (1). |
| 6 | `0x00466E90` | `0x066E90` | 57 | `__thiscall` | `AIBTNode_Dtor` | Base ActiveLife BT node destructor. Restores vtable 0x00DD8078, stops and detaches from tree if initialized, then resets vtable to purecall base 0x00EA5C30. |
| 7 | `0x00466ED0` | `0x066ED0` | 77 | `__thiscall` | `AIBTNode_ScalarDeletingDtor` | Base ActiveLife BT node scalar deleting destructor (vt+0x00). Runs inline AIBTNode_Dtor cleanup and calls GameAllocator_Free(this) if (flags & 1). |
| 8 | `0x00467070` | `0x067070` | 90 | `__thiscall` | `AIBTHintedSelector_Shutdown` | HintedSelector Shutdown (vt+0x08). Releases condition objects at +0x74 and +0x78 via 0x0040F2A0, clears callback (+0x7C), hint fields (+0x70, +0x50), and chains to CompositeNode shutdown 0x00466C90. |
| 9 | `0x004670D0` | `0x0670D0` | 44 | `__thiscall` | `AIBTHintedSelector_Ctor` | HintedSelector constructor. Calls AIBTNode_Ctor, installs vtable 0x00DD80FC, zeroes active child count (+0x2C), source child count (+0x50), hint pointers/callback (+0x70..+0x7C), and shuffle flag (+0x80). |
| 10 | `0x00467100` | `0x067100` | 432 | `__thiscall` | `AIBTHintedSelector_RebuildChildOrder` | Buckets up to 7 source children (+0x34..+0x4C) by priority level 0..4 (+0x54..+0x6C), optionally shuffles each bucket (0x00467530 if +0x80!=0), assigns jittered weights using DAT_00F01D5C[0..4]*100 via RNG 0x0045C520, sorts 12B tuples via 0x00467C90, writes ordered child array at +0x10 (+0x2C count), and invokes optional callback (+0x7C)(tree). |
| 11 | `0x004672B0` | `0x0672B0` | 36 | `__thiscall` | `AIBTHintedSelector_Start` | HintedSelector Start (vt+0x0C). If rebuild-condition (+0x74) is null or evaluates true (vt+0x04), calls AIBTHintedSelector_RebuildChildOrder (0x00467100), then delegates to AIBTSelector_Start (0x00467F10). |
| 12 | `0x004672E0` | `0x0672E0` | 35 | `__thiscall` | `AIBTHintedSelector_SetChildPriority` | HintedSelector priority updater (vt+0x20). Writes priority (0..4: Negative..Positive) into this+0x54[child_idx]; if changed and no external condition (+0x74==0), immediately rebuilds order via 0x00467100. |
| 13 | `0x00467310` | `0x067310` | 143 | `__cdecl` | `StlSort12_PushHeap` | MSVC STL std::_Push_heap instantiation for 12-byte HintedSelector priority tuples (child_ptr, weight, bucket). Called by 0x00467470. |
| 14 | `0x004673A0` | `0x0673A0` | 208 | `__cdecl` | `StlSort12_MedianOf3` | MSVC STL std::_Med3 instantiation for 12-byte HintedSelector tuples. Orders *a <= *b <= *c by comparator. Called by 0x00467580. |
| 15 | `0x00467470` | `0x067470` | 187 | `__cdecl` | `StlSort12_AdjustHeap` | MSVC STL std::_Adjust_heap instantiation for 12-byte HintedSelector tuples. Sifts down then calls StlSort12_PushHeap (0x00467310). |
| 16 | `0x00467530` | `0x067530` | 75 | `__cdecl` | `StlRandomShuffle4_Uint32` | MSVC STL std::random_shuffle instantiation for 4-byte child pointer buckets in AIBTHintedSelector_RebuildChildOrder (0x00467100), using RNG LAB_00466f20. |
| 17 | `0x00467580` | `0x067580` | 176 | `__cdecl` | `StlSort12_MedianOf9` | MSVC STL std::_Median instantiation for 12-byte HintedSelector tuples (Tukey ninther when count > 40, else Med3 via 0x004673A0). |
| 18 | `0x00467630` | `0x067630` | 110 | `__cdecl` | `StlSort12_MakeHeap` | MSVC STL std::_Make_heap instantiation for 12-byte HintedSelector tuples. Calls StlSort12_AdjustHeap (0x00467470). |
| 19 | `0x004676B0` | `0x0676B0` | 727 | `__cdecl` | `StlSort12_UnguardedPartition` | MSVC STL std::_Unguarded_partition (3-way Dutch-flag quicksort partition) for 12-byte HintedSelector tuples. Calls StlSort12_MedianOf9 (0x00467580). |
| 20 | `0x00467990` | `0x067990` | 249 | `__cdecl` | `StlSort12_InsertionSort` | MSVC STL std::_Insertion_sort instantiation for 12-byte HintedSelector tuples (used for subarrays <= 32 elements). |
| 21 | `0x00467AC0` | `0x067AC0` | 50 | `__thiscall` | `FixedString132_AssignCStr` | Measures strlen(src), stores length at this+0x84, and copies bytes via _memcpy_s into this+0x00 (132-byte fixed string buffer). |
| 22 | `0x00467B00` | `0x067B00` | 39 | `__thiscall` | `AIBTSelector_GetName` | Selector GetDebugName (vt+0x1C). Writes "Selector" (len 8) into out_name (+0x84=8). |
| 23 | `0x00467B30` | `0x067B30` | 159 | `__cdecl` | `StlSort12_SortHeap` | MSVC STL std::_Sort_heap instantiation for 12-byte HintedSelector tuples. Repeatedly pops max via StlSort12_AdjustHeap (0x00467470). |
| 24 | `0x00467BF0` | `0x067BF0` | 39 | `__thiscall` | `AIBTHintedSelector_GetName` | HintedSelector GetDebugName (vt+0x1C). Writes "HintedSelector" (len 14) into out_name (+0x84=14). |
| 25 | `0x00467C20` | `0x067C20` | 30 | `__thiscall` | `AIBTNode_DeletingDtorWrapper` | Shared scalar deleting destructor thunk (vt+0x00) for BT node subclasses without extra destructor work: calls AIBTNode_Dtor (0x00466E90) then GameAllocator_Free if (flags & 1). |
| 26 | `0x00467C90` | `0x067C90` | 330 | `__cdecl` | `StlSort12_IntroSort` | MSVC STL std::_Sort (introsort) instantiation for 12-byte HintedSelector priority tuples using comparator LAB_00466f40. Dispatches to partition (0x004676B0), heapsort (0x00467630/0x00467B30), and insertion sort (0x00467990). |
| 27 | `0x00467DE0` | `0x067DE0` | 59 | `__thiscall` | `AIBTParallelExecution_Start` | ParallelExecution Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70) and starts all children in this+0x10[0..child_count-1] via child->Start (vt+0x0C). |
| 28 | `0x00467EA0` | `0x067EA0` | 39 | `__thiscall` | `AIBTParallelExecution_GetName` | ParallelExecution GetDebugName (vt+0x1C). Writes "ParallelExecution" (len 17) into out_name (+0x84=17). |
| 29 | `0x00467F10` | `0x067F10` | 37 | `__thiscall` | `AIBTSelector_Start` | Selector Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70), resets active child cursor (+0x30) = &this->children[0] (+0x10), and invokes first child's Start (vt+0x0C). Also called by HintedSelector_Start. |
| 30 | `0x00467F40` | `0x067F40` | 91 | `__thiscall` | `AIBTSelector_Tick` | Selector Tick (vt+0x18). Ticks active child (**cursor). If non-RUNNING (1=SUCCESS or 2=FAILURE), stops child (vt+0x10); on FAILURE (2) advances cursor (+0x30)+=4 and starts next child returning RUNNING (0) until exhausted. |
| 31 | `0x00467FE0` | `0x067FE0` | 32 | `__thiscall` | `AIBTSequence_Start` | Sequence Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70), sets cursor (+0x30) = &this->children[0] (+0x10), and tail-calls first child's Start (vt+0x0C). |
| 32 | `0x00468080` | `0x068080` | 39 | `__thiscall` | `AIBTSequence_GetName` | Sequence GetDebugName (vt+0x1C). Writes "Sequence" (len 8) into out_name (+0x84=8). |
| 33 | `0x004680F0` | `0x0680F0` | 20 | `__thiscall` | `AIBTTimer_Start` | Timer Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70) and reloads remaining_time (+0x10) from configured duration (+0x14). |
| 34 | `0x004681B0` | `0x0681B0` | 39 | `__thiscall` | `AIBTTimer_GetName` | Timer GetDebugName (vt+0x1C). Writes "Timer" (len 5) into out_name (+0x84=5). |
| 35 | `0x00468210` | `0x068210` | 30 | `__thiscall` | `AIBTConditionalExecution_Start` | ConditionalExecution Start (vt+0x0C). Calls AIBTDecorator_Start (0x00468BA0); if ok, resets/starts attached condition (+0x14) via vt+0x0C. |
| 36 | `0x00468230` | `0x068230` | 53 | `__thiscall` | `AIBTConditionalExecution_Tick` | ConditionalExecution Tick (vt+0x18). Evaluates condition (+0x14) via vt+0x04; if true returns child->Tick(dt) (+0x10, vt+0x18), otherwise returns FAILURE (2). |
| 37 | `0x00468270` | `0x068270` | 45 | `__thiscall` | `AIBTConditionalExecution_Shutdown` | ConditionalExecution Shutdown (vt+0x08). If initialized (+0x0C), releases condition (+0x14) via 0x0040F2A0 and chains to AIBTDecorator_Shutdown (0x00468C20). |
| 38 | `0x004682A0` | `0x0682A0` | 48 | `__cdecl` | `AIBTConditionalExecution_PoolCreate` | ClassFactory pool allocator for ConditionalExecution (called from init thunk 0x00D1AFA0). Allocates from ObjectPool(0x13), runs AIBTDecorator_Ctor (0x00468B80), installs vtable 0x00DD81E4. |
| 39 | `0x004682D0` | `0x0682D0` | 39 | `__thiscall` | `AIBTConditionalExecution_GetName` | ConditionalExecution GetDebugName (vt+0x1C). Writes "ConditionalExecution" (len 20) into out_name (+0x84=20). |
| 40 | `0x00468320` | `0x068320` | 36 | `__thiscall` | `AIBTConditionalLoop_Ctor` | ConditionalLoop constructor. Calls AIBTDecorator_Ctor (0x00468B80), installs vtable 0x00DD8228, clears condition (+0x14) and loop state flags (+0x19..+0x1B), sets check_before_first (+0x18) = 1. |
| 41 | `0x00468350` | `0x068350` | 123 | `__thiscall` | `AIBTConditionalLoop_Tick` | ConditionalLoop Tick (vt+0x18). Checks condition (+0x14, vt+0x04) per flags (+0x18..+0x1B), returning SUCCESS (1) if loop condition is false; ticks child (+0x10), and if child returns SUCCESS (1) while condition remains true, stops and restarts child and returns RUNNING (0). |
| 42 | `0x004683D0` | `0x0683D0` | 34 | `__thiscall` | `AIBTConditionalLoop_Start` | ConditionalLoop Start (vt+0x0C). Calls AIBTDecorator_Start (0x00468BA0), starts condition (+0x14, vt+0x0C) if ok, and clears has_executed (+0x1A) = 0. |
| 43 | `0x00468400` | `0x068400` | 45 | `__thiscall` | `AIBTConditionalLoop_Shutdown` | ConditionalLoop Shutdown (vt+0x08). If initialized, frees condition (+0x14) via 0x0040F2A0 and calls AIBTDecorator_Shutdown (0x00468C20). |
| 44 | `0x00468430` | `0x068430` | 5 | `__cdecl` | `ReturnFalse_Stub_00468430` | 5-byte COMDAT-folded virtual stub returning 0 (false). Shared by AI BT/condition classes and 21 Quazal vtables via MSVC ICF. |
| 45 | `0x00468460` | `0x068460` | 69 | `__cdecl` | `AIBTConditionalLoop_PoolCreate` | ClassFactory pool allocator for ConditionalLoop (called from 0x00D1AFC0). Allocates from ObjectPool(0x13), runs AIBTDecorator_Ctor, installs vtable 0x00DD8228 and default flags (+0x18=1). |
| 46 | `0x004684B0` | `0x0684B0` | 39 | `__thiscall` | `AIBTConditionalLoop_GetName` | ConditionalLoop GetDebugName (vt+0x1C). Writes "ConditionalLoop" (len 15) into out_name (+0x84=15). |
| 47 | `0x00468500` | `0x068500` | 12 | `__thiscall` | `AIBTForLoop_Start` | ForLoop Start (vt+0x0C). Resets iteration counter (+0x18) = 0 and delegates to AIBTDecorator_Start (0x00468BA0). |
| 48 | `0x00468510` | `0x068510` | 26 | `__thiscall` | `AIBTForLoop_Ctor` | ForLoop constructor. Calls AIBTDecorator_Ctor (0x00468B80), zeroes max_iterations (+0x14) and current_iteration (+0x18), installs vtable 0x00DD8264. |
| 49 | `0x00468590` | `0x068590` | 62 | `__cdecl` | `AIBTForLoop_PoolCreate` | ClassFactory pool allocator for ForLoop (called from 0x00D1AFE0). Allocates from ObjectPool(0x13), runs AIBTDecorator_Ctor, installs vtable 0x00DD8264, zeroes +0x14/+0x18. |
| 50 | `0x004685D0` | `0x0685D0` | 39 | `__thiscall` | `AIBTForLoop_GetName` | ForLoop GetDebugName (vt+0x1C). Writes "ForLoop" (len 7) into out_name (+0x84=7). |
| 51 | `0x00468650` | `0x068650` | 39 | `__thiscall` | `AIBTIgnoreFailure_GetName` | IgnoreFailure GetDebugName (vt+0x1C). Writes "IgnoreFailure" (len 13) into out_name (+0x84=13). |
| 52 | `0x00468710` | `0x068710` | 39 | `__thiscall` | `AIBTLoop_GetName` | Loop decorator GetDebugName (vt+0x1C). Writes 4-byte name string from DAT_00DD82F8 ("Loop", between IgnoreFailure 0x00DD82C0 and Negate 0x00DD8328) into out_name (+0x84=4). |
| 53 | `0x00468770` | `0x068770` | 48 | `__cdecl` | `AIBTNegate_PoolCreate` | ClassFactory pool allocator for Negate decorator (called from 0x00D1B040). Allocates from ObjectPool(0x13), runs AIBTDecorator_Ctor, installs vtable 0x00DD8300. |
| 54 | `0x004687A0` | `0x0687A0` | 39 | `__thiscall` | `AIBTNegate_GetName` | Negate GetDebugName (vt+0x1C). Writes "Negate" (len 6) into out_name (+0x84=6). |
| 55 | `0x004687D0` | `0x0687D0` | 5 | `__thiscall` | `AIBTNode_ShutdownThunk` | 5-byte jump thunk directly to AIBTNode_Shutdown (0x00466E40), used as vt+0x08 slot for Reference/leaf BT node subclasses. |
| 56 | `0x00468820` | `0x068820` | 48 | `__cdecl` | `AIBTReference_PoolCreate` | ClassFactory pool allocator for Reference decorator (called from 0x00D1B060; strings "Reference" / "Ref [%s]" at 0x00DD8358..0x00DD8364). Allocates from ObjectPool(0x13), runs AIBTDecorator_Ctor, installs vtable 0x00DD8330. |
| 57 | `0x00468920` | `0x068920` | 35 | `__thiscall` | `AIBTSequenceWithFallback_Ctor` | SequenceWithFallback constructor. Calls AIBTDecorator_Ctor, installs vtable 0x00DD8370, zeroes entry_cond (+0x14), continue_cond (+0x18), fallback_node (+0x1C), primary_started (+0x20), fallback_active (+0x21). |
| 58 | `0x00468950` | `0x068950` | 48 | `__thiscall` | `AIBTSequenceWithFallback_Start` | SequenceWithFallback Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70), resets primary_started (+0x20) and fallback_active (+0x21) to 0, and starts both entry_cond (+0x14) and continue_cond (+0x18) via vt+0x0C. |
| 59 | `0x00468980` | `0x068980` | 56 | `__thiscall` | `AIBTSequenceWithFallback_Stop` | SequenceWithFallback Stop (vt+0x10). Calls AIBTNode_Stop (0x00466E80); stops primary child (+0x10) if active (+0x0D) and stops fallback child (+0x1C) if active (+0x0D), clearing +0x20/+0x21. |
| 60 | `0x004689C0` | `0x0689C0` | 136 | `__thiscall` | `AIBTSequenceWithFallback_Tick` | SequenceWithFallback Tick (vt+0x18). If fallback_active (+0x21), ticks fallback (+0x1C). Else if !primary_started (+0x20), waits for entry_cond (+0x14) then starts primary (+0x10); while running checks continue_cond (+0x18), switching to fallback (+0x1C) on false. |
| 61 | `0x00468A50` | `0x068A50` | 134 | `__thiscall` | `AIBTSequenceWithFallback_Shutdown` | SequenceWithFallback Shutdown (vt+0x08). Frees entry_cond (+0x14) and distinct continue_cond (+0x18), stops/shuts down/frees fallback child (+0x1C) via 0x0040F2A0, clears +0x20/+0x21, chains to AIBTDecorator_Shutdown (0x00468C20). |
| 62 | `0x00468B00` | `0x068B00` | 66 | `__cdecl` | `AIBTSequenceWithFallback_PoolCreate` | ClassFactory pool allocator for SequenceWithFallback (called from 0x00D1B080). Allocates from ObjectPool(0x13), runs AIBTDecorator_Ctor, installs vtable 0x00DD8370 and zeroes +0x14..+0x21. |
| 63 | `0x00468B50` | `0x068B50` | 39 | `__thiscall` | `AIBTSequenceWithFallback_GetName` | SequenceWithFallback GetDebugName (vt+0x1C). Writes "SequenceWithFallback" (len 20) into out_name (+0x84=20). |
| 64 | `0x00468B80` | `0x068B80` | 25 | `__thiscall` | `AIBTDecorator_Ctor` | Base single-child BT decorator constructor. Calls AIBTNode_Ctor (0x00466E20), installs vtable 0x00DD83B4, zeroes child (+0x10). Called by 10 decorator ctors/factories. |
| 65 | `0x00468BA0` | `0x068BA0` | 40 | `__thiscall` | `AIBTDecorator_Start` | Base BT decorator Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70) and child->Start (vt+0x0C), returning 1 only if both succeed. |
| 66 | `0x00468BD0` | `0x068BD0` | 40 | `__thiscall` | `AIBTDecorator_Stop` | Base BT decorator Stop (vt+0x10). Calls AIBTNode_Stop (0x00466E80) and child->Stop (vt+0x10), returning 1 only if both succeed. |
| 67 | `0x00468C00` | `0x068C00` | 31 | `__thiscall` | `AIBTDecorator_Init` | Base BT decorator Init (vt+0x24). Calls AIBTNode_Init(tree) (0x00466E10), binds this->child (+0x10) = child and sets child->parent (+0x08) = this. |
| 68 | `0x00468C20` | `0x068C20` | 68 | `__thiscall` | `AIBTDecorator_Shutdown` | Base BT decorator Shutdown (vt+0x08). If initialized, stops child (+0x10) if active, invokes child->Shutdown (vt+0x08), frees child via 0x0040F2A0, then calls AIBTNode_Shutdown (0x00466E40). |
| 69 | `0x00468C70` | `0x068C70` | 20 | `__thiscall` | `AIBTTimedLoop_Start` | TimedLoop Start (vt+0x0C). Calls AIBTDecorator_Start (0x00468BA0) and reloads remaining_time (+0x14) from duration (+0x18). |
| 70 | `0x00468CD0` | `0x068CD0` | 87 | `__thiscall` | `AIBTTimedLoop_Tick` | TimedLoop Tick (vt+0x18). While remaining_time (+0x14) > 0: ticks child (+0x10); on SUCCESS (1) stops/restarts child and returns RUNNING (0); decrements remaining_time by dt. Returns SUCCESS (1) when timer expires. |
| 71 | `0x00468D30` | `0x068D30` | 48 | `__cdecl` | `AIBTTimedLoop_PoolCreate` | ClassFactory pool allocator for TimedLoop (called from 0x00D1B0A0). Allocates from ObjectPool(0x13), runs AIBTDecorator_Ctor, installs vtable 0x00DD83DC. |
| 72 | `0x00468D60` | `0x068D60` | 39 | `__thiscall` | `AIBTTimedLoop_GetName` | TimedLoop GetDebugName (vt+0x1C). Writes "TimedLoop" (len 9) into out_name (+0x84=9). |
| 73 | `0x00468DE0` | `0x068DE0` | 39 | `__thiscall` | `AIBTAddWanderNodeToRoute_GetName` | AddWanderNodeToRoute leaf action GetDebugName (vt+0x1C). Writes "AddWanderNodeToRoute" (len 20) into out_name (+0x84=20). |
| 74 | `0x00468E60` | `0x068E60` | 25 | `__thiscall` | `AIBTClearFlag_Ctor` | ClearFlag leaf action constructor (debug string "Clear flag [%i]" at 0x00DD84C4). Calls AIBTNode_Ctor, installs vtable 0x00DD84A0, zeroes flag_mask (+0x10). |
| 75 | `0x00468FB0` | `0x068FB0` | 39 | `__thiscall` | `AIBTClearHints_GetName` | ClearHints leaf action GetDebugName (vt+0x1C). Writes "ClearHints" (len 10) into out_name (+0x84=10). |
| 76 | `0x00468FE0` | `0x068FE0` | 25 | `__thiscall` | `AIBTBehaviourDispatcher_Ctor` | Top-level ActiveLife sub-behaviour dispatcher node constructor. Calls AIBTNode_Ctor, installs vtable 0x00DD8554, zeroes active_subbehaviour (+0x10). |
| 77 | `0x00469000` | `0x069000` | 114 | `__thiscall` | `ActiveLifeBehaviour_OnComplete` | [Canonical] Called when an ActiveLife sub-behaviour finishes (from 0x00469180). Resets nav state (0x00412770), clears agent behaviour (0x00413580), and invokes Lua vehicleManager.activeLifeBehaviourCompleteCallback(gameVehicle) via 0x005E8910/Lua_PushGameVehicle/0x005E4760. |
| 78 | `0x004690A0` | `0x0690A0` | 96 | `__thiscall` | `AIBTBehaviourDispatcher_Shutdown` | BehaviourDispatcher Shutdown (vt+0x08). Destroys and frees active_subbehaviour (+0x10) via ClassFactory_ClassOf/ClassFactory_FreeObject (or deleting dtor if class_id==0x5B), then chains to AIBTNode_Shutdown (0x00466E40). |
| 79 | `0x00469180` | `0x069180` | 410 | `__thiscall` | `AIBTBehaviourDispatcher_Tick` | BehaviourDispatcher Tick (vt+0x18). If active_subbehaviour (+0x10) is null or controller flag bit 3 (+0xE90) is set, clears flag bit 3 (0x00412640), switches on controller->driving_mode (+0xE88: 1->0x60, 2->0x62, 3->0x63, 4->0x64, 5->0x65, 6->0x67, 8->0x61), instantiates behaviour via 0x00469390 and wraps in ClassFactory 0x68, ticks it (vt+0x0C); on completion calls ActiveLifeBehaviour_OnComplete (0x00469000) and 0x0040E560. |
| 80 | `0x00469360` | `0x069360` | 37 | `__thiscall` | `FixedString132_CopyAssign` | Copies length (+0x84) and byte payload via _memcpy_s from src FixedString132 into this. |
| 81 | `0x00469390` | `0x069390` | 43 | `__cdecl` | `ClassFactory_MakeObjectAndGetInfo` | Helper wrapping ClassFactory_MakeObject(&tmp, class_id) + ClassFactory_GetClassInfo(class_id), writing instance pointer to *out_obj. Called across AI/Replay/Felony (7 callers). |
| 82 | `0x00469420` | `0x069420` | 395 | `__thiscall` | `AIBTControlSpeedToStop_Tick` | ControlSpeedToStop Tick (vt+0x18). If stop_immediately (+0x10)!=0, sets controller->target_stop_speed (+0xE34)=0. Else computes distance from vehicle pos (+0x74..+0x80) to stop pos (controller+0xDE8..+0xDF4) minus braking lead max(0, 2*speed-9), sets speed = min(desired_speed (+0xCC0), sqrt(225 + 9*(dist - stop_radius (+0xE00)))). Returns RUNNING (0). |
| 83 | `0x004695F0` | `0x0695F0` | 39 | `__thiscall` | `AIBTControlSpeedToStop_GetName` | ControlSpeedToStop GetDebugName (vt+0x1C). Writes "ControlSpeedToStop" (len 18) into out_name (+0x84=18). |
| 84 | `0x004697D0` | `0x0697D0` | 39 | `__thiscall` | `AIBTCreateOneNodeRoute_GetName` | CreateOneNodeRoute GetDebugName (vt+0x1C). Writes "CreateOneNodeRoute" (len 18) into out_name (+0x84=18). |
| 85 | `0x00469820` | `0x069820` | 47 | `__thiscall` | `AIBTCreatePath_Ctor` | CreatePath async action constructor. Calls AIBTNode_Ctor, installs primary vtable 0x00DD86A8 and async-callback interface vtable 0x00DD86A0 at +0x10 (base 0x00DE45EC), zeroes status (+0x14), sets job_handle (+0x18)=-1, clears flag (+0x1C). |
| 86 | `0x00469850` | `0x069850` | 57 | `__thiscall` | `AIBTCreatePath_Start` | CreatePath Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70), clears status (+0x14)=0, and submits async pathfinding request via 0x00413A80(callback_iface, flag), storing job_handle at +0x18. |
| 87 | `0x00469890` | `0x069890` | 52 | `__thiscall` | `AIBTCreatePath_Stop` | CreatePath Stop (vt+0x10). If active (+0x0D): cancels pending path job (+0x18 != -1) via 0x00415160, resets handle to -1, and calls AIBTNode_Stop (0x00466E80). |
| 88 | `0x004698D0` | `0x0698D0` | 52 | `__thiscall` | `AIBTCreatePath_Tick` | CreatePath Tick (vt+0x18). If status (+0x14)==0 and job_handle (+0x18)==-1, re-submits async path request via 0x00413A80. Returns current async completion status (+0x14). |
| 89 | `0x00469980` | `0x069980` | 39 | `__thiscall` | `AIBTCreatePath_GetName` | CreatePath GetDebugName (vt+0x1C). Writes "CreatePath" (len 10) into out_name (+0x84=10). |
| 90 | `0x004699B0` | `0x0699B0` | 46 | `__thiscall` | `AIBTCreateRoute_Ctor` | CreateRoute async action constructor. Calls AIBTNode_Ctor, installs primary vtable 0x00DD8708 and async-callback vtable 0x00DD8700 at +0x10, zeroes status (+0x14), sets job_handle (+0x18)=-1. |
| 91 | `0x004699E0` | `0x0699E0` | 59 | `__thiscall` | `AIBTCreateRoute_Start` | CreateRoute Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70), clears status (+0x14)=0, and submits async route request via 0x004135F0(callback_iface, controller+0xD7C), storing job_handle at +0x18. |
| 92 | `0x00469A20` | `0x069A20` | 52 | `__thiscall` | `AIBTCreateRoute_Stop` | CreateRoute Stop (vt+0x10). If active (+0x0D): cancels pending route job (+0x18 != -1) via 0x004151B0, resets handle to -1, and calls AIBTNode_Stop (0x00466E80). |

### Part 6 (`aibt_part6.c`: `0x00469A60` – `0x0046F990`, 92 functions)

| # | VA | RVA | Size | CC | Name | Summary |
|---:|---|---|---:|---|---|---|
| 93 | `0x00469A60` | `0x069A60` | 54 | `__thiscall` | `AIBTCreateRoute_Tick` | CreateRoute Tick (vt+0x18). If status (+0x14)==0 and job_handle (+0x18)==-1, submits route request via 0x004135F0(callback_iface, controller+0xD7C). Returns async status (+0x14). |
| 94 | `0x00469AF0` | `0x069AF0` | 37 | `__thiscall` | `AIBTAsyncPathNode_ScalarDeletingDtor` | Shared scalar deleting destructor (vt+0x00) for multi-inheritance async path/route BT nodes (CreatePath, CreateRoute, UpdateDynamicPath). Resets secondary vtable (+0x10) to 0x00EA5C30, calls AIBTNode_Dtor (0x00466E90), frees if (flags & 1). |
| 95 | `0x00469B70` | `0x069B70` | 39 | `__thiscall` | `AIBTCreateRoute_GetName` | CreateRoute GetDebugName (vt+0x1C). Writes "CreateRoute" (len 11) into out_name (+0x84=11). |
| 96 | `0x00469BC0` | `0x069BC0` | 25 | `__thiscall` | `AIBTExecuteBehaviour_Ctor` | ExecuteBehaviour leaf action constructor. Calls AIBTNode_Ctor, installs vtable 0x00DD8738, zeroes nested_behaviour (+0x10). |
| 97 | `0x00469BE0` | `0x069BE0` | 27 | `__thiscall` | `AIBTExecuteBehaviour_Start` | ExecuteBehaviour Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70) and tail-calls nested_behaviour->Start (+0x10, vt+0x10). |
| 98 | `0x00469C00` | `0x069C00` | 21 | `__thiscall` | `AIBTExecuteBehaviour_Stop` | ExecuteBehaviour Stop (vt+0x10). Calls nested_behaviour->Stop (+0x10, vt+0x14) then AIBTNode_Stop (0x00466E80). |
| 99 | `0x00469C40` | `0x069C40` | 96 | `__thiscall` | `AIBTExecuteBehaviour_Shutdown` | ExecuteBehaviour Shutdown (vt+0x08). Destroys/frees nested_behaviour (+0x10) via ClassFactory_ClassOf/ClassFactory_FreeObject (or deleting dtor if class_id==0x5B), then chains to AIBTNode_Shutdown (0x00466E40). |
| 100 | `0x00469D00` | `0x069D00` | 39 | `__thiscall` | `AIBTExecuteBehaviour_GetName` | ExecuteBehaviour GetDebugName (vt+0x1C). Writes "ExecuteBehaviour" (len 16) into out_name (+0x84=16). |
| 101 | `0x00469D50` | `0x069D50` | 25 | `__thiscall` | `AIBTFailIfCondition_Ctor` | FailIfCondition leaf action constructor. Calls AIBTNode_Ctor, installs vtable 0x00DD8774, zeroes condition (+0x10). |
| 102 | `0x00469D90` | `0x069D90` | 96 | `__thiscall` | `AIBTFailIfCondition_Shutdown` | FailIfCondition Shutdown (vt+0x08). Destroys/frees condition (+0x10) via ClassFactory_ClassOf/ClassFactory_FreeObject (or deleting dtor if class_id==0x5B), then calls AIBTNode_Shutdown (0x00466E40). |
| 103 | `0x00469E50` | `0x069E50` | 39 | `__thiscall` | `AIBTFailIfCondition_GetName` | FailIfCondition GetDebugName (vt+0x1C). Writes "FailIfCondition" (len 15) into out_name (+0x84=15). |
| 104 | `0x00469F30` | `0x069F30` | 39 | `__thiscall` | `AIBTGetawayRouteUpdated_GetName` | GetawayRouteUpdated leaf action GetDebugName (vt+0x1C). Writes "GetawayRouteUpdated" (len 19) into out_name (+0x84=19). |
| 105 | `0x00469F60` | `0x069F60` | 22 | `__thiscall` | `AIBTInvalidatePath_Ctor` | InvalidatePath leaf action constructor. Calls AIBTNode_Ctor, installs vtable 0x00DD8834, clears full_reset flag (+0x10) = 0. |
| 106 | `0x00469F80` | `0x069F80` | 73 | `__thiscall` | `AIBTInvalidatePath_Tick` | InvalidatePath Tick (vt+0x18). If flag (+0x10)==0 clears controller path-valid flags (+0xB8C, +0xB90); else calls full path reset 0x00413530. Resets vehicle steer/indicator state via 0x008CEC90(0) and returns SUCCESS (1). |
| 107 | `0x0046A030` | `0x06A030` | 39 | `__thiscall` | `AIBTInvalidatePath_GetName` | InvalidatePath GetDebugName (vt+0x1C). Writes "InvalidatePath" (len 14) into out_name (+0x84=14). |
| 108 | `0x0046A0D0` | `0x06A0D0` | 39 | `__thiscall` | `AIBTInvalidateRoute_GetName` | InvalidateRoute GetDebugName (vt+0x1C). Writes "InvalidateRoute" (len 15) into out_name (+0x84=15). |
| 109 | `0x0046A120` | `0x06A120` | 152 | `__thiscall` | `AIBTLoopRoute_Tick` | LoopRoute Tick (vt+0x18). Queries vehicle's current route node via 0x0044F870, trims route head via 0x00450360 until reaching current node, appends looped route nodes from controller+0xDFC via 0x004505C0, and returns SUCCESS (1). |
| 110 | `0x0046A1F0` | `0x06A1F0` | 39 | `__thiscall` | `AIBTLoopRoute_GetName` | LoopRoute GetDebugName (vt+0x1C). Writes "LoopRoute" (len 9) into out_name (+0x84=9). |
| 111 | `0x0046A290` | `0x06A290` | 39 | `__thiscall` | `AIBTRemoveRouteFrontNode_GetName` | RemoveRouteFrontNode GetDebugName (vt+0x1C). Writes "RemoveRouteFrontNode" (len 20) into out_name (+0x84=20). |
| 112 | `0x0046A2C0` | `0x06A2C0` | 26 | `__thiscall` | `AIBTSetIndicators_Ctor` | SetIndicators leaf action constructor (debug format "Set indicators [%s, %s]" at 0x00DD89CC). Calls AIBTNode_Ctor, clears left/right indicator bools (+0x10, +0x11), installs vtable 0x00DD89A8. |
| 113 | `0x0046A3C0` | `0x06A3C0` | 25 | `__thiscall` | `AIBTSetOverrideMode_Ctor` | SetOverrideMode leaf action constructor. Calls AIBTNode_Ctor, installs vtable 0x00DD8A10, zeroes override_mode (+0x10). |
| 114 | `0x0046A460` | `0x06A460` | 39 | `__thiscall` | `AIBTSetOverrideMode_GetName` | SetOverrideMode GetDebugName (vt+0x1C). Writes "SetOverrideMode" (len 15) into out_name (+0x84=15). |
| 115 | `0x0046A500` | `0x06A500` | 39 | `__thiscall` | `AIBTSetRecalculatePath_GetName` | SetRecalculatePath GetDebugName (vt+0x1C). Writes "SetRecalculatePath" (len 18) into out_name (+0x84=18). |
| 116 | `0x0046A530` | `0x06A530` | 28 | `__thiscall` | `AIBTUpdateDynamicPath_Start` | UpdateDynamicPath Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70), clears async status (+0x14)=0 and job_handle (+0x18)=-1. |
| 117 | `0x0046A550` | `0x06A550` | 46 | `__thiscall` | `AIBTUpdateDynamicPath_Ctor` | UpdateDynamicPath async action constructor. Calls AIBTNode_Ctor, installs primary vtable 0x00DD8AD4 and async-callback vtable 0x00DD8ACC at +0x10 (base 0x00DE45EC), zeroes status (+0x14), sets job_handle (+0x18)=-1. |
| 118 | `0x0046A580` | `0x06A580` | 52 | `__thiscall` | `AIBTUpdateDynamicPath_Stop` | UpdateDynamicPath Stop (vt+0x10). If active (+0x0D): cancels pending dynamic path job (+0x18 != -1) via 0x00415200, resets handle to -1, and calls AIBTNode_Stop (0x00466E80). |
| 119 | `0x0046A5C0` | `0x06A5C0` | 71 | `__thiscall` | `AIBTUpdateDynamicPath_Tick` | UpdateDynamicPath Tick (vt+0x18). Fails immediately (2) unless controller->takedown_state (+0xB64)==1; otherwise if job not queued submits dynamic path update via 0x00413C30(callback_iface) and returns async status (+0x14). |
| 120 | `0x0046A6B0` | `0x06A6B0` | 39 | `__thiscall` | `AIBTUpdateDynamicPath_GetName` | UpdateDynamicPath GetDebugName (vt+0x1C). Writes "UpdateDynamicPath" (len 17) into out_name (+0x84=17). |
| 121 | `0x0046A760` | `0x06A760` | 39 | `__thiscall` | `AIBTUpdateRoute_GetName` | UpdateRoute GetDebugName (vt+0x1C). Writes "UpdateRoute" (len 11) into out_name (+0x84=11). |
| 122 | `0x0046A7E0` | `0x06A7E0` | 39 | `__thiscall` | `AIBTUpdateRouteFallback_GetName` | UpdateRouteFallback GetDebugName (vt+0x1C). Writes "UpdateRouteFallback" (len 19) into out_name (+0x84=19). |
| 123 | `0x0046A8F0` | `0x06A8F0` | 111 | `__thiscall` | `AIBTUpdateRouteMatchMetadata_FilterCandidates` | Filters 16-byte road transition candidates in in_list (count at +0xA0) by testing each road handle against controller->road_type_mask (+0xEC0) via AIRoadHandle_MatchesTypeMask (0x0047F920), appending matches to out_list. |
| 124 | `0x0046AB40` | `0x06AB40` | 39 | `__thiscall` | `AIBTUpdateRouteMatchMetadata_GetName` | UpdateRouteMatchMetadata GetDebugName (vt+0x1C). Writes "UpdateRouteMatchMetadata" (len 24) into out_name (+0x84=24). |
| 125 | `0x0046ABC0` | `0x06ABC0` | 39 | `__thiscall` | `AIBTUpdateRouteToRoadType_GetName` | UpdateRouteToRoadType GetDebugName (vt+0x1C). Writes "UpdateRouteToRoadType" (len 21) into out_name (+0x84=21). |
| 126 | `0x0046B1C0` | `0x06B1C0` | 39 | `__thiscall` | `AIBTUpdateRouteWander_GetName` | UpdateRouteWander GetDebugName (vt+0x1C). Writes "UpdateRouteWander" (len 17) into out_name (+0x84=17). |
| 127 | `0x0046B320` | `0x06B320` | 39 | `__thiscall` | `AIBTUpdateRouteZigZag_GetName` | UpdateRouteZigZag GetDebugName (vt+0x1C). Writes "UpdateRouteZigZag" (len 17) into out_name (+0x84=17). |
| 128 | `0x0046B350` | `0x06B350` | 437 | `__cdecl` | `AIBTUpdateRouteZigZag_ShouldFlipDirection` | Checks if the leftmost (turn_dir==0) or rightmost (turn_dir!=0) candidate road has small turn angle (\|angle\|<0.25) and looks one junction ahead via AIRoadNetwork_GetConnectedRoads (0x0047BE80) + 0x00456BD0 to decide whether zig-zag direction should flip. |
| 129 | `0x0046B750` | `0x06B750` | 39 | `__thiscall` | `AIBTUpdateTimeSinceLastRecovery_GetName` | UpdateTimeSinceLastRecovery GetDebugName (vt+0x1C). Writes "UpdateTimeSinceLastRecovery" (len 27) into out_name (+0x84=27). |
| 130 | `0x0046B8D0` | `0x06B8D0` | 100 | `__thiscall` | `AIBTCompositeCondition_Clear` | Destroys and frees all sub-conditions in the 8-byte-entry array at this+0x04 (count at +0x24) via ClassFactory_ClassOf/ClassFactory_FreeObject (or deleting dtor if class_id==0x5B), then zeroes count. |
| 131 | `0x0046B940` | `0x06B940` | 22 | `__thiscall` | `AIBTCompositeCondition_Dtor` | CompositeCondition destructor. Sets vtable 0x00DD8DC0, calls AIBTCompositeCondition_Clear (0x0046B8D0), resets vtable to purecall base 0x00EA5C30. |
| 132 | `0x0046B990` | `0x06B990` | 42 | `__thiscall` | `AIBTCompositeCondition_ScalarDeletingDtor` | CompositeCondition scalar deleting destructor (vt+0x00). Sets vtable 0x00DD8DC0, calls AIBTCompositeCondition_Clear (0x0046B8D0), resets vtable to 0x00EA5C30, frees if (flags & 1). |
| 133 | `0x0046B9E0` | `0x06B9E0` | 25 | `__thiscall` | `AIBTConditionNode_Ctor` | Condition leaf node constructor. Calls AIBTNode_Ctor (0x00466E20), installs vtable 0x00DD8DD0, zeroes condition (+0x10). |
| 134 | `0x0046BA00` | `0x06BA00` | 30 | `__thiscall` | `AIBTConditionNode_Start` | Condition leaf node Start (vt+0x0C). Calls AIBTNode_Start (0x00466E70) and starts attached condition (+0x10) via vt+0x0C. |
| 135 | `0x0046BAD0` | `0x06BAD0` | 39 | `__thiscall` | `AIBTConditionNode_GetName` | Condition leaf node GetDebugName (vt+0x1C). Writes "Condition" (len 9) into out_name (+0x84=9). |
| 136 | `0x0046BB00` | `0x06BB00` | 10 | `__thiscall` | `AIBTCond_InitControllerPtr_46BB00` | Trivial BT condition initializer: stores controller pointer at this+0x04. |
| 137 | `0x0046BBF0` | `0x06BBF0` | 407 | `__thiscall` | `AIBTCond_TargetDistAndFacing_Evaluate` | BT condition Evaluate (vt+0x04). Computes vector from controller->game_vehicle pos (+0x74..+0x80) to target vehicle (+0x08); optionally checks forward dot-product polarity per mode (+0x0C: 1=behind, 2=ahead), and returns true if dist_sq > 10000.0 (100m). |
| 138 | `0x0046BDC0` | `0x06BDC0` | 10 | `__thiscall` | `AIBTCond_IsNearEndOfRoute_Init` | Initializer for BT condition ClassFactory 0x50 (called from 0x00464250): stores controller pointer at this+0x04. |
| 139 | `0x0046BE00` | `0x06BE00` | 420 | `__thiscall` | `AIBTCond_IsNearEndOfRoute_Evaluate` | BT condition 0x50 Evaluate (vt+0x04). Returns true if no route (+0xB80==0), route end mode reached, or vehicle snapped distance along the final route node is within route->end_offset (+0x220) or 10% of road length. |
| 140 | `0x0046BFE0` | `0x06BFE0` | 10 | `__thiscall` | `AIBTCond_NotPastStopTarget_Init` | Initializer for BT condition ClassFactory 0x44 (called from 0x00465790): stores controller pointer at this+0x04. |
| 141 | `0x0046C020` | `0x06C020` | 417 | `__thiscall` | `AIBTCond_NotPastStopTarget_Evaluate` | BT condition 0x44 Evaluate (vt+0x04). Checks if vehicle is on the last node of its route (+0xB80) and its distance along the road has passed the snapped stop position (controller+0xDE8 via 0x0047B250); returns 0 if passed, else 1. |
| 142 | `0x0046C200` | `0x06C200` | 17 | `__thiscall` | `AIBTCond_ControllerFlagMask_Init` | Initializer for BT condition ClassFactory 0x4F (7 callers in BT builders: 0x004636C0..0x0046ED90). Stores controller at +0x04 and flag bitmask (e.g. 0x20, 0x200, 0x20000) at +0x08. |
| 143 | `0x0046C2A0` | `0x06C2A0` | 10 | `__thiscall` | `AIBTCond_OnRouteWithinRoadWidth_Init` | Initializer for BT condition ClassFactory 0x43 (called from 0x0046DC50, 0x00464D50, 0x00466920): stores controller pointer at this+0x04. |
| 144 | `0x0046C2E0` | `0x06C2E0` | 447 | `__thiscall` | `AIBTCond_OnRouteWithinRoadWidth_Evaluate` | BT condition 0x43 Evaluate (vt+0x04). Projects vehicle onto route via 0x0044F7F0, queries road width via AIRoadHandle_GetWidthAtDistance (0x0047E5F0), and returns true if longitudinal distance is within road bounds and \|lateral_offset\| < 0.5 * road_width. |
| 145 | `0x0046C4A0` | `0x06C4A0` | 91 | `__thiscall` | `AIRoute_GetTargetNodeIterator` | Builds a 12-byte route iterator pointing to route->target_node_index (+0x228) via 0x00420190 (or sentinel -1 if none). Called by 0x0046C2E0. |
| 146 | `0x0046C580` | `0x06C580` | 102 | `__thiscall` | `AIBTNegatedCondition_Dtor` | Destructor for negated condition wrapper (ClassFactory 0x4A, vtable 0x00DD8F5C). Destroys/frees inner condition (+0x04) via ClassFactory_ClassOf/ClassFactory_FreeObject and resets vtable to 0x00EA5C30. |
| 147 | `0x0046C620` | `0x06C620` | 30 | `__thiscall` | `AIBTNegatedCondition_ScalarDeletingDtor` | Scalar deleting destructor (vt+0x00) for AIBTNegatedCondition. Calls AIBTNegatedCondition_Dtor (0x0046C580) and frees if (flags & 1). |
| 148 | `0x0046C640` | `0x06C640` | 10 | `__thiscall` | `AIBTCond_IsOffRouteOrWrongWay_Init` | Initializer for BT condition ClassFactory 0x47 (called from 0x00410E40, 0x00464500, 0x004669F0, 0x00464A80): stores controller pointer at this+0x04. |
| 149 | `0x0046C660` | `0x06C660` | 17 | `__thiscall` | `AIBTCond_IsOffRouteOrWrongWay_Ctor` | Constructor for stack/pooled AIBTCond_IsOffRouteOrWrongWay (ClassFactory 0x47). Installs vtable 0x00DD8F9C, zeroes controller (+0x04) and return_true_if_no_route flag (+0x08). |
| 150 | `0x0046C680` | `0x06C680` | 14 | `__thiscall` | `AIBTCond_IsOffRouteOrWrongWay_Dtor` | Destructor for AIBTCond_IsOffRouteOrWrongWay. Clears controller (+0x04) and resets vtable to purecall base 0x00EA5C30. |
| 151 | `0x0046C690` | `0x06C690` | 1221 | `__thiscall` | `AIBTCond_IsOffRouteOrWrongWay_Evaluate` | BT condition 0x47 Evaluate (1221B, also called directly from 0x00410E40). Snaps vehicle to road (0x0047BAA0), checks if on route (+0xB80), verifies heading alignment on divided roads via 0x0047E4C0/DAT_00FEC9F8 when driving_mode==8, or if off-route checks spline overlap (0x004515E0) and adjacent junction connectivity within 25m via AIRoadNetwork_GetConnectedRoads (0x0047BE80). |
| 152 | `0x0046CDD0` | `0x06CDD0` | 36 | `__thiscall` | `AIBTCond_TargetMoved_Init` | Initializer for BT condition ClassFactory 0x53 (called from 0x00465AB0). Stores controller at +0x08 and caches squared distance threshold = (0.75 * GameVehicle_GetLength())^2 at +0x04. |
| 153 | `0x0046CE00` | `0x06CE00` | 272 | `__thiscall` | `AIBTCond_TargetMoved_Evaluate` | BT condition 0x53 Evaluate (vt+0x04). Computes squared distance between vehicle pos (+0x74..+0x80) and saved anchor pos (controller+0xE14..+0xE20) plus squared speed-braking term (speed^2 * DAT_00F01F90)^2; returns 1 if > threshold (+0x04). |
| 154 | `0x0046D000` | `0x06D000` | 10 | `__thiscall` | `AIBTCond_IsOutsideRoadBounds_Init` | Initializer for BT condition ClassFactory 0x51 (called from 0x00464330): stores controller pointer at this+0x04. |
| 155 | `0x0046D040` | `0x06D040` | 331 | `__thiscall` | `AIBTCond_IsOutsideRoadBounds_Evaluate` | BT condition 0x51 Evaluate (vt+0x04). Projects vehicle onto current route node (0x0044F870), queries road width via AIRoadHandle_GetWidthAtDistance (0x0047E5F0), returns 0 if inside [0, length] and \|lat\| < 0.5*width, else 1. |
| 156 | `0x0046D1C0` | `0x06D1C0` | 17 | `__thiscall` | `AIBTCond_RouteNodeCountLessThan_Init` | Initializer for BT condition ClassFactory 0x55 (called from 0x00464D50, 0x00464A80): stores controller at +0x04 and node count threshold at +0x08. |
| 157 | `0x0046D210` | `0x06D210` | 32 | `__thiscall` | `AIBTCond_RouteNodeCountLessThan_Evaluate` | BT condition 0x55 Evaluate (vt+0x04). Calls route node count getter (0x0044CDC0) and returns count < threshold (+0x08). |
| 158 | `0x0046D290` | `0x06D290` | 17 | `__thiscall` | `AIBTCond_TargetPastRouteTail_Init` | Initializer for BT condition ClassFactory 0x4B (called from 0x00466570, 0x00463E70, 0x004654D0): stores controller at +0x04 and tail node offset at +0x08. |
| 159 | `0x0046D2E0` | `0x06D2E0` | 969 | `__thiscall` | `AIBTCond_TargetPastRouteTail_Evaluate` | BT condition 0x4B Evaluate (969B, vt+0x04). For mode 2 (StopAt), checks if vehicle passed snapped stop position + 5m on final node. Otherwise checks if chase/target vehicle (+0xDF8) has passed or diverged from the (N - tail_offset - 1)th route node along the same road. |
| 160 | `0x0046D6E0` | `0x06D6E0` | 17 | `__thiscall` | `AIBTCond_IsRouteTailNodeValid_Init` | Initializer for BT condition ClassFactory 0x48 (called from 0x00463E70, 0x004653A0): stores controller at +0x04 and tail offset at +0x08. |
| 161 | `0x0046D730` | `0x06D730` | 219 | `__thiscall` | `AIBTCond_IsRouteTailNodeValid_Evaluate` | BT condition 0x48 Evaluate (vt+0x04). Queries target road info (0x00454050) and checks whether route node at (count - tail_offset - 1) matches/is valid via 0x004121F0. |
| 162 | `0x0046D840` | `0x06D840` | 10 | `__thiscall` | `AIBTCond_InitControllerPtr_54` | Initializer for BT condition ClassFactory 0x54 (called from 0x00465AB0): stores controller pointer at this+0x04. |
| 163 | `0x0046D8D0` | `0x06D8D0` | 10 | `__thiscall` | `AIBTCond_InitControllerPtr_46D8D0` | Initializer for BT condition (called from 0x00465790): stores controller pointer at this+0x04. |
| 164 | `0x0046D950` | `0x06D950` | 10 | `__thiscall` | `AIBTCond_WithinStopRadius_Init` | Initializer for BT condition (called from 0x00466430): stores controller pointer at this+0x04. |
| 165 | `0x0046D990` | `0x06D990` | 225 | `__thiscall` | `AIBTCond_WithinStopRadius_Evaluate` | BT condition Evaluate (vt+0x04). Computes Euclidean distance between vehicle pos (+0x74..+0x80) and controller stop target (+0xDE8..+0xDF4); returns 1 if distance < controller->stop_radius (+0xE00). |
| 166 | `0x0046DAB0` | `0x06DAB0` | 163 | `__cdecl` | `AIBTBuilder_MakeInvalidateRouteAndPathSeq` | Tree-builder helper (4 callers in aibt_part4.c). Creates ClassFactory 0x27 (InvalidateRoute) and 0x26 (InvalidatePath) nodes and wraps both inside a ClassFactory 0x22 (Sequence) node. |
| 167 | `0x0046DC10` | `0x06DC10` | 58 | `__cdecl` | `AIBTBuilder_MakeInvalidatePathNode` | Tree-builder helper (10 callers in aibt_part4.c). Creates ClassFactory 0x26 (InvalidatePath), initializes it, and writes flag byte at node+0x1C. |
| 168 | `0x0046DC50` | `0x06DC50` | 192 | `__cdecl` | `AIBTBuilder_MakeOnRouteRecoveryBranch` | Tree-builder helper (6 callers in aibt_part4.c). Instantiates ClassFactory 0x29 node, 0x43 condition (OnRouteWithinRoadWidth via 0x0046C2A0), 0x5E ConditionalExecution, and 0x56 IgnoreFailure wrapper. |
| 169 | `0x0046DF40` | `0x06DF40` | 118 | `__thiscall` | `AIBTDebugDrawVisitor_Ctor` | Debug BT visual-layout visitor constructor. Installs vtable 0x00DD9240, initializes screen cursor (+0x04..+0x10) and parent pos (+0x14..+0x20) to (0.5f, 0.3f, 0, 0), depth (+0x24)=0, and self-ptr (+0x28)=this. |
| 170 | `0x0046E180` | `0x06E180` | 481 | `__thiscall` | `AIBTDebugDrawVisitor_VisitSequenceWithFallback` | Debug BT visitor method for SequenceWithFallback. Increments depth (+0x24), computes left/right child screen offsets from DAT_00FED1B0..00FED1CC scaled by (7-depth), invokes AcceptVisitor (vt+0x20) on primary (+0x10) and fallback (+0x1C), and restores cursor/depth. |
| 171 | `0x0046E390` | `0x06E390` | 562 | `__thiscall` | `AIBTDebugDrawVisitor_VisitComposite` | Debug BT visitor method for Composite nodes. Increments depth (+0x24), distributes node->child_count (+0x2C) children horizontally across DAT_00FED1C0..00FED1CC * (7-depth), invokes AcceptVisitor (vt+0x20) on each child in node+0x10, and restores cursor/depth. |
| 172 | `0x0046E5D0` | `0x06E5D0` | 188 | `__thiscall` | `AIBTDebugDrawVisitor_VisitDecorator` | Debug BT visitor method for single-child Decorator nodes. Steps screen cursor by DAT_00FED1B0..00FED1BC, increments depth (+0x24), calls child->AcceptVisitor (+0x10, vt+0x20), and restores cursor/depth. |
| 173 | `0x0046E760` | `0x06E760` | 173 | `__thiscall` | `AIBTDebugTextVisitor_FormatNodeLine` | Debug BT text dumper visitor. Emits depth (+0x04) tab characters (0x09), queries node->GetDebugName (vt+0x1C), formats via ActiveLifeBT_FormatNodeName (0x00463990) with format string DAT_00DD93C4, and copies into local FixedString132. |
| 174 | `0x0046ED90` | `0x06ED90` | 500 | `__thiscall` | `ActiveLifeBehaviour_RouteHintedWander_BuildTree` | Builds the Route-Hinted Wander behaviour tree: attaches HintedSelector (ClassFactory 0x24) with callback LAB_0046ed30, condition 0x4F (mask 0x20000), child 0x2E, and 4 route-update children (0x2D, 0x2C, 0x2A, 0x2B), sequenced with fallback 0x38 inside Sequence (0x22). |
| 175 | `0x0046F060` | `0x06F060` | 191 | `__cdecl` | `ActiveLifeBehaviour_GetRouteTailRoadAndDir` | Reads owner behaviour from EAX; if controller has non-empty route (+0xB80), returns tail node's road handle (+0x18) and inverted direction bit (+0x1A). Otherwise copies vehicle world matrix (+0x44) and snaps position/heading via 0x00456A40. |
| 176 | `0x0046F120` | `0x06F120` | 81 | `__cdecl` | `ActiveLifeRouteHints_SetDefaultPriorities` | Resets default HintedSelector priorities via beh->SetHintPriority (vt+0x20): if slot 3 (+0xEB4)==2 sets (3,0), if slot 0 (+0xEA8)==2 sets (0,4), if slot 1 (+0xEAC)==2 sets (1,4). |
| 177 | `0x0046F180` | `0x06F180` | 254 | `__cdecl` | `ActiveLifeRouteHints_UpdateMetadataPreference` | Stores road_type_mask (+0xEC0) and metadata_param (+0xEC4) on controller. When controller flag bit 17 (+0xE90) is set and dirty, queries route tail road (0x0046F060) and AIRoadHandle_HasAdjacentMatchingType (0x0047FAC0) to prioritize slot 0 vs slot 1. |
| 178 | `0x0046F2E0` | `0x06F2E0` | 587 | `__cdecl` | `ActiveLifeRouteHints_FindNearbyPreferredRoad` | Computes endpoint matrix/direction of route tail road via 0x0047E3A0, searches AIRoadNetwork_FindClosestRoadByTypeMask (0x0047B7F0, mask 0xB) within distance threshold DAT_00FED3B4..C0, maps bitmask (8/2/1) into hint_state+0x2C, and updates HintedSelector slot 0. |
| 179 | `0x0046F530` | `0x06F530` | 483 | `__cdecl` | `ActiveLifeRouteHints_UpdateRoadTypePreference` | Ticks 15.0s road-search cooldown (beh+0x18) by 1/120s (0.008333334f), reconciles completed hint slots (controller+0xEA8..0xEC9), queries current tail road flags via AIRoadHandle_GetTypeMask (0x0047F9F0), and updates HintedSelector priorities or triggers nearby search (0x0046F2E0). |
| 180 | `0x0046F8E0` | `0x06F8E0` | 11 | `__thiscall` | `AIVehicleGroup_SetFollowParamsThunk` | 11-byte forwarding thunk to AIGroupFollowController_SetParams (0x00472340). Called from 0x0040E560 and 0x00689FD0. |
| 181 | `0x0046F8F0` | `0x06F8F0` | 11 | `__thiscall` | `AIVehicleAgent_SetGroupTakedownParams` | [Canonical] 11-byte forwarding thunk to AIGroupTakedownController_SetParams (0x004724B0). Called by FelonyGetaway_Update (0x00804530) and 8 other chase/felony callers. |
| 182 | `0x0046F900` | `0x06F900` | 11 | `__thiscall` | `AIVehicleGroup_GetFollowParamsThunk` | 11-byte forwarding thunk to AIGroupFollowController_GetParams (0x00472370). Called from 0x0040E560 and 0x00689FD0. |
| 183 | `0x0046F910` | `0x06F910` | 11 | `__thiscall` | `AIVehicleGroup_GetTakedownParamsThunk` | 11-byte forwarding thunk to AIGroupTakedownController_GetParams (0x00472510). Called from 0x0040E560 and 0x0042B580. |
| 184 | `0x0046F990` | `0x06F990` | 51 | `__thiscall` | `AIVehicleGroup_ContainsGameVehicle` | Iterates doubly-linked member list (head at this+0x100, sentinel &this+0xFC), comparing member->controller->game_vehicle (+0xF98) == veh. Returns 1 if found, 0 otherwise. |

### Part 7 (`aibt_part7.c`: `0x0046F9D0` – `0x004798A0`, 92 functions)

| # | VA | RVA | Size | CC | Name | Summary |
|---:|---|---|---:|---|---|---|
| 185 | `0x0046F9D0` | `0x06F9D0` | 386 | `__thiscall` | `AIVehicleGroup_FindClosestController` | Scans all controllers in the group linked list (+0x100..+0xFC) and writes the controller whose game_vehicle position (+0x74..+0x80) has the smallest squared 4D distance to *pos. |
| 186 | `0x0046FB60` | `0x06FB60` | 156 | `__thiscall` | `AIVehicleGroup_AllMembersShareTarget` | Checks whether every member controller in the group (+0x100..+0xFC) with chase/follow target mode (3 or 4) points to the same underlying target vehicle returned by target_iface->vt+0x28. |
| 187 | `0x0046FC00` | `0x06FC00` | 111 | `__thiscall` | `AIVehicleGroup_SetMemberRole` | Switches ctrl->group_role (+0xE8C: 0=takedown, 1=follow-spacing). Notifies old role controller (0x00472490/0x00472320) and registers with new role controller (0x00472520/0x00472330). |
| 188 | `0x0046FCD0` | `0x06FCD0` | 58 | `__thiscall` | `AIVehicleGroup_Clear` | Detaches every member controller (zeroing controller->group_ptr at +0xF9C) and resets the fixed-pool doubly-linked list (+0x00..+0x100) to empty. |
| 189 | `0x0046FD10` | `0x06FD10` | 106 | `__thiscall` | `AIVehicleGroup_RemoveMember` | Unlinks ctrl from the group linked list (+0x100..+0xFC), pushes node back onto the free list (+0x00/+0x04/+0x08), and notifies follow/takedown sub-controller if not found. |
| 190 | `0x0046FD80` | `0x06FD80` | 73 | `__thiscall` | `AIVehicleGroup_CollectMembersByRole` | Appends all member controllers matching role_filter (or all if role_filter==-1) from the group list (+0x100..+0xFC) into out_list (20-slot fixed array, count at +0x50). |
| 191 | `0x0046FDD0` | `0x06FDD0` | 155 | `__thiscall` | `AIVehicleGroup_ComputeTargetProjectedDistances` | For each group member, computes signed forward-projected distance to target_mat+0x30 via 0x004711F0, subtracts controller->rubber_band_group_follow_distance (+0xD08), and appends to out_dists. |
| 192 | `0x0046FE70` | `0x06FE70` | 123 | `__thiscall` | `AIVehicleGroup_AddMember` | Allocates a 12-byte node from the embedded pool (+0x00/+0x04/+0x08), links ctrl at the tail of the circular sentinel list (+0xFC/+0x100), and registers ctrl with follow (0x00472330) or takedown (0x00472520) sub-controller per ctrl+0xE8C. |
| 193 | `0x0046FEF0` | `0x06FEF0` | 228 | `__thiscall` | `AIVehicleGroup_Ctor` | Constructs dsf_AIVehicleGroup: initializes circular member pool (+0x00..+0x100), default takedown/follow parameters (+0x108=20.0f, +0x110=1.0f, slots [1,1,3], mask -1, profile 1, +0x138=5.0f), assigns unique group ID from DAT_00FED3C4++, and initializes takedown (0x00472480) & follow (0x004722F0) controllers. |
| 194 | `0x0046FFE0` | `0x06FFE0` | 233 | `__thiscall` | `AIVehicleGroup_CollectRaceProgress` | Looks up active race via RaceManager_FindRaceById (0x007DF830) and queries each group member's race progress via 0x007E7E60 if group (+0xD04) or player (+0xD10) rubber-banding is enabled. |
| 195 | `0x004700D0` | `0x0700D0` | 593 | `__thiscall` | `AIVehicleGroup_ComputeGroupRubberBandDelta` | Computes group rubber-band speed adjustment (*out_delta) from params->rubber_band_group_strength (+0x5C), follow_distance (+0x60), and follow_range (+0x64). Queries nearby convoy vehicles via 0x0040D990, projects 2s predicted poses (0x0040F970/0x004711F0), clamps ratio to [-1,1]. |
| 196 | `0x00470330` | `0x070330` | 279 | `__cdecl` | `AIVehicleGroup_GetPlayerTargetAndPredictedPos` | Resolves ctrl->player_target_override (+0x10F4) or falls back to player_position (0x007A7B30) / PlayerVehicleMgr_GetPlayerVehicle (0x007A7650); if vehicle exists, predicts position 2.0s ahead via 0x008CE630. |
| 197 | `0x00470450` | `0x070450` | 173 | `__thiscall` | `AIVehicleGroup_ValidateTargetConsistency` | Validation helper called by AIVehicleGroup_UpdateRubberBanding (0x00470D90): checks felony/race participation for modes 5/6 (0x00801020/0x008CD5A0) or shared target via AIVehicleGroup_AllMembersShareTarget (0x0046FB60). |
| 198 | `0x00470510` | `0x070510` | 464 | `__thiscall` | `AIVehicleGroup_ComputeRacePlayerRubberBandDists` | For each member in a race, computes signed distance to player along the race spline (0x007E7E60/0x007E7E10 + 2*speed lead) or world projection (0x007E6F70/0x004711F0) minus controller->rubber_band_player_follow_distance (+0xD14). |
| 199 | `0x004706F0` | `0x0706F0` | 235 | `__thiscall` | `AIVehicleGroup_ComputeWorldPlayerRubberBandDists` | Non-race fallback: computes signed forward-projected distance from each group member's predicted matrix to player predicted position (0x00470330/0x004711F0) minus controller->rubber_band_player_follow_distance (+0xD14). |
| 200 | `0x004707F0` | `0x0707F0` | 342 | `__thiscall` | `AIVehicleGroup_ComputeMedianGroupOffset` | Sorts copies of member_progress and member follow distances (+0xD08) via StlSort4_Float_IntroSort (0x00472030) to find both medians, then outputs (median_progress - (follow_dist - median_follow_dist)) - progress[i] per member. |
| 201 | `0x00470950` | `0x070950` | 66 | `__cdecl` | `AIVehicleGroup_SortControllersByDistToPoint` | Sorts list of dsf_AIVehicleController* by ascending squared 4D distance to *ref_pos using StlSort4_CtrlDist_IntroSort (0x00472130). Called by FollowSpacing (0x00472380) and Takedown (0x00472C40). |
| 202 | `0x004709A0` | `0x0709A0` | 996 | `__thiscall` | `AIVehicleGroup_ComputeRubberBandDistances` | Dispatches rubber-band distance computation across 3 modes: (1) Race spline progress (0x0046FFE0/0x004707F0/0x00470510), (2) Target chase/follow predicted matrices (0x0046FDD0/0x004706F0), (3) Felony pursuit Euclidean distance to player (0x00801020/0x00470330). |
| 203 | `0x00470D90` | `0x070D90` | 1070 | `__thiscall` | `AIVehicleGroup_UpdateRubberBanding` | Main per-frame group rubber-banding update (1070B). Computes player (+0xE6C) and group (+0xE70) speed deltas, clamps target speed (+0xE68) between min (+0xD00) and max (+0xCFC/+0xE78), calculates catchup performance tweak (+0xE74) with late-race difficulty fairness damping (0x007E6C70..0x007E6CA0), and sets controller flag bit 0x800. |
| 204 | `0x004711C0` | `0x0711C0` | 33 | `__thiscall` | `AIVehicleGroup_Update` | Master group tick called from AI manager (0x0040E180). Sequentially updates TakedownController (0x00473350), FollowSpacingController (0x00472380), and RubberBanding (0x00470D90). |
| 205 | `0x004711F0` | `0x0711F0` | 291 | `__cdecl` | `Vector4_SignedForwardDistance` | Computes Euclidean distance between to_pos and from_pos multiplied by sign(dot(to_pos - from_pos, fwd)) via 0x00419980. Used across rubber-banding distance calculations. |
| 206 | `0x00471320` | `0x071320` | 281 | `__thiscall` | `AIVehicleController_CompareDistSqToPoint` | STL strict-weak-ordering comparator: returns 1 if (*a)->game_vehicle (+0xF98) is strictly closer (4D dist^2) to *ref_pos than (*b)->game_vehicle. |
| 207 | `0x00471440` | `0x071440` | 122 | `__cdecl` | `StlSort4_CtrlDist_MedianOf3` | MSVC STL std::_Med3 instantiation for dsf_AIVehicleController* using AIVehicleController_CompareDistSqToPoint (0x00471320). |
| 208 | `0x004714C0` | `0x0714C0` | 129 | `__cdecl` | `StlSort4_Float_AdjustHeap` | MSVC STL std::_Adjust_heap (with inline _Push_heap) instantiation for ascending float arrays (used in median computation 0x004707F0). |
| 209 | `0x00471550` | `0x071550` | 94 | `__cdecl` | `StlSort4_CtrlDist_PushHeap` | MSVC STL std::_Push_heap instantiation for dsf_AIVehicleController* distance sorting (comparator 0x00471320). |
| 210 | `0x004715C0` | `0x0715C0` | 277 | `__cdecl` | `StlSort4_CtrlDist_MedianOf9` | MSVC STL std::_Median (Tukey ninther / Med3) instantiation for dsf_AIVehicleController* distance sorting. Calls 0x00471440. |
| 211 | `0x004716E0` | `0x0716E0` | 542 | `__cdecl` | `StlSort4_Float_MedianOf9` | MSVC STL std::_Median (inlined Tukey ninther / Med3) instantiation for ascending float arrays. |
| 212 | `0x00471900` | `0x071900` | 61 | `__cdecl` | `StlSort4_Float_MakeHeap` | MSVC STL std::_Make_heap instantiation for ascending float arrays. Calls StlSort4_Float_AdjustHeap (0x004714C0). |
| 213 | `0x00471940` | `0x071940` | 145 | `__cdecl` | `StlSort4_CtrlDist_AdjustHeap` | MSVC STL std::_Adjust_heap instantiation for dsf_AIVehicleController* distance sorting. Calls 0x00471320 and 0x00471550. |
| 214 | `0x004719E0` | `0x0719E0` | 484 | `__cdecl` | `StlSort4_CtrlDist_UnguardedPartition` | MSVC STL std::_Unguarded_partition instantiation for dsf_AIVehicleController* distance sorting. Calls 0x004715C0 and 0x00471320. |
| 215 | `0x00471BD0` | `0x071BD0` | 410 | `__cdecl` | `StlSort4_Float_UnguardedPartition` | MSVC STL std::_Unguarded_partition instantiation for ascending float arrays. Calls StlSort4_Float_MedianOf9 (0x004716E0). |
| 216 | `0x00471D80` | `0x071D80` | 92 | `__cdecl` | `StlSort4_CtrlDist_MakeHeap` | MSVC STL std::_Make_heap instantiation for dsf_AIVehicleController* distance sorting. Calls 0x00471940. |
| 217 | `0x00471DE0` | `0x071DE0` | 178 | `__cdecl` | `StlSort4_CtrlDist_InsertionSort` | MSVC STL std::_Insertion_sort instantiation for dsf_AIVehicleController* distance sorting (comparator 0x00471320). |
| 218 | `0x00471EA0` | `0x071EA0` | 121 | `__cdecl` | `StlSort4_Float_InsertionSort` | MSVC STL std::_Insertion_sort instantiation for ascending float arrays. |
| 219 | `0x00471F30` | `0x071F30` | 81 | `__cdecl` | `StlSort4_Float_SortHeap` | MSVC STL std::_Sort_heap instantiation for ascending float arrays. Calls StlSort4_Float_AdjustHeap (0x004714C0). |
| 220 | `0x00471FC0` | `0x071FC0` | 112 | `__cdecl` | `StlSort4_CtrlDist_SortHeap` | MSVC STL std::_Sort_heap instantiation for dsf_AIVehicleController* distance sorting. Calls 0x00471940. |
| 221 | `0x00472030` | `0x072030` | 242 | `__cdecl` | `StlSort4_Float_IntroSort` | MSVC STL std::_Sort (introsort) instantiation for ascending float arrays. Called by AIVehicleGroup_ComputeMedianGroupOffset (0x004707F0). |
| 222 | `0x00472130` | `0x072130` | 433 | `__cdecl` | `StlSort4_CtrlDist_IntroSort` | MSVC STL std::_Sort (introsort) instantiation for dsf_AIVehicleController* distance sorting. Called by AIVehicleGroup_SortControllersByDistToPoint (0x00470950). |
| 223 | `0x004722F0` | `0x0722F0` | 22 | `__thiscall` | `AIGroupFollowController_Init` | Initializes embedded group follow-spacing controller: binds owner_group (+0x00) = group and sets re-sort timer (+0x08) = 2.0f. |
| 224 | `0x00472320` | `0x072320` | 11 | `__thiscall` | `AIGroupFollowController_OnMemberRemoved` | Resets follow re-sort timer (+0x08) = 0.0f so member follow distances recompute immediately on next tick. |
| 225 | `0x00472330` | `0x072330` | 11 | `__thiscall` | `AIGroupFollowController_OnMemberAdded` | Resets follow re-sort timer (+0x08) = 0.0f when a role-1 member joins the group. |
| 226 | `0x00472340` | `0x072340` | 37 | `__thiscall` | `AIGroupFollowController_SetParams` | Copies base_follow_distance (+0x04) (and optionally timer +0x08 if include_timer!=0) from params. Target of thunk 0x0046F8E0. |
| 227 | `0x00472370` | `0x072370` | 4 | `__thiscall` | `AIGroupFollowController_GetParams` | Returns pointer to follow params (this+0x04). Target of thunk 0x0046F900. |
| 228 | `0x00472380` | `0x072380` | 246 | `__thiscall` | `AIGroupFollowController_Update` | Collects role-1 members (0x0046FD80), decrements timer (+0x08) by 1/60s (0.016666668f); when <=0 reloads 2.0s, sorts members by distance to target (0x00470950), and assigns staggered controller->follow_distance (+0x10E8) stepping by GameVehicle_GetLength()+1.0f. |
| 229 | `0x00472480` | `0x072480` | 9 | `__thiscall` | `AIGroupTakedownController_Init` | Initializes embedded group takedown controller: stores owner_group (+0x00) = group. |
| 230 | `0x00472490` | `0x072490` | 3 | `__thiscall` | `AIGroupTakedownController_OnMemberRemovedNoOp` | 3-byte no-op hook called when a role-0 (takedown) member leaves the group (from 0x0046FC00 / 0x0046FD10). |
| 231 | `0x004724B0` | `0x0724B0` | 82 | `__thiscall` | `AIGroupTakedownController_SetParams` | Copies 11 dwords (0x2C bytes) if copy_all!=0 else 8 dwords (0x20 bytes) of takedown configuration (cooldown, follow_dist, max_slots[3], maneuver_mask, profile_idx, etc.) into this+0x04. Target of AIVehicleAgent_SetGroupTakedownParams (0x0046F8F0). |
| 232 | `0x00472510` | `0x072510` | 4 | `__thiscall` | `AIGroupTakedownController_GetParams` | Returns pointer to takedown params block (this+0x04). Target of thunk 0x0046F910. |
| 233 | `0x00472520` | `0x072520` | 111 | `__thiscall` | `AIGroupTakedownController_OnMemberAdded` | Configures newly added takedown vehicle: boosts performance via GameVehicle_SetPerformance(aggression*0.25 + 1.0), copies driving_params (+0xCA8, 0xD4B), sets local override field (+0x4C=0.5f), and applies via AIVehicleController_ApplyDrivingParams (0x00410A80). |
| 234 | `0x00472590` | `0x072590` | 88 | `__thiscall` | `AIGroupTakedownController_AbortManeuver` | Clears exclusive maneuver slot flag (+0x2C/+0x2D/+0x2E for maneuver IDs 1/2/3), zeroes 24-byte maneuver block (controller+0xB60..0xB77), and invalidates controller path flags (+0xB8C, +0xB90). |
| 235 | `0x004725F0` | `0x0725F0` | 1616 | `__thiscall` | `AIGroupTakedownController_ValidateActiveManeuvers` | For every active takedown member (1616B), builds kinematic context (pos/fwd/vel/speed/len/width of attacker & target) and calls maneuver abort predicate DAT_00F01A58[maneuver_id]; aborts via 0x00472590 if predicate fires, blocked flag (+0xE90 bit 8), stuck timer (+0xE58>0.5s), or recovery timer (+0xE40>0). |
| 236 | `0x00472C40` | `0x072C40` | 1795 | `__thiscall` | `AIGroupTakedownController_AssignManeuvers` | Periodic (30Hz / 0.0333s) takedown maneuver scheduler (1795B). Sorts attackers by distance to target (0x00470950), counts active maneuver categories via DAT_00F01AB0[0..12] against slot caps (+0x10..+0x18), evaluates 13 maneuver eligibility predicates (DAT_00F01A00[0..12]) and weighted random profile scores (DAT_00F02098[profile*13+id] * rand), assigns winning maneuver ID into controller+0xB6C (or maneuver 0xB if stuck>0.5s). |
| 237 | `0x00473350` | `0x073350` | 64 | `__thiscall` | `AIGroupTakedownController_Update` | Collects role-0 members via AIVehicleGroup_CollectMembersByRole (0x0046FD80); if non-empty validates active maneuvers (0x004725F0) and schedules new maneuvers (0x00472C40). |
| 238 | `0x004733D0` | `0x0733D0` | 111 | `__thiscall` | `AIDynamicTrajectory_PropagateBrakingSpeedLimits` | Backward pass over 0x18-byte waypoints (count at +0xF0): propagates deceleration-limited speed cap (uint8_t at +0x14, decel 15.0 m/s^2, default cap 70=0x46) from tail to head. |
| 239 | `0x00473450` | `0x073450` | 221 | `__thiscall` | `AIDynamicTrajectory_AppendWaypoint` | Appends a 0x18-byte waypoint (vec4 pos, float time, uint8 speed_limit) at this+count*0x18, accumulating total polyline arc length at this+0x104 and incrementing count (+0xF0). |
| 240 | `0x00473590` | `0x073590` | 224 | `__thiscall` | `AIDynamicPathPlanner_BuildVelocityDistanceTable` | Stores 40 velocity samples (0.05s steps, 2.0s horizon) at this+0xC90..+0xD2F and integrates cumulative travel distance (trapezoidal kinematic integration) into this+0xD30..+0xDCF. |
| 241 | `0x004736B0` | `0x0736B0` | 287 | `__cdecl` | `AIDynamicPathPlanner_AddJunctionLanesToSlice` | Iterates special/junction lane entries (road+0x27) via 0x00907070/0x0090B840, appends (lateral_offset, cost) candidates into slice+0x80 (count +0x120), and updates lateral bounds [*io_min_lat, *io_max_lat]. |
| 242 | `0x004737D0` | `0x0737D0` | 1555 | `__cdecl` | `AIDynamicPathPlanner_MeasureCornerApproachDist` | Walks road spline segments (road+0x26) from entry/exit end via 0x00906E10/0x00910930 accumulating segment lengths until tangent delta exceeds 0.2 per component, measuring straight approach length before a turn. |
| 243 | `0x00473DF0` | `0x073DF0` | 348 | `__thiscall` | `AIDynamicPathPlanner_BuildTrajectoryFromCandidate` | Converts ranked candidate[candidate_idx] (at this+0x984, stride 0x48) into a world-space dsf_AIDynamicTrajectory via 0x004759B0/0x00473450, runs backward braking pass (0x004733D0), and stores final lane offset at out_traj+0x108. |
| 244 | `0x00473F90` | `0x073F90` | 17 | `__thiscall` | `AIDynamicPathPlanner_Reset` | Zeroes slice_count (+0x980) and completed_candidate_count (+0xC54). |
| 245 | `0x00473FB0` | `0x073FB0` | 27 | `__thiscall` | `AIDynamicPathPlanner_GetTrajectoryWrapper` | Wrapper calling AIDynamicPathPlanner_BuildTrajectoryFromCandidate (0x00473DF0) ignoring out_cost and returning out_traj. |
| 246 | `0x00473FD0` | `0x073FD0` | 3778 | `__thiscall` | `AIDynamicPathPlanner_BuildCorridorSlices` | Core corridor lattice generator (3778B). Samples 8 forward cross-sections (0.65s steps, min 10m apart) along route via 0x0044DBD0; populates candidate lateral offsets & lane costs from divided/undivided lanes, oncoming/offroad shoulders, Atlas_AverageRoadWidth (0x00907680), and junction lanes (0x004736B0); sorts each slice by lateral offset (0x004756A0) and copies into this+0x000[0..7] (stride 0x130). |
| 247 | `0x00474EA0` | `0x074EA0` | 383 | `__thiscall` | `AIDynamicPathPlanner_InitAndBuildCorridor` | Initializes planner state (+0xC54..+0xDF5), builds 40-step velocity/distance lookup table (0x00473590), computes oncoming/offroad lane penalties from driving_params (+0x04/+0x08; 1024.0 if forbidden), and calls BuildCorridorSlices (0x00473FD0). |
| 248 | `0x00475020` | `0x075020` | 91 | `__cdecl` | `StlSort8_LatCost_PushHeap` | MSVC STL std::_Push_heap instantiation for 8-byte (lateral_offset, cost) pairs sorted by ascending lateral_offset. |
| 249 | `0x00475090` | `0x075090` | 146 | `__cdecl` | `StlSort8_LatCost_MedianOf3` | MSVC STL std::_Med3 instantiation for 8-byte (lateral_offset, cost) pairs sorted by ascending lateral_offset. |
| 250 | `0x00475130` | `0x075130` | 126 | `__cdecl` | `StlSort8_LatCost_AdjustHeap` | MSVC STL std::_Adjust_heap instantiation for 8-byte (lateral_offset, cost) pairs. Calls 0x00475020. |
| 251 | `0x004751C0` | `0x0751C0` | 174 | `__cdecl` | `StlSort8_LatCost_MedianOf9` | MSVC STL std::_Median (Tukey ninther / Med3) instantiation for 8-byte (lateral_offset, cost) pairs. Calls 0x00475090. |
| 252 | `0x00475270` | `0x075270` | 68 | `__cdecl` | `StlSort8_LatCost_MakeHeap` | MSVC STL std::_Make_heap instantiation for 8-byte (lateral_offset, cost) pairs. Calls 0x00475130. |
| 253 | `0x004752C0` | `0x0752C0` | 519 | `__cdecl` | `StlSort8_LatCost_UnguardedPartition` | MSVC STL std::_Unguarded_partition instantiation for 8-byte (lateral_offset, cost) pairs. Calls 0x004751C0. |
| 254 | `0x004754E0` | `0x0754E0` | 171 | `__cdecl` | `StlSort8_LatCost_InsertionSort` | MSVC STL std::_Insertion_sort instantiation for 8-byte (lateral_offset, cost) pairs (shifts via 0x007F9110). |
| 255 | `0x004755A0` | `0x0755A0` | 137 | `__thiscall` | `AIDynamicPathSlice_CopyAssign` | Copies a 0x130-byte corridor slice: two 4x4 matrices (+0x00..+0x7F), candidate count (+0x120) and active (lat,cost) pairs (+0x80 via _memcpy), center offset (+0x124), speed limit (+0x128), road spatial ID (+0x12C), and blocked flag (+0x12E). |
| 256 | `0x00475630` | `0x075630` | 99 | `__cdecl` | `StlSort8_LatCost_SortHeap` | MSVC STL std::_Sort_heap instantiation for 8-byte (lateral_offset, cost) pairs. Calls 0x00475130. |
| 257 | `0x004756A0` | `0x0756A0` | 277 | `__cdecl` | `StlSort8_LatCost_IntroSort` | MSVC STL std::_Sort (introsort) instantiation for 8-byte (lateral_offset, cost) pairs sorted by ascending lateral_offset. Called by 0x00473FD0 and 0x00477910. |
| 258 | `0x004757C0` | `0x0757C0` | 117 | `__thiscall` | `AIDynamicPathPlanner_SampleDistanceAtTime` | Linearly interpolates cumulative travel distance at time t (seconds, 20Hz table, clamped to index 38) from this+0xD30[0..39]. |
| 259 | `0x00475840` | `0x075840` | 166 | `__thiscall` | `AIDynamicPathPlanner_SampleSpeedAtTime` | Linearly interpolates predicted vehicle speed at time t (20Hz table) from this+0xC90[0..39], floored by planner->min_speed (+0xDF0). |
| 260 | `0x004758F0` | `0x0758F0` | 147 | `__thiscall` | `AIDynamicPathPlanner_SampleTimeAtDistance` | Binary-searches cumulative distance table this+0xD30[0..39] and linearly interpolates time (0.05s/step) required to cover dist. |
| 261 | `0x004759B0` | `0x0759B0` | 128 | `__thiscall` | `AIDynamicPathPlanner_GetCandidateWorldPos` | Unpacks packed byte step+0x07 (low nibble = slice index 0..7, high nibble = lane candidate index), reads lateral offset from slice+0x80, and transforms (lat, 0, 0, 1) by slice matrix via 0x00408F70. |
| 262 | `0x00475A30` | `0x075A30` | 31 | `__thiscall` | `AIDynamicPathPlanner_GetCandidateLateralOffset` | Unpacks packed slice/lane nibbles from step+0x07 and returns the raw float lateral offset from slice+0x80. |
| 263 | `0x00475A90` | `0x075A90` | 415 | `__cdecl` | `AIDynamicPathPlanner_ScoreHazardProximity` | Projects hazard_pos onto segment [seg_start, seg_start + seg_dir*seg_len]; if lateral clearance <= 4.0m returns normalized hazard penalty (0..0.5 if facing_away, 0.5..1.0 if oncoming type 3), else 0.5. |
| 264 | `0x00475C30` | `0x075C30` | 478 | `__cdecl` | `AIDynamicPathPlanner_PredictTargetPosAtTime` | Samples predicted target vehicle position at time t (20Hz steps up to 3.1s via 0x00419820; linearly extrapolates beyond 3.1s using heading 0x00424970 * speed at target_predictor+0x7BC). |
| 265 | `0x00475F30` | `0x075F30` | 386 | `__thiscall` | `AIDynamicPathPlanner_ValidateSegmentTurn` | Computes start/end speeds via 0x004757C0/0x004758F0/0x00475840, evaluates turn feasibility via 0x00461FB0, packs quantized curvature/steer (*300) into out_step+0x04, and rejects segments violating steering limits unless lateral shift <= 2.0m. |
| 266 | `0x004760C0` | `0x0760C0` | 1608 | `__thiscall` | `AIDynamicPathPlanner_EvaluateTrafficHazardCost` | Scans hazard entries (stride 0x50, count at +0xC80) of types 2 and 3 ahead of seg_start, finds closest hazard, scores via 0x00475A90, and blends with planner->hazard_weight (+0xDD0). |
| 267 | `0x00476710` | `0x076710` | 949 | `__thiscall` | `AIDynamicPathPlanner_EvaluateTargetProximityCost` | If tracking a moving target (+0xDF4!=0), computes segment-to-target swept distance via 0x00475C30 + 0x00479A90; else if static target active (+0xDE0>=0), computes point-to-segment distance to target_pos (+0xC78) via 0x00419F60. Normalizes distance within 10m to [0, 1]. |
| 268 | `0x00476AD0` | `0x076AD0` | 2387 | `__cdecl` | `AIDynamicPathPlanner_SweepDynamicVehicleObstacles` | Swept OBB collision test (2387B) over 20Hz vehicle prediction frames [round(t0*20)..min(79, round(t1*20))] across near (0..51) and far (52..79) prediction grids. Broadphase sphere-checks vehicles, then runs exact OBB distance via 0x004244C0 to count hard/soft hits and min clearance (capped at 4.0m). |
| 269 | `0x00477430` | `0x077430` | 1240 | `__thiscall` | `AIDynamicPathPlanner_EvaluateSegmentCost` | Master lattice edge cost evaluator (1240B). Combines dynamic vehicle swept OBB hits/clearance (0x00476AD0), lane cost (+0x84), traffic hazard score (0x004760C0), target proximity (0x00476710), cornering speed cap (0x0045E760 -> *out_speed_cap), travel-time or lane-change penalty, and static world collision raycast (0x00920E40 / DAT_00FED6FC). |
| 270 | `0x00477910` | `0x077910` | 2270 | `__thiscall` | `AIDynamicPathPlanner_PruneBlockedSliceCandidates` | Pre-search corridor pruning (2270B). For each slice, sorts candidates by \|lateral_offset\| (0x0047A790), clips candidates behind previous slice half-plane, tests world obstacle clearance via 0x0043F3C0, removes blocked outer lanes, re-sorts surviving candidates (0x004756A0), and records last reachable slice index at this+0xDE8. |
| 271 | `0x00478200` | `0x078200` | 293 | `__thiscall` | `AIDynamicPathPlanner_PushOrRecordCandidate` | If cand has not reached last slice (+0xDE8), allocates a 0x50-byte open-list node (0x0047A2B0), inserts into the min-heap and sifts up (0x004798A0). Otherwise records completed path in top-10 array (+0x984, count +0xC54) and sorts via 0x0047AE70/0x0047AFE0. |
| 272 | `0x00478330` | `0x078330` | 4532 | `__thiscall` | `AIDynamicPathPlanner_ExpandBestNode` | Best-first lattice expansion step (4532B). Pops min-cost partial path (0x004798E0), selects branching factor [5,3,3,2,2,1,1,1] (or [3,3,3,3,2,1,1,1] above 35 m/s), projects desired lateral offset onto next slice (0x0045D0E0), picks K nearest lane candidates (0x004797A0), validates turn (0x00475F30), evaluates edge cost (0x00477430), and pushes child candidates (0x00478200). |
| 273 | `0x004794F0` | `0x0794F0` | 574 | `__thiscall` | `AIDynamicPathPlanner_SearchBestPaths` | Runs complete dynamic lattice path search: prunes blocked slice lanes (0x00477910), estimates total corridor time (+0xDDC via 0x004758F0), seeds 181-slot min-heap open list, and loops ExpandBestNode (0x00478330) until exhausted or top-10 completed paths all beat min-heap cost. |
| 274 | `0x00479730` | `0x079730` | 109 | `__cdecl` | `StlSort8_AbsLat_PushHeap` | MSVC STL std::_Push_heap instantiation for 8-byte (lat, cost) pairs ordered by ascending fabs(lat). |
| 275 | `0x004797A0` | `0x0797A0` | 250 | `__thiscall` | `AIDynamicPathSlice_FindKNearestCandidates` | Finds up to max_k candidate lane indices in slice+0x80 (count +0x120) minimizing \|target_lat - cand.lat\|, maintaining a sorted insertion buffer of top-K indices. Called by 0x00478330. |
| 276 | `0x004798A0` | `0x0798A0` | 52 | `__thiscall` | `AIDynamicPathOpenHeap_SiftUp` | Binary min-heap sift-up on open-list node pointers ordered by candidate total cost (node+0x4C). Called by 0x00478200. |

### Part 8 (`aibt_part8.c`: `0x004798E0` – `0x0047FEB0`, 92 functions)

| # | VA | RVA | Size | CC | Name | Summary |
|---:|---|---|---:|---|---|---|
| 277 | `0x004798E0` | `0x0798E0` | 107 | `__thiscall` | `AIDynamicPathOpenHeap_SiftDown` | Binary min-heap sift-down on open-list node pointers (count at +0x2D4) ordered by candidate total cost (node+0x4C). Called by 0x00478330. |
| 278 | `0x00479950` | `0x079950` | 161 | `__cdecl` | `StlSort8_AbsLat_MedianOf3` | MSVC STL std::_Med3 instantiation for 8-byte (lat, cost) pairs ordered by ascending fabs(lat). |
| 279 | `0x00479A00` | `0x079A00` | 129 | `__cdecl` | `StlSort8_AbsLat_AdjustHeap` | MSVC STL std::_Adjust_heap instantiation for 8-byte (lat, cost) pairs ordered by ascending fabs(lat). Calls 0x00479730. |
| 280 | `0x00479A90` | `0x079A90` | 704 | `__cdecl` | `Geometry_SegmentToSegmentDistance` | Computes closest distance between two 3D/4D line segments (p0+d0, p1+d1) by constructing degenerate oriented boxes around their midpoints/half-lengths and invoking OBB distance query 0x004244C0. Called by 0x00476710. |
| 281 | `0x00479D50` | `0x079D50` | 174 | `__cdecl` | `StlSort8_AbsLat_MedianOf9` | MSVC STL std::_Median (Tukey ninther / Med3) instantiation for 8-byte (lat, cost) pairs ordered by fabs(lat). Calls 0x00479950. |
| 282 | `0x00479E00` | `0x079E00` | 68 | `__cdecl` | `StlSort8_AbsLat_MakeHeap` | MSVC STL std::_Make_heap instantiation for 8-byte (lat, cost) pairs ordered by fabs(lat). Calls 0x00479A00. |
| 283 | `0x00479E50` | `0x079E50` | 597 | `__cdecl` | `StlSort8_AbsLat_UnguardedPartition` | MSVC STL std::_Unguarded_partition instantiation for 8-byte (lat, cost) pairs ordered by fabs(lat). Calls 0x00479D50. |
| 284 | `0x0047A0B0` | `0x07A0B0` | 173 | `__cdecl` | `StlSort8_AbsLat_InsertionSort` | MSVC STL std::_Insertion_sort instantiation for 8-byte (lat, cost) pairs ordered by fabs(lat) (shifts via 0x007F9110). |
| 285 | `0x0047A170` | `0x07A170` | 200 | `__cdecl` | `StlSort72_PathCand_PushHeap` | MSVC STL std::_Push_heap instantiation for 0x48-byte dsf_AIDynamicPathCandidate structs ordered by total_cost (+0x44). |
| 286 | `0x0047A240` | `0x07A240` | 101 | `__cdecl` | `StlSort72_PathCand_CopyBackward` | MSVC STL std::copy_backward instantiation for 0x48-byte dsf_AIDynamicPathCandidate structs (copies active steps*8 bytes via _memcpy plus count +0x40 and cost +0x44). |
| 287 | `0x0047A2B0` | `0x07A2B0` | 143 | `__thiscall` | `AIDynamicPathOpenPool_AllocNode` | Allocates a 0x50-byte open-list node (8B intrusive list links + 0x48B candidate copy) from free list or bump pointer in SearchBestPaths's stack pool. |
| 288 | `0x0047A340` | `0x07A340` | 69 | `__thiscall` | `AIDynamicPathPlanner_AppendCompletedCandidate` | Appends a 0x48-byte completed candidate at cand_array[count] (count at +0x2D0 = planner+0xC54) using active-step _memcpy. |
| 289 | `0x0047A390` | `0x07A390` | 99 | `__cdecl` | `StlSort8_AbsLat_SortHeap` | MSVC STL std::_Sort_heap instantiation for 8-byte (lat, cost) pairs ordered by fabs(lat). Calls 0x00479A00. |
| 290 | `0x0047A400` | `0x07A400` | 175 | `__cdecl` | `StlSort72_PathCand_Swap` | Swaps two 0x48-byte dsf_AIDynamicPathCandidate structs copying only active steps (+0x40 * 8B) and cost (+0x44). |
| 291 | `0x0047A4B0` | `0x07A4B0` | 278 | `__cdecl` | `StlSort72_PathCand_AdjustHeap` | MSVC STL std::_Adjust_heap instantiation for 0x48-byte dsf_AIDynamicPathCandidate structs ordered by cost (+0x44). Calls 0x0047A170. |
| 292 | `0x0047A5D0` | `0x07A5D0` | 99 | `__cdecl` | `StlSort72_PathCand_CopyBackwardWrapper` | Wrapper calling StlSort72_PathCand_CopyBackward (0x0047A240) and returning adjusted destination start pointer. |
| 293 | `0x0047A640` | `0x07A640` | 170 | `__cdecl` | `StlSort72_PathCand_PopHeap` | MSVC STL std::_Pop_heap_0 instantiation for 0x48-byte dsf_AIDynamicPathCandidate structs. Copies root to dest and calls 0x0047A4B0. |
| 294 | `0x0047A6F0` | `0x07A6F0` | 144 | `__cdecl` | `StlSort72_PathCand_MakeHeap` | MSVC STL std::_Make_heap instantiation for 0x48-byte dsf_AIDynamicPathCandidate structs. Calls 0x0047A4B0. |
| 295 | `0x0047A790` | `0x07A790` | 277 | `__cdecl` | `StlSort8_AbsLat_IntroSort` | MSVC STL std::_Sort (introsort) instantiation for 8-byte (lat, cost) pairs ordered by fabs(lat). Called by 0x00477910. |
| 296 | `0x0047A8B0` | `0x07A8B0` | 535 | `__cdecl` | `StlSort72_PathCand_MedianOf9` | MSVC STL std::_Median (Tukey ninther / Med3) instantiation for 0x48-byte dsf_AIDynamicPathCandidate structs ordered by cost (+0x44). Calls 0x0047A400. |
| 297 | `0x0047AAD0` | `0x07AAD0` | 344 | `__cdecl` | `StlSort72_PathCand_InsertionSort` | MSVC STL std::_Insertion_sort instantiation for 0x48-byte dsf_AIDynamicPathCandidate structs ordered by cost (+0x44). Calls 0x0047A5D0. |
| 298 | `0x0047AC30` | `0x07AC30` | 393 | `__cdecl` | `StlSort72_PathCand_UnguardedPartition` | MSVC STL std::_Unguarded_partition instantiation for 0x48-byte dsf_AIDynamicPathCandidate structs ordered by cost (+0x44). Calls 0x0047A8B0 and 0x0047A400. |
| 299 | `0x0047ADE0` | `0x07ADE0` | 142 | `__cdecl` | `StlSort72_PathCand_SortHeap` | MSVC STL std::_Sort_heap instantiation for 0x48-byte dsf_AIDynamicPathCandidate structs. Calls 0x0047A640. |
| 300 | `0x0047AE70` | `0x07AE70` | 355 | `__cdecl` | `StlSort72_PathCand_IntroSort` | MSVC STL std::_Sort (introsort) instantiation for 0x48-byte dsf_AIDynamicPathCandidate structs ordered by cost (+0x44). Called by 0x00478200 and 0x0047AFE0. |
| 301 | `0x0047AFE0` | `0x07AFE0` | 50 | `__cdecl` | `StlSort72_PathCand_SortWrapper` | Thin wrapper invoking StlSort72_PathCand_IntroSort (0x0047AE70) with ideal_depth = (last - first) / 0x48. Called by 0x00478200. |
| 302 | `0x0047B020` | `0x07B020` | 110 | `__thiscall` | `AIDynamicPathPlanner_RunSearchJob` | Async/job entry point for dynamic path planning: builds local 0x1230-byte static nav-query cache via 0x0091F610, then invokes AIDynamicPathPlanner_SearchBestPaths (0x004794F0). |
| 303 | `0x0047B120` | `0x07B120` | 20 | `__cdecl` | `AIRoadNetwork_GetRoadRecordByIndex` | Returns pointer to 0x34-byte road descriptor record at g_TrafficSettingsTable->roads (+0x04) + road_index * 0x34. |
| 304 | `0x0047B1C0` | `0x07B1C0` | 136 | `__cdecl` | `AIRoadNetwork_GetVehicleRoadLocation` | Queries cached vehicle road info (0x008CE490), selects carriageway side (0/1 for divided road bit 0 of road+0x2A, else 2), packs dsf_AIRoadHandle via 0x0047E340, and centers *out_lateral by subtracting average lane offset (0x0047E950). |
| 305 | `0x0047B250` | `0x07B250` | 119 | `__cdecl` | `AIRoadNetwork_FindClosestRoadForPosition` | Calls Atlas_ClosestRoadIndexAndDistanceAlong (0x00906580, filter 0x0040ACF0), determines carriageway side (0/1/2), packs dsf_AIRoadHandle (0x0047E340), and adjusts *out_lateral by average lane center offset (0x0047E950). |
| 306 | `0x0047B2D0` | `0x07B2D0` | 249 | `__cdecl` | `AIRoadNetwork_FindClosestRoadWithDirection` | Calls Atlas_ClosestRoadIndexAndDistanceAlong (0x00906580), packs dsf_AIRoadHandle (0x0047E340), adjusts *out_lateral (0x0047E950), evaluates road tangent via 0x0047E4C0, and sets *out_dir = (dot(heading, tangent) <= 0). |
| 307 | `0x0047B3D0` | `0x07B3D0` | 698 | `__thiscall` | `AIRoadNetwork_BuildRoadTypeBuckets` | Scans all roads in g_TrafficSettingsTable (called from 0x0040DB40). Locates 4 special San Francisco roads by name ("lombard_street AI Road 0" -> +0x828, "mt_shortcut_02b AI Road 0" -> +0x82A, "mt_shortcut_02a AI Road 0" -> +0x82C, "dt__8l_west_01 AI Road 3" -> +0x830) and classifies road indices into 4 type buckets (+0x000 bit 1, +0x2D4 freeway connectors, +0x3C8 bit 10 freeways, +0x624 bit 9 dirt/special). |
| 308 | `0x0047B6A0` | `0x07B6A0` | 27 | `__thiscall` | `AIRoadNetwork_ClearBuckets` | Resets all 4 road-type bucket counts (+0x2D0, +0x3C4, +0x620, +0x824) to 0. Called from 0x0040EB40. |
| 309 | `0x0047B6C0` | `0x07B6C0` | 299 | `__cdecl` | `AIRoadNetwork_CollectEndpointConnections` | Collects both direct road links (0x00906F10/0x00906F80, indexing DAT_016DA834) and junction links (0x00906E80/0x00906EF0/0x00906DC0/0x00906DE0) at road end end_idx, appending (dsf_AIRoadHandle, dir_flag) pairs into out_list (+0x50 count). |
| 310 | `0x0047B7F0` | `0x07B7F0` | 676 | `__thiscall` | `AIRoadNetwork_FindClosestRoadByTypeMask` | Searches requested road-type buckets (bit 0 -> 0x0047C8A0, bit 1 -> 0x0047CCB0 with filter LAB_0047b0c0, bit 2 -> 0x0047D0C0, bit 3 -> 0x0047D4D0) and returns the closest road handle matching type_mask. |
| 311 | `0x0047BAA0` | `0x07BAA0` | 37 | `__cdecl` | `AIRoadNetwork_GetVehicleRoadLocationSimple` | Wrapper calling AIRoadNetwork_GetVehicleRoadLocation (0x0047B1C0) discarding out_reverse. Widely called (13 callers, including GameVehicleResource_getSnappedPredictedPosition). |
| 312 | `0x0047BAD0` | `0x07BAD0` | 436 | `__cdecl` | `AIRoadNetwork_ClassifyTurnDirection` | Classifies turn direction (0=straight, 1=right, 2=left): for non-junction roads compares turn_angle against +-threshold; for junction roads (road+0x2A bit 6) tests endpoint position (0x0047E3A0) against ref_mat right axis. |
| 313 | `0x0047BC90` | `0x07BC90` | 201 | `__cdecl` | `AIRoadTransitionList_MoveMatchingRoad` | Finds the first 16-byte transition entry in src_list whose road index resolves to target_road_ptr, appends it to dst_list (+0xA0 count), and removes it from src_list by shifting subsequent entries. |
| 314 | `0x0047BD60` | `0x07BD60` | 27 | `__thiscall` | `AIRoadNetwork_ClearBuckets_Alt` | Duplicate/COMDAT instance resetting the 4 road-type bucket counts (+0x2D0, +0x3C4, +0x620, +0x824) to 0. Called from 0x0040F220. |
| 315 | `0x0047BD80` | `0x07BD80` | 132 | `__thiscall` | `AIRoadNetwork_IsRoadInTypeMask` | Tests whether *road belongs to road-type buckets specified in type_mask (bit 1 scans connector bucket +0x2D4/+0x3C4 linearly; bits 0, 2, 3 delegate to AIRoadHandle_MatchesTypeMask 0x0047F920). |
| 316 | `0x0047BE10` | `0x07BE10` | 52 | `__cdecl` | `AIRoadNetwork_GetVehicleRoadHandle` | Convenience wrapper calling AIRoadNetwork_GetVehicleRoadLocation (0x0047B1C0) and returning only the packed dsf_AIRoadHandle. |
| 317 | `0x0047BE50` | `0x07BE50` | 39 | `__cdecl` | `AIRoadNetwork_ClassifyTransitionTurn` | Unpacks trans->end_idx (+0x08) and trans->turn_angle (+0x04) and forwards to AIRoadNetwork_ClassifyTurnDirection (0x0047BAD0). |
| 318 | `0x0047BE80` | `0x07BE80` | 1904 | `__thiscall` | `AIRoadNetwork_GetConnectedRoads` | Primary AI road-graph adjacency query (1904B, 18 callers). Enumerates outgoing road links via 0x00922930/0x00922940/0x00922970, filters locked mt_shortcut_02a/02b (+0x82A/+0x82C when DAT_00FE7AD4==0), computes junction turn angles (0x00904820), adds U-turn fallback (PI=0x40490FDB) on divided roads, falls back to excluded/disabled lists if empty, and sorts 16B entries via 0x0047E1A0. |
| 319 | `0x0047C610` | `0x07C610` | 389 | `__thiscall` | `AIRoadNetwork_GetLaneConnectedRoads` | Queries AIRoadNetwork_GetConnectedRoads (0x0047BE80), iterates lanes of road (0x0047E870/0x0047E920) and their lane-link targets (0x0090D930..0x0090E350), moves matching roads to out_list via 0x0047BC90, and sorts via 0x0047E1A0. |
| 320 | `0x0047C7A0` | `0x07C7A0` | 152 | `__cdecl` | `StlSort16_RoadTrans_PushHeap` | MSVC STL std::_Push_heap instantiation for 16-byte dsf_AIRoadTransition entries (comparator LAB_008f7040). |
| 321 | `0x0047C840` | `0x07C840` | 83 | `__cdecl` | `StlSort16_RoadTrans_CopyBackward` | MSVC STL std::copy_backward instantiation for 16-byte dsf_AIRoadTransition entries. Called by 0x0047DFE0. |
| 322 | `0x0047C8A0` | `0x07C8A0` | 1032 | `__cdecl` | `AIRoadNetwork_FindClosestInBucket0` | Template instantiation FindClosestInBucket<360> (count at bucket+0x2D0). Tests both endpoints of each road in bucket 0 via 0x00907120, adds +200.0 penalty if behind fwd, and packs closest handle via 0x0047E340. |
| 323 | `0x0047CCB0` | `0x07CCB0` | 1032 | `__cdecl` | `AIRoadNetwork_FindClosestInBucket1` | Template instantiation FindClosestInBucket<120> (count at bucket+0xF0 = this+0x3C4) for freeway connector bucket 1. Identical algorithm to 0x0047C8A0. |
| 324 | `0x0047D0C0` | `0x07D0C0` | 1032 | `__cdecl` | `AIRoadNetwork_FindClosestInBucket2` | Template instantiation FindClosestInBucket<300> (count at bucket+0x258 = this+0x620) for freeway bucket 2. Identical algorithm to 0x0047C8A0. |
| 325 | `0x0047D4D0` | `0x07D4D0` | 1032 | `__cdecl` | `AIRoadNetwork_FindClosestInBucket3` | Template instantiation FindClosestInBucket<256> (count at bucket+0x200 = this+0x824) for dirt/special bucket 3. Identical algorithm to 0x0047C8A0. |
| 326 | `0x0047D8E0` | `0x07D8E0` | 83 | `__cdecl` | `AIRoadNetwork_Create` | Allocates 0x834-byte dsf_AIRoadNetwork via GameAllocator_Allocate (0x00C28780), zeroes all 4 bucket counts (+0x2D0, +0x3C4, +0x620, +0x824), and initializes the 3 special road handles (+0x828..+0x82C) to invalid sentinel 0x3FFF via 0x0047E2B0. |
| 327 | `0x0047D940` | `0x07D940` | 246 | `__cdecl` | `StlSort16_RoadTrans_MedianOf3` | MSVC STL std::_Med3 instantiation for 16-byte dsf_AIRoadTransition entries. |
| 328 | `0x0047DA40` | `0x07DA40` | 212 | `__cdecl` | `StlSort16_RoadTrans_AdjustHeap` | MSVC STL std::_Adjust_heap instantiation for 16-byte dsf_AIRoadTransition entries. Calls 0x0047C7A0. |
| 329 | `0x0047DB30` | `0x07DB30` | 156 | `__cdecl` | `StlSort16_RoadTrans_MedianOf9` | MSVC STL std::_Median (Tukey ninther / Med3) instantiation for 16-byte dsf_AIRoadTransition entries. Calls 0x0047D940. |
| 330 | `0x0047DBD0` | `0x07DBD0` | 102 | `__cdecl` | `StlSort16_RoadTrans_MakeHeap` | MSVC STL std::_Make_heap instantiation for 16-byte dsf_AIRoadTransition entries. Calls 0x0047DA40. |
| 331 | `0x0047DC40` | `0x07DC40` | 914 | `__cdecl` | `StlSort16_RoadTrans_UnguardedPartition` | MSVC STL std::_Unguarded_partition instantiation for 16-byte dsf_AIRoadTransition entries. Calls 0x0047DB30. |
| 332 | `0x0047DFE0` | `0x07DFE0` | 287 | `__cdecl` | `StlSort16_RoadTrans_InsertionSort` | MSVC STL std::_Insertion_sort instantiation for 16-byte dsf_AIRoadTransition entries. Calls 0x0047C840. |
| 333 | `0x0047E110` | `0x07E110` | 131 | `__cdecl` | `StlSort16_RoadTrans_SortHeap` | MSVC STL std::_Sort_heap instantiation for 16-byte dsf_AIRoadTransition entries. Calls 0x0047DA40. |
| 334 | `0x0047E1A0` | `0x07E1A0` | 257 | `__cdecl` | `StlSort16_RoadTrans_IntroSort` | MSVC STL std::_Sort (introsort) instantiation for 16-byte dsf_AIRoadTransition entries. Called by 0x0047BE80 and 0x0047C610. |
| 335 | `0x0047E2B0` | `0x07E2B0` | 11 | `__thiscall` | `AIRoadHandle_InitInvalid` | Initializes packed 16-bit road handle *this = 0x3FFF (invalid index sentinel, carriageway 0). 21 callers across AI navigation. |
| 336 | `0x0047E2C0` | `0x07E2C0` | 29 | `__thiscall` | `AIRoadHandle_HasSameCarriageway` | Compares top 2 carriageway bits (0xC000): returns ((*other ^ *this) & 0xC000) == 0. |
| 337 | `0x0047E2F0` | `0x07E2F0` | 69 | `__thiscall` | `AIRoadHandle_SetRoadPtr` | Encodes (road_ptr - g_TrafficSettingsTable->roads) / 0x34 into bits 0..13 (or 0x3FFF if null), preserving carriageway bits 14..15. |
| 338 | `0x0047E340` | `0x07E340` | 94 | `__thiscall` | `AIRoadHandle_SetRoadAndCarriageway` | Encodes road_ptr index (or 0x3FFF if null) into bits 0..13 and carriageway (0=side0, 1=side1, 2=full) into bits 14..15. 15 callers. |
| 339 | `0x0047E3A0` | `0x07E3A0` | 282 | `__thiscall` | `AIRoadHandle_GetEndpointMatrix` | Fetches road endpoint 4x4 transform via 0x009070C0; for divided carriageway (side 0/1 != 2), shifts row3 position laterally by -0.5 * half_width (0x009077B0) along right axis (row0). |
| 340 | `0x0047E4C0` | `0x07E4C0` | 298 | `__thiscall` | `AIRoadHandle_GetMatrixAtDistance` | Evaluates road 4x4 transform at dist_along via 0x009081F0; for divided carriageway (side != 2), offsets row3 position laterally by -0.5 * carriageway_width (0x00909920) along row0. 13 callers. |
| 341 | `0x0047E5F0` | `0x07E5F0` | 216 | `__thiscall` | `AIRoadHandle_GetWidthAtDistance` | Returns drivable road width at dist_along: full road width via 0x00909670 if carriageway==2, else \|half_width\| via 0x00909750 for side 0 or 1. |
| 342 | `0x0047E6D0` | `0x07E6D0` | 110 | `__thiscall` | `AIRoadHandle_GetEndpointHalfWidth` | Calls road endpoint width query 0x00907760 and halves the result when carriageway != 2 (divided road). |
| 343 | `0x0047E740` | `0x07E740` | 136 | `__thiscall` | `AIRoadHandle_GetHalfWidthAtDistance` | Calls road width-at-distance query 0x00909750 and halves the result when carriageway != 2 (divided road). 6 callers. |
| 344 | `0x0047E7D0` | `0x07E7D0` | 147 | `__thiscall` | `AIRoadHandle_GetLeftRightWidthsAtDistance` | Queries both road half-widths via 0x00909840 and halves both values when carriageway != 2 (divided road). |
| 345 | `0x0047E870` | `0x07E870` | 175 | `__thiscall` | `AIRoadHandle_GetSideLaneCount` | Reads lane count byte at road+0x22 (side 0) or road+0x23 (side 1) from DAT_016DA800[idx*0x34], returning 0 if the requested side does not match a single-carriageway handle. |
| 346 | `0x0047E920` | `0x07E920` | 45 | `__thiscall` | `AIRoadHandle_GetLaneDescriptor` | Resolves road index (& 0x3FFF) and forwards to Atlas road lane descriptor getter 0x00907030. |
| 347 | `0x0047E950` | `0x07E950` | 166 | `__thiscall` | `AIRoadHandle_GetAverageLaneCenterOffset` | For divided carriageways (side 0/1 != 2), averages lateral center offset across all lanes on that side via 0x0047E870/0x00907030/0x0090B840; returns 0.0f for undivided roads. |
| 348 | `0x0047EA00` | `0x07EA00` | 51 | `__thiscall` | `AIRoadHandle_IsDividedRoad` | Returns bit 0 of road flags (DAT_016DA800[idx*0x34 + 0x2A] & 1), indicating a divided two-carriageway road. |
| 349 | `0x0047EA40` | `0x07EA40` | 55 | `__thiscall` | `AIRoadHandle_GetSpatialId` | Resolves road pointer from DAT_016DA800[idx*0x34] (or 0 if 0x3FFF) and calls spatial/nav region ID lookup 0x00916BD0. |
| 350 | `0x0047EA80` | `0x07EA80` | 98 | `__thiscall` | `AIRoadHandle_EqualsRoad` | Resolves both handles to road pointers in DAT_016DA800 (ignoring carriageway bits) and returns true if they reference the same underlying road. |
| 351 | `0x0047EAF0` | `0x07EAF0` | 98 | `__thiscall` | `AIRoadHandle_GetCarriagewayCenterOffset` | Returns -0.5 * road_side_width at dist_along via 0x00909920 for carriageway side 0 vs non-0. |
| 352 | `0x0047EB60` | `0x07EB60` | 1202 | `__thiscall` | `AIRoadHandle_ProjectPoint` | Projects world pos/fwd onto road (1202B): finds dist_along via 0x009084A0, evaluates centerline/carriageway frame (0x009081F0/0x0047E4C0/0x0047E950), determines heading polarity (*out_reverse), and computes clamped distance squared to road edge (*out_edge_dist_sq) via 0x0047E740. |
| 353 | `0x0047F020` | `0x07F020` | 1379 | `__thiscall` | `AIRoadHandle_CheckJunctionAdjacency` | Checks whether the non-junction endpoints of *this and *other connect to additional distinct roads within 0.01 dist^2 tolerance (1379B), scanning junction links via 0x00906E80/0x00906EF0/0x009119D0. |
| 354 | `0x0047F590` | `0x07F590` | 140 | `__thiscall` | `AIRoadHandle_GetTotalLaneCount` | Returns total lane count applicable to this handle: road+0x22 for side 0, road+0x23 for side 1, or (road+0x22 + road+0x23) for undivided carriageway 2. |
| 355 | `0x0047F620` | `0x07F620` | 173 | `__thiscall` | `AIRoadHandle_ProjectPointSimple` | Wrapper calling AIRoadHandle_ProjectPoint (0x0047EB60) with dummy forward vector (1,0,0,0) and discarding snapped pos & reverse flag. |
| 356 | `0x0047F6D0` | `0x07F6D0` | 172 | `__thiscall` | `AIRoadHandle_ProjectPointAndGetCenterPos` | Projects pos via AIRoadHandle_ProjectPointSimple (0x0047F620), evaluates centerline matrix via 0x009081F0 to write *out_center_pos, and returns dist_along. |
| 357 | `0x0047F780` | `0x07F780` | 269 | `__thiscall` | `AIRoadHandle_FindTransitionToRoad` | Queries AIRoadNetwork_GetConnectedRoads (0x0047BE80) from *this end_idx and searches for target/target_end (optionally matching carriageway bits); returns 0 if none, 1 if non-traffic link, 2 if traffic link. |
| 358 | `0x0047F890` | `0x07F890` | 53 | `__thiscall` | `AIRoadHandle_IsEnabledInWorld` | Extracts 14-bit road index (*this & 0x3FFF) and queries road active/open state via Engine singleton -> 0x007D0620. |
| 359 | `0x0047F8D0` | `0x07F8D0` | 78 | `__thiscall` | `AIRoadHandle_QueryTrafficOverlay` | Resolves road record pointer in DAT_016DA800 and invokes Engine singleton -> 0x0076EEA0(road_ptr, param). |
| 360 | `0x0047F920` | `0x07F920` | 208 | `__thiscall` | `AIRoadHandle_MatchesTypeMask` | Returns 1 if *this matches any bit in type_mask: bit 0 (road+0x2A bit 1), bit 1 (connector bucket via 0x0047BD80), bit 2 (road+0x2A bit 10), bit 3 (road+0x2A bit 9). |
| 361 | `0x0047F9F0` | `0x07F9F0` | 195 | `__thiscall` | `AIRoadHandle_GetTypeMask` | Builds 4-bit road classification mask for *this: bit 0 (road+0x2A bit 1), bit 1 (connector bucket via 0x0047BD80), bit 2 (road+0x2A bit 10), bit 3 (road+0x2A bit 9). |
| 362 | `0x0047FAC0` | `0x07FAC0` | 159 | `__thiscall` | `AIRoadHandle_HasAdjacentRoadMatchingType` | Queries AIRoadNetwork_GetConnectedRoads (0x0047BE80) at end_idx and returns 1 if any connected road satisfies AIRoadHandle_MatchesTypeMask(type_mask) (0x0047F920). |
| 363 | `0x0047FB60` | `0x07FB60` | 329 | `__cdecl` | `RoadAtlas_QueryClosestRoadForVehicleOrMatrix` | If veh!=null and cached road lookup (0x008CE490) succeeds, returns cached road ptr + dist/lateral/reverse. Else calls Atlas_ClosestRoadIndexAndDistanceAlong (0x00906580, filter 0x00905FB0) and sets *out_reverse from heading dot product via 0x00908360. |
| 364 | `0x0047FCB0` | `0x07FCB0` | 65 | `__cdecl` | `RoadAtlas_QueryClosestRoadSimple` | Stack-forwarding wrapper copying 4x4 matrix and invoking RoadAtlas_QueryClosestRoadForVehicleOrMatrix (0x0047FB60) with local extra output slot. |
| 365 | `0x0047FD00` | `0x07FD00` | 115 | `__thiscall` | `AISessionService_Create` | Checks EngineSingleton->online_session_base_manager+0x3C and unique_session_id_manager: instantiates ClassFactory 0x6C (single-player) or 0x6D (online) session AI object into *this. |
| 366 | `0x0047FD80` | `0x07FD80` | 60 | `__thiscall` | `AISessionService_Destroy` | Destroys and frees *this via ClassFactory_ClassOf/ClassFactory_FreeObject (or deleting dtor if class_id==0x5B). Called from 0x005399D0. |
| 367 | `0x0047FDF0` | `0x07FDF0` | 170 | `__thiscall` | `Vector4_BroadcastMulIndexedFloats` | Reads float a = this->base[this->idx], b = other->base[other->idx], and broadcasts (a * b) across all 4 lanes of *out_vec. Called by Occupant_BuildBodyPose (0x005650A0) and 6 animation/AI callers. |
| 368 | `0x0047FEB0` | `0x07FEB0` | 29 | `__thiscall` | `NetSync_UnpackByteAndTwoDwords` | Unpacks 9 bytes from buf into this+0x04 (uint8), this+0x08 (uint32), and this+0x0C (uint32), returning 9. Called from 0x004E1EE0. |

