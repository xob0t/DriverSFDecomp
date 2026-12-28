# PC 1.04 relocation fixes, Wave 2A

All 504 annotated functions in the 13 changed translation units matched with zero byte differences (52,364 bytes). All 141 literal and constant fields now verify against the PE. Three corrected Lua calls remain `unproven` in the verifier because their target functions lack independent symbol records.

The baseline was `df76730c055e8f1bfbc319beba84e81de173069c`. Both the local image and the image read on `dsf-build` had SHA-256 `847224A7DF8536E653A6D39C65D9A242E7A42F4E9D87F14A3D02DCABCF5DC34B`. Addresses and field offsets below are hexadecimal. Offsets identify the relocated word.

## Corrected data

| Function and offset | PE address | Change | Evidence |
|---|---|---|---|
| `0072F5E0+04` | `00E29524` | Voice audio registration from `"VoiceChat"` to `"VOIP"` | `56 4F 49 50 00` |
| `007D6590+0C,+13` | `00E2ED24`, `00E2ED20` | Shift telemetry from `"YES"`, `"NO"` to `"Yes"`, `"No"` | `59 65 73 00`, `4E 6F 00` |
| `00824900+41` | `00DDB730` | `restorePlayerControl` signature from `""` to `">"` | `3E 00` |
| `005E4A70+19` | `00DDB730` | `updateLuaUserFunctions` signature from `""` to `">"` | `3E 00` |
| `00505A10+6D` | `00DDB730` | `profileLoadedCallback` signature from `""` to `">"` | `3E 00` |
| `00504C60+46` | `00DDB730` | `initialiseProfileData` signature from `""` to `">"` | `3E 00` |
| `004A68C0+22` | `00DDB730` | `closeSplitscreenIntro` signature from `""` to `">"` | `3E 00` |
| `0067CC60+12` | `00E12B00` | Lua module name from `"Demo"` to `"E3Demo"` | `45 33 44 65 6D 6F 00` |
| `0089E9B0+1C` | `00E3A020` | Collision damage multiplier from `2.2369363f` to `0.0745680f` | `400F29F7` to `3D98B71C`, exactly 0.0745680034160614013671875 |
| `007389B0+33` | `00E2989C` | Live replay duration threshold from `kPresets+8` to separate `2.0f` storage | `00 00 00 40`, addend zero |
| `00740DA0+0D,+15` | `00FEA754` | Use bit 0 of the shared `g_QpcFreqInitGuard` | Both fields verified by the global ledger |
| `00740DA0+2A,+30` | `00FEA750` | Store and reload `g_QpcFreqFloat` | Both fields verified by the global ledger |
| `00740DA0+36` | `00E9949C` | Multiply the cached frequency by the default interval of `0.0f` | `00 00 00 00` in read-only data |

The last two string corrections came from the Batches 14–17 scan. The evidence text for `LuaModule_Demo_Register` in `symbols/functions.jsonl` says `"Demo"`. The complete PE string is `"E3Demo"`. The class and ledger names were left intact.

**Replay storage.** VC9 pooled a plain `2.0f` and a named `static const float` with the third speed preset. That implied a 24-byte table at `00E29894` where only the requested float agreed. A function-local `static const volatile float` preserves the separate four-byte read. All five references from `0073D380` still verify the complete preset table at `00E29F2C`.

**Repeat timer.** Reversing the source multiplication left the same mismatched relocations under VC9. The original x87 sequence stores the frequency, reloads it, then multiplies by zero. The shared cache and guard in `symbols/globals.jsonl` and an explicit zero-second default reproduce all five fields. Other translation units still model this shared cache with local statics.

## Lua call targets

- At `00669D30+23,+6B`, the PE calls `005F69C0` with the state, stack index and null length pointer. This helper calls the confirmed `lua_tolstring` at `005F2D20`. On null it formats `"%s expected, got %s"` with the expected type `"string"` and calls the argument error routine at `005F66E0`. Both calls now use `luaL_checklstring`. The four remaining `lua_tolstring` calls in this file now verify at `005F2D20`.
- At `00668A10+4A`, the PE calls `005E94B0`, which accepts exactly Lua tags 7 and 2 (full and light userdata). The evidence for `Lua_GetUserdataField` at `005E8780` identifies that helper as `lua_isuserdata`. The call now uses this predicate before converting the optional impulse. The two other `lua_isvector` calls still reach `005EF5D0`.

