# Shared build checkpoint

The [dashboard](../progress/PROGRESS.md) separates relocation-masked matches from verified spans. Each accepted build has local reports in `build/spike/integration<N>/`, including `landing.log`, `reloc.json`, `paired-ci/report.json` and `landed-abi.json`. The full link still fails. Preserve every source before testing changes.

## Earlier milestones

| Pass | Commit | Accepted change | Verified bytes | Unresolved names |
| --- | --- | --- | ---: | ---: |
| 36 | `219f1df` | Self-right removal, +148 matched bytes | 132,850 | 2,855 |
| 38 | `6ca9fc6` | Shared declarations | 132,927 | 2,831 |
| 39 | `6e58114` | Network and speech splits | 133,342 | 2,823 |
| 40 | `a331091` | Route and simulation helpers | 134,410 | 2,802 |
| 41 | `a540d8a` | Minimap cleanup at `0075B4F0`, +111 matched bytes | 134,521 | 2,799 |
| 42 | `0f7422d` | ATRD, sector and abandoned vehicle cleanup | 134,674 | 2,775 |
| 44 | `3d0eaf0` | Zap list and listener arguments | 134,958 | 2,757 |
| 45 | `405ca8b` | Lua vectors, spline cache, commentary accessors | 135,144 | 2,736 |
| 46 | `0e89a80` | Replay effects, vehicle configuration and matrix calls | 135,933 | 2,704 |

## Holds and prerequisites

* Passes 36 and 37 reproduced 63 equal-length and 33 other mismatches against current headers. Ten more need extent, Gear, ATRD or deletion-path evidence. See the [earlier review](pass33-partial-review.md) and address-specific scratch results. Sky `00595B70` needs the list head, empty string and cleanup callback. Controls `00502150` needs manager storage, return width and extent evidence.
* Keep the listener bases separate. The minimap secondary-base adjustment and the active-life base both matter. The unused arguments at `008D3840` and `008D3880` need further evidence. Four high-severity union observations remain at `008F8BB0`.
* Pass 42's cutscene constructor added nine failed relocations through three inherited slots. Traffic lane, Zap transition, font request and matrix trials introduced unresolved sites. Pass 44's light call changed registers. Pass 45's audio bank handle conflicted at `008497D0`, and the lane getter changed `00769220` by 18 bytes. Distinct event views and callback types still need proof.
* The allocator flag at `004A3B40` conflicts with the ledger as bool and changes 22 bytes after int conversion. The vehicle trajectory and traffic class tags affect unrelated external names.

## Pass 47

Commit `17d95d7` resolved 23 names across Lua, menus, CityLock, vehicle, audio and world code. All 1,059 focused and 3,505 full matches passed. Matched spans stayed at 302,814 bytes. Eight functions added 453 verified bytes, reaching 136,386 across 1,922 functions. All 102 units and 122 headers compiled with 45 warnings and no duplicates. The link has 2,681 unresolved names. Confirmed ABI findings fell to 57. Quality and dashboard checks passed with the same 908 failed relocation fields.

The Lua wrapper has 13 verified caller relocations. Its ledger still lists three consumed arguments. The input manager trial introduced a new reference to an undefined global. The menu overlay trial exposed an alignment conflict. Both are preserved in `build/spike/integration47/`. The mesh update pointer version changed all four callers. The by-value version added three unresolved names.

## Pass 48

Commit `1c5c6de` shares the menu and replay layouts and aligns the existing vehicle, accessory, page, audio and resource calls. All 857 focused and 3,505 full matches passed. Matched spans stayed at 302,814 bytes. The siren function at `008D2F50` added 195 verified bytes, reaching 136,581 across 1,923 functions. All 102 units and 124 headers compiled with 45 warnings and no duplicates. There are 2,669 unresolved names and 56 confirmed ABI findings. The same 908 relocation fields failed. Quality and dashboard comparisons passed.

The offset-zero vehicle specification view preserves the measured address. The original source relationship is unknown. The shared menu fixes the audio overlay alignment issue. Online error callbacks still use a different tracker tag. The Zap transition int argument changed 95 bytes and retagging the getters broke RequestLevel.

## Pass 49

Commit `84cb6a6` separated the particle comparator, CityLock cleanup and lane entry lifetimes from their callers. The replay iterator tag, traffic level, prop records and matrix returns now use shared declarations. All 745 focused and 3,505 full matches passed. Matched spans stayed at 302,814 bytes. Ten functions added 1,047 verified bytes for 137,628 in 1,933 functions. All 104 units and 128 headers compiled with 45 warnings, no duplicates, 2,660 unresolved names and 56 confirmed ABI findings. The same 908 failed fields remain. Quality and dashboard checks passed.

The slot release template qualifies the destructor to preserve direct dispatch. The particle stop callback still declares two arguments where the emitter accepts three. The shared Zap input base added a failed virtual slot. Changing the menu controller destructor required absent derived destructors and ResetState. Keep those original declarations.

## Pass 50

Commit `37cfa86` shares replay state with the film director, separates accessory destructors, and aligns the grid and map destructor declarations. All 357 focused and 3,505 full matches passed. Matched spans stayed at 302,814 bytes. Three accessory callers (`00563F30`, `00563FA0`, `00563FF0`) added 300 verified bytes for 137,928 in 1,936 functions. All 105 units and 128 headers compiled with 45 warnings and no duplicates. The link has 2,652 unresolved names. There are 56 confirmed ABI findings and the same 908 failed relocation fields. Quality and dashboard comparisons passed.

The film view now covers another 0x20 bytes with the existing ReplaySystem at offset zero. Five external film methods remain unresolved. The renderer allocation leaves 0x8E88 bytes at +0x10, short of the provider's 0x8E90, so the consumer retains its 0x100 prefix. Direct destructor qualification at `007950B0` preserves dispatch. The route lookup change at `00412970` cleared four failures in isolation but added four unresolved Weight3 sites. It needs a supplied definition.

