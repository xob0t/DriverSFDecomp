# Which helper results do callers use?

At `2e99a55`, callers use only the **LookupByStr pointer** and **ClassOf ID** among these five results. The [confirmed findings](../docs/ABI_SIGNATURE_AUDIT.md#return-29) establish conflicting declarations. All five helpers are unresolved in the saved compiler report. A relocation identifies a destination but cannot show a read of EAX or establish the original prototype.

| Helper and observed destination | Declarations in the conflicting parameter group | Source expressions using result / total | Joined REL32 slots / emitted |
|---|---|---:|---:|
| `Game_Snprintf` · `00903E90` | C 1 `int`, 1 `void`. C++ 8 `int` | 0/22 | 21/21 |
| `Str_CopySafe` · `00903B70` | C 1 `int`, 1 `void`. C++ 5 `int`, 1 `void` | 0/28 | 27/29 |
| `StringManager::LookupByStr` · `008353A0` | C++ 1 `const wchar_t*`, 1 `const unsigned short*` | 2/2 | 2/2 |
| `ClassFactory_ClassOf` · `00869E30` | C++ `(void*)` → 15 `int`, 8 `unsigned int` | 39/39 | 87/157 |
| `ClassFactory_FreeObject` · `00869DA0` | C++ `(unsigned int, void*)` → 7 `void`, 1 `void*` | 0/41 | 89/159 |

The last two columns include all argument variants. Count each inline or template body once in source. Optimization may merge or replicate calls. All joined slots have local status `verified` and a multiple-symbol review flag. The remaining slots lack caller and target attribution.

## Formatting and copying

Both take a destination, 32-bit unsigned capacity and `const char*` under x86 `__cdecl`. Only the formatter is variadic. Each C name hides a return disagreement **within C linkage**. Bare `extern` [outside the C block](../decomp/include/citylock/RouteArrowsTracking.h#L14) retains C++ linkage, where changing a return type changes the linker name.

* `_Game_Snprintf` covers [minimap's int](../decomp/include/minimap/TrafficLaneMovie.h#L26) and [vehicle's void](../decomp/src/vehicle/vehicle_spec_vsct.cpp#L12). [Minimap measures the buffer](../decomp/src/minimap/traffic_lane_movie.cpp#L162) with `strlen`. [Vehicle computes the prefix length separately](../decomp/src/vehicle/vehicle_spec_vsct.cpp#L253). C++ emits only `?Game_Snprintf@@YAHPADIPBDZZ` (int). [Two speech formats](../decomp/src/world/chunk_providers_audio.cpp#L502) share one recorded slot in caller `0048F310`.
* `_Str_CopySafe` covers [commentary's int](../decomp/include/audio/CommentaryManagerCore.h#L15) and [PIP's void](../decomp/include/minimap/PipCivilianTraffic.h#L13). C++ emits both `?Str_CopySafe@@YAHPADIPBD@Z` and `?Str_CopySafe@@YAXPADIPBD@Z`. [Profile measures the destination](../decomp/src/profile/profile_manager.cpp#L4) after the int form. [Audio's four alternatives](../decomp/src/audio/audio_manager.cpp#L290) yield one void slot. The two unjoined int slots belong to the [garage copy constructor](../decomp/include/ui/GarageFrontend.h#L362), section 20, offsets 61 and 76.

## LookupByStr

Both `__thiscall` references take `const char*`. [Profile](../decomp/include/profile/ProfileManager.h#L138) emits `?LookupByStr@StringManager@@QAEPB_WPBD@Z` at relocation `005046B3` and [passes the subtitle to WStr_CopySafe](../decomp/src/profile/profile_manager.cpp#L218). [UI](../decomp/include/ui/UiFontDialog.h#L369) emits `?LookupByStr@StringManager@@QAEPBGPBD@Z` at `0072A3B0` and [tests for null before wide formatting](../decomp/src/ui/ui_font_dialog.cpp#L459). Both expect a 32-bit pointer to 16-bit units. VC9 distinguishes native `wchar_t` (`_W`) from [uint16_t](../decomp/include/common/dsf_integer_types.h#L7) (`G`). No `/Zc:wchar_t-` appears in the saved flags. Equal width leaves the producer's element type open.

## ClassFactory

All 39 ClassOf expressions store a 32-bit ID ([21 signed](../decomp/src/ai/ai_path_manager_stuck.cpp#L163), [18 unsigned](../decomp/src/audio/sim120hz_audio_bridge.cpp#L37)) and test `!= 0x5B`. Equality and forwarding cannot establish signedness. The audit groups exclude the two `int(const void*)` declarations in [ZapCoreExtended](../decomp/include/zap/ZapCoreExtended.h#L765) and [ZapVisualController](../decomp/include/zap/ZapVisualController.h#L30), and 17 `void(int, void*)` declarations.

Across 82 callers, 85 ClassOf/FreeObject pairs agree on ID type in their C++ `__cdecl` decorations. Relocation order shows 31 signed pairs (one `const void*` input) and 54 unsigned pairs. [Two wrappers split the operations](../decomp/src/core/vehicle_shadow_engine_slots.cpp#L174) and [two frees use literal IDs](../decomp/src/vehicle/lane_track_trajectory.cpp#L406). Only [GebiProvider](../decomp/src/world/chunk_providers_prop_bill.cpp#L181) references the [pointer-returning declaration](../decomp/include/world/ChunkProvidersPropBill.h#L50) (`?ClassFactory_FreeObject@@YAPAXIPAX@Z`, slot `0048C492`). It discards the pointer.

## Evidence still needed

The ABI report treats database hints (`int` for both string writers, unsigned ID, `void` free) as uncertain and lists no stack check for these helpers. Before consolidating, seek a callee contract or a caller that uses each discarded result, the string owner's element type and a sign-sensitive ID use.

## Reproducing the comparison offline

* Filter `abi_2e99a55.json` findings by `level=confirmed`, `code=return` and the five names. Inspect whole-word occurrences in [the source inventory](../tools/abi_inputs.py#L11), including headers. Separate declarations from call expressions and follow assigned values. Exclude `WStr_CopySafe`. The [ABI parser](../tools/audit_abi_signatures.py#L460) models i686 MS C++98.
* The SHA-256s of `ci_v4_integrity23/report.json` and `relocs/v4_local_slots_5.json` match the [documented replay](verification-v4.md#L83) of the [07eb825 capture](verification-v4.md#L3). This is earlier compiler evidence. VC9 x86 15.00.30729.01 recorded `/nologo /c /O2 /Ob2 /Oi /Ot /Oy /GF /Gy /GR- /GS- /EHs-c- /arch:SSE /fp:fast /MT`.
* Join `units[].coff.undefined` type 20 to v4 `.text` call records by exact symbol, owner file, section and `owner_offset + va - owner_va` as in [inventory](../tools/abi_linkage_evidence.py#L233). Check caller and target against owner VA and base. Group factory slots by caller VA, sort by offset and compare ClassOf result with FreeObject argument one (`H` signed, `I` unsigned).