The two new target names have no standalone confirmed record or landed definition. The verifier therefore reports all three changed fields as `unproven` with no contradictions. The PE checks establish the behavior independently. No symbol records or verifier logic changed.

## File-by-file results

Each row uses a separate `python tools/verify_relocs.py --jobs 1 --json <file.cpp>` run at each revision. Code and vtable slot counts are verified / unproven / failed. Slot counts were unchanged. Literal counts are verified / failed and are included in the code counts. No literal was unproven. Every function in the match column passed `python tools/match.py <file.cpp>`.

| Translation unit | Matched | Code before | Code after | Slots | Literals before | Literals after |
|---|---:|---:|---:|---:|---:|---:|
| `speech_particle_commentary.cpp` | 46 | 70/70/1 | 71/70/0 | 0/2/0 | 4/1 | 5/0 |
| `route_arrows_tracking.cpp` | 47 | 79/35/5 | 81/35/3 | 0/1/0 | 12/2 | 14/0 |
| `cutscene_director_audio.cpp` | 42 | 120/53/1 | 121/53/0 | 0/1/0 | 4/1 | 5/0 |
| `lua_host.cpp` | 47 | 157/99/1 | 158/99/0 | 0/0/0 | 16/1 | 17/0 |
| `profile_ext.cpp` | 42 | 76/76/1 | 77/76/0 | 0/8/0 | 10/1 | 11/0 |
| `profile_manager.cpp` | 24 | 66/22/1 | 67/22/0 | 0/0/0 | 3/1 | 4/0 |
| `calibration_core.cpp` | 4 | 2/0/1 | 3/0/0 | 0/0/0 | 2/1 | 3/0 |
| `replay_system.cpp` | 19 | 53/18/1 | 54/18/0 | 0/0/0 | 10/1 | 11/0 |
| `film_director_ui.cpp` | 42 | 159/183/2 | 164/180/0 | 0/0/0 | 10/0 | 11/0 |
| `lua_spool_props_modules.cpp` | 47 | 211/144/34 | 215/146/28 | 7/29/21 | 22/0 | 22/0 |
| `lua_markers_props.cpp` | 48 | 248/111/19 | 248/114/16 | 5/27/17 | 14/0 | 14/0 |
| `online_session_base.cpp` | 48 | 112/139/3 | 113/139/2 | 1/3/0 | 10/1 | 11/0 |
| `lua_race_atlas_modules.cpp` | 48 | 229/154/25 | 230/154/24 | 5/27/17 | 12/1 | 13/0 |
| Total | 504 | 1582/1104/95 | 1602/1106/73 | 18/98/55 | 129/11 | 141/0 |

A combined run over the same 13 files verified all 109 strings, 26 floats and six other constants. It reported the same code counts and `18/96/57` for slots because two more slot conflicts appear across files. The remaining 73 failed code fields consist of 68 Lua instance table references and five calls through or to jump thunks. The thunk chains are `007D7430` to `007D8490`, `007DA1C0` to `007DA0E0` and `004DC8A0` to `004DC7C0`. The verifier still exits 1 for the affected files and for the combined run.

## Batches 14–17

The 14 translation units added from `15f4b8b` through `df76730` contain 643 functions. Two scans of the same set covered 2,431 code fields plus 387 vtable slots. The code counts changed from `1466/905/60` to `1468/905/58`. Slot counts stayed at `29/183/175`. The two new string fixes above brought the total to 86 verified strings. All 62 floats and the one SIMD mask verified both times. No double fields occurred.