## Pass 51

Commit `cbdc3e8` shares Mat44f::SetRows and the menu registry and uses the existing byte flag for vehicle visibility. MmDkPage contains a four-byte MenuPage prefix with the timeline manager still at +0xC4. All 418 focused and 3,505 full matches passed. Matched spans stayed at 302,814 bytes. The particle caller at `0051C6E0` added 46 verified bytes for 137,974 in 1,937 functions. All 105 units and 128 headers compiled with 45 warnings, no duplicates and 2,648 unresolved names. Confirmed ABI findings fell to 55. Quality and dashboard checks passed with the same 908 failed fields.

Gear `00402230` matched 101 bytes in the supplied WIP using a named high index and two direct reads. Its ESI convention needs a real caller and both globals lack providers. See `build/spike/00402230/pass50/report.md`. The profile getter trial added a signature conflict or two alias warnings. The isolated lane getter needs pool storage. Commentary needs GetName at `00730F50`. The connecting dialog needs compatible callback and tracker providers. For the selection dialog, argument 7 is an integer and argument 8 a string at the Orbit call. The UI declaration reverses those types. The downstream ASCII implementation is absent.

## Pass 52

Commit `fcfd30a` uses the existing trajectory Vec4 rows for the shared AI pose and raw sample. The pose occupies the first 0x40 bytes of a 0x50-byte keyframe. The raw sample offsets and all row offsets have compile-time checks. All 85 focused and 3,505 full matches passed. The constructor at `008F4540` added 19 verified bytes, reaching 137,993 across 1,938 functions. Matched spans stayed at 302,814 bytes. All 105 units and 129 headers compiled with 45 warnings, no duplicates and 2,647 unresolved names. Confirmed ABI findings stayed at 55. Quality and dashboard checks passed with the same 908 failed fields.

The bounds matrix experiment at `00BA13B0` needed nine additional default constructor calls with the supplied declarations. The alternative introduced five additional compiler sections, so neither entered the build.

## Pass 53

Commit `6d756c6` forwards the road list at `0076EF80` and shares the Shift level type between `007CBC60` and `007BAE30`. All 136 focused and 3,505 full matches passed. Matched spans stayed at 302,814 bytes. The Shift caller added 52 verified bytes for 138,045 in 1,939 functions. All 105 units and 129 headers compiled with 45 warnings, no duplicates and 2,645 unresolved names. ABI findings include 55 confirmed and 2,398 uncertain. Quality and dashboard checks passed with the same 908 failed relocation fields.

Scratch results remain outside those totals. The two leaderboard functions at `0072D350` and `0072D3D0` matched 224 bytes but require 14 unresolved sites including an online callback. Vehicle functions `008D2900` and `008D3650` matched 358 bytes and verified 15 relocations but added 16 net unresolved sites. Zoom at `007BAED0` matched 281 bytes but added five unresolved sites for two level constants and two methods. The load order at `006C0C80` still differs in five bytes.

## Pass 54

Commit `0b17ce0` shares the two supplied Shift camera argument types. Both calls from `007CCC90` through `007B9F30` to `007B9B30` now resolve and verify. The interface conflict is gone. Both existing ledger comparisons still report a four-byte wrapper versus void*. The provider uses the public Camera base recorded in ZapTransitionEnterL0.h. All 75 focused and 3,505 full matches passed. Coverage stayed at 302,814 masked bytes and 138,045 verified in 1,939 functions. All 105 units and 130 headers compiled with 45 warnings, zero duplicates and 2,644 unresolved names. ABI findings include 55 confirmed and 2,397 uncertain. Quality and dashboard checks passed with the same 908 failed fields.

Using a trivial copy on the first call changed 43 bytes. Passing a raw pointer to the final method changed 168. Isolated camera functions `007CAEC0` and `007C4110` matched 463 bytes but added 22 net unresolved sites. Paused camera `005AD9D0` matched 135 bytes but added eight sites and one ABI uncertainty. ATRD `0048DE70` remains five bytes off and the cutscene transform `00822420` four.

## Pass 55

Commit `8d78ce4` binds three one-shot sound calls, two color lookups and two loading-screen input calls. All 234 focused and 3,505 full matches passed. All 105 units and 130 headers compiled with 45 warnings, no duplicates and 2,642 unresolved names. Coverage stayed at 302,814 masked bytes and 138,045 verified in 1,939 functions. Quality and dashboard checks passed with 55 confirmed ABI findings and 908 failed fields. The stop callback at `0072F820` still needs a compatible declaration. The typed null callbacks do not establish the stop callback's signature.

Isolated matches held for ABI review include `00415EE0` (72 bytes, hidden result versus explicit output) and `0058A560` (133 bytes, handle and pool versus integer parameters). Nine explicit output trials at `00415EE0` measured 83 bytes. The 142-byte cancellation at `00416020` needs `0040F2A0`. Both spool functions at `00484D10` and `00481EE0` matched 359 bytes but added 27 unresolved sites. Moving agent shutdown changed the owning file of four unresolved references. Moving the traffic road lookup left a lane call unresolved at `007742F2`.

## Pass 56

Commit `202b0ac` binds the four AudioEmitter destruction calls to the existing cleanup body at `0084C3E0` and passes the existing handle to AppendBank. The ledger lists the same four callers as the exported graph and the objects. The original source name is unknown. AppendBank still has a one-word wrapper versus an integer in the ledger. RemoveStreamedBank retains its pointer signature.

All 94 focused and 3,505 full matches passed. The three emitter callers at `0084AA20`, `0084AAD0`, `0084AC20` and bank loader `0084BF30` added 514 verified bytes for 138,559 in 1,943 functions. Matched spans stayed at 302,814 bytes. All 105 units and 131 headers compiled with 45 warnings, no duplicates and 2,640 unresolved names. Quality and dashboard checks passed with 55 confirmed ABI findings and the same 908 failed fields.

## Pass 58

Commit `395df30` binds five FixedString68 vector calls to the existing helper bodies through explicit VC9 specializations. Callers `00506330`, `00506470`, `005066B0`, `005066F0` and `00506790` add 325 relocation-verified bytes for 138,884 in 1,948 functions. All 42 focused and 3,505 full matches passed with 302,814 masked bytes. The five helpers retain their existing ledger findings under their new names.

All 105 units and 131 headers compiled with 45 warnings and no duplicates. The link still lacks 2,640 names across 10,980 sites, four fewer sites than pass 56. The dashboard comparison showed no regressions. ABI findings remain at 55 confirmed and 2,394 uncertain, with 908 failed relocation fields.

Pass 57's thunk made `007D8490` appear as an unmatched target. The 198-byte `008F3A40` scratch match uses a hidden Vec4 result where the ledger records an explicit output pointer. Both remain outside the accepted build.

## Pass 60

Commit `3a8a7e4` integrates the supplied trajectory sample at `008F3A40`. Pass 59 matched the bytes with a Vec4 output pointer but added an ABI finding. Using the public Vec4f base for the output matches the ledger and verifies the call to `004158D0`. The function adds 198 bytes to both totals. All 92 focused and 3,506 full matches passed for 303,012 masked bytes and 139,082 verified bytes in 1,949 functions.

The calls to `00730F80` and `00731000` now resolve through CommentaryEventExtern. The caller `00731EB0` still needs GetName and the string comparison. GetField8A retains its existing return width uncertainty. All 105 units and 131 headers compiled with 45 warnings and no duplicates. The link still lacks 2,638 names across 10,978 sites. The dashboard reported no regressions. The 55 confirmed and 2,394 uncertain ABI findings and 908 failed relocation fields remain.

## Pass 61

Commit `b535e77` verifies seven additional calls. The particle, grid cell and route arrow heap callers at `00730A70`, `007730F0` and `007D61D0` add 425 verified bytes. The AI lookup, graphics copy and two profile calls still have other dependencies. All 267 focused and 3,506 full matches passed for 303,012 masked bytes and 139,507 verified in 1,952 functions. The link still lacks 2,638 names across 10,974 sites. All 105 units and 131 headers compiled with 45 warnings and no duplicates. No dashboard regressions or new failed fields appeared.

The profile caller at `00506630` pushes three pointers and reclaims 12 bytes. The graphics caller at `00BAE550` pushes six arguments including three iterator tags and reclaims 24 bytes. Both ledger comparisons remain uncertain. The ABI audit retains 55 confirmed and 2,394 uncertain findings. A separate profile name getter trial matched 168 functions but conflicted with the recorded const char pointer return. It stays outside the build.

## Pass 63

Commit `9593bbe` shares three HUD copy constructors. Placement construction in the online pools accounts for all 12 previously unresolved references. Six mapped calls now verify, adding 372 bytes from `006CF4D0`, `006CF560` and `006D2940`. The other six references are in emitted helpers without mapped image addresses. All 272 focused and 3,506 full matches passed for 303,012 masked bytes and 139,879 verified in 1,955 functions.

The viewport flags are a 128-word array and the pending reference count is unsigned. Zap levels one and four use the const declarations, and the selector had no use for the conflicting scalar declaration. Confirmed ABI conflicts dropped from 55 to 51, with 2,394 uncertain. All 105 units and 132 headers compiled with 45 warnings and no duplicates. The link still lacks 2,635 names across 10,962 sites. The dashboard found no regressions and all 908 failed relocation fields were unchanged.

Pass 62 matched the wide string specializations in isolation and in the full build. The ABI parser lacked basic_string, and the object signature check modeled two protected methods as public. The trial was held.

## Pass 65

Commit `462d335` binds six profile calls to five existing VC9 wide string members. The range constructor helper at `00506720` adds 98 verified bytes. Both the 42-function focused gate and the full gate passed. Totals are 303,012 masked bytes across 3,506 functions and 139,977 verified in 1,956. The 105 units and 132 headers compiled with 45 warnings and no duplicates. The link still lacks 2,635 names across 10,957 sites. No dashboard regressions or changes to the 908 failed relocation fields appeared.

The offline parsers now model the VC9 wide string template, including protected access for _Copy, _Chassign and _Grow. The control scan on pass 63 reproduced all UB results and ABI counts. The return type spelling at `00504E20` expanded from std::wstring to std::basic_string<wchar_t>. The integrated scan joins all 3,506 markers with 51 confirmed and 2,394 uncertain ABI findings. The tests include a deliberately incorrect public COFF signature.

## Pass 66

Commit `4a6b14f` binds the profile string erase call from `00506590` to `00506390` and the vector insert call from `00506BB0` to `00506AE0`. The VC9 overloads take const iterators. Both callers still have other dependencies. The link lacks 2,635 names across 10,949 sites, eight fewer sites than in pass 65.

All 42 focused and 3,506 full matches passed. Coverage remains 303,012 masked bytes and 139,977 verified bytes in 1,956 functions. All 105 units and 132 headers compiled with 45 warnings and no duplicates. The control scan reproduced the ABI and UB findings. The dashboard recorded no regressions and all 908 failed relocation fields were unchanged.

## Pass 67

Commit `43f8f54` shares the explosion, ambience and Zap shield service declarations between their implementations and the code that releases them. Both branches in each of `0048B0E0`, `00539FB0` and `00539750` now call the supplied destructor. These six calls verify, but all three callers still have a failed operator delete relocation. All 333 focused and 3,506 full matches passed with 303,012 masked bytes and 139,977 verified bytes in 1,956 functions.

All 105 units and 135 headers compiled with 45 warnings and no duplicates. The link still lacks 2,632 names across 10,936 sites. The ABI check retains 51 confirmed and 2,391 uncertain findings. The explosion calling convention and two service layout disagreements are resolved. The shared Zap shield declaration replaces three copies of the same unchecked layout, reducing low severity observations by two. All 908 failed fields were unchanged and the dashboard recorded no regressions.