| File | Strings | Floats | Other | Finding |
|---|---:|---:|---|---|
| `lua_spawn_routes_modules.cpp` | 14 | 5 | | All literals verified |
| `runtime_prop_fragments.cpp` | 0 | 4 | | All verified |
| `ai_path_manager_stuck.cpp` | 7 | 3 | | All literals verified |
| `graphics_resource_mgr.cpp` | 0 | 1 | | Verified, read-only |
| `commentary_manager_core.cpp` | 6 | 4 | | All literals verified |
| `vehicle_sim_arbiter.cpp` | 0 | 5 | | All verified |
| `traffic_road_selector.cpp` | 0 | 10 | 1 SIMD | All literals verified |
| `multiplayer_online_hud.cpp` | 19 | 6 | | All literals verified |
| `chunk_providers_audio.cpp` | 2 | 0 | 2 virtual base tables | Both strings verified, both tables failed |
| `cutscene_track_types.cpp` | 3 | 8 | | All literals verified |
| `online_session_base.cpp` | 10 | 1 | | Fixed `004A68C0+22` |
| `lua_race_atlas_modules.cpp` | 11 | 2 | | Fixed `0067CC60+12` |
| `singleplayer_hud_online.cpp` | 14 | 5 | | All literals verified |
| `skydome_animated_prop.cpp` | 0 | 8 | | All literals verified |

### Remaining layout and binding findings

The verifier classifies MSVC virtual base tables as constants. The constructors below both store a table pointer at object offset `+8`. The first signed displacement in each compiled table is `-4` (`FC FF FF FF`). The PE has `-8` (`F8 FF FF FF`). The second displacement agrees. These files belong to Wave 2C and were kept read-only.

| Site | COFF table | PE address | Object words | PE words |
|---|---|---|---|---|
| `0048E780+1E` | `??_8AmbvProvider@@7B@` | `00DE43D0` | `-4, 0x08` | `-8, 0x08` |
| `0048EB60+1D` | `??_8CprtAudioProvider@@7B@` | `00DD9FCC` | `-4, 0x618` | `-8, 0x618` |

The other 56 failed code fields in the 14-file scan break down as follows.

- The two new Lua module files each have 24 conflicting instance table references. Two `IOverlayRenderable` vtable references in `cutscene_track_types.cpp` resolve to `00DD7938` and `00EA5C30`.
- Two `AIRoute::Clear` calls at `00415F30+1B,+33` go through `0044FDB0` to `0044F6F0`. The two online session shutdown calls at `004A67C0+51` and `004A6D80+36` go through `004DC8A0` to `004DC7C0`. Both intermediate entries are direct jumps.
- `00773DC0+13` in `traffic_road_selector.cpp` targets `0077D8B0`, while the same decorated `TrafficLaneTrack` constructor is landed at `00769DC0` in `traffic_lane_movie.cpp`. The two headers describe different sizes (`0x7FC` and `0x16C`). The former constructor initializes a list at `+4BC` beyond the smaller object. These types need distinct identities.
- At `006D6CC0+3F` the multiplayer HUD calls the correct landed `MenuController::UpdateImpl` at `006CC020`. In `singleplayer_hud_online.cpp` the `OnlineMenuController` vtable slot at `00E1A5DC` uses that same base symbol for `006D3E20`, the ledger's `OnlineMenuController_Update`. The derived class needs review for a missing override.

The yaw transition at `007B6860+15,+28` is in `zap_core_extended.cpp`, assigned to Wave 2B. The PE value at `00DE3008` is `401921FB60000000` (6.2831854820251465). Its correction is outside the counts for this change.

## Reproduction

Run in the repository root with the PC 1.04 image and the `dsf-build` VC9 SP1 toolchain. In the commands below, `$changed` is the set of 13 C++ files in this change. Run the same checks at the baseline for the before counts.

```powershell
$fix = git log -1 --format=%H --diff-filter=A -- research/reloc-wave2-fixes.md
$changed = git diff-tree --no-commit-id --name-only -r $fix -- decomp/src
$new = git diff --name-only --diff-filter=A 15f4b8b df76730 -- decomp/src
foreach ($file in $changed) {
    python tools/match.py $file
    python tools/verify_relocs.py --jobs 1 $file
}
python tools/landing_gate.py --jobs 2 $changed
python tools/verify_relocs.py --jobs 1 $changed
python tools/verify_relocs.py --jobs 1 $new
.\tests\run_all.ps1
$env:DSF_RELOC_LIVE = '1'
python tests/test_verify_relocs.py
```

Use `--json` on either relocation command to inspect the `source`, `status`, `kind` and `payload` of each field. The targeted landing gate and all ten offline suites passed. With live checks enabled, all 24 relocation tests passed, including seven remote tests.