The separate LevelChunkLoader trial stays outside the build. Its caller sets ECX but the body overwrites it before use. The recorded cdecl convention at `0048AF80` does not support changing the declaration to a member destructor.

## Pass 69

Commit `032fa57` corrects the vehicle formatter and PIP string copy result types, uses the CRT declaration of _stricmp and keeps just the forward declaration for the player vehicle manager pointer. Confirmed ABI conflicts dropped from 51 to 48 and uncertain findings from 2,391 to 2,389. The audio copy declaration still has a different return type. No UB findings changed.

All 179 focused and 3,506 full matches passed with 303,012 masked bytes and 139,977 verified bytes in 1,956 functions. All 105 units and 135 headers compiled with 45 warnings and no duplicates. The link still lacks 2,632 names across 10,936 sites. There were no dashboard regressions and all 908 failed fields were unchanged.

Pass 68 kept the five-byte forwarding method at `007D7430` out of line. The call at `007D6934` and jump at `007D7431` then verified. The remaining unresolved listener at `007D8490` moved from a landed address mismatch to an unmatched native dependency. The dashboard flagged this change, so the trial stays in scratch. The traffic reset at `00769220` still differs by 18 bytes with a compiler barrier and 19 when global optimization is disabled.

## Pass 70

The single-file matcher and diagnostic now search explicit include directories in command-line order before repository headers. Invalid directories stop the run. The two compiler listings in `build/spike/007D6930/pass70/` show why the order matters. Both builds matched the 37 bytes at `007D6930` after masking. Only the build with the explicit trial header called the forwarding method. The default batch gate retained all 3,506 matches and the pass 69 baselines still verified.

Two other conflicts remain. The inherited menu update slot at `00E1A5DC` needs the missing derived method at `006D3E20`. The call at `006D6CFF` already targets the correct base method. At `008F631F` the mapped comparison uses Lua equality with metamethod dispatch, while `00662334` uses raw equality. The build lacks a lua_equal provider. Neither extra declaration can be added without an unresolved reference. The evidence is in `build/spike/006D6CC0/pass69/` and `build/spike/006622F0/pass69/`.

## Pass 71

Commit `bf89925` integrates the supplied PlayerAnalysisChannel decay step at `007F50A0`. Initializing the result to zero and using a separate local in the lower branch kept the constants in the correct registers. Both constant references at `007F50B8` and `007F50FD` verified. The 153 bytes bring the total to 303,165 masked bytes across 3,507 functions and 140,130 verified bytes across 1,957 functions.

The focused gate passed all 45 functions. All 105 units and 135 headers compiled with 45 warnings and no duplicates. There were no dashboard regressions or changes to the 908 failed fields, ABI findings or UB findings. The link still lacks 2,632 names across 10,936 sites. The garage parameter block at `006C1E50` remains 14 bytes off. The range check at `007F2EB0` ends with ret 8, which conflicts with the recorded cdecl convention.

## Pass 74

Commit `28c1929` resolves five calls. The recovery handler at `004A2B00` uses the supplied NetworkEvent type and three stack slots. The four broadcasts now resolve to `004A3690`. The selection call at `00732315` resolves to `00730D90`. The shared bank models the manager's event view as a nonvirtual base at offset zero. This is a layout choice, and the original class relationship is unknown. Both GetName references remain external. The engine references in recovery and the CRT comparison in selection remain unproven.

The focused gate passed 236 functions and the full gate passed 3,507. Coverage remains 303,165 masked bytes and 140,130 verified bytes in 1,957 functions. All 105 units and 137 headers compiled with 45 warnings and no duplicates. The link still lacks 2,630 names across 10,931 sites. ABI findings fell to 47 confirmed and 2,385 uncertain. The UB audit retained four high findings and fell to 313 medium and 1,113 low. The three Orbit pointer operations retain their prior verdicts. No dashboard regressions appeared and all 908 failed fields were unchanged.

The pass 72 audio, control loader, empty string and platform ID declarations matched all bytes but introduced four unresolved references in new translation units. They remain in scratch. The particle normalization at `005163F0` still differs by 16 bytes, the keyframe search at `008206E0` by 37, and the trajectory truncation at `008F3000` by 37.

## Pass 75

Commit `d4da22c` makes Clang's anonymous type locations relative to the checkout in cast diagnostics. Two scans of the pass 74 inputs in different directories produced byte-identical JSON. Only the path in the existing alias observation at `007712B0` changed. The rule, severity, source location and expression stayed intact.

## Pass 76

Commit `aaa4e28` replaces the union and casts in `008F8BB0` with the supplied vector constructor and an ordinary copy. The 41 focused matches and 3,507 full matches passed. The strict UB audit passed for both source trees with zero critical or high findings, 311 medium and 1,113 low. ABI findings and all 908 failed relocation fields stayed unchanged.

All 105 units and 137 headers compiled with 45 warnings and no duplicates. The link still lacks 2,630 names across 10,931 sites. Coverage remains 303,165 masked bytes and 140,130 verified bytes in 1,957 functions. There were no dashboard regressions.

## Passes 77 and 78

Commit `269a0a9` removes five medium findings from the prop bounds transform, AI normalization and both replay free lists. At `00593B70`, naming either the product or its reference added a four-byte LEA. Binding the const reference in the call retained the original code. The normalization at `004154A0` matched 171 bytes with a size-checked copy. Field assignment produced 179 bytes and the all-AIVec4 version produced 138.

All 126 focused and 3,507 tracked matches passed. Both strict UB reports agree at zero critical or high findings, 306 medium and 1,113 low. All 105 units and 137 headers compiled with 45 warnings and no duplicates. The link still lacks 2,630 names across 10,931 sites. Coverage remains 303,165 masked bytes and 140,130 verified bytes in 1,957 functions. ABI findings and 908 failed relocation fields stayed unchanged. The dashboard recorded no regressions.

## Passes 79 and 80

Pass 79 changed the return type of ResolveHolderPtrInline. All matched code stayed exact, but the new decorated helper name created an unresolved g_ResourceManager site at +0x29. Pass 80 preserved the helper signature and read the tagged pointer representation with memcpy. Commit `5fa0682` also makes the release queue use the slot holder type. Replay nodes now store the pair as a member and check its offset and size. Placement construction at `0074B120` added two calls and expanded the function from 73 to 122 bytes. The existing guarded assignment retained 73.

All 105 focused functions and 3,507 tracked functions matched. The strict reports agreed at zero critical or high findings, 299 medium and 1,113 low. All 105 units and 137 headers compiled with 45 warnings and no duplicates. ABI findings stayed unchanged. The link still lacks 2,630 names across 10,931 sites. Coverage stayed at 303,165 masked bytes and 140,130 verified bytes in 1,957 functions. All 908 failed relocation fields stayed unchanged and the dashboard showed no regressions.

## Passes 81 to 83

Commit `98a2dea` replaces five aliasing operations in the profile input lookup, barrier direction copy and player XZ projection. The zero-argument profile helper in pass 81 emitted three unresolved references in its own COMDAT. In pass 82, the member getter conflicted with the static declaration in FlowStatesTail.h. The accepted helper takes a const volatile Engine pointer. The old service template's two g_Engine references and one Engine_GetSingleton call disappeared. No tracked relocation changed.

The focused gate passed 132 functions across five units. All 3,507 matches passed. Both strict UB reports recorded zero critical or high findings, 294 medium and 1,113 low. All 105 units and 137 headers compiled with 45 warnings and no duplicates. The link still lacks 2,630 names across 10,928 sites. Coverage stayed at 303,165 masked bytes and 140,130 verified bytes in 1,957 functions. ABI findings and the 908 failed relocation fields remained unchanged. No dashboard regressions appeared.

## Passes 84 and 85

Commit `d46f4b3` uses typed link bases for AI, traffic and Zap list sentinels. The two Zap headers now share a single FixedList definition. A size assertion in pass 84 caused VC9 to instantiate the traffic list while TrafficSlot was still declared class. Despite the matching bytes, the symbol differed from the recorded struct decoration. Pass 85 changed the forward declaration to struct, restored the original symbol and removed two C4099 diagnostic occurrences. The accepted matches file is unchanged.

All 133 focused functions and 3,507 tracked functions matched. Both strict reports recorded zero critical or high findings, 289 medium and 1,113 low. All 105 units and 139 headers compiled with 43 warnings and no duplicates. The link still lacks 2,630 names across 10,928 sites. ABI findings and all 908 failed relocation fields stayed unchanged. Coverage remained 303,165 masked bytes and 140,130 verified bytes in 1,957 functions. No dashboard regressions appeared.

## Passes 86 to 88

Commit `4b21a2d` aligns nine class and struct forward declarations with their definitions. The PIP destructor now uses the same movie player access as the readiness check. The unused wrapper had two references to the engine singleton slot. The leaderboard and UI changes remove two sentinel casts. The road junction copy at `00766130` matched, but its allocator return type conflicted with MinimapMspace.h in pass 86. Pass 87 introduced two unresolved references in the renamed movie player wrapper. Both trials remain in scratch.

All 279 focused functions and 3,507 tracked functions matched. The strict reports recorded zero critical or high findings, 287 medium and 1,113 low. All 105 units and 139 headers compiled with 25 warnings and no duplicates. The link still lacks 2,630 names across 10,926 sites. ABI findings and all 908 failed relocation fields stayed unchanged. Coverage remained 303,165 masked bytes and 140,130 verified bytes in 1,957 functions. No dashboard regressions appeared.

## Passes 89 to 94

Commit `7986927` fixes postfix increment in the road sort and specializes the eight-endpoint list. Pass 90 exposed an unchecked layout. Pass 91 verifies the 0x134 size, nodes at 0x0C and sentinel at 0x12C. The mood copies now use one typed storage object. The five transfers preserve both 153 and 160 byte functions. The memcpy trial matched but left self-assignment concerns. The memmove trial added four calls per function.

All 144 focused and 3,507 tracked functions matched. All 105 units and 139 headers compiled with 17 warnings and zero duplicates. Both strict reports found zero critical or high findings, 285 medium and 1,113 low. ABI findings stayed at 47 confirmed, 29 safe and 2,385 uncertain. The link still lacks 2,630 names across 10,926 sites. All 908 failed fields and the dashboard comparison stayed unchanged. Coverage remains 303,165 masked bytes and 140,130 verified bytes in 1,957 functions.

### Held partition measurement

The separate pass 89 annotation at `007734C0` matched 672 bytes and verified both calls at `007734EA` and `00773BB8`. The 669 reachable bytes plus a three-byte internal gap end at `00773760` with no trailing padding. The dsf-build refresh reproduced all 160 earlier rows. VC9 algorithm lines 3181-3184 and 3248-3249 use an iterator pair return. The listing shows a hidden result pointer and three arguments. The C ledger records an explicit output and different parameter types, adding one uncertain signature. The new boundary snapshot also needs an independent index or a reviewed pin for offline reproduction. Keep the annotation and proof in scratch. Neither the partition nor its 257-byte caller adds verified coverage here.

## Pass 95

The relocation verifier now uploads shared headers once per live batch. Each translation unit keeps a private compiler directory with its own source and adjacent headers. The response must have one nonempty object and listing per source in order. A dropped SSH connection retries the same packed input. Compiler failures stop the batch. Offline replay still checks original file hashes and function spans.

With four workers on the same 105 units at `7986927`, the old capture took 52.95 seconds and the final batch took 10.46 seconds. Both used `--jobs 4 --json --save-artifacts` with separate fresh directories. Raw captures remain private under `build/spike/integration95/{before,final}`. All object bytes and listing bytes agreed after ignoring only the COFF timestamp and random directory name in this comparison. No normalization runs in the verifier. Both live and both replay reports were byte-identical, SHA-256 `67c7c2bd92fbfe047475ab603820ee2b2a9ad0515b26a6f48e3736ff37ea169d`. All 92 relocation tests passed with live fixtures enabled. The full build reproduced pass 94 with no ABI, UB, site, coverage or dashboard changes.

## Pass 98

Commit `ca0f8a9` bounds the AI target copy, initializes the minimap grid as one array and makes the two profile headers agree on the default STL exception setting. All 160 focused and 3,507 tracked functions matched. All 105 units and 139 headers compiled with 10 warnings and zero duplicates. The two C4530 and five C4996 diagnostics cleared without warning suppression. Both strict reports retained zero critical or high findings and 285 medium findings. Low findings fell to 1,111. ABI findings stayed at 47 confirmed, 29 safe and 2,385 uncertain.

The link still lacks 2,630 names across the same 10,926 sites. All 908 failed fields and the dashboard comparison stayed unchanged. Coverage remains 303,165 masked bytes and 140,130 verified bytes in 1,957 functions.

The independent export in `build/spike/007734C0/pass97/` validated all 161 boundaries in the pass 89 trial. The source signature disagreement at `007734C0` still blocks that annotation.

## Offline suite scheduling

The PowerShell wrapper keeps setup, schema checks and both C programs serial. It then runs at most two independent Python suites at a time in fresh interpreters. Use `-PythonJobs 1` for serialized debugging. Live relocation testing forces serial suite scheduling. Results print in their original order. Failure stops further scheduling once observed, waits for active processes and reports the earliest failed script in suite order.

The scratch benchmark in `build/spike/00000095/pass97/` measured 106.35 seconds with one worker and 59.30 and 54.14 seconds with two. The benchmark excluded Git history and setup. Synthetic checks covered failure order, output order and the worker bound. The canonical run after `ca0f8a9` took 69.67 seconds including setup and real Git history. All 70 suite counts matched the earlier full run. There were 915 passes, nine skipped tests and one skipped class.

## Passes 99 to 104

Commit `67e8d1d` shares the two resource dispatchers and the cutscene lookup. Four resource calls, four lookups, three 120 Hz reads, one Zap deadzone read and one Lua signature reference now verify. Five functions at `0048DC20`, `007BA370`, `007CE500`, `007CE570` and `00824710` added 438 verified bytes. All 678 focused and 3,507 tracked matches passed. Masked spans stayed at 303,165 bytes. Verified spans reached 140,568 bytes in 1,962 functions. The dashboard found no regressions. All 908 failed fields remained unchanged.

All 105 units and 140 headers compiled with nine warnings and no duplicates. The link still lacks 2,621 names across 10,903 sites. All 23 removed unresolved sites were checked against their original owners and offsets. No unresolved site was added. The dialog units now share one zero-valued 16-bit object. Its ten uses resolve by name, but the original address identity remains unproven. The previous safe extern-only ABI observation disappears with the definition.

The registry retains 19 homogeneous wrapper slots and one listener. The two existing ledger uncertainties at `0048B8C0` and `0048D9D0` now name the shared receiver. The same FixedArray parameter disagreement is reported against its shared header. The class hierarchy is a source model. ANOD insertion relies on recorded field and factory evidence. Existing wrapper interface differences across units remain. ABI totals are 47 confirmed, 28 safe and 2,385 uncertain. The strict UB reports agree on zero critical or high findings, 274 medium and 1,109 low.

The initial scene helper created an unresolved InsertOut reference at a different offset. Moving the lookup into its one caller fixed that issue. Pass 103 replaced the two alternative link views with a common live prefix and started the output iterator lifetime explicitly. The physical pointer checks retained their original classifications after review. The physics destructor trial at `00582B40` would have bound the same virtual callback to both `00582FA0` and `00C6E1B0`. That trial stayed in scratch.

## Passes 105 to 109

Commit `65d5342` cleared 22 medium and six low findings. The 612 focused checks covered 53,598 bytes in 15 units. All 3,507 tracked functions matched at 303,165 bytes. Relocation coverage remains 140,568 bytes in 1,962 functions. All 908 failed fields and all 10,903 unresolved sites retained their identities and offsets. The link still lacks 2,621 names. All 105 units and 140 headers compile with nine warnings and no duplicate symbols. ABI counts remain 47 confirmed, 28 safe and 2,385 uncertain. No dashboard regressions were observed.

Pool sentinels contain links only. Live slots supply payloads after a sentinel check. AttachedPropList no longer exposes the unused inherited Contains or the old base conversion. The independent x86 checks measured the minimap, replay, attached prop and online listener offsets. The billboard and watch layouts passed the separate 22-predicate check. Size assertions cover non-standard-layout lists without relying on nonportable offsetof in the headers. Clang reported two fewer always-true comparisons and no added diagnostics. VC9 still emitted the traffic copy checks. The supplied cutscene units match, although no separate GetKeyTime body was emitted.

The online capacity and frame arena trials would remove operations from the pinned pointer review. They remain outside this change. The separate weight map specialization needs a consistent declaration in the other vehicle unit. Serialized speech construction without initialization did not establish safe reads of the original fields. Copying the serialized fields separately changed the generated code.

## Passes 110 and 111

Commit `968d6cc` removed 24 always-true member address checks and one output pointer cast. The autogeneration of placement checks was confirmed with VC9 on dsf-build. The 273 focused matches cover 25,077 bytes. All 3,507 tracked functions still match at 303,165 bytes. The existing anonymous entry alias at `007712B0` moved eight lines. Its source is identical. The two strict reports agree on 227 medium and 1,103 low findings with zero high or critical findings. No ABI changes, site changes or dashboard regressions were observed.

All 105 units and 140 headers still compile with nine warnings and no duplicates. The link still lacks 2,621 names across 10,903 sites. Verified coverage is unchanged at 140,568 bytes in 1,962 functions. The packed online callback alternatives both lost the unregister call and remain in scratch.

## Passes 112 to 115

Commit `8b31bd1` verified the call at `0058060D` to the existing getter at `005018B0`. Its caller `005805F0` adds 85 verified bytes. The world view inherits the supplied manager declaration and has no extra fields. This models the observed layout and preserves both external names for the global at `01209E98`. The relationship between the two original types is unknown. Both views now have the measured 352-byte size. The same global remains a confirmed ABI conflict because the type names differ. Other profile units retain separate declarations. The getter now returns the opaque buffer recorded in the ledger. The caller uses 28-byte entries as documented by `00501730`. The raw binding records still use a 12-byte stride.

All 312 focused checks covering 28,652 bytes and all 3,507 tracked checks passed. Matched spans remain 303,165 bytes. Verified spans reached 140,653 bytes in 1,963 functions. All 908 failed relocation fields remained unchanged. There were no new unresolved references or dashboard regressions. All 105 units and 141 headers compiled with nine warnings and no duplicates. The link still lacks 2,620 names across 10,902 sites. ABI totals are 47 confirmed, 28 safe and 2,384 uncertain. The two strict UB reports agree on 226 medium and 1,095 low findings with no high or critical findings.

The first replay reset helper emitted an extra unresolved memset in a separate COMDAT. A local pointer inside Clear preserves the conditional reset without adding that reference. The new hash indexes group each bucket array with its following pointer. The garage copy groups 20 vehicle IDs and their count. The two original insertion bounds findings remain at `006C5740` and `006C7B40` with the same capacity. No extra capacity checks were inferred.

## Passes 116 to 121

Commit `e5fe487` grouped the confirmed fields and shared one 72-byte LaggedFibRng declaration across seven headers. The playlist uses Random at `00866260` with its existing unsigned result. The ledger calls the result signed. NextUInt32 is a separate call at `008662E0`. Neither method has a supplied implementation. The party view ends after the privacy field. The geometry view ends after the index buffer. Neither prefix establishes the full object size.

All 694 focused checks covering 62,468 bytes and 3,507 tracked checks passed. All 105 units and 142 headers compiled with nine warnings and zero duplicates. VC9 also emitted two inline constructors for the commentary flags and trajectory samples. Both sections have zero relocations. No tracked call depends on either helper. The 969 resolved names and 2,620 unresolved names at 10,902 sites are unchanged. The link still fails. All 908 failed relocation fields are unchanged. Verified coverage remains 140,653 bytes in 1,963 functions out of 303,165 matched bytes. There were no dashboard regressions.

ABI counts are 47 confirmed, 28 safe and 2,380 uncertain. The shared generator removed one alignment conflict. The two ID views and the counted sample buffer removed three field conflicts. Both strict UB reports agree on 212 medium and 1,087 low findings with zero high or critical findings. Independent x86 layout checks covered the commentary fields, runtime prop links and generator state. Clang emitted no new warnings.

The two independent ABI runs measured 16.98 seconds in sequence and 8.66 seconds in parallel at `4d5133c`. All four reports agreed. The final parallel runs took 8.31 seconds before the field comparison. Pass 116 explicit output trials still missed the original code generation. The partition and hash helper candidates remain outside the build.

## Passes 120, 122 and 123

Commit `8492019` removed eight alignment disagreements and one field conflict. The two wheel arrays use one index. Three forwarding sites still lack bounds proof. The input slot keeps the supplied non-const IsPressed receiver despite a const ledger signature. The two lane views remain distinct. The release routine still calls an unresolved LevelChunkLoader destructor. The direct cdecl experiment in pass 124 lost two ECX loads at `00791810` and produced 110 of 114 bytes. Both reloads were identified by the mismatch diagnostic.

All 644 focused checks covering 54,529 bytes and all 3,507 tracked checks passed. Matched spans cover 303,165 bytes. Verified spans cover 140,653 bytes in 1,963 functions. All 908 failed relocation fields are unchanged. All 150 headers and 105 units compiled with nine warnings, 969 resolved names and zero duplicates. The link still lacks 2,620 names across 10,902 sites. No new unresolved sites or dashboard regressions appeared.

ABI totals are 47 confirmed, 28 safe and 2,371 uncertain. Both strict UB reports agree on 211 medium and 1,081 low findings with zero high or critical findings. The two reviewed ATRD pointer operations moved together and keep the original verdicts. Sharing the resource interfaces exposes two more existing force-inline declarations to the audio bridge. The COFF definition count is unchanged.

## Passes 125 and 127

Commit `99cb7fb` consolidated TrafficEvent, TrafficFelony, SpeechManager and MoodManager declarations. The original speech query returns a C++ bool. The ledger describes a byte. The caller tests AL. The mood name types retain their distinct copy behavior. Traffic event virtual methods outside the supplied declarations remain unknown. The map at +0xE0 still extends four bytes past the recorded field. The source moves account for six ABI findings and four UB findings that retained the same evidence.

All 264 focused matches covering 23,084 bytes and all 3,507 tracked matches passed. All 153 headers and 105 units compiled with nine warnings, 969 resolved names and zero duplicates. The link still lacks 2,620 names across 10,902 sites. Matched spans remain 303,165 bytes and verified coverage remains 140,653 bytes in 1,963 functions. All 908 failed relocation fields were unchanged and no dashboard regressions appeared. Both ABI scans reported 47 confirmed, 28 safe and 2,367 uncertain. Both strict UB reports agreed on 211 medium and 1,070 low findings with zero critical or high findings.

The separate prop provider inclusion repeated two Clang warnings from the registry's offset checks. The lighting hierarchy trial changed an unannotated getter's decorated name even though its observed callers did not use that symbol. Both trials remain in scratch.

## Passes 126, 128 and 130

Commit `36f66dc` consolidated AI driving and vehicle state, animation entry, particle render, road spline, traffic pool and party declarations. The two low-level AI managers and the Zap event dispatcher start with verified vtable pointers. The dispatcher owner follows at +4. Separate Zap method lists preserve the different level tags. AIManager still has multiple partial views, but both 467,108-byte views now agree on four-byte alignment.

Pass 128 introduced a new Clang warning in two callers by checking the nonstandard Orphanage type with offsetof. Pass 130 kept the pre-existing checks and verified the normal preset at +0x650 and the crowded preset at +0x57C in a separate layout probe. The same probe confirmed the pool at +0x56CDDC with the active sentinel at pool +0x5D43C. The node stride discrepancy of 0x2FC versus 0x300 remains open. No vehicle array layout was inferred. The animation format's on-disk alignment, the full party manager extent and the ASRD release slot remain unproven.

All 601 focused functions covering 53,255 bytes and all 3,507 tracked functions matched. All 160 headers and 105 units compiled with nine warnings, zero duplicates and 969 resolved names. The link still lacks 2,620 names across 10,902 sites. All 908 failed fields were unchanged. The dashboard showed no regressions and retained 303,165 masked bytes and 140,653 verified bytes in 1,963 functions. The paired ABI checks agreed on 47 confirmed, 28 safe and 2,356 uncertain findings. Strict UB checks agreed on 211 medium and 1,063 low findings with zero high or critical findings.

## Passes 129, 131 and 132

Commit `cfd7a94` shared the 0x4CF8 profile record, 0x88 prop spawn record, 0x88 quad batcher and Zap level table. Two independent copies use all 34 words of the spawn record. Replay uses all four bytes at +0x78. The model UID at +0xA0 supplies natural alignment for both physics fragments. Keep the two VehiclePtr wrappers separate. Combining them changed tracked bytes. The signed profile version and input device retain their supplied declarations despite a database discrepancy.

The movie, viewport and both PIP batchers retain their offsets. A separate probe confirmed the five enclosing layouts, including the viewport array in the minimap manager. The short PIP declaration in audio remains unresolved. The full view now has eight-byte alignment. Only the duplicate fragment pool declaration disappeared from the iterator comparison. Two relocated Zap findings in pass 131 were addressed with checks against documented fields. The transition caller still uses a different level parameter type. Request creation still has conflicting flags and result declarations, and binding the request submission would add a ReleaseRequest site.

All 628 focused checks across 58,102 bytes and all 3,507 tracked checks passed. All 164 headers and 105 translation units compiled with nine warnings, zero duplicates and 969 resolved names. The link still lacks 2,620 names across the same 10,902 sites. The 908 failed fields did not change. The dashboard retained 303,165 masked bytes and 140,653 verified bytes in 1,963 functions with no regressions. Both ABI checks reported 47 confirmed, 28 safe and 2,348 uncertain. Both strict UB checks reported 211 medium and 1,045 low findings, with no high or critical findings.

## Passes 133 and 134

Commit `50c98bb` moved the existing migration setter and component attachment definitions to the unit with the verified virtual declarations. Four virtual references now resolve to definitions in the same unit. Attachment at 00E2D31C and 00E2D4B4 newly verifies. Migration at 00E2D304 and 00E2D49C previously relied on the function database. The SNV override remains separate. Competing table lengths still preclude a claim about final linker selection. The AI route receiver, Zap callback manager, input action map, actor prefix and HUD list layout were checked in the same run. The HUD probes confirmed the texture UID at +0xD38 and lists at +0xD40, +0xE94 and +0x1470 in both consumers. The existing update slot and callback parameter discrepancies remain.

The separate Lua trial removed duplicate base tables, including 14 observations of existing fields. The surviving Atlas metadata slot still selected 006784C0 where the original table points to purecall. That change remains in scratch. The ballistic fragment trial exposed more typed members in a partially initialized copy and remains on hold.

All 748 focused functions across 67,803 bytes and all 3,507 tracked functions matched. All 166 headers and 105 units compiled with nine warnings, zero duplicates and 969 resolved names. Two fewer names and four fewer sites remain unresolved. The link still lacks 2,618 names across 10,898 sites. The 908 failed relocation fields were identical. The dashboard showed no regressions and retains 303,165 masked bytes and 140,653 verified bytes in 1,963 functions. The paired ABI reports agreed on 47 confirmed, 28 safe and 2,342 uncertain. Both strict UB reports found 210 medium and 1,038 low issues, with no critical or high findings.

After the full scratch match wrote its progress records, the independent compile diagnostic, relocation, ABI, UB and registry checks ran concurrently. They completed in 12.94 seconds in pass 133 and 10.81 seconds in pass 134. Pairing the compiler snapshot with the relocation audit still ran after both completed.

## Pass 136

Commit `03035c0` moved the supplied SNO position getter into the unit with its virtual declaration. The SNO table reference at +0x28 now resolves. The only relocation in the getter at 007A2F48 still targets 00DD6414. Moving UnpackUpdate would transfer two unresolved calls to another unit, so the reader stays in place. The position return still differs from the registry's explicit buffer form. The shared PIPManager, InputControlSetManager and PropProvider layouts cleared three alignment findings.

The 520 focused functions matched across 46,448 bytes. All 3,507 tracked matches passed. The compiler accepted 171 headers and 105 units with nine warnings and zero duplicates. The link still lacks 2,617 names across 10,897 sites, one fewer name and one fewer site. All 908 failed fields were unchanged. Dashboard coverage stayed at 303,165 masked bytes and 140,653 verified bytes in 1,963 functions, without regressions. The ABI reports agreed on 47 confirmed, 28 safe and 2,339 uncertain. Both UB runs retained 210 medium and 1,038 low findings.
