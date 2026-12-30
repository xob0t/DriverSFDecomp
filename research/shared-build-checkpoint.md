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

## Passes 138 through 141

Commit `7468adc` shares the existing visual controller, movie, active profile and world fragment declarations. The grid at vehicle manager +0x18 ends at +0x6DC0. Four bytes at grid +0x4CA4 remain unidentified. The movement controller now extends to the visual controller at player +0x454. Player settings span +0xB58 through +0xED7. The profile device field keeps its existing signed C++ type. Its signedness is still unproven.

Pass 138 failed standalone compilation of the visual header. In pass 139 a struct forward declaration produced four C4099 warnings because two callers already use class. VC9 decorates those tags differently. Pass 140 declared the reference type only when missing, retaining all caller names. Non-standard-layout offsets remain checked by VC9. Independent x86 tests check the movie, profile and Zap records under Clang. Pass 141 made the camera movement size and two field checks visible to the layout audit. Seven existing steering markers moved into three headers. All 2,054 physical markers retained their kind and text. Reviewing the changes to the include graph accounted for 16 updated registry rows and 22 more uses across units.

All 679 focused matches across 60,960 bytes and all 3,507 tracked matches passed. All 176 headers and 105 units compiled with nine warnings and zero duplicates. All 13,978 relocation sites, including 908 failures, stayed unchanged. The link still lacks 2,617 names across 10,897 sites. The dashboard reports no regressions and retains 303,165 masked and 140,653 verified bytes. ABI findings are 47 confirmed, 28 safe and 2,331 uncertain. Both UB reports agreed on 206 medium and 1,019 low findings.

## Pass 143

Commit `dc73fda` integrates the shared TextureSlot, ProjectedQuadPool and SoundAudioStateService declarations and the typed online listener. Five registry rows now reference the relocated steering markers. All 2,054 physical markers retain their text and kind. The GetKeyPayload +8 pointer review follows the same expression to its new line with the debt verdict intact.

dsf-build VC9 matched 369/369 focused functions (34,422 bytes) and all 3,507 tracked functions (303,165 masked bytes). All 179 standalone headers and 105 translation units compiled with nine existing warnings and no duplicate definitions. The 13,978 relocation fields include 908 failures. The link still fails on 2,617 unresolved names across 10,897 sites. Verified coverage remains 1,963 functions and 140,653 bytes. ABI totals are 47 confirmed, 28 safe and 2,327 uncertain with unchanged stack checks. The paired dashboard comparison recorded no regressions. The scoring movie and voice service trials remain separate pending stronger symbol and identity evidence.

## Pass 146

Commit `91b6de5` shares NetBitStream, AIRoute, LaneTrackDataService and VehicleTrajectoryBuffer. The existing route extent does not prove its allocation size. The first combined trial (145) matched all bytes but introduced C4530 for the standalone bitset header and two Clang diagnostics. Pass 146 applies the same guarded exception setting as the consumers and checks GameVehicle +0x550 and +0x578 in both VC9 and the x86 parser. Four registry rows track the moved declarations, the qualified inline definition and the additional guarded setting.

dsf-build matched 388/388 focused functions (35,097 bytes) and 3,507/3,507 overall (303,165 masked bytes). All 183 headers and 105 translation units compiled with nine existing warnings and zero duplicate symbols. The paired comparison found identical relocation fields (13,978 including 908 failed) and unresolved sites (10,897 for 2,617 names). Linking still fails. Verified coverage remains 1,963 functions and 140,653 bytes. Four uncertain ABI findings cleared, leaving 47 confirmed, 28 safe and 2,323 uncertain with unchanged stack checks. No dashboard regressions.

## Pass 149

Commit `c70de0f` shares WwiseMotionManager, VehicleProvider, ShiftSceneTracking, GameplayTracking and the Lua and minimap MspaceTable. Orbit stays separate because the bool argument trial changed 22 bytes at 0x004A3B40. Pass 148 exposed new GameplayTracking offset diagnostics. VC9 verifies the offsets in pass 149 and the offline Clang test checks all four x86 views. The QPC seed remains at +0x2320 with 8-byte alignment. The other changed alignment report location is the same anonymous union on its new line. Three steering declarations moved, with ten registry rows and two pointer locations reviewed.

All 763 focused functions matched (60,817 bytes), as did all 3,507 tracked functions (303,165 masked bytes). dsf-build compiled 188 standalone headers and 105 translation units with nine existing warnings and no duplicates. ABI totals are 47 confirmed, 28 safe and 2,318 uncertain. All 60 stack checks, 13,978 relocation fields and 10,897 unresolved sites were unchanged. The 908 failed fields and link failure on 2,617 names remain. Verified coverage is unchanged at 1,963 functions and 140,653 bytes. No dashboard regressions.

## Pass 152

Commit `954ceec` consolidates CameraController, CameraSceneManager, CutsceneDirector, the compatible GameSoundManager and SNVMgr callers and the existing scene pointer argument. The scene disable signatures, SNVMgr provider and Zap transition handles remain separate. The camera trial in 150 exposed non-standard-layout offset warnings in the cutscene header. Pass 152 keeps the VC9 offsets and independently checks both maps and the director in three x86 consumers. The tests also verify the controller and camera scene in five consumers each. Eight registry rows and two pointer reviews changed without altering the 2,055 physical marker texts or kinds.

dsf-build matched all 588 focused functions (56,284 bytes) and 3,507 tracked functions (303,165 masked bytes). All 194 headers and 105 translation units compiled with nine existing warnings and no duplicates. The ABI audit reports 47 confirmed, 28 safe and 2,314 uncertain with unchanged stack and alignment results. All 13,978 relocation fields including 908 failures and all 10,897 unresolved sites are unchanged. The link still fails on 2,617 unresolved names. Verified coverage stays at 1,963 functions and 140,653 bytes with no dashboard regressions.

## Pass 154

Commit `de99eb0` shares the compatible BillProvider, AnodProvider, ChunkReader, AudioEmitter and network dialog views. The first combined trial (153) exposed new Clang diagnostics in the tracker and film UI. Callback list consolidation remains separate. SkyDome keeps its own placement operators and other registry consumers still get the standard declarations. The narrow include guard avoids the previous CRT reference. The four dialogs calls select the original callback overload with a typed null. Orbit uses the explicit template argument. The bridge PostEventSimple conflict and alternate reader signatures remain open.

All 603 focused functions matched (51,436 bytes) and all 3,507 tracked functions matched (303,165 masked bytes). dsf-build compiled 201 headers and 105 units with nine existing warnings and no duplicate definitions. Six inline declarations moved, five registry rows and two pointer reviews changed. ABI counts are 47 confirmed, 28 safe and 2,312 uncertain. Stack and alignment results are unchanged. No dashboard regressions. All 13,978 relocation records including 908 failures and 10,897 unresolved sites for 2,617 names are unchanged. Linking still fails. Verified coverage remains 1,963 functions and 140,653 bytes.

## Pass 155

Commit `03fb867` shares compatible camera, route, autopilot, traffic, shader and fragment declarations. It removes an unused civilian traffic declaration. The network and movie track uses the 0x16C stride and the road track uses 0x7FC. The ABI audit no longer flags the tracks after removing the one-byte placeholder and exposing both WrapDistance overloads. The different strides and call signatures remain deliberate. The Lua traffic spooler, cockpit and sky fragment views and two 16-byte shader views stay separate.

dsf-build verified 1,040/1,040 focused functions across 33 units (93,536 bytes) and all 3,507 tracked functions (303,165 masked bytes). All 209 standalone headers and 105 units compiled with nine existing warnings and no duplicates. The two identical renderer unions became one physical marker, leaving 2,054 markers and 19 reviewed registry updates. ABI counts are 47 confirmed, 28 safe and 2,300 uncertain. Stack checks are unchanged. The extra alignment observation was the duplicate shader union. All 13,978 relocation fields including 908 failures and all 10,897 unresolved sites for 2,617 names remain unchanged. The link still fails. No dashboard regression or verified coverage change (1,963 functions and 140,653 bytes).

## Pass 157

Commit `9beca44` shares the world sector pool across four consumers, the scoring and asynchronous grid layout, and the compatible prop proxy pairs. The separate OrphanageAssist handler and the existing scene disable signatures remain unchanged. Pass 156 introduced offset diagnostics. In 157 VC9 verifies the full expressions and x86 tests check the components, including both list sentinels and the grid at +0xA0. Clang parses are reused within each test. Seven registry entries and the Hinf pointer review follow the same bodies. The extra physical marker is the declaration for the existing forced inline GetLocalMat definition.

All 412 focused functions matched (38,963 bytes). All 3,507 tracked functions matched (303,165 masked bytes). dsf-build compiled 214 headers and 105 units with nine existing warnings and no duplicates. ABI counts are 47 confirmed, 28 safe and 2,296 uncertain, with unchanged alignment and stack checks. The 13,978 relocation fields, 908 failures and 10,897 unresolved sites are unchanged. Linking still fails on 2,617 names. No dashboard regressions. Verified coverage remains 1,963 functions and 140,653 bytes.

## Pass 158

Commit `a664e05` shares the network callback tracker and the HUD and film tracker within their respective pairs. Their original flat storage, construction order and different destructor declarations remain separate. The derived node experiment in pass 153 introduced layout diagnostics. The two UnregisterHandle overloads remain distinct. The world sector and sky consumers use the same eight-byte animated prop handle. VC9 and x86 layout tests check both manager consumers. Seven markers moved intact, four registry entries changed, and the Orbit header review moved one line with no change to the pointer expressions.

All 419 focused functions matched across nine units (38,605 bytes), as did all 3,507 tracked functions (303,165 masked bytes). dsf-build compiled 218 headers and 105 units with nine existing warnings and no duplicate symbols. ABI counts are 47 confirmed, 28 safe and 2,293 uncertain. Alignment and stack checks are unchanged. All 13,978 relocation fields including 908 failures and 10,897 unresolved sites for 2,617 names are unchanged. The link still fails. No dashboard regressions. Verified coverage remains 1,963 functions and 140,653 bytes.

## Pass 160

Commit `ddfb7e7` shares the FX and scoring replay calls, replay save buffer, three AudioManager caller views, the online HUD and garage overlay interface, and four graphics caller views. CreateDynamicMesh still has two signatures. The by-value bank and raw pointer declarations and the two different replay storage sizes remain separate. The one fewer uncertain ABI finding reflects the mesh overloads now visible in a single header.

All 713 focused functions across 16 units matched (60,215 bytes). All 3,507 tracked functions matched (303,165 masked bytes). dsf-build compiled 223 headers and 105 units with nine existing warnings and no duplicates. ABI counts are 47 confirmed, 28 safe and 2,292 uncertain. Stack, alignment and the steering registry were unchanged. All 13,978 relocation fields including 908 failures and all 10,897 unresolved sites are unchanged. The link still fails on 2,617 names. No dashboard regressions. Fully verified coverage remains 1,963 functions and 140,653 bytes.

The offline layout suite now loads the ledger and ten reference headers once, verifies that its inputs stayed stable, and keeps the per-test translation unit cache. On the same 13 tests the parse count fell from 517 to 57, with 47 source parses in both runs. The v4 snapshot tests now recompute the current totals, caller verdicts, dashboard data and unresolved references on every run. The reviewed counts still apply to the original input digest. All four tests passed on the 93-unit snapshot at `68ed7b7` and on this 105-unit capture.

## Pass 162

Commit `f0ee49e` records ten VC9 runtime bindings using [the supplied static library](vc9-crt.md). The independent scan checks both archive indexes and every placement before reading any inventory. The copy and move sections share their fixed bytes. Calls from the distinct secure wrappers select the entries. The existing Game_Memcpy name and size remain intact. No game code or trust rules changed.

The 35 affected units passed 1,492 focused matches (138,956 bytes). All 3,507 tracked functions still match (303,165 masked bytes). The unchanged verifier promoted exactly 105 fields across all 13,978 observations. No field moved or changed its target, and all 908 failed fields remain. Fully verified coverage gained 38 functions and 4,524 bytes to reach 2,001 functions and 145,177 bytes. The dashboard retains 1,102 unproven and 404 failed functions. The verifier reports 1,119 unproven and 387 failed functions because of the existing shared-address policy difference.

dsf-build compiled 223 headers and 105 units with the existing nine warnings and no duplicates. All 10,897 unresolved references for 2,617 names remain, so linking still fails. ABI, UB, stack, alignment and steering findings are unchanged. Both compact baselines reproduced from raw evidence with no dashboard regressions.

## Pass 164

Commit `2e4588b` adds 19 VC9 library entries and three aliases for existing Game_Free, Game_Malloc and Game_Fopen records. The [archive check](vc9-crt.md) uses 71 helper and data constraints to distinguish the 22 additional entries. These constraints apply after the blind scan. All 118 library fields agree. The existing Game_Free size stays at 133 bytes despite the 142-byte contribution.

All 983 focused functions in 23 units matched (89,628 bytes). All 3,507 tracked functions matched (303,165 masked bytes). The standard verifier changed only 80 unproven fields to verified. The newly verified 27 functions cover 3,105 bytes. The dashboard now measures 2,028 fully verified functions (148,282 bytes), 1,075 unproven and 404 failed. All 908 failed fields among the 13,978 observations remain. No dashboard regressions.

dsf-build compiled 223 headers and 105 units with nine warnings and no duplicate definitions. The same 10,897 unresolved sites for 2,617 names prevent linking. All steering, ABI, UB, stack and alignment findings remain unchanged.

## Pass 166

Commit `65ebf2f` shares compatible camera accessors, ZapCamera, loading and menu views, Lua prop generation, world prop links, physics and render service calls, and the 0x34 road segment. The Lua road view now has four-byte alignment. The AI and audio road views and differing RuntimeProp::Destroy declarations remain separate. VC9 and x86 tests check the menu fields. The Hinf pointer review follows the same pool advance. Three noinline declarations moved and four registry rows changed.

All 1,190 focused functions across 28 units matched (106,859 bytes). All 3,507 tracked functions matched (303,165 masked bytes). dsf-build compiled 232 headers and 105 units with the existing nine warnings and no duplicates. ABI counts are 47 confirmed, 28 safe and 2,288 uncertain. Alignment and stack checks are unchanged. The 13,978 relocation checks including 908 failures and all 10,897 unresolved sites remain unchanged. Linking still fails on 2,617 names. No dashboard regressions. Fully verified coverage remains 2,028 functions and 148,282 bytes.

## Pass 171

Commit `8e78593` shares the AI controller prefix, the complete barrier view of CityLockManager and the caller declarations for AI and one-shot audio services. VC9 and Clang confirm the 0x10E8 controller prefix at alignment 4 and the 0xAC0 barrier view at alignment 8. Agent and navigation layouts remain context-specific. The common base replaces an identical vehicle declaration. The shared volatile read replaces two copies. Eleven registry rows and one pointer review moved with their declarations.

All 18 layout tests passed. Replaying the broken include order in scratch reported the two affected units and no unrelated failures. Eight Clang offsetof warnings disappeared. ABI results are 47 confirmed, 28 safe, 2,287 uncertain, with all 60 stack checks unchanged. The duplicate texture alignment record disappeared. The four low findings removed do not resolve the two AI field widths under review.

All 554 focused functions across 17 units matched (49,549 bytes). All 3,507 tracked functions matched (303,165 masked bytes). dsf-build compiled 238 headers and 105 units with nine existing warnings and no duplicates. The 13,978 relocation fields including 908 failures and all 10,897 unresolved sites are unchanged. Linking still fails on 2,617 names. No dashboard regressions. Fully verified coverage remains 2,028 functions and 148,282 bytes.

## Pass 172

Commit `98df485` adds [23 caller spellings](caller-labels.md) to 18 confirmed records. The matrix identity calls, reader operations and lifetimes, replay methods, Lua registration pair and historical shader name account for 164 newly verified fields in 118 callers. All 13,978 field identities and destinations remain unchanged, including all 908 failed fields. The existing verifier now covers 24 more functions and 3,046 more bytes. Dashboard totals are 2,052 verified (151,328 bytes), 1,051 unproven and 404 failed. The verifier counts 1,068 unproven and 387 failed under its shared-address policy.

All 876 focused functions in 20 units matched (83,321 bytes). All 3,507 tracked functions matched (303,165 masked bytes). dsf-build compiled 238 headers and 105 units with the same nine warnings and no duplicate definitions. All 10,897 unresolved sites for 2,617 names remain. Linking still fails. No ABI, UB, stack, alignment, steering or dashboard regressions.

## Pass 174

Commit `9a28b3f` records [19 additional caller spellings](lifetime-labels.md) on 18 confirmed entries. The verifier promoted exactly 102 fields in 72 callers, with 52 additional fully verified functions covering 5,090 bytes. All 13,978 field identities are unchanged and 908 failures remain. Dashboard coverage is 2,104 verified (156,418 bytes), 999 unproven and 404 failed. The verifier counts 1,016 unproven and 387 failed.

The 21-unit focused gate passed 895 functions (73,704 bytes). All 3,507 tracked functions matched (303,165 masked bytes). dsf-build compiled 238 headers and 105 units with nine warnings and no duplicates. Linking still fails with 2,617 unresolved names and 10,897 unresolved sites. The ABI, UB, alignment, stack and steering results are unchanged. No dashboard regressions.

## Pass 175

Commit `a983244` adds [two Lua provider records](lua-providers.md), 26 reflected table spellings, two mask names and two math labels. The independent registration check requires the confirmed registration owner and first table entry. Exactly 166 fields became verified in 109 callers. All 13,978 field identities and all 908 failed fields remain. The dashboard now counts 2,117 verified functions (158,222 bytes), 986 unproven and 404 failed. This gained 13 functions and 1,804 bytes. The verifier counts 1,003 unproven and 387 failed.

All 416 focused functions in nine units matched (44,470 bytes), as did all 3,507 tracked functions (303,165 masked bytes). dsf-build compiled 238 headers and 105 units with nine warnings and no duplicates. Linking still fails with 10,897 unresolved sites for 2,617 names. No ABI, UB, stack, alignment, steering or dashboard regressions.

## Pass 176

Commit `924f808` corrects [three ledger signatures](map-receivers.md), adds eight caller labels and identifies five Lua table and predicate routines. The standard verifier promoted 97 fields in 79 callers. All 13,978 field identities and all 908 failed fields remain. The additional 34 verified functions cover 3,042 bytes. Dashboard totals are 2,151 verified functions (161,264 bytes), 952 unproven and 404 failed. The verifier reports 969 unproven and 387 failed.

All 786 focused functions in 19 units matched (82,806 bytes). The integrated total remains 3,507 matches (303,165 masked bytes). dsf-build compiled all 238 headers and 105 units with nine warnings and no duplicates. All 10,897 unresolved sites for 2,617 names remain. Linking still fails. No ABI, UB, alignment, stack, steering or dashboard regressions.

## Pass 179

Commit `d0f7eb4` verifies [38 direct table references and 12 physics calls](table-addresses.md). None of the 22 table address labels changes a slot or resolves a caller on its own. The physics entries added seven verified functions and 417 bytes. Exactly 50 of 13,978 fields changed status. All 908 failed fields remain. The dashboard counts 2,158 verified functions (161,681 bytes), 945 unproven and 404 failed. The verifier counts 962 unproven and 387 failed.

All 731 focused functions in 20 units matched (62,508 bytes), as did all 3,507 tracked functions (303,165 masked bytes). dsf-build compiled 238 headers and 105 units with nine warnings and no duplicates. Linking still fails with 10,897 unresolved sites for 2,617 names. No ABI, UB, alignment, stack, steering or dashboard regressions.

## Pass 183

Commit `cb4a578` records [two entries and 14 existing caller contracts](caller-contracts.md). Exactly 34 of 13,978 relocation fields became verified across 31 callers. All 908 failed fields remain. The additional 17 functions cover 1,374 bytes. The dashboard counts 2,175 verified functions (163,055 bytes), 928 unproven and 404 failed. The verifier reports 945 unproven and 387 failed.

All 847 focused functions in 19 units matched (78,096 bytes), as did all 3,507 tracked functions (303,165 masked bytes). dsf-build compiled 238 headers and 105 units with nine warnings and no duplicates. Linking still fails with 10,897 unresolved sites for 2,617 names. No ABI, UB, alignment, stack, steering or dashboard regressions. The extra 21 fields from trial 181 remain unproven because the three additional Lua label groups introduced ABI diagnostics.

## Pass 184

Commit `e5157a7` verifies [105 ordinary destructor calls](ordinary-destructors.md) using 65 existing entries. Four functions gained full verification (302 bytes). Of 61 affected callers, 46 still fail and 11 remain unproven. All 13,978 field identities and 908 failed fields remain. Dashboard totals are 2,179 verified functions (163,357 bytes), 924 unproven and 404 failed. The verifier reports 941 unproven and 387 failed.

All 957 focused functions in 22 units matched (87,966 bytes), as did all 3,507 tracked functions (303,165 masked bytes). dsf-build compiled 238 headers and 105 units with nine warnings and no duplicates. Linking still fails with 10,897 unresolved sites for 2,617 names. No ABI, UB, alignment, stack, steering or dashboard regressions.

## Pass 186

Commit `bd52680` verifies [60 constructor references](constructor-callers.md) using 46 caller spellings at 44 entries. The additional 19 verified functions cover 1,972 bytes. All 13,978 field identities and 908 failed fields remain. Dashboard totals are 2,198 verified functions (165,329 bytes), 905 unproven and 404 failed. The verifier reports 922 unproven and 387 failed.

All 1,280 focused functions in 30 units matched (111,463 bytes), as did all 3,507 tracked functions (303,165 masked bytes). dsf-build compiled 238 headers and 105 units with nine warnings and no duplicates. Linking still fails with 10,897 unresolved sites for 2,617 names. No ABI, UB, alignment, stack, steering or dashboard regressions.

## Pass 187

Commit `3e9520c` adds [24 entries and two tracker labels](resource-entries.md). The standard verifier promoted 36 fields in 30 callers. Seven functions gained verification (513 bytes). All 16 single-object factories still fail on allocation. The dashboard counts 2,205 verified functions (165,842 bytes), 898 unproven and 404 failed. The verifier reports 915 unproven and 387 failed. All 13,978 field identities and 908 failed fields remain.

All 371 focused functions in eight units matched (32,041 bytes), as did all 3,507 tracked functions (303,165 masked bytes). dsf-build compiled 238 headers and 105 units with nine warnings and no duplicates. Linking still fails with 10,897 unresolved sites for 2,617 names. No ABI, UB, alignment, stack, steering or dashboard regressions.

## Pass 188

Commit `44d5095` verifies [20 call operands and seven data references](menu-storage.md). Ten functions gained verification (1,112 bytes). The dashboard counts 2,215 verified functions (166,954 bytes), 888 unproven and 404 failed. The verifier reports 905 unproven and 387 failed. All 13,978 field identities and 908 failed fields remain.

All 404 focused functions in nine units matched (38,795 bytes), as did all 3,507 tracked functions (303,165 masked bytes). dsf-build compiled 238 headers and 105 units with nine warnings and no duplicates. Linking still fails with 10,897 unresolved sites for 2,617 names. No ABI, UB, alignment, stack, steering or dashboard regressions.

## Pass 190

Commit `9be2e30` records [engine and VM storage evidence](cache-storage.md). All 402 zero-addend DIR32 fields gained independent storage identities. The 86 unanchored engine fields, class-static storage claims and competing wrappers stay open. No provider, type or code changes.

Focused matching covered 914 functions and 89,215 bytes across 23 units. All 3,507 masked matches and 303,165 bytes reproduce. The dashboard gains 79 verified functions and 8,854 bytes, reaching 2,294 and 175,808. It retains 809 unproven and 404 failed functions. The verifier retains 826 unproven and 387 failed. All 13,978 field identities, 908 failed fields and existing reviews outside the selected operands are unchanged.

All 238 standalone headers and 105 units compile with nine VC9 warnings, no duplicates and unchanged Clang diagnostics. Linking still fails on 2,617 names and 10,897 references. The two ABI runs agree on 47 confirmed, 28 safe and 2,287 uncertain findings. Quality checks cover 160 size boundaries and 2,054 physical markers. The 18 pointer reviews include four debt items. No new UB findings, hygiene warnings or dashboard regressions. The paired evidence remains under `build/spike/integration190` and the offline log is `build/s190-final.log`.

## Pass 192

Commit `5ac7e27` adds [13 function identities](direct-call-evidence.md) for 21 direct transfers in 20 callers. Eleven more functions and 1,272 bytes are fully verified. The dashboard now shows 2,305 verified functions and 177,080 bytes, 798 unproven functions and 404 failures. The verifier retains 815 unproven functions and 387 failures. Every one of the 13,978 relocation fields and all 908 failures remain accounted for.

The focused gate reproduced 610 matches and 58,286 bytes across 14 units. The full gate reproduced 3,507 masked matches and 303,165 bytes. All 238 headers and 105 translation units compiled, with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 unresolved names and 10,897 references. The 47 confirmed, 28 safe and 2,287 uncertain ABI findings reproduce. The quality audit covers all 160 sizes and 18 pointer reviews with no new issues. Saved reports are under `build/spike/integration192` and `build/s192-final.log`.

## Pass 194

Commit `4ee385d` records [twelve marker calls and six callback operands](marker-callback-operands.md). Nine more functions and 849 bytes are fully verified. The dashboard shows 2,314 verified functions and 177,929 bytes with 789 unproven and 404 failed. The verifier retains 806 unproven and 387 failed. All 13,978 field identities and 908 failed fields remain in place.

The focused gate covered 213 matches and 24,189 bytes across five units. The combined gate reproduced all 3,507 masked matches and 303,165 bytes. All 238 headers and 105 units compiled with the same nine VC9 warnings, no duplicates and unchanged Clang diagnostics. Linking still fails on 2,617 names and 10,897 references. ABI counts remain 47 confirmed, 28 safe and 2,287 uncertain. The 160 size checks and 18 pointer reviews remain intact. No dashboard regression or new quality finding. Evidence is under `build/spike/integration194` and the offline log is `build/s194-final.log`.

## Pass 196

Commit `af30970` identifies [eleven direct transfers](input-transform-calls.md) in ten mapped functions. Nine more functions and 967 bytes are fully verified. Dashboard totals are 2,323 verified functions and 178,896 bytes, 780 unproven and 404 failed. The verifier retains 797 unproven and 387 failed. All 13,978 field identities and 908 failures are preserved.

Focused matching passed for 401 functions and 37,009 bytes across nine units. Full matching reproduced 3,507 masked matches and 303,165 bytes. All 238 headers and 105 units compiled with nine VC9 warnings, zero duplicates and unchanged Clang diagnostics. Linking still fails on 2,617 names and 10,897 references. ABI findings remain 47 confirmed, 28 safe and 2,287 uncertain. All 160 sizes and 18 pointer reviews reproduce. No new quality issues or dashboard regressions. See `build/spike/integration196` and `build/s196-final.log`.

## Pass 197

Commit `eae41f5` adds the [ledger comparison](../tools/check_ledger_delta.py) and eight offline tests. Each report must validate against its own saved inputs. Comparing passes 188 and 196 covered 13,978 fields. All 452 gains belonged to the 43 new names and all 908 failures persisted. The separate 194 to 196 replay counted eleven gains. No verifier or baseline rules changed.

## Pass 199

Commit `6ace3cd` verifies [five Gear manager loads and nine direct transfers](gear-and-caller-labels.md). The new comparison and the full observation comparison agree on all 14 changes. Eight functions and 981 bytes gained full verification. Dashboard coverage reaches 2,331 functions and 179,877 bytes, with 772 unproven and 404 failed. The verifier retains 789 unproven and 387 failed. All 908 failed fields remain.

The focused gate covered 316 functions and 21,766 bytes across nine units. The full gate reproduced 3,507 masked matches and 303,165 bytes. All 238 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 unresolved names and 10,897 references. ABI totals stay at 47 confirmed, 28 safe and 2,287 uncertain. Quality checks found no new issues across 160 sizes and 18 pointer reviews. Paired evidence and the offline log are in `build/spike/integration199` and `build/s199-final.log`.

## Pass 203

Commit `3167986` corrects the [Lua registrar arguments](lua-function-table.md) and shares two layouts. The new test checks the 16-byte entry in five units and the signed reference in three. Pass 201 remains in scratch because renaming the 24 early zero stores would misidentify their storage. All 90 registrar calls gained verification. Of 30 owners, 18 remain unproven and 12 still fail. Coverage stays at 2,331 functions and 179,877 bytes. All 13,978 field identities and 908 failed fields remain.

The focused gate covered 239 functions and 28,420 bytes. The full gate retained all 3,507 masked matches and 303,165 bytes. All 240 headers and 105 units compiled, with nine warnings, zero duplicates and unchanged Clang diagnostics. The link still fails on 2,617 names and 10,897 references. ABI totals remain 47 confirmed, 28 safe and 2,287 uncertain. The quality audit retained 160 size checks and 18 pointer reviews. No dashboard regression. Private evidence is in `build/spike/integration203` and `build/s203-final.log`.

## Pass 205

Commit `725a16e` identifies [20 direct transfers](marker-road-spool-calls.md) across 14 callers. Four marker wrappers and 604 bytes gained full verification. The dashboard now reports 2,335 verified functions and 180,481 bytes with 768 unproven and 404 failed. The verifier retains 785 unproven and 387 failed. The ledger comparison found the same 13,978 operands and 908 failed fields.

All 330 focused matches and 31,818 bytes across seven units passed. The combined build retained 3,507 masked matches and 303,165 bytes. All 240 headers and 105 units compiled with the same nine warnings, zero duplicates and unchanged Clang diagnostics. Linking still fails on 2,617 names and 10,897 references. ABI totals remain 47 confirmed, 28 safe and 2,287 uncertain. Quality retained 160 size checks and 18 pointer reviews. No dashboard regression. See `build/spike/integration205` and `build/s205-final.log`.

## Pass 207

Commit `d5ba7d3` verifies [65 Lua data operands](lua-module-storage.md) against 48 names. Eighteen functions and 1,613 bytes gained full verification. The dashboard reaches 2,353 verified functions and 182,094 bytes, with 750 unproven and 404 failed. The verifier retains 767 unproven and 387 failed. The ledger comparison preserved 13,978 identities and 908 failed fields.

Focused matching passed for 143 functions and 16,625 bytes across three units. Combined matching retained 3,507 masked matches and 303,165 bytes. The same nine warnings, zero duplicates and unchanged Clang diagnostics accompany 240 passing headers and 105 passing units. The failed link retains 2,617 names and 10,897 references. ABI totals remain 47 confirmed, 28 safe and 2,287 uncertain. No regression in the dashboard, 160 size checks or 18 pointer reviews. Private evidence is under `build/spike/integration207` and `build/s207-final.log`.

## Pass 209

Commit `d6d7c15` verifies [32 alias operands and eight direct transfers](alias-pointers-and-ui.md). Sixteen Lua unbind routines and 1,440 bytes gained full verification. Dashboard coverage reaches 2,369 functions and 183,534 bytes, with 734 unproven and 404 failed. The verifier retains 751 unproven and 387 failed. All 13,978 identities and 908 failed fields remain.

Focused matching passed for 451 functions and 46,276 bytes across ten units. The full gate retained 3,507 masked matches and 303,165 bytes. All 240 headers and 105 units compiled with the same nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI totals remain 47 confirmed, 28 safe and 2,287 uncertain. No new quality issue or dashboard regression. The 160 size checks and 18 pointer reviews are unchanged. Private evidence is under `build/spike/integration209` and `build/s209-final.log`.

## Pass 211

Commit `aedfb77` shares the [Lua enum table](lua-enum-layout.md) and corrects the reverse lookup signature. The 20 layout tests passed. One uncertain parameter comparison disappeared when both Register overloads became visible together. All other ABI findings were retained, with 47 confirmed, 28 safe and 2,286 uncertain. The 13,978 site records are identical, including 908 failed fields. Coverage stays at 2,369 verified functions and 183,534 bytes.

The focused gate covered 239 functions and 28,420 bytes in five units. Full matching reproduced all 3,507 masked matches and 303,165 bytes. All 241 headers and 105 units compiled with the same nine warnings, zero duplicates and unchanged Clang diagnostics. Linking still fails on 2,617 names and 10,897 references. Quality retained all 160 size checks and 18 pointer reviews. No dashboard regression. Evidence is under `build/spike/integration211` and `build/s211-final.log`.

## Pass 213

Commit `e5a3095` verifies [24 enum references](lua-enum-storage.md) covering eleven receivers and five arrays. Three functions and 492 bytes gained full verification. The dashboard reports 2,372 verified functions and 184,026 bytes with 731 unproven and 404 failed. The verifier retains 748 unproven and 387 failed. The ledger comparison preserves 13,978 identities and 908 failed fields.

Focused matching passed for 239 functions and 28,420 bytes in five units. The full gate retained 3,507 masked matches and 303,165 bytes. All 241 headers and 105 units compiled with the same nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI totals remain 47 confirmed, 28 safe and 2,286 uncertain. No dashboard regression or new quality issue across the 160 size checks and 18 pointer reviews. Private evidence is in `build/spike/integration213` and `build/s213-final.log`.

## Pass 215

Commit `a2ec4a6` verifies [18 direct calls](lua-and-runtime-calls.md) across eleven units. Twelve functions and 1,322 bytes gained full verification. The dashboard reports 2,384 verified functions and 185,348 bytes with 719 unproven and 404 failed. The verifier retains 736 unproven and 387 failed. The comparison preserves all 13,978 field identities and 908 failed fields.

Focused matching passed for 495 functions and 45,687 bytes. The full gate retained 3,507 masked matches and 303,165 bytes. All 241 headers and 105 units compiled with the same nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI totals remain 47 confirmed, 28 safe and 2,286 uncertain. No dashboard regression or new quality issue across the 160 size checks and 18 pointer reviews. Private evidence is in `build/spike/integration215` and `build/s215-final.log`.

## Pass 217

Commit `20a6bf2` verifies [14 menu, graphics, HUD and level-zero references](menu-render-and-hud-references.md) in seven units. Eight functions and 957 bytes gained full verification. The dashboard reports 2,392 verified functions and 186,305 bytes with 711 unproven and 404 failed. The verifier retains 728 unproven and 387 failed. All 13,978 field identities and 908 failed fields are preserved.

Focused matching passed for 308 functions and 27,516 bytes. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. The dashboard comparison and quality review found no regressions. Private evidence is in `build/spike/integration217` and `build/s217-final.log`.

## Pass 219

Commit `883efa2` verifies [14 references](reflected-arrays-and-map-keys.md) across six units. All 34 live records in eight arrays agree with the binding database. No additional function reached full verification. Coverage remains 2,392 functions and 186,305 bytes. The dashboard retains 711 unproven and 404 failed functions. The verifier retains 728 unproven and 387 failed. The comparison preserves all 13,978 field identities and 908 failed fields.

Focused matching passed for 288 functions and 26,575 bytes. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration219` and `build/s219-final.log`.

## Pass 225

Commit `2f2453c` reconciles [the Lua integer return type and 26 references](lua-integer-and-container-calls.md). Trials 221 and 223 remain in scratch. Ten more functions and 1,098 bytes reached full verification. The dashboard reports 2,402 verified functions and 187,403 bytes with 701 unproven and 404 failed. The verifier retains 718 unproven and 387 failed. The comparison preserves all 13,978 field identities and 908 failed fields.

Focused matching passed for 341 functions and 37,770 bytes across eight units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration225` and `build/s225-final.log`.

## Pass 227

Commit `ec3a68c` verifies [47 Lua predicate calls and three global references](lua-number-predicate.md). The original runtime citation remains with the address. The new signature has static support. An additional 33 functions and 5,321 bytes reached full verification. The dashboard reports 2,435 verified functions and 192,724 bytes with 668 unproven and 404 failed. The verifier retains 685 unproven and 387 failed. All 13,978 field identities and 908 failed fields are preserved.

Focused matching passed for 331 functions and 35,573 bytes across seven units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration227` and `build/s227-final.log`.

## Pass 229

Commit `817de5e` verifies [14 calls under twelve project names](call-signatures-and-receivers.md). Three additional functions and 425 bytes reached full verification. The dashboard reports 2,438 verified functions and 193,149 bytes with 665 unproven and 404 failed. The verifier retains 682 unproven and 387 failed. The comparison preserves all 13,978 field identities and 908 failed fields.

Focused matching passed for 389 functions and 40,593 bytes across nine units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration229` and `build/s229-final.log`.

## Pass 231

Commit `b30368d` verifies [five virtual targets](owner-and-request-slots.md) across nine COFF observations. All four affected tables still contain unproven entries. Coverage remains 2,438 verified functions and 193,149 bytes, with 665 unproven and 404 failed on the dashboard and 682 unproven and 387 failed in the verifier. All 13,978 field identities, 908 failed fields and function verdicts are preserved.

Focused matching passed for 104 functions and 11,319 bytes across four units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration231` and `build/s231-final.log`.

## Pass 235

Commit `98ba78c` separates the [D3D9 receiver and device pointer](device-wrapper-and-pointer.md) and adds three importer regression tests. The exact comparison found 17 newly verified references across 11 owners and no other changes to the 13,978 fields. All 908 failures remain. Five functions and 194 bytes gained full verification. The dashboard reports 2,443 verified functions and 193,343 bytes with 660 unproven and 404 failed. The verifier retains 677 unproven and 387 failed.

Pass 233 stayed in scratch. The OrbitString experiment passed 96 focused and 3,507 integrated byte checks, but changing the sentinel qualifier introduced a new unresolved spelling in `mood_loading_online_error.cpp`. A lower aggregate unresolved count did not clear that regression.

Pass 235 matched 89 functions and 9,129 bytes in two focused units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration235` and `build/s235-final.log`.

## Pass 237

Commit `dbf4b88` verifies [three Zap event tables and five virtual targets](zap-tables-and-virtual-targets.md). The 18 newly verified observations cover 15 physical addresses. All 13,978 identities, 908 failures and function verdicts remain. The dashboard reports 2,443 verified functions and 193,343 bytes with 660 unproven and 404 failed. The verifier retains 677 unproven and 387 failed.

Focused matching passed for 201 functions and 16,915 bytes across five units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration237` and `build/s237-final.log`.

## Pass 239

Commit `7508b73` verifies [eight registration and ownership operands](registration-and-owner-slots.md). All 13,978 identities, 908 failures and function verdicts remain. The dashboard reports 2,443 verified functions and 193,343 bytes with 660 unproven and 404 failed. The verifier retains 677 unproven and 387 failed. The billboard purecall conflict, component table extent disagreements and neighboring traffic overrides remain open.

Focused matching passed for 166 functions and 14,116 bytes across four units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration239` and `build/s239-final.log`.

## Pass 241

Commit `e04cc5d` verifies [six function-local objects](local-static-storage.md) with 36 distinct DIR32 references across three units. Five new regression tests cover scope, spelling, storage, extent and initialization. The descriptor and spline getter add two fully verified functions and 287 bytes. The dashboard reports 2,445 verified functions and 193,630 bytes with 658 unproven and 404 failed. The verifier retains 675 unproven and 387 failed. All 13,978 identities and 908 failures remain.

Focused matching passed for 135 functions and 11,342 bytes. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration241` and `build/s241-final.log`.

## Pass 245

Commit `17c2935` verifies [seven calls and 21 data operands](lua-registrations-and-result-storage.md). Two callers gained full verification, adding 167 bytes. The dashboard reports 2,447 verified functions and 193,797 bytes with 656 unproven and 404 failed. The verifier retains 673 unproven and 387 failed. All 13,978 identities and 908 failures remain. Pass 243 stayed in scratch after the old lowered result signature introduced one additional uncertain finding.

Focused matching passed for 476 functions and 47,329 bytes in eleven units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration245` and `build/s245-final.log`.

## Pass 247

Commit `fa853f9` verifies [five operands in four units](stream-and-boot-bindings.md). Stream construction and boot registration add two fully verified callers and 315 bytes. The dashboard reports 2,449 verified functions and 194,112 bytes with 654 unproven and 404 failed. The verifier retains 671 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 182 functions and 13,328 bytes. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration247` and `build/s247-final.log`.

## Pass 251

Commit `e24f2e5` verifies [two direct call operands](filter-dispatch-and-event-result.md) and tests E4 imports with fresh and repeated worker names. Pass 249 exposed an additional uncertain arity finding when the dispatcher became unambiguous. It stayed in scratch. The new trial records both inputs passed by the caller and preserves the consumed-input description. No whole-function verdict changed. The dashboard retains 2,449 verified functions and 194,112 bytes with 654 unproven and 404 failed. The verifier retains 671 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 90 functions and 7,680 bytes in two units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration251` and `build/s251-final.log`.

## Pass 253

Commit `d01fd7e` verifies [12 vtable references and 14 slot observations](virtual-slot-comparisons.md). The new comparison reproduced both prior vtable trials and checked the current pair. Six synthetic tests exercise rejection and replay. No whole-function verdict changed. The dashboard retains 2,449 verified functions and 194,112 bytes with 654 unproven and 404 failed. The verifier retains 671 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 185 functions and 20,064 bytes across four units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration253` and `build/s253-final.log`.

## Pass 255

Commit `1bef3bf` checks [six read-only replay operands](local-replay-data.md). The speed selector adds one fully verified function and 216 bytes. The dashboard reports 2,450 verified functions and 194,328 bytes with 653 unproven and 404 failed. The verifier retains 670 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 19 functions and 2,171 bytes. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration255` and `build/s255-final.log`.

## Pass 257

Commit `4055369` verifies [34 cache and call operands](replay-cache-and-engine-getter.md). Four replay functions gain full verification, adding 383 bytes. All 352 Engine cache references and 181 cached getter calls remain open. The dashboard reports 2,454 verified functions and 194,711 bytes with 649 unproven and 404 failed. The verifier retains 666 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 120 functions and 12,264 bytes across 4 units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration257` and `build/s257-final.log`.

## Pass 259

Commit `7b850d4` verifies [21 virtual slots](controller-listener-slots.md). No whole-function status changed. The dashboard reports 2,454 verified functions and 194,711 bytes with 649 unproven and 404 failed. The verifier retains 666 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 239 functions and 21,621 bytes across 8 units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration259` and `build/s259-final.log`.

## Pass 263

Commit `1d28707` verifies [12 operands](menu-lua-storage.md) and completes five functions totaling 671 bytes. The pass 261 vector trial exposed an extra ABI finding and remains excluded. The dashboard reports 2,459 verified functions and 195,382 bytes with 644 unproven and 404 failed. The verifier retains 661 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 206 functions and 18,096 bytes across 5 units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration263` and `build/s263-final.log`.

## Pass 267

Commit `5ab288b` corrects [two receiver contracts](replay-distance-receivers.md), completing four functions totaling 287 bytes. Pass 265 exposed two matrix pointer discrepancies and remains excluded. The dashboard reports 2,463 verified functions and 195,669 bytes with 640 unproven and 404 failed. The verifier retains 657 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 77 functions and 4,676 bytes across 2 units. All 3,507 masked matches and 303,165 bytes reproduced. All 241 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration267` and `build/s267-final.log`.

## Pass 269

Commit `7fbe9ec` consolidates [five Lua vector definitions](shared-lua-vector.md). The first shared assignment trial regressed three functions. The revised copy passes the focused and integrated gates with unchanged coverage. The dashboard reports 2,463 verified functions and 195,669 bytes with 640 unproven and 404 failed. The verifier retains 657 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 238 functions and 27,487 bytes across 5 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration269` and `build/s269-final.log`.

## Pass 271

Commit `e832394` verifies [nine vector and traffic operands](vector-transfers.md), completing seven functions totaling 824 bytes. All differing-name reviews remain. The dashboard reports 2,470 verified functions and 196,493 bytes with 633 unproven and 404 failed. The verifier retains 650 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 190 functions and 18,326 bytes across 4 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration271` and `build/s271-final.log`.

## Pass 275

Commit `b8d9a81` verifies [five adapter observations](pvs-damage-adapters.md). No whole-function verdict changed. The pass 273 trial raised the unmatched native count by two and stays excluded. The dashboard reports 2,470 verified functions and 196,493 bytes with 633 unproven and 404 failed. The verifier retains 650 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 95 functions and 10,903 bytes across 2 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. ABI retained 47 confirmed, 28 safe and 2,286 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration275` and `build/s275-final.log`.

## Pass 277

Commit `7c5b6d8` resolves thirteen uncertain [Lua, property and traffic signature findings](lua-prop-traffic-signatures.md) using direct call and project COFF evidence. The iterator result remains open. The dashboard reports 2,470 verified functions and 196,493 bytes with 633 unproven and 404 failed. The verifier retains 650 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 284 functions and 26,940 bytes across 6 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,273 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration277` and `build/s277-final.log`.

## Pass 279

Commit `cddbace` corrects [twenty-two project signatures](aggregate-returns-and-material-uids.md) and removes twenty-three uncertain findings. The packed color result remains open because no direct caller was found. The dashboard reports 2,470 verified functions and 196,493 bytes with 633 unproven and 404 failed. The verifier retains 650 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 391 functions and 34,900 bytes across 9 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,250 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration279` and `build/s279-final.log`.

## Pass 285

Commit `fb98610` aligns the unused [minimap declaration](minimap-result-and-caller-trials.md) with its HUD consumers. Pass 281 failed at 007C2140 and pass 283 introduced three unresolved file and name pairs. Both trials remain excluded. The dashboard reports 2,470 verified functions and 196,493 bytes with 633 unproven and 404 failed. The verifier retains 650 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 141 functions and 11,106 bytes across 3 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,249 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration285` and `build/s285-final.log`.

## Pass 287

Commit `481e833` records [two W setter caller labels](w-component-calls.md), adding 251 verified bytes across two functions. The ledger replay retained both competing-name reviews and the linker still reports both external names. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 127 functions and 11,861 bytes across 3 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,249 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration287` and `build/s287-final.log`.

## Pass 289

Commit `83726b9` corrects [fifteen aggregate returns](aggregate-result-callers.md) in the signature ledger. All six calls at issue for `004175A0` discard the result, so its earlier signature remains. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 264 functions and 24,836 bytes across 7 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,234 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration289` and `build/s289-final.log`.

## Pass 291

Commit `2cc02a6` corrects [nineteen argument lists and results](aggregate-argument-boundaries.md), including two graphics member conventions. The recursive ATRD call is supported by a reference only. The separate teleport facade still needs review. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 450 functions and 43,535 bytes across 12 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,213 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration291` and `build/s291-final.log`.

## Pass 293

Commit `b84c933` corrects [twenty signatures](return-storage-cleanup.md), including two convention discrepancies. The ABI audit now checks 80 documented cleanup values. The separate result of `00412BB0` remains unused by its caller, so that proposal is held. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 474 functions and 42,984 bytes across 11 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,191 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration293` and `build/s293-final.log`.

## Pass 295

Commit `8d363a7` corrects [thirty-two signatures](factory-dispatch-arguments.md), including three graphics calling conventions. Thirty-one new stack checks bring the total to 111. The facade entry has no linked source declaration. Virtual layout and allocator conflicts remain. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 266 functions and 25,239 bytes across 6 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,157 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration295` and `build/s295-final.log`.

## Pass 297

Commit `6bec9e6` adds a [reachable return checker](reachable-return-operands.md) and six offline tests. Three scans agreed. The strict run exits 1 with five model discrepancies, two unknown predictions and 257 incomplete paths. It confirms agreement at 3,243 addresses. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 209 functions and 19,825 bytes across 5 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,157 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration297` and `build/s297-final.log`.

## Pass 299

Commit `3ab41ee` adds [bounded switch checks](bounded-switch-paths.md) using the paired relocation report. The expanded scan has 3,290 agreements and 229 additional return sites. The strict result remains 1 for five mismatches, two unknowns and 210 incomplete paths. The original direct-flow result reproduced byte for byte. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 936 functions and 85,463 bytes across 21 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,157 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration299` and `build/s299-final.log`.

## Pass 301

Commit `2ffe671` aligns [the minimap tile arguments](minimap-road-tile-arguments.md) with three caller sequences. The new name changes the owner spelling of ten relocation sites, with identical targets and results. The observed 28 bytes of cleanup agree with the declaration. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 48 functions and 3,148 bytes across 1 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,156 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration301` and `build/s301-final.log`.

## Pass 303

Commit `d70be25` corrects [twenty-seven traffic, replay and service signatures](traffic-replay-service-arguments.md), including three convention discrepancies. The audit checks 138 documented cleanup values. The seek wrapper jumps to a separate method whose exit is excluded from the local count. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 453 functions and 42,797 bytes across 11 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,126 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration303` and `build/s303-final.log`.

## Pass 305

Commit `c60b928` aligns [two supplied ability audio declarations and definitions](ability-audio-arguments.md) with the observed vehicle and string pointers. The two decorated names changed without changing any unresolved reference. The ledger now checks 140 cleanup values. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 47 functions and 3,663 bytes in one unit. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,124 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration305` and `build/s305-final.log`.

## Pass 307

Commit `87ebc99` records [27 prop, camera and HUD signatures](prop-camera-hud-arguments.md) including one convention correction. All 167 documented cleanup values agree. The shared list entry retains its broader runtime evidence. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 395 functions and 33,024 bytes across 9 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,096 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration307` and `build/s307-final.log`.

## Pass 309

Commit `aff697f` models the [active mood address](sky-binding-argument.md) passed by all three sky binding callers. The owner name of one verified resolver call changed. Its target and status are unchanged. The audit checks 168 cleanup values. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 44 functions and 2,965 bytes in one unit. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,095 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration309` and `build/s309-final.log`.

## Pass 311

Commit `b1cf536` corrects [32 iterator, grid and traffic signatures](iterator-grid-arguments.md) and the convention of the replay end iterator. The 200 cleanup checks include a name-based check of an external median declaration. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 468 functions and 37,111 bytes across 12 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,062 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration311` and `build/s311-final.log`.

## Pass 315

Commit `a97402d` accounts for the [two trailing grid heap arguments](grid-heap-type-arguments.md). Pass 313 retained a pointer alias disagreement. Pass 315 spells out both corresponding ledger types and checks 201 cleanup values. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 48 functions and 5,385 bytes in one unit. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,061 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration315` and `build/s315-final.log`.

## Pass 317

Commit `53181fb` corrects [27 network, vehicle and related call signatures](network-vehicle-arguments.md). The 228 cleanup checks include the external road callback. The strict return scan still records both mixed local and external paths as incomplete. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 415 functions and 37,924 bytes across 13 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,034 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration317` and `build/s317-final.log`.

## Pass 319

Commit `67e0141` corrects [27 profile, lighting and world signatures](profile-lighting-arguments.md) including the serialized stream helper convention. The 254 cleanup checks exclude the exit of a separate session tail target. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 565 functions and 51,042 bytes across 13 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 2,006 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration319` and `build/s319-final.log`.

## Pass 321

Commit `4ffd10e` corrects [23 calling conventions and 20 related signature discrepancies](scheduler-service-conventions.md). The audit checks 277 cleanup values. The arms callback still lacks a verified dispatch site. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 339 functions and 33,095 bytes across 8 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,963 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration321` and `build/s321-final.log`.

## Pass 323

Commit `265d0a0` corrects [VC9 iterator and member record predictions](vc9-iterator-cleanup.md) for five profile methods. Expanded traversal has 3,295 agreements and 210 incomplete functions. Two Gear stack mismatches remain. No original exit or coverage change. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 42 functions and 4,519 bytes in one unit. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,963 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration323` and `build/s323-final.log`.

## Pass 325

Commit `63f848e` records [five profile method signatures](profile-method-signatures.md) and their measured cleanups. All 282 documented checks agree, with the two separate Gear mismatches still open. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 42 functions and 4,519 bytes in one unit. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,958 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration325` and `build/s325-final.log`.

## Pass 327

Commit `f6322c8` records [46 member call signatures](member-calls-and-tail-transfers.md) and removes 72 uncertain findings. There are 322 documented checks. All 20 partial or tail-only paths in this batch remain incomplete in the return scan. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 711 functions and 58,547 bytes across 16 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,886 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration327` and `build/s327-final.log`.

## Pass 329

Commit `f325b64` records [29 caller-supported results](result-uses-replay-ui.md). The 350 documented cleanups exclude the tail-only random float wrapper. The strict scan still has two mismatches and 210 incomplete functions. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 656 functions and 51,035 bytes across 17 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,857 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration329` and `build/s329-final.log`.

## Pass 331

Commit `fcb7a10` records [46 result types](result-widths-and-constructors.md) and brings the documented cleanup total to 396. The strict scan retains two Gear disagreements and 210 incomplete functions. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 1003 functions and 83,781 bytes across 26 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,811 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration331` and `build/s331-final.log`.

## Pass 335

Commit `46cfa09` records [33 result corrections](vehicle-cutscene-render-results.md) after rejecting seven malformed proposals in scratch pass 333. All 429 documented checks agree. Two strict mismatches and 210 incomplete functions remain. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 666 functions and 58,142 bytes across 17 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,778 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration335` and `build/s335-final.log`.

## Pass 337

Commit `e522c01` records [47 argument signatures](route-resource-render-parameters.md), including the viewport and camera argument order. There are 475 documented cleanup checks. The road history tail transfer remains incomplete. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 606 functions and 56,719 bytes across 14 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,731 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration337` and `build/s337-final.log`.

## Pass 339

Commit `be417f3` records [the sector, camera and render argument checks](sector-camera-argument-checks.md) with 535 documented cleanups and unchanged coverage. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 525 functions and 47,474 bytes across 12 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,671 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration339` and `build/s339-final.log`.

## Pass 341

Commit `3a5260f` records [nine ABI corrections](uncertain-identity-abi.md) with all eight hypothesis findings retained. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 235 functions and 19,887 bytes across 7 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,660 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration341` and `build/s341-final.log`.

## Pass 343

Commit `a9e58ec` records [61 parameter corrections](menu-audio-replay-arguments.md) with one retained hypothesis and 605 documented checks. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 577 functions and 49,570 bytes across 15 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,599 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration343` and `build/s343-final.log`.

## Pass 345

Commit `a8c686f` records [71 parameter corrections](traffic-replay-allocation-abi.md) and retains all disputed traffic entries. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 521 functions and 39,990 bytes across 13 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 28 safe and 1,528 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration345` and `build/s345-final.log`.

## Pass 349

Commit `4c21421` records [76 signature corrections](camera-track-vehicle-signatures.md) with three retained hypotheses, 750 documented checks and one newly consistent scalar declaration. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 722 functions and 59,378 bytes across 23 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,452 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration349` and `build/s349-final.log`.

## Pass 351

Commit `e7b60f1` records [63 corrections to parameters and results](vehicle-vector-result-arguments.md) and retains five conflicting signatures. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 717 functions and 65,843 bytes across 17 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,389 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration351` and `build/s351-final.log`.

## Pass 353

Commit `7c188f3` records [61 result corrections](prop-deleting-helper-results.md) and 874 documented stack checks. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 1026 functions and 91,825 bytes across 24 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,328 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration353` and `build/s353-final.log`.

## Pass 355

Commit `1116734` records [58 result changes](road-identifiers-result-widths.md) with 57 fewer uncertain findings and 932 documented checks. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 996 functions and 86,830 bytes across 26 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,271 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration355` and `build/s355-final.log`.

## Pass 357

Commit `e7c0c31` records [seven completed calling signatures](native-convention-completion.md), six additional stack checks and the remaining tail transfer. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 250 functions and 20,959 bytes across 7 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,263 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration357` and `build/s357-final.log`.

## Pass 359

Commit `359c348` records [88 signature changes](device-resource-timer-signatures.md) with 1,022 documented stack checks and 15 retained hypotheses. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 492 functions and 44,211 bytes across 11 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,173 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration359` and `build/s359-final.log`.

## Pass 361

Commit `62fbca6` records [78 signature corrections](input-prop-lua-signatures.md) with 1,100 documented stack checks. The dashboard reports 2,472 verified functions and 196,744 bytes with 631 unproven and 404 failed. The verifier retains 648 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 785 functions and 78,003 bytes across 18 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,083 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration361` and `build/s361-final.log`.

## Pass 363

Commit `16f3c06` records the [platform user scalar fallback](platform-user-deleting-destructor.md). The slot verifies two additional functions and 78 bytes. The dashboard reports 2,474 verified functions and 196,822 bytes with 629 unproven and 404 failed. The verifier retains 646 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 86 functions and 8,616 bytes across 2 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,083 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration363` and `build/s363-final.log`.

## Pass 365

Commit `68605d4` records [77 calling signatures](menu-commentary-replay-signatures.md) with 1,177 documented cleanup checks. The dashboard reports 2,474 verified functions and 196,822 bytes with 629 unproven and 404 failed. The verifier retains 646 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 734 functions and 63,362 bytes across 17 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,003 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration365` and `build/s365-final.log`.

## Pass 367

Commit `7631ad5` records [three scalar fallback identities](replay-grid-font-destructors.md), verifying four more functions and 243 bytes. The dashboard reports 2,478 verified functions and 197,065 bytes with 625 unproven and 404 failed. The verifier retains 642 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 137 functions and 9,238 bytes across 3 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,003 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration367` and `build/s367-final.log`.

## Pass 369

Commit `95eedb3` records [three slot-zero identities](scene-graphics-route-destructors.md) and verifies two additional functions and 61 bytes. The dashboard reports 2,480 verified functions and 197,126 bytes with 623 unproven and 404 failed. The verifier retains 640 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 134 functions and 10,447 bytes across 3 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 1,003 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration369` and `build/s369-final.log`.

## Pass 371

Commit `5b1aaeb` records [103 signatures](traffic-flow-player-cutscene-signatures.md) and 1,280 cumulative documented stack checks. The dashboard reports 2,480 verified functions and 197,126 bytes with 623 unproven and 404 failed. The verifier retains 640 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 850 functions and 69,740 bytes across 25 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 898 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration371` and `build/s371-final.log`.

## Pass 373

Commit `0bdb00f` records [54 audio, graphics, vehicle and track declarations](audio-graphics-vehicle-abi-373.md) and retains conflicting exports and specific callback types. The dashboard reports 2,480 verified functions and 197,126 bytes with 623 unproven and 404 failed. The verifier retains 640 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 533 functions and 49,060 bytes across 12 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 837 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration373` and `build/s373-final.log`.

## Pass 375

Commit `a886b73` records [six scalar destructor references](scalar-destructor-references-375.md) without promoting whole functions. The dashboard reports 2,480 verified functions and 197,126 bytes with 623 unproven and 404 failed. The verifier retains 640 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 259 functions and 21,339 bytes across 6 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 837 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration375` and `build/s375-final.log`.

## Pass 377

Commit `908e037` records [66 corrected declarations](receiver-and-result-checks-377.md) and retains the original hypothesis and incomplete control flow. The dashboard reports 2,480 verified functions and 197,126 bytes with 623 unproven and 404 failed. The verifier retains 640 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 902 functions and 79,780 bytes across 22 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 765 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration377` and `build/s377-final.log`.

## Pass 379

Commit `dd18e3f` records [41 supported ABI corrections](transform-handle-dispatch-379.md), including the replay checked iterator forms. The dashboard reports 2,480 verified functions and 197,126 bytes with 623 unproven and 404 failed. The verifier retains 640 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 1019 functions and 94,502 bytes across 24 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 721 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration379` and `build/s379-final.log`.

## Pass 381

Commit `ad77e2d` records the [engine slot registry layout and global](engine-slot-registry-381.md), fully verifying two replay functions and 234 bytes. The dashboard reports 2,482 verified functions and 197,360 bytes with 621 unproven and 404 failed. The verifier retains 638 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 41 functions and 2,334 bytes in one unit. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 29 safe and 721 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration381` and `build/s381-final.log`.

## Pass 383

Commit `4d2401b` records [62 ABI corrections](camera-replay-dispatch-383.md) and retains all conflicting declarations. The dashboard reports 2,482 verified functions and 197,360 bytes with 621 unproven and 404 failed. The verifier retains 638 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 1670 functions and 146,230 bytes across 43 units. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 30 safe and 658 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration383` and `build/s383-final.log`.

## Pass 385

Commit `9b80fad` corrects [callback result spelling in the ABI audit](callback-result-spelling-385.md) and adds negative controls. The dashboard reports 2,482 verified functions and 197,360 bytes with 621 unproven and 404 failed. The verifier retains 638 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 47 functions and 4,398 bytes in one unit. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 30 safe and 658 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration385` and `build/s385-final.log`.

## Pass 387

Commit `b40fbe2` records the [Evidence Board pointer and alias](evidence-board-storage-387.md) and adds one fully verified function covering 72 bytes. The dashboard reports 2,483 verified functions and 197,432 bytes with 620 unproven and 404 failed. The verifier retains 637 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 48 functions and 4,325 bytes in one unit. All 3,507 masked matches and 303,165 bytes reproduced. All 242 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 30 safe and 658 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration387` and `build/s387-final.log`.

## Pass 389

Commit `2f5bbf2` consolidates [41 repeated declarations into 15 shared declarations](shared-file-render-hash-389.md). The dashboard reports 2,483 verified functions and 197,432 bytes with 620 unproven and 404 failed. The verifier retains 637 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 840 functions and 77,793 bytes across 20 units. All 3,507 masked matches and 303,165 bytes reproduced. All 248 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 15 safe and 658 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration389` and `build/s389-final.log`.

## Pass 391

Commit `0461f6e` records [the shared declarations](shared-service-declarations-391.md) and retains two consolidation candidates. The dashboard reports 2,483 verified functions and 197,432 bytes with 620 unproven and 404 failed. The verifier retains 637 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 1464 functions and 126,839 bytes across 44 units. All 3,507 masked matches and 303,165 bytes reproduced. All 259 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 2 safe and 658 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration391` and `build/s391-final.log`.

## Pass 393

Commit `a40e7c0` adds [the offline weak alias comparison](weak-alias-replay-393.md) and ten regression tests. The dashboard reports 2,483 verified functions and 197,432 bytes with 620 unproven and 404 failed. The verifier retains 637 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 644 functions and 51,000 bytes across 15 units. All 3,507 masked matches and 303,165 bytes reproduced. All 259 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 2 safe and 658 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration393` and `build/s393-final.log`.

## Pass 395

Commit `8029259` refreshes [the current ABI report](abi-report-395.md) and preserves the 93-unit snapshot. The dashboard reports 2,483 verified functions and 197,432 bytes with 620 unproven and 404 failed. The verifier retains 637 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

Focused matching passed for 371 functions and 35,803 bytes across 9 units. All 3,507 masked matches and 303,165 bytes reproduced. All 259 headers and 105 units compiled with nine warnings, zero duplicates and unchanged Clang diagnostics. The failed link retains 2,617 names and 10,897 references. The ABI audit reported 47 confirmed, 2 safe and 658 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration395` and `build/s395-final.log`.

## Pass 398

Commit `5ac523f` fixes [verify_relocs identifier demangling](verify-relocs-identifier-398.md) for template parameter/return types and namespaced vtable symbols, with exact-alias precedence before demangling. Twenty-four call sites verify against existing confirmed `Class_Method` records, promoting 17 functions and 2,062 bytes. The dashboard reports 2,500 verified functions and 199,494 bytes with 603 unproven and 404 failed. The verifier reports 620 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

All 3,507 masked matches and 303,165 bytes remain unchanged. All 259 headers and 105 units compile with nine warnings, zero duplicates and 2,617 unresolved names across 10,897 references. The ABI audit retains 47 confirmed, 2 safe and 658 uncertain findings. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration398`.

## Pass 399

Commit `6d48453` records [28 independently proven global storage and Lua metadata identities](global-storage-identities-399.md) in `symbols/globals.jsonl` (16 new rows and 12 alias updates, preserving the Pass 360 hold on `g_RenderFrameCounter64`). `check_ledger_delta.py` verifies all 77 newly verified `.text` global operands and 11 promoted functions (+1,710 bytes). The dashboard reports 2,511 verified functions and 201,204 bytes with 592 unproven and 404 failed. The verifier reports 609 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

All 3,507 masked matches, 259 headers, 105 units, 2,617 unresolved names, ABI findings (47 confirmed, 2 safe, 658 uncertain) and UB findings remain unchanged. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration399` and `build/s399-final.log`.

## Pass 400

Commit `b0f7c1f` generalizes `check_weak_delta.py` and binds [105 verified weak scalar-deleting destructor aliases](scalar-deleting-destructors-400.md) in `symbols/functions.jsonl`, verifying 105 slot addresses, upgrading 110 `.text` provider references, and promoting 32 functions (+1,815 bytes). The dashboard reports 2,543 verified functions and 203,019 bytes with 560 unproven and 404 failed. The verifier reports 577 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

All 3,507 masked matches, 259 headers, 105 units, 2,617 unresolved names, ABI findings (47 confirmed, 2 safe, 658 uncertain) and UB findings remain unchanged. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration400` and `build/s400-final.log`.

## Pass 401

Commit `6006977` records [21 verified non-destructor vtable slot identities](vtable-slot-identities-401.md) in `symbols/functions.jsonl` (17 new rows and 4 alias updates), verifying 23 vtable slot observations and completing `??_7PlayerZapTransitionMgr@@6B@` (`0x00E2E380`) to promote two synergy functions (`0x007C18C0`, `0x007C2110`, +121 bytes). The dashboard reports 2,545 verified functions and 203,140 bytes with 558 unproven and 404 failed. The verifier reports 575 unproven and 387 failed. All 13,978 identities and 908 failed observations remain.

All 3,507 masked matches, 259 headers, 105 units, 2,617 unresolved names, ABI findings (47 confirmed, 2 safe, 658 uncertain) and UB findings remain unchanged. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration401` and `build/s401-final.log`.

## Pass 402

Commit `2174f45` fixes [two mis-anchored code-relocation DB records](failed-text-db-fixes-402.md) (`g_SplitScreenViewportRects` paired with `SplitScreenManager_IsSplitScreenActive`, and `GameplayZapTracker_Reset`), reducing failed observations from 908 to 905 and promoting three failed functions directly to full verification (+319 bytes). The dashboard reports 2,548 verified functions and 203,459 bytes with 558 unproven and 401 failed. The verifier reports 575 unproven and 384 failed.

All 3,507 masked matches, 259 headers, 105 units, 2,617 unresolved names, ABI findings (47 confirmed, 2 safe, 658 uncertain) and UB findings remain unchanged. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration402` and `build/s402-final.log`.

## Pass 403

Commit `e9c82f5` replaces `g_EmptyString` and six `.rdata` string-literal externs with inline VC9 `/GF` literals, fixes `ChunkResourceBase::LoadFromChunk` at vtable slot 0, and completes the last two safe consolidations (`_ReadWriteBarrier`, `g_ZapLeaveLevel0PlayerPosParam`) ([details](string-literals-audio-vtable-403.md)). Verified coverage rises by three functions (+245 bytes) to 2,551 verified functions and 203,704 bytes (555 unproven, 401 failed; verifier 572 unproven, 384 failed).

All 3,507 masked matches and 303,165 bytes reproduced. All 260 headers and 105 units compile with nine warnings and zero duplicates. Unresolved external names drop from 2,617 to 2,609 (-8) across 10,876 references (-21). ABI findings drop to 46 confirmed (-1), 0 safe (-2) and 658 uncertain, with 1,483 stack checks. UB findings, pointer verdicts and the 905 failed observations are unchanged. No dashboard regression or new quality issue. Private evidence is in `build/spike/integration403` and `build/s403-final.log`.

## Pass 404

Commit `04b24cb` lands cast-free provider bindings (`GraphicsManager::UpdateDynamicMeshBuffers` via shared `DynamicMeshFillCallbackRef.h`, `AudioManager::RemoveStreamedBank`, `MspaceTable::SetSlotThreadSafe`, `PlayerZapController::GetLevelSettings`) alongside dead-declaration and inline/template ABI cleanups ([details](landed-provider-bindings-404.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Verified coverage holds at 2,551 verified functions and 203,704 bytes (555 unproven, 401 failed; verifier 572 unproven, 384 failed; 905 failed observations), with call review notes down by 7 (2,822 -> 2,815) and aliases down by 1 (253 -> 252). All 261 headers and 105 units compile with nine warnings and zero duplicates. Unresolved external names drop from 2,609 to 2,603 (-6). ABI uncertain findings drop from 658 to 630 (-28), with 46 confirmed and 0 safe. UB findings (1,156), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration404`.

## Pass 405

Commit `1b8080f` unifies cross-TU `alignment` layouts across 20 headers and `vehicle_spec_vsct.cpp` (including `UidTable::m_entries[1]`, `CityLockManager`, `FrontendOverlayManager`, `MmDkPage`, `PauseMapFlowState`, `PlayerGamePlay`, `PropFragmentManager`, and 15 partial-layout/stub upgrades) ([details](alignment-cleanups-405.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Verified coverage holds at 2,551 verified functions and 203,704 bytes (555 unproven, 401 failed; verifier 572 unproven, 384 failed; 905 failed observations). All 261 headers and 105 units compile with nine warnings, zero duplicates and 2,603 unresolved external names. ABI confirmed conflicts drop from 46 to 45 (-1, resolving `g_UidTable` `global-size`), safe stays 0, and uncertain drops from 630 to 622 (-8 `alignment`). UB findings drop from 1,156 to 1,155 (-1 `LOW unchecked-layout` on `FrontendOverlayManager`), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration405`.

## Pass 406

Commit `dfe6f28` lands the zero-regression subset (`B1`, `D`, `E`, `F`, `H`, `I`) of non-ICF failed vtable slot fixes across `OrphanageAssist.h`, `CutsceneTrackCore.h`, `CutsceneTrackTypes.h`, `FrontendSingleplayerHud.h`, `CameraSystem.h`, `CameraControllerScene.h`, and `ZapEventsTasks.h` ([details](vtable-slot-fixes-406.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Failed relocation observations drop from 905 to 874 (-31; vtable slots 619 -> 588 failed, 347 -> 364 verified, 581 -> 578 unproven, 910 -> 890 review), while verified function coverage holds at 2,551 verified functions and 203,704 bytes (555 unproven, 401 failed; verifier 572 unproven, 384 failed). All 261 headers and 105 units compile with nine warnings and zero duplicates. Resolved external names rise from 966 to 968 (+2) and unresolved names drop from 2,603 to 2,602 (-1). ABI findings (45 confirmed, 0 safe, 622 uncertain), UB findings (1,155), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration406`.

## Pass 407

Commit `988be5a` refactors 15 calling-convention ABI disagreements across landed functions and unused headers (7 Sub-bucket B source fixes and 8 Sub-bucket C paired `__thiscall` + `symbols/functions.jsonl` updates, keeping unmatched `0x004A27B0` held on the per-TU CI baseline gate) ([details](calling-convention-refactors-407.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,551 verified functions, 203,704 verified bytes, 555 unproven, 401 failed, 874 failed observations), CI counts (261 headers, 105 units, 9 warnings, 0 duplicates, 968 resolved, 2,602 unresolved), UB findings (1,155), and return-scan results have zero regressions. ABI `symbol-convention` disagreements drop from 33 to 18 (-15), and total uncertain findings drop from 622 to 601 (-21), with 45 confirmed and 0 safe. Pointer verdicts and steering checks pass (`docs/REMATCH.md` digest refreshed for `cockpit_occupant.cpp` with line 338 unshifted), and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration407`.

## Pass 408

Commit `a8c7dfb` reconciles 112 binary-verified `symbols/functions.jsonl` rows (12 calling-convention updates, 22 concrete-type `symbol-placeholder` updates, 75 VA-joined `symbol-incomplete`/`symbol-signature` updates, 3 name-joined `symbol-signature` updates) and 19 `symbols/fields.jsonl` width/offset rows (including `dsf_HighLevelAIRouteManager.active_count` `+0x64 -> +0x68`, preserving prior holds on `AIVehicleController.m_behaviourSubcontroller` and `GraphicsManager.backbuffer_target`) ([details](abi-ledger-reconciliation-408.md)).

All 3,507 masked matches, relocation counts (2,551 verified functions, 203,704 verified bytes, 555 unproven, 401 failed, 874 failed observations), CI counts (261 headers, 105 units, 9 warnings, 0 duplicates, 968 resolved, 2,602 unresolved), and return-scan counts (3,295 agree, 210 incomplete, 2 mismatch) are unchanged. ABI uncertain findings drop from 601 to 470 (-131), `symbol-convention` drops from 18 to 6 (-12), verified `stack_checks` rise from 1,485 to 1,578 (+93), and `UiText_FormatLocalized` becomes a new `safe` consolidation candidate (45 confirmed, 1 safe). UB findings drop from 1,155 to 1,140 (-15 MEDIUM `field-conflict` findings), no dashboard regression or quality issue appears, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration408`.

## Pass 409

Commit `fd098a3` consolidates `UiText_FormatLocalized` into `decomp/include/ui/UiTextFormat.h` and aligns four proven header `field-layout` definitions (`SingleplayerHudOnline.h` `HudMenuVars`, `UiFontDialog.h` `ErrorMessageManager.m_activePriorityQueue`, `types/include/CameraAndScheduler.h` `dsf_SimTask120Hz`, and `CommentaryManagerCore.h` `CommentaryLIABDebugState`) ([details](safe-and-field-headers-409.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,551 verified functions, 203,704 verified bytes, 555 unproven, 401 failed, 874 failed observations) and CI counts (262 headers, 105 units, 9 warnings, 0 duplicates, 968 resolved, 2,602 unresolved) have zero regressions. ABI `safe` findings drop from 1 to 0 (-1) and `uncertain` drops from 470 to 466 (-4 `field-layout`), with 45 confirmed. UB findings drop from 1,140 to 1,137 (-3 MEDIUM `field-conflict`), no dashboard regression or quality issue appears, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration409`.

## Pass 410

Commit `7d7405c` records 49 newly confirmed PC 1.04 function entries and 101 verified call aliases across 96 confirmed entries from the Wave 2 function-identity and callback audits (`000F0770`, `000F0771`, `000F0772`, `000F0773`, `000F0774`, `000F0778`), while holding `0x00BCFC90`, six TU-private synthetic `static` LTCG stubs, and all ICF/ABI-conflicting targets ([details](wave2-function-identities-410.md)).

All 3,507 masked matches and 303,165 bytes reproduced. `check_ledger_delta.py` passes with +251 verified `.text` operands, lifting verified coverage by 140 functions (+16,251 bytes) to 2,691 verified functions and 219,955 bytes (415 unproven, 401 failed; verifier 432 unproven, 384 failed; 874 failed observations unchanged). All 262 headers and 105 units compile with nine warnings, zero duplicates, 968 resolved and 2,602 unresolved external names. ABI findings hold at 45 confirmed, 0 safe and 466 uncertain while documented stack checks rise from 1,578 to 1,598 (+20). UB findings (1,137), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration410`.

## Pass 411

Commit `7212f77` records 36 verified PC 1.04 code-side vtable identities and exact slot extents in `symbols/vtables.jsonl` (`12` new `confirmed-static` rows and `24` confirmed rows upgraded with verified `slot_count`, `slots`, aliases, and static evidence), while holding 101 truncated, overextended, competing, shared-ICF, hypothesis, no-provider, synthetic-duplicate, and existing-RTTI entries ([details](code-vtable-identities-411.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Code-side `.text` vtable sites improve from 258 to 321 verified (+63), 345 to 282 unproven (-63), and 308 to 271 review (-37), with all 1,530 `vtable_slot` observations and 874 failed observations unchanged. Verified coverage rises by 2 functions (+45 bytes, via `0x00E2E428` `ZapEvent_OnLeaveLevel`) to 2,693 verified functions and 220,000 bytes (413 unproven, 401 failed; verifier 430 unproven, 384 failed). All 262 headers and 105 units compile with nine warnings, zero duplicates, 968 resolved and 2,602 unresolved external names. ABI findings (45 confirmed, 0 safe, 466 uncertain, 1,598 stack checks), UB findings (1,137), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration411`.

## Pass 412

Commit `ed031c3` reconciles 12 newly unblocked PC 1.04 ABI signatures (`000F0777`) and promotes 20 independently binary-verified `hypothesis` function rows to `confirmed-static` (`000F077A`) in `symbols/functions.jsonl`, while holding all remaining unconfirmed Gear/Orbit/Hermes/MmDk hypotheses, incomplete return paths, and binary return-type contradictions ([details](wave2-abi-hypotheses-412.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,693 verified functions, 220,000 verified bytes, 413 unproven, 401 failed; verifier 430 unproven, 384 failed; 874 failed observations) and CI counts (262 headers, 105 units, 9 warnings, 0 duplicates, 968 resolved, 2,602 unresolved) are unchanged. ABI uncertain findings drop from 466 to 433 (-33: -20 `symbol-incomplete`, -8 `symbol-signature`, -5 `symbol-placeholder`), confirmed stays 45, safe stays 0, and documented stack checks rise from 1,598 to 1,621 (+23). UB findings (1,137), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration412`.

## Pass 413

Commit `f83988a` binds 7 cast-free landed providers (`AsyncFChunkLoader::CreateRequest`, `AsyncFChunkLoader::SubmitRequest`, `ErrorMessageManager::OpenConnecting`, `PropSystem::FindAttachedProps`, `RenderBoundsBox::TransformByMatrix`, `ProfileManager::GetName`, `LevelChunkLoader::~LevelChunkLoader`) alongside 3 paired `symbols/functions.jsonl` signature updates, while holding `MenuController::~MenuController` (CI baseline on synthesized `FrontEndMenuController` dtor externals), `SNO::UnpackUpdate` (vtable slot offset mismatch), and `GameplayDrivingTracker::UnregisterCollidedVehicleListener` (dashboard `unmatched_native` monotonicity) ([details](castfree-provider-bindings-413.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Verified coverage rises by 2 functions (+366 bytes: `0x007389B0`, `0x00738A90`) to 2,695 verified functions and 220,366 bytes (411 unproven, 401 failed; verifier 428 unproven, 384 failed; 874 failed observations unchanged), with call review notes down by 12 (2,716 -> 2,704). All 262 headers and 105 units compile with nine warnings and zero duplicates; resolved external names rise from 968 to 975 (+7) and unresolved external names drop from 2,602 to 2,595 (-7). ABI uncertain findings drop from 433 to 427 (-6, 0 added) while documented stack checks rise from 1,621 to 1,623 (+2). UB findings drop from 1,137 to 1,136 (-1 `MEDIUM alignment`, removing the repository's only alignment UB finding). Pointer verdicts (`docs/REMATCH.md` digest refreshed for `HinfPropSystem.h:509` with unchanged `layout` verdict) and steering checks pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration413`.

## Pass 414

Commit `c604f4b` eliminates 53 `MEDIUM` UB findings across 36 headers (including shared global-namespace `decomp/include/common/ServiceSlotRef.h` preserving VC9 COMDAT return-type mangling) and 8 `.cpp` files (`-27 wrapper`, `-11 assume`, `-8 null-contract`, `-4 cast-view` [100% eliminated], `-2 alias`, `-1 field-conflict`), while holding `ui_font_dialog.cpp`'s `VaListHelper` stub edit on the CI `--baseline` per-COMDAT offset gate ([details](medium-ub-cleanups-414.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,695 verified functions, 220,366 verified bytes, 411 unproven, 401 failed; verifier 428 unproven, 384 failed; 874 failed observations) and ABI counts (45 confirmed, 0 safe, 427 uncertain, 1,623 stack checks) have zero regressions. All 263 headers and 105 units compile with nine warnings, zero duplicates, 975 resolved and 2,595 unresolved external names (`Gate findings: 0`). UB findings drop from 1,136 to 1,083 (-53 `MEDIUM`: 184 -> 131, 952 `LOW`, 0 `HIGH`, 0 `CRITICAL`, 0 added). Pointer verdicts (0 digest changes) and steering checks pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration414`.

## Pass 415

Commit `169f89a` records Wave 3 verified PC 1.04 relocation identities across `symbols/functions.jsonl` (+45 new `confirmed-static` rows, 61 rows updated with +64 aliases across Wwise `AK::*` PE exports `000F0780`, ctor/dtor/template calls `000F0782`, remaining calls `000F0783`, weak dtors & `@@W` adjustor thunks `000F0781`/`000F078B`, and Pass-406-unlocked non-dtor slots `000F0786`) and `symbols/globals.jsonl` (`g_UidTable` alias on `0x00FEE178` from `000F0784`), paired with the 2-line exact-symbol precedence sync in `tools/check_ledger_delta.py` ([details](wave3-relocation-identities-415.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Verified coverage rises by 70 functions (+6,753 bytes) to 2,765 verified functions and 227,119 bytes (341 unproven, 401 failed; verifier 358 unproven, 384 failed; 874 failed observations unchanged), with +119 verified `.text` call sites, +7 verified global sites, +39 verified `vtable_slot` sites, and -74 call review notes (2,704 -> 2,630). All 263 headers and 105 units compile with nine warnings, zero duplicates, 975 resolved and 2,595 unresolved external names. ABI findings hold at 45 confirmed, 0 safe and 427 uncertain while documented stack checks rise from 1,623 to 1,633 (+10). UB findings (1,083), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration415`.

## Pass 416

Commit `42a835d` extends `tools/check_abi_returns.py` with bounded matched-range tail-jump BFS and call-free unlanded leaf CFG traversal (`000F078A`, +3 unit tests) and reconciles 8 newly unlocked PC 1.04 ABI signatures in `symbols/functions.jsonl` (`000F078D`: `0x005892E0`, `0x00593350`, `0x006C0C70`, `0x0076F490`, `0x007B12E0`, `0x007CC3C0`, `0x008D0CF0`, `0x00BA13B0`) ([details](return-scan-and-abi-416.md)).

All 3,507 masked matches and 303,165 bytes reproduced. `check_abi_returns.py` agreements rise from 3,295 to 3,384 (+89) and incomplete paths drop from 210 to 121 (-89, -42.4%), with 2 mismatches unchanged and 12/12 offline tests passing. Relocation counts (2,765 verified functions, 227,119 verified bytes, 341 unproven, 401 failed; verifier 358 unproven, 384 failed; 874 failed observations) and CI counts (263 headers, 105 units, 9 warnings, 0 duplicates, 975 resolved, 2,595 unresolved) are unchanged. ABI uncertain findings drop from 427 to 419 (-8: -5 `symbol-signature`, -1 `symbol-placeholder`, -2 `symbol-incomplete`), confirmed stays 45, safe stays 0, and documented stack checks rise from 1,633 to 1,641 (+8). UB findings (1,083), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration416`.

## Pass 417

Commit `cd03ebe` fixes 135 non-ICF failed `vtable_slot` observations across five clean families (`000F0787` Families G, J, K, L, M: `IActiveLifeBehaviour`/`FlowStateBase`, `CutsceneTrackBase`, `MenuController`, `ZapTransitionTask_EnterLevel0Base`, `LoadingHintScreenBase`) with 12 genuine non-ICF `symbols/functions.jsonl` entries, 2 scalar-deleting dtor aliases, and 8 exact-extent `symbols/vtables.jsonl` entries, explicitly excluding Families A & C and all synthetic `VSlotNN` / shared-ICF stub aliases ([details](failed-vtable-slot-fixes-417.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Failed relocation observations drop from 874 to 739 (-135: `vtable_slot` 588 -> 453, `vtable_slot` review 890 -> 838 [-52]), verified fields rise by 73 (`vtable` 321 -> 337, `vtable_slot` 403 -> 460), and unproven fields drop by 4 net, while verified function coverage holds at 2,765 verified functions and 227,119 bytes (341 unproven, 401 failed; verifier 358 unproven, 384 failed). All 263 headers and 105 units compile with nine warnings and zero duplicates; resolved external names rise from 975 to 982 (+7) and unresolved external names drop from 2,595 to 2,588 (-7). ABI findings (45 confirmed, 0 safe, 419 uncertain, 1,641 stack checks), UB findings (1,083), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration417`.

## Pass 418

Commit `f6bbdcb` resolves 8 zero-CI-gate cross-TU ABI findings across 8 headers with 0 `.cpp` edits (`000F0789`: `AK::SoundEngine::RegisterGameObj` overload co-declaration, `PtrHandle<T>` and `RenderTargetHandle` default constructors / private `MinimapRenderTargetHandle` rename, `DynamicLightPodIter::operator-`, `ErrorMessageManager::OpenConnectingAscii` `0x00744FC0` overload co-declaration, `IPropSmashCallback::OnDestroy` `AnimatedPropInstance *`, and `FragmentPoolList::m_storage` `__declspec(align(8))`) ([details](cross-tu-abi-cleanups-418.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,765 verified functions, 227,119 verified bytes, 341 unproven, 401 failed; verifier 358 unproven, 384 failed; 739 failed observations) and CI counts (263 headers, 105 units, 9 warnings, 0 duplicates, 982 resolved, 2,588 unresolved) are unchanged. ABI uncertain findings drop from 419 to 411 (-8: -4 `parameter-count`, -2 `placeholder`, -1 `parameter-type`, -1 `wide-dependent` [1 -> 0]), confirmed stays 45, safe stays 0, and documented stack checks hold at 1,641. UB findings (1,083), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration418`.

## Pass 419

Commit `3901084` adds 168 PC 1.04-proven `sizeof` and 282 `offsetof` compile-time layout assertions across 30 non-PV headers (`000F078C`, strictly holding all partial/truncated stub views and pointer-review files) ([details](proven-layout-asserts-419.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,765 verified functions, 227,119 verified bytes, 341 unproven, 401 failed; verifier 358 unproven, 384 failed; 739 failed observations), CI counts (263 headers, 105 units, 9 warnings, 0 duplicates, 982 resolved, 2,588 unresolved), and ABI counts (45 confirmed, 0 safe, 411 uncertain, 1,641 stack checks) are unchanged. UB findings drop from 1,083 to 915 (-168 `LOW unchecked-layout`: 794 -> 626; 131 `MEDIUM`, 784 `LOW`, 0 added). Pointer verdicts (0 digest changes) and steering checks pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration419`.

## Pass 420

Commit `642dd1c` lands the non-stub structural cleanups from Wave 3 audit `000F0788` across 56 headers and 2 translation units (`sno_snv_managers.cpp`, `vehicle_sim_arbiter.cpp`), unifying 29 cross-TU alignment mismatches (23 `align=4` and 6 `__declspec(align(8))` records, plus a proven `offsetof(VoiceAudioStream, m_gameObjId) == 0x04` assert in `VehicleShadowEngineSlots.h`), eliminating 4 remaining `layout`-PV `MEDIUM` UB findings (`HinfPropSystem.h` alias/wrapper and paired `OrbitStringOnlineAccess.h`/`MoodLoadingOnlineError.h` wrappers via `common/ServiceSlotRef.h`), and eliminating all 3 `LOW wrapper` findings (strictly omitting all blanket stub layout assertions) ([details](alignment-and-ub-cleanups-420.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,765 verified functions, 227,119 verified bytes, 341 unproven, 401 failed; verifier 358 unproven, 384 failed; 739 failed observations) and CI counts (263 headers, 105 units, 9 warnings, 0 duplicates, 982 resolved, 2,588 unresolved) are unchanged. ABI uncertain findings drop from 411 to 382 (-29 `alignment`: 31 -> 2; 0 added), confirmed stays 45, safe stays 0, and documented stack checks hold at 1,641. UB findings drop from 915 to 908 (-4 `MEDIUM`: 131 -> 127 [-1 `alias`, -3 `wrapper`]; -3 `LOW wrapper`: 3 -> 0; `LOW unchecked-layout` steady at 626; 0 added). Pointer verdicts (`OrbitStringOnlineAccess.h` and `HinfPropSystem.h` digests refreshed with unchanged `layout` verdicts) and steering checks pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration420`.

## Pass 421

Commit `7189081` combines two disjoint Wave 4 audits (`000F079B-A1` and `000F0797`): disambiguates `AsyncTaskGroup::Release` (`0x00BC8850` 32-group pool vs `0x00BC7D20` `AsyncTaskSystem4Group_Release`), splits the genuine MSVC9 multiple-inheritance polymorphic base `0x00DE2390` (`IntrusiveRenderNode_Base_ScalarDeletingDtor` `0x00591AF0`) across `ParticleExplosions.h`, `VehicleShadowEngineSlots.h`, and `CockpitOccupant.h` (with `CollisionDebrisManager` alias on `0x00DE245C`), and binds 14 already-landed non-ICF virtual methods (`MenuController::IsPageAnimationStopped` in `MenuControllerOps.h` + 13 `MmDkResourceFactory::CreateCRes*` overrides under `__declspec(novtable) MmDkIResourceFactory` in `MmDkMenuController.h`, zero synthetic aliases) ([details](wave4-relocs-and-vtable-slots-421.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Verified coverage rises by 5 functions (+439 bytes) to 2,770 verified functions and 227,558 bytes (339 unproven [-2], 398 failed [-3]; verifier 356 unproven [-2], 381 failed [-3]), failed relocation observations drop from 739 to 736 (-3 `.text` `call`), verified fields rise by 26 (`call` +3, `vtable` +6, `vtable_slot` +17), unproven fields drop by 23 (`vtable` -6, `vtable_slot` -17), and `vtable_slot` review notes drop by 14 (838 -> 824). All 263 headers and 105 units compile with nine warnings and zero duplicates; resolved external names rise from 982 to 984 (+2) and unresolved external names drop from 2,588 to 2,574 (-14 `synthetic`: 133 -> 119, -50 unresolved sites). ABI findings (45 confirmed, 0 safe, 382 uncertain, 1,641 stack checks), UB findings (908), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration421`.

## Pass 422

Commit `e3c0ae9` combines three Wave 4 pipeline and ledger upgrades (`000F0795`, `000F0798`, `000F079A`): adds Tier 3 `walk_unlanded()` abstract interpretation to `tools/check_abi_returns.py` (+5 positive/negative test suites in `tests/test_abi_returns.py`), appends independently CFG-verified static exit-cleanup evidence to 76 Pass-416-unlocked `confirmed-static` rows in `symbols/functions.jsonl`, and upgrades `tools/ci_compile_link_diag.py` (+ unit test) with VC9 SP1 `libcmt.lib`-proven CRT operator VAs (`0x00C28780`, `0x00C2875A`, `0x00C27A03`, `0x00C296F2`) and confirmed middleware-band DB checks paired with 12 `confirmed-static` `TU-37:CRT`/`TU-34:OrbitMg`/`TU-39:UbisoftGear` rows and 3 `TU-34:OrbitMg` subsystem metadata updates ([details](wave4-returns-stackchecks-ownership-422.md)).

All 3,507 masked matches and 303,165 bytes reproduced. `check_abi_returns.py` agreements rise from 3,384 to 3,429 (+45) and incomplete paths drop from 121 to 76 (-45, -37.2%; 2 mismatches unchanged, 17/17 tests pass). Verified coverage rises by 1 function (+46 bytes, `0x004A3440` via `Orbit_ThrowOutOfRange` at `0x00B89C80`) to 2,771 verified functions and 227,604 bytes (338 unproven [-1], 398 failed; verifier 355 unproven [-1], 381 failed; 736 failed observations; `.text` `call` verified 6,351 -> 6,353 [+2]). All 263 headers and 105 units compile with nine warnings, zero duplicates, 984 resolved and 2,574 unresolved external names; CI `unknown_reasons.unconfirmed_import` drops from 66 to 39 (-27 names, -73 pairs, -193 sites / 70.4%) as external ownership rises from 217 to 244 (+27 names, 1,304 -> 1,497 sites) and unknown drops from 414 to 387 (982 -> 789 sites; 49/49 tests pass). ABI documented stack checks rise from 1,641 to 1,717 (+76) with 0 new findings (45 confirmed, 0 safe, 382 uncertain). UB findings (908), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration422`.

## Pass 423

Commit `2f16805` combines three Wave 4 non-PV consolidation and UB-elimination audits (`000F079A`, `000F0799`, `000F0793`): extracts 5 shared global-namespace COMDAT headers (`common/ServiceProxy.h`, `common/Vec4fInit.h`, `lua/ModuleNameBuf.h`, `common/FlowStatePtrArg.h`, `network/IsTrivialDtor.h`) consolidating 28 duplicate definitions across 24 headers, eliminates 35 `MEDIUM` UB findings (9 non-PV source cleanups + 26 sound detector false-positive fixes for flat exact-matching nested parts and literal-initialized `do-while` bounds guards with 7 positive/negative tests in `tests/test_ub_audit.py`), and eliminates 30 `LOW shift-range`/`signed-range` UB findings (9 non-PV source cleanups + 21 sound C++98/C++03 interval-analysis detector refinements with 3 test suites) ([details](wave4-comdats-and-ub-cleanups-423.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,771 verified functions, 227,604 verified bytes, 338 unproven, 398 failed; verifier 355 unproven, 381 failed; 736 failed observations) and ABI counts (45 confirmed, 0 safe, 382 uncertain, 1,717 stack checks) are unchanged. All 268 headers (+5 shared) and 105 units compile with nine warnings, zero duplicates, 984 resolved and 2,574 unresolved external names (`Gate findings: 0`). UB findings drop from 908 to 843 (-65, 0 added: `MEDIUM` 127 -> 92 [-35: -25 `field-conflict`, -8 `wrapper`, -1 `alias`, -1 `count-index`]; `LOW` 781 -> 751 [-30: -19 `signed-range`, -11 `shift-range`]). Pointer verdicts (0 digest changes) and steering checks (4 `network` registry rows refreshed) pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration423`.

## Pass 424

Commit `8a28c85` combines all three disjoint Wave 4 PC 1.04-proven compile-time layout assertion audits (`000F0790`, `000F0791`, `000F0792`) across 68 non-PV files (66 headers + 2 `.cpp` files; 226 `sizeof` + 664 `offsetof` assertions proven by `types/include/`, `symbols/fields.jsonl`, or PC 1.04 `Driver.exe`, strictly holding truncated/partial stub sizes and all PV files) and adds `DSF_LAYOUT_ASSERT` recognition to `checked_layouts()` in `tools/audit_ub_false_positives.py` (+ unit test in `tests/test_audit_ub_false_positives.py`, 52/52 OK) ([details](wave4-proven-layout-asserts-424.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,771 verified functions, 227,604 verified bytes, 338 unproven, 398 failed; verifier 355 unproven, 381 failed; 736 failed observations), CI counts (268 headers, 105 units, 9 warnings, 0 duplicates, 984 resolved, 2,574 unresolved), and ABI counts (45 confirmed, 0 safe, 382 uncertain, 1,717 stack checks) are unchanged. UB findings drop from 843 to 512 (-331 `LOW unchecked-layout`: 626 -> 295 [-52.9%]; 0 CRIT, 0 HIGH, 92 MEDIUM, 420 LOW, 0 added). Pointer verdicts (0 digest changes) and steering checks (3 registry rows refreshed) pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration424`.

## Pass 425

Commit `d38d017` combines four disjoint Wave 5 pure-ledger, canonical-registry, and pipeline upgrades (`000F07A1`, `000F07A5`, `000F07A6`, `000F07A7`, zero `decomp/` edits): adds Tier 4 Rule G (PE-exported `__cdecl` + CFG cross-check, 18/18 tests) to `tools/check_abi_returns.py`, appends independently PC 1.04 CFG-traced static exit-cleanup evidence to 26 Pass-422 Tier-3 rows in `symbols/functions.jsonl`, registers 54 independently PC 1.04-proven `confirmed-static` rows (`29` functions, `23` globals, `2` vtables; zero speculative aliases) for CI `unregistered_target_*` entries, and fixes 2 parser bugs in `tools/type_registry.py` (`36/36` tests) alongside 7 C11 headers in `types/include/` and 173 canonical type refinements + 3 Engine alias fixes in `symbols/fields.jsonl` ([details](wave5-ledger-registry-returns-425.md)).

All 3,507 masked matches and 303,165 bytes reproduced. `check_abi_returns.py` agreements rise from 3,429 to 3,431 (+2) and incomplete paths drop from 76 to 74 (-2; 2 mismatches unchanged). Relocation counts (2,771 verified functions, 227,604 verified bytes, 338 unproven, 398 failed; verifier 355 unproven, 381 failed; 736 failed observations) are unchanged. All 268 headers and 105 units compile with nine warnings, zero duplicates, 984 resolved and 2,574 unresolved external names (`Gate findings: 0`); CI `unknown_reasons.unregistered_target_in_atlas` drops from 29 to 0 (-100%) and `unregistered_target_outside_atlas` drops from 50 to 34 (-16), raising `internal` ownership from 1,943 to 1,988 (+45 names, 8,488 -> 8,555 sites) and dropping `unknown` from 387 to 342 (789 -> 722 sites). ABI documented stack checks rise from 1,717 to 1,743 (+26) with 0 new findings (45 confirmed, 0 safe, 382 uncertain). `type_registry.py` errors drop from 1,515 to 1,284 (-231) and warnings drop from 3,394 to 3,213 (-181, -412 total). UB findings (512), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration425`.

## Pass 426

Commit `5ad8c58` lands the strictly monotonic 7-family Wave 5 failed-`vtable_slot` fixes (`000F07A0` rebased from `000F0796`: `W4-1` Lua Race/Atlas, `W4-2_full` UI Controllers/Screens/Factory, `W4-3` Cutscene Tracks/Channels/Scene, `W4-4` FlowStates & `ICameraEffectListener`, `W4-5` `IZapTransitionTask` Level-5, `W4-6` `Orphanage`/`OnlineOrphanage`, and `W4-7_mono` `TrafficEvent::RemoveVehicle` + `DamageFakerVehicleList`) across 11 source/header files, 63 genuine non-ICF `symbols/functions.jsonl` rows, 11 function updates, and 1 `symbols/vtables.jsonl` slot-name sync (`0x00E30D08`), with zero synthetic positional or `/OPT:ICF` stub aliases ([details](wave5-monotonic-vtable-slots-426.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Verified coverage rises by 2 functions (+250 bytes: `0x006D6CC0` `failed -> verified`, `0x007F3900` `unproven -> verified`) to 2,773 verified functions and 227,854 bytes (337 unproven [-1], 397 failed [-1]; verifier 354 unproven [-1], 380 failed [-1]). Failed relocation observations drop from 736 to 636 (-100: `vtable_slot` 453 -> 354 [-99], `.text` `call` 199 -> 198 [-1]), verified fields rise by 115 (`vtable_slot` 477 -> 591 [+114], `.text` `call` +1), unproven fields drop by 15 (`vtable_slot` 534 -> 519), and review notes drop by 31 (`vtable_slot` 824 -> 795, `call` 2,639 -> 2,637). All 268 headers and 105 units compile with nine warnings and zero duplicates; resolved external names rise from 984 to 985 (+1) and unresolved external names drop from 2,574 to 2,569 (-5; `Gate findings: 0`). ABI findings (45 confirmed, 0 safe, 382 uncertain, 1,743 stack checks), UB findings (512), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration426`.

## Pass 427

Commit `df311df` combines two Wave 5 non-PV consolidation and UB-elimination audits (`000F07A4` and `000F07A8`) across 54 modified files and 14 new shared global-namespace headers (net -516 duplicate lines): fixes 6 cross-TU ODR size-drift bugs (`VehicleHandle`, `FloatInVec`, `RuntimePropHandle`, `ZeroVec4`, `CommonInterfaceBase`, `FrameSchedulerTaskBase`), consolidates 60 duplicate COMDAT definitions into 14 new shared headers + existing `common/IActiveLifeBehaviour.h`, and removes 3 dead unused `MEDIUM` UB items (`ViewportLayerFlagList::PushBack`, `DeferredFreeArray::PushBack`, `AnchorHandlePod`) ([details](wave5-odr-comdats-ub-427.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Failed relocation observations drop from 636 to 606 (-30 `vtable_slot`: 354 -> 324 via unified `LuaReflectionModuleBase.h`), unproven `vtable_slot` fields drop by 2 (519 -> 517), and `vtable_slot` review notes drop by 32 (795 -> 763); dashboard coverage holds at 2,773 verified functions and 227,854 bytes (337 unproven, 397 failed; verifier 355 unproven, 379 failed; 0 dashboard regressions). All 282 headers (+14 shared) and 105 units compile with nine warnings, zero duplicates, 985 resolved and 2,569 unresolved external names (`Gate findings: 0`). ABI counts (45 confirmed, 0 safe, 382 uncertain, 1,743 stack checks) are unchanged. UB findings drop from 512 to 509 (-3 `MEDIUM`: 92 -> 89 [-2 `count-index`, -1 `wrapper`]; 0 added). Pointer verdicts (0 digest changes) and steering checks (3 registry rows refreshed) pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration427`.

## Pass 428

Commit `d3326da` combines both disjoint Wave 5 PC 1.04-proven compile-time layout assertion audits (`000F07A2` and `000F07A3`) across 45 non-PV files (43 headers + 2 `.cpp` files; 63 exact `sizeof` + 489 `offsetof` assertions), applying `offsetof`-only verification to standard-layout partial/prefix views while strictly holding truncated non-standard-layout classes and all pointer-review files ([details](wave5-proven-layout-asserts-428.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,773 verified functions, 227,854 verified bytes, 337 unproven, 397 failed; verifier 355 unproven, 379 failed; 606 failed observations), CI counts (282 headers, 105 units, 9 warnings, 0 duplicates, 985 resolved, 2,569 unresolved), and ABI counts (45 confirmed, 0 safe, 382 uncertain, 1,743 stack checks) are unchanged. UB findings drop from 509 to 324 (-185 `LOW unchecked-layout`: 295 -> 110 [-62.7%]; 0 CRIT, 0 HIGH, 89 MEDIUM, 235 LOW, 0 added). Pointer verdicts (0 digest changes) and steering checks pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration428`.

## Pass 429

Commit `b24d9fb` combines four Wave 6 pure-ledger, canonical-registry, and pipeline upgrades (`000F07B0`, `000F07B3`, `000F07B5`, `000F07B7`): applies 151 canonical type/alias updates + 175 `field.name` aliases + 127 `EXACT MATCH`/PC 1.04 Capstone-proven new rows to `symbols/fields.jsonl` (`9,582 -> 9,709`) and syncs 6 `types/include/` headers (`src/dsf_profile.c`, `tests/test_reconstructions.c`), fixes AST-verified assertion-typedef detection (`-2,080` fake defs, `types 5,030 -> 2,961`), `DSF_CHECK_SIZE`, canonical typedef attribution, and `void *[N]` array refinement in `tools/type_registry.py` (`13/13` Section 7 suites / `170/170` tests), adds `+2` Tier-4 stack checks (`0x00848330`, `0x008497A0`), single-xref non-ICF `0x00782DE0` (`PlayerGamePlay_OnPlayerJoined`), `__declspec(novtable)` on dead `ZapInputComponentBase`/`LuaReflectionModuleBase` vtables, and paired-CI corroborated relocation ownership refinement in `tools/ci_compile_link_diag.py` (`50/50` + `9/9` CI tests) ([details](wave6-ledger-registry-ownership-429.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Verified coverage rises by 1 function (+195 bytes: `0x00782BA0` `PlayerGamePlay::PlayerGamePlay`) to 2,774 verified functions and 228,049 bytes (336 unproven [-1], 397 failed; verifier 354 unproven [-1], 379 failed; 606 failed observations; `vtable_slot` verified 591 -> 592 [+1]). All 282 headers and 105 units compile with nine warnings and zero duplicates; unresolved external names drop from 2,569 to 2,567 (-2; 981 resolved, `Gate findings: 0`), while CI `unknown` ownership drops from 337 to 252 (-85, -25.2%: `unique_name_candidate` 83 -> 3 [-80], `name_only` 65 -> 60 [-5]; `internal` 1,988 -> 2,071 [+83], `external` 244). ABI documented stack checks rise from 1,743 to 1,745 (+2) and `field_joins` rise from 4,234 to 4,438 (+204) with 0 new findings (45 confirmed, 0 safe, 382 uncertain). `type_registry.py` errors drop from 1,275 to 1,107 (-168) and warnings drop from 3,006 to 2,535 (-471, -639 total). UB findings (324), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration429`.

## Pass 430

Commit `8caefd7` lands the strictly monotonic 5-family Wave 6 failed-`vtable_slot` fixes (`000F07B6`: `W6-1` `LuaReflectionModuleBase::RegisterLuaDocumentation` + 5 concrete `BindToLua` overrides + `Lua_UnwrapGameVehicleOut`, `W6-2` `IVehicleManagerListener`/`IOrphanage` slots on `OnlineOrphanage`/`Orphanage`, `W6-3` `CutsceneTrack*`/`CutsceneScene`/`CutsceneEventChannel`, `W6-4` `FlowStatesScoring`/`FlowStatesTail`, and `W6-5` `IZapTransitionTask` + `??_EZapRoadTracker@@UAEPAXI@Z`) across 8 header files (zero `.cpp` edits), 41 genuine non-ICF `symbols/functions.jsonl` additions, 8 function updates, 6 `symbols/vtables.jsonl` alias/slot-name updates, and 1 `progress/matches.json` decorated symbol refresh (`0x00482090` `QAE -> UAE`), with zero synthetic positional or `/OPT:ICF` stub aliases ([details](wave6-monotonic-vtable-slots-430.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Verified coverage rises by 6 functions (+1,129 bytes: `0x006628E0`, `0x00663180`, `0x006847D0`, `0x00684A00`, `0x007B7B90`, `0x007B7CC0`) to 2,780 verified functions and 229,178 bytes (330 unproven [-6], 397 failed; verifier 348 unproven [-6], 379 failed; 0 dashboard regressions). Failed relocation observations drop from 606 to 555 (-51 `vtable_slot`: 324 -> 273), verified fields rise by 105 (`vtable_slot` 592 -> 684 [+92], `call` 6,354 -> 6,359 [+5], `vtable` 343 -> 351 [+8]), and unproven fields drop by 50 (`vtable_slot` 516 -> 479 [-37], `call` 299 -> 294 [-5], `vtable` 260 -> 252 [-8]). All 282 headers and 105 units compile with nine warnings and zero duplicates; unresolved external names drop from 2,567 to 2,564 (-3; 981 resolved, `Gate findings: 0`). ABI counts (45 confirmed, 0 safe, 382 uncertain, 1,745 stack checks), UB counts (324), pointer verdicts and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration430`.

## Pass 431

Commit `ed5f33d` lands Wave 6 shared-header layout assertions and exact PC 1.04 truncation fixes (`000F07B2`) across 70 non-PV files (39 shared headers previously lacking layout checks + 29 `decomp/include/` headers + 2 `types/include/` portable headers): adds PC 1.04-proven `DSF_LAYOUT_ASSERT` checks (`sizeof` for complete types/handles, `offsetof`-only for pointer-only service views), extends 40 truncated non-PV structs to their exact PC 1.04 `Driver.exe` `operator new` / `types/include/` sizes, and syncs tail padding on `dsf_AudioManager` (`0x954C -> 0x9550`) and `dsf_TimeMgr` (`0x198 -> 0x1A0`) ([details](wave6-shared-asserts-and-truncations-431.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,780 verified functions, 229,178 verified bytes, 330 unproven, 397 failed; verifier 348 unproven, 379 failed; 555 failed observations; 0 dashboard regressions) and CI counts (282 headers, 105 units, 9 warnings, 0 duplicates, 981 resolved, 2,564 unresolved, `Gate findings: 0`) are unchanged. UB findings drop from 324 to 287 (-37 `LOW unchecked-layout`: 110 -> 73; 0 CRIT, 0 HIGH, 89 MEDIUM, 198 LOW, 0 added). `type_registry.py` `headers_without_checks` drops from 38 to 1 (`ZapVehiclePool.h`), errors drop from 1,107 to 1,106 (-1), and warnings drop from 2,535 to 2,453 (-82; -83 total). ABI counts (45 confirmed, 0 safe, 382 uncertain, 1,745 stack checks; `field_joins` 4,438 -> 4,440 [+2]), pointer verdicts (0 digest changes), and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration431`.

## Pass 432

Commit `7ec75e2` lands Wave 6 canonical type-registry ODR fixes (`000F07B1`) across 85 non-PV files (80 modified headers/sources + 5 new standalone `/W3`-clean shared headers: `common/GamerTagManager.h`, `common/IPlatformHost.h`, `common/PlatformHost.h`, `minimap/TrafficSlotPool.h`, `world/IPropSmashCallback.h`; holding the 3 `ZapCallbackMgr` method-declaration hunks to avoid adding 2 `WeakHandle<GameVehicle>` vs `GameVehicleHandle` ABI parameter-type findings), resolving 112 cross-TU ODR diagnostics with zero pointer-review or steering-marker edits ([details](wave6-odr-fixes-432.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,780 verified functions, 229,178 verified bytes, 330 unproven, 397 failed; verifier 348 unproven, 379 failed; 555 failed observations; 0 dashboard regressions) and UB counts (287; 0 added) are unchanged. All 287 headers (+5 shared) and 105 units compile with nine warnings, zero duplicates, 981 resolved and 2,564 unresolved external names (`Gate findings: 0`). `type_registry.py` errors drop below 1,000 from 1,106 to 990 (-116), warnings drop from 2,453 to 2,447 (-6), `headers_without_checks` stays at 1 (`ZapVehiclePool.h`), and total ODR diagnostics drop from 334 to 222 (-112: `odr.typedef` 2 -> 0, `odr.incomplete` 1 -> 0, `odr.interface` 117 -> 40 [-77], `odr.layout` 214 -> 182 [-32]). ABI `uncertain` findings drop from 382 to 375 (-7, 0 added; 45 confirmed, 0 safe, 1,745 stack checks). Pointer verdicts (0 digest changes) and steering checks pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration432`.

## Pass 433

Commit `f52379f` lands Wave 6 Batch 3 non-PV shared COMDAT & duplicate header consolidation (`000F07B4`), rebased cleanly onto Pass 432 across 100 files (38 new standalone `/W3`-clean global-namespace shared headers + 62 modified headers/sources; preserving Pass 432's `ICameraRenderListener::OnCameraEvent()` alignment and zero pointer-review or steering-marker edits), consolidating 61 identical-layout types (-84 duplicate definitions) with PC 1.04-proven `DSF_LAYOUT_ASSERT` checks in every new header ([details](wave6-comdats-batch3-433.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,780 verified functions, 229,178 verified bytes, 330 unproven, 397 failed; verifier 348 unproven, 379 failed; 555 failed observations; 0 dashboard regressions) and ABI counts (45 confirmed, 0 safe, 375 uncertain, 1,745 stack checks; 0 added) are unchanged. All 325 headers (+38 shared) and 105 units compile with nine warnings, zero duplicates, 981 resolved and 2,564 unresolved external names (`Gate findings: 0`). `type_registry.py` definitions drop from 3,388 to 3,304 (-84), errors drop from 990 to 986 (-4), warnings drop from 2,447 to 2,346 (-101: `assert.missing` 909 -> 811 [-98], `layout.prefix` 123 -> 122 [-1]; -105 total), and `headers_without_checks` stays at 1 (`ZapVehiclePool.h`). UB counts hold at 287 (0 net change; 3 `LOW shift-range` lines moved verbatim with `BitFlags16` into `BitFlags16.h`). Pointer verdicts (0 digest changes) and steering checks pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration433`.

## Pass 434

Commit `9dbd3db` combines two strictly disjoint Wave 7 hardening audits (`000F07C7` and `000F07C9`): fixes `CLASS_TEMPLATE_PARTIAL_SPECIALIZATION` layout-check attribution in `tools/type_registry.py` (`41/41` `tests/test_type_registry.py`) eliminating the final unchecked header (`ZapVehiclePool.h`: `headers_without_checks` `1 -> 0`), resolves 8 zero-reloc-regression `odr.interface` diagnostics across 16 non-PV headers, applies 42 canonical updates + 14 `EXACT MATCH`/Capstone-proven new `confirmed-static` rows to `symbols/fields.jsonl` (`9,709 -> 9,723`), and atomically syncs 8 portable C11 headers in `types/include/` ([details](wave7-hwc-zero-and-fields-sync-434.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,780 verified functions, 229,178 verified bytes, 330 unproven, 397 failed; verifier 348 unproven, 379 failed; 555 failed observations; 0 dashboard regressions) and CI counts (325 headers, 105 units, 9 warnings, 0 duplicates, 981 resolved, 2,564 unresolved, `Gate findings: 0`) are unchanged. `type_registry.py` `headers_without_checks` drops to **0** (100% of 325 `decomp/include/` headers checked), errors drop from 986 to 931 (-55), and warnings drop below 2,000 from 2,346 to 1,935 (-411, -466 total: `odr.interface` 40 -> 32, `assert.missing` 811 -> 807, `field.size` 204 -> 189, `field.type` 524 -> 492, `field.name` 341 -> 230, `field.unmapped` 929 -> 633). ABI `uncertain` findings drop from 375 to 371 (-4, 0 added; 45 confirmed, 0 safe, 1,745 stack checks; `field_joins` 4,440 -> 4,692 [+252]). UB findings drop from 287 to 283 (-4 `MEDIUM field-conflict`: `MEDIUM` 89 -> 85, `field-conflict` 6 -> 2, 0 added). Pointer verdicts (0 digest changes) and steering checks pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration434`.

## Pass 435

Commit `b2e8b20` lands Wave 7 `layout.size`/`layout.align` clearance and `odr.layout` fixes (`000F07C8`) across 48 non-PV files (8 new standalone `/W3`-clean shared headers: `common/SplitScreenManager.h`, `render/EnvironmentLightingState.h`, `render/RenderView.h`, `replay/ReplayCamera.h`, `replay/ReplayEventEnvelope.h`, `replay/ReplayStreamHeader.h`, `ui/HudMenuVars.h`, `vehicle/GameVehicleTuningOverrides.h` + 34 modified headers + 6 modified `.cpp` files; zero pointer-review or steering-marker edits), eliminating 100% of `layout.size` (`4 -> 0`), 100% of `layout.align` (`3 -> 0`), and 14 `odr.layout` errors (`182 -> 168`) ([details](wave7-odr-layout-and-size-align-435.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Relocation counts (2,780 verified functions, 229,178 verified bytes, 330 unproven, 397 failed; verifier 348 unproven, 379 failed; 555 failed observations; 0 dashboard regressions) and UB counts (283; 0 added) are unchanged. All 333 headers (+8 shared) and 105 units compile with nine warnings, zero duplicates, 981 resolved and 2,564 unresolved external names (`Gate findings: 0`). `type_registry.py` `headers_without_checks` stays at **0** (100% of 333 headers checked), `layout.size` drops from 4 to 0, `layout.align` drops from 3 to 0, `odr.layout` drops from 182 to 168 (-14), errors drop from 931 to 901 (-30), and warnings drop from 1,935 to 1,903 (-32; -62 total). ABI `uncertain` findings drop from 371 to 370 (-1, 0 added; 45 confirmed, 0 safe, 1,745 stack checks). Pointer verdicts (0 digest changes) and steering checks pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration435`.

## Pass 436

Commit `a56a330` lands Wave 7 monotonic vtable-slot fixes (`000F07CA`) cleanly rebased onto Pass 435 across 23 non-PV headers (zero `.cpp` edits, zero pointer-review or steering-marker edits), 63 new PC 1.04-proven `confirmed-static` `symbols/functions.jsonl` rows (`19,468 -> 19,531`), and 8 function alias/evidence updates (zero synthetic names/aliases, zero `/OPT:ICF` stubs) ([details](wave7-vtable-slots-and-unresolved-burn-436.md)).

All 3,507 masked matches and 303,165 bytes reproduced. Verified coverage rises by 2 functions (+260 bytes: `0x0072B570` `ErrorMessageDialog_Ctor`, `0x007A0050` `TrafficPromotionArbiter_Construct`) to 2,782 verified functions and 229,438 bytes (328 unproven [-2], 397 failed; verifier 346 unproven [-2], 379 failed; 0 dashboard regressions). Failed relocation observations drop from 555 to 546 (-9 `vtable_slot`: 273 -> 264), verified `vtable_slot` fields rise by 94 (684 -> 778), unproven `vtable_slot` fields drop by 81 (479 -> 398), and `vtable_slot` review notes drop by 28 (761 -> 733). All 333 headers and 105 units compile with nine warnings and zero duplicates; unresolved external names drop below 2,500 from 2,564 to 2,493 (-71: `synthetic` 112 -> 56 [-56], `unmatched_native` 2,141 -> 2,126 [-15]; 981 resolved, `Gate findings: 0`). ABI counts (45 confirmed, 0 safe, 370 uncertain, 1,745 stack checks; 0 added), UB counts (283; 0 added), `type_registry.py` counts (901 errors, 1,903 warnings, 0 unchecked headers), pointer verdicts (0 digest changes), and steering checks have zero regressions, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration436`.

## Pass 437

Commit `f699bd2` lands the first Workstream A growth translation unit (`decomp/include/minimap/MinimapMarkerManager.h` + `decomp/src/minimap/minimap_marker_manager.cpp`), combining three strictly disjoint pure-leaf spikes (`000F07C0` [18 funcs, 1,559 B], `000F07C1` [17 funcs, 1,277 B], and `000F07D6` [44 funcs, 4,263 B]) across `0x00813EC0..0x00817F00`, adding 79 new byte-exact functions (+7,099 bytes) with two `dsf-build`-verified AOT-truncation `SIZE` boundaries (`0x00815050=0x115`, `0x00815660=0x72`) and three `/alternatename:` directives reconciling multi-signature callers ([details](growth-minimap-marker-manager-437.md)).

All 3,586 masked matches (+79) and 310,264 bytes (+7,099 B, 7.5358%) pass `landing_gate.py`. Verified coverage rises by 79 functions (+7,099 bytes) to 2,861 verified functions and 236,537 bytes (328 unproven, 397 failed; verifier 346 unproven, 379 failed; 546 failed observations; `float.verified` 448 -> 450 [+2]; 0 dashboard regressions). All 334 headers (+1) and 106 units (+1) compile with nine warnings (+0) and zero duplicates; resolved external names cross 1,000 from 981 to 1,019 (+38) and unresolved external names drop from 2,493 to 2,455 (-38: `unmatched_native` 2,126 -> 2,088, `matched_va_mismatch` 27, `synthetic` 56; only expected MSVC CRT `__fltused` sentinel on the new TU). UB counts remain 283 (0 added), confirmed ABI counts remain 45 (0 added; 416 uncertain with +44 expected C-ledger `symbol-signature` diffs on newly matched C++ methods, 1,753 stack checks [+8]), `type_registry.py` keeps 0 unchecked headers (`layout.size` 0, `layout.align` 0, 909 errors, 1,916 warnings), pointer verdicts (0 digest changes) and steering checks (`162/162` SIZE boundaries, `103/103` marked TUs, 0 errors) pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration437`.

## Pass 438

Commit `1a26562` lands 10 Workstream A growth translation units and headers across Core Math and `VehicleCore` (`000F07C4`, `000F07C5`, `000F07D8`, `000F07D9`: `core_math_leaves.cpp` [8], `game_vehicle_leaves.cpp` [10], `vehicle_actors_leaves.cpp` [20], `traffic_spooler_leaves.cpp` [4], `vehicle_manager_leaves.cpp` [9], `vehicle_containers_leaves.cpp` [11], `vehicle_spatial_grid_leaves.cpp` [11], `game_vehicle_leaves_p2.cpp` [23], `vehicle_swap_leaves.cpp` [4], `dynamic_vehicle_actor_leaves_p2.cpp` [11]), extending `types/include/GameVehicle.h` (`dsf_DynamicVehicleActor` `0x2C0 -> 0x2C8`) with binary-proven `+0x2C0 collision_blame_attacker` and `+0x2C4..+0x2C5` flags and adding 11 `/alternatename:` directives reconciling multi-signature callers ([details](growth-coremath-vehicle-leaves-438.md)).

All 3,697 masked matches (+111) and 319,859 bytes (+9,595 B, 7.7689%) pass `landing_gate.py`. Verified coverage rises by 111 functions (+9,595 bytes) to 2,972 verified functions and 246,132 bytes (328 unproven, 397 failed; verifier 346 unproven, 379 failed; 546 failed observations; 0 unproven/failed added; 0 dashboard regressions). All 344 headers (+10) and 116 units (+10) compile with nine warnings (+0) and zero duplicates; resolved external names rise from 1,019 to 1,075 (+56) and unresolved external names drop from 2,455 to 2,402 (-53: `unmatched_native` 2,088 -> 2,035, `matched_va_mismatch` 27, `synthetic` 56; `Gate findings: 0` on paired-CI). UB counts stay at 0 CRIT / 0 HIGH (86 MEDIUM, 200 LOW), confirmed ABI stays at 45 (0 added), `type_registry.py` keeps 0 unchecked headers (`layout.size` 0, `layout.align` 0, 983 errors, 2,033 warnings), pointer verdicts (0 digest changes) and steering checks (`167/167` SIZE boundaries, `112/112` marked TUs, 0 errors) pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration438`.

## Pass 439

Commit `b0a3477` lands 11 Workstream A growth translation units and 10 headers across UI/HUD (`000F07E4`), ReplayCore & Commentary (`000F07DA`), ChunkStrMath & ZLib 1.2.5 (`000F07DB`), and CoreUtils/LuaBinding (`000F07DC`), adding 122 new byte-exact functions (+12,986 bytes) across 11 TUs and crossing both 8.0% native `.text` coverage and 3,000 verified functions ([details](growth-replay-ui-zlib-utils-439.md)).

All 3,819 masked matches (+122) and 332,845 bytes (+12,986 B, 8.0843%) pass `landing_gate.py`. Verified coverage rises by 122 functions (+12,986 bytes) to 3,094 verified functions and 259,118 bytes (328 unproven, 397 failed; verifier 346 unproven, 379 failed; 546 failed observations; 0 unproven/failed added). All 354 headers (+10) and 127 units (+11) compile with nine warnings (+0) and zero duplicates; resolved external names rise from 1,075 to 1,087 (+12) and unique unresolved external names drop below 2,400 from 2,402 to 2,398 (-4: `unmatched_native` 2,035 -> 2,031, `matched_va_mismatch` 27, `synthetic` 56; `Gate findings: 0` on paired-CI; `(TU, symbol)` pair count `unresolved_references` rises 3,196 -> 3,207 due to per-TU MSVC CRT `__fltused` sentinels across the 11 new TUs). UB counts stay at 0 CRIT / 0 HIGH / 86 MEDIUM (+0; 205 LOW), `type_registry.py` keeps 0 unchecked headers (`layout.size` 0, `layout.align` 0, 1,109 errors, 2,224 warnings), pointer verdicts (0 digest changes) and steering checks (`183/183` SIZE boundaries, `123/123` marked TUs, 0 errors) pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration439`.

## Pass 440

Commit `e9e427e` lands 24 Workstream A growth translation units and 24 headers spanning high-fan-in pure leaves (`000F07C2`, `000F07C3`, `000F07C6`, `000F07CB`, `000F07CC`, `000F07CD`, `000F07D0`) and `UI_HUD_p3` (`000F07E6`), adding 211 new byte-exact functions (+11,127 bytes), crossing **4,000 matched functions** (`4,030 / 18,242` = `22.0919%` of native functions, `8.3546%` bytes), and moving `SpoolCentreManager::GetPosition` out-of-line in `LuaSpoolPropsModules.h` (zero `LNK2005`, `47/47 EXACT MATCH` preserved) ([details](growth-high-fanin-uihud-440.md)).

All 4,030 masked matches (+211) and 343,972 bytes (+11,127 B, 8.3546%) pass `landing_gate.py`. Verified coverage jumps by **217 functions** (+11,907 bytes — all 211 new functions plus 6 newly verified pre-existing callers) to **3,311 verified functions** and **271,025 bytes** (322 unproven [-6], 397 failed; verifier 340 unproven [-6], 379 failed; 546 failed observations; `call.unproven` -15, `call.verified` +37; 0 unproven/failed added; **0 dashboard regressions**). All 378 headers (+24) and 151 units (+24) compile with nine warnings (+0) and zero duplicates; resolved external names surge from 1,087 to **1,303 (+216)**, unique unresolved external names drop from 2,398 to **2,191 (-207: `unmatched_native` 2,031 -> 1,824 [-207], `matched_va_mismatch` 27, `synthetic` 56)**, and `unresolved_references` drops below 3,000 from 3,207 to **2,961 (-246)** (`Gate findings: 0` on paired-CI). UB counts stay at 0 CRIT / 0 HIGH / 86 MEDIUM (+0; 242 LOW, 0 new unchecked-layout), `type_registry.py` keeps 0 unchecked headers (`layout.size` 0, `layout.align` 0, 1,272 errors, 2,378 warnings), pointer verdicts (0 digest changes) and steering checks (`189/189` SIZE boundaries, `140/140` marked TUs, 0 errors) pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration440`.

## Pass 441

Commit `8c2df9f` lands 15 Workstream A growth translation units and 15 headers spanning Wave 8/9 1-hop callers (`000F07D2`), virtual-call/D3D9 2-hop leaves (`000F07D4`), CoreMath band leaves (`000F07D7`), and Zap/SNV band leaves (`000F07DF`, `000F07E0`), plus merges `LaggedFibRng::LaggedFibRng()` (`0x00866500`) into `decomp/src/common/chunk_rng_str_leaves.cpp` to avoid duplicating `LaggedFibRng::Seed`, adding **131 new byte-exact functions** (+11,043 bytes -> `4,161 / 18,242` = `22.81%` of native functions, `8.6228%` bytes) ([details](growth-1hop-coremath-zap-441.md)).

All 4,161 masked matches (+131) and 355,015 bytes (+11,043 B, 8.6228%) pass `landing_gate.py`. Verified coverage rises by **131 functions** (+11,043 bytes) to **3,442 verified functions** and **282,068 bytes** (322 unproven, 397 failed; verifier 340 unproven, 379 failed; 546 failed observations; `call.verified` +84, `float.verified` +55, `import.verified` +3, `simd.verified` +3, `string.verified` +3; 0 unproven/failed added; three dashboard flags for two new Windows imports). All 393 headers (+15) and 166 units (+15) compile with nine warnings (+0) and zero duplicates; resolved external names rise from 1,303 to **1,372 (+69)** and unique unresolved external names drop from 2,191 to **2,154 (-37: `unmatched_native` 1,824 -> 1,785 [-39], `matched_va_mismatch` 27, `synthetic` 56)** (`Gate findings: 0` on standalone paired CI). UB counts stay at 0 CRIT / 0 HIGH / 86 MEDIUM (+0; 243 LOW, 0 new unchecked-layout), `type_registry.py` keeps 0 unchecked headers (`layout.size` 0, `layout.align` 0, 1,379 errors, 2,526 warnings), pointer verdicts (0 digest changes, 0 unreviewed) and steering checks (`193/193` SIZE boundaries, `155/155` marked TUs, 0 hygiene warnings, 0 errors) pass, and `tests/run_all.ps1` passes. Private evidence is in `build/spike/integration441`.

The comparison with pass 440 flags the import count increase from 284 to 286 and both new names, EnterCriticalSection and WideCharToMultiByte. Their relocation targets verify. The separate CI comparison with the pass 440 baseline exits 1 on 20 new file and symbol pairs. Thirteen concern the compiler marker __fltused, three concern Windows imports and four concern existing unresolved names. The full comparison is in `build/spike/integration441/recheck-vs440/report.json`. The ABI audit reports 50 confirmed conflicts, up from 49. The added Str_CatSafe definition returns an integer while the existing callers declare void.

## Pass 442

Commit `c7e2ff6` adds [30 AI and D3D9 functions and reconciles seven ABI conflicts](ai-render-abi-442.md). All 329 focused and 4,191 full masked matches passed. The new spans add 4,426 bytes to both totals, reaching 359,441 matched bytes (8.7303%) and 286,494 verified bytes across 3,472 functions. Dashboard counts remain at 322 unproven and 397 failed. The raw verifier reports 340 unproven, 379 failed and 546 failed sites. Neither check gained a bad site.

All 397 headers and 166 units compiled with nine warnings and zero duplicates. The final link still has 2,154 unresolved names across 2,939 references. The standalone and pass 441 comparison gates both had zero findings. The dashboard shows no regressions. Confirmed ABI findings fell to 43. The UB audit reports zero critical or high findings, 86 medium and 247 low. All 199 size boundaries, 157 steering entries and both compact baselines passed verification. Private evidence is in `build/spike/integration442/`.

The full offline suite passed, including the C11 header and reconstruction tests.

## Pass 443

Commit `035e6f7` adds [15 vehicle and AI functions](vehicle-ai-abi-443.md) and resolves three more confirmed declaration conflicts. The 362 focused and 4,206 full masked matches passed. The 2,183 new bytes bring the totals to 361,624 matched bytes (8.7833%) and 288,677 verified bytes across 3,487 functions. The dashboard still counts 322 unproven and 397 failed. The raw verifier still counts 340 unproven, 379 failed and 546 failed sites.

All 399 headers and 166 units compiled with nine warnings and no duplicate definitions. Both paired comparisons and the dashboard show zero regressions. The link remains incomplete with 2,154 unresolved names. Confirmed ABI findings fell to 40 and medium UB findings stayed at 86, with none high or critical. All 201 size boundaries, 158 steering entries, 14 pointer reviews and both compact baselines passed verification. Private evidence is in `build/spike/integration443/`.

The full offline suite passed.

## Pass 444

Commit `0cd0d8c` adds [23 vehicle, garage and player analysis functions](vehicle-garage-handles-444.md). All 392 focused and 4,229 full masked matches passed. The 1,888 new bytes bring the totals to 363,512 matched bytes (8.8292%) and 290,565 verified bytes across 3,510 functions. The dashboard retains 322 unproven and 397 failed. The verifier retains 340 unproven, 379 failed and 546 failed sites.

All 401 headers and 166 units compiled with nine warnings and no duplicate symbols. The baseline comparisons, paired check and dashboard reported zero regressions. The link still has 2,154 unresolved names. Confirmed ABI findings stayed at 40. Medium UB findings dropped to 83, with zero high or critical. Registry errors fell to 1,374. All 204 size boundaries, 158 steering entries, 14 pointer reviews and both compact baselines passed verification. Private evidence is in `build/spike/integration444/`.

The full offline suite passed.

## Pass 445

Commit `26196cf` adds [22 vehicle, profiler and vector functions](vehicle-effects-profiler-445.md). The 60 focused and 4,251 full masked matches passed. The 3,277 new bytes bring the totals to 366,789 matched bytes (8.9088%) and 293,842 verified bytes across 3,532 functions. The dashboard still counts 322 unproven and 397 failed. The verifier still counts 340 unproven, 379 failed and 546 failed sites.

All 404 headers and 167 units compiled with nine warnings and zero duplicate definitions. The standalone check, paired comparisons and dashboard reported zero regressions. The link remains incomplete with 2,154 unresolved names. Confirmed ABI findings remained at 40. Medium UB findings stayed at 83 with none high or critical. All 209 size boundaries, 159 steering entries, 14 pointer reviews and both compact baselines passed verification. Private evidence is in `build/spike/integration445/`.

The full offline suite passed.
## Pass 446

Commit `2aca8c5` adds [29 AI, audio, icon and high-fan-in provider functions and aligns `GameVehicle::GetSpatialRoadProxy`](ai-audio-providers-abi-446.md). All 519 focused and 4,280 full masked matches passed. The 4,884 new bytes bring the totals to 371,673 matched bytes (9.0274%) and 298,726 verified bytes across 3,561 functions. The dashboard retains 322 unproven and 397 failed; the verifier retains 340 unproven, 379 failed and 546 failed sites (`aliases` drop from 235 to 234).

All 406 headers and 167 units compiled with nine warnings and zero duplicate definitions. Standalone CI, paired comparison against pass 445 and the dashboard reported zero regressions. Unique unresolved external names drop from 2,154 to 2,151 (-3: `GameplayTracking::InitEventNameMap`, `TrafficVehiclePool::InitDirtDamageTable`, `VehicleTrajectoryBuffer::ComputeLinearAccelAtIndex`). Confirmed ABI conflicts drop from 40 to 39 (9 safe, 836 uncertain), type-registry errors drop from 1,374 to 1,371 (0 unchecked headers), and UB findings stay at 0 critical, 0 high, 83 medium and 252 low. All 211 size boundaries, 159 steering entries, 15 pointer reviews (`CAkFilePackageLUT::Setup` recorded as `layout`) and both compact baselines passed verification. Private evidence is in `build/spike/integration446/`.

The full offline suite passed.
## Pass 447

Commit `64d333a` adds [97 input, cutscene, profile, D3D9 state-cache, UI and vehicle functions](input-cutscene-d3d9-ui-447.md). All 512 focused and 4,377 full masked matches passed. The 6,573 new bytes bring the totals to 378,246 matched bytes (9.1870%) and 305,299 verified bytes across 3,658 functions. The dashboard retains 322 unproven and 397 failed; the verifier retains 340 unproven, 379 failed, 546 failed sites and 234 aliases.

All 412 headers and 171 units compiled with nine warnings and zero duplicate definitions. Standalone CI, paired comparison against pass 446 and the dashboard reported zero regressions. Resolved external names rise from 1,367 to 1,370 and unique unresolved names stay at 2,151. Type-registry errors drop from 1,371 to 1,370 (0 unchecked headers), confirmed ABI conflicts stay at 39 (9 safe, 869 uncertain), and UB findings stay at 0 critical, 0 high, 83 medium and 254 low (0 parse errors). All 214 size boundaries, 163 steering entries, 15 pointer reviews and both compact baselines passed verification. Private evidence is in `build/spike/integration447/`.

The full offline suite passed.
## Pass 448

Commit `a4c29aa` adds [73 camera, LOD and D3D9 render functions and reconciles 10 render field layouts](camera-render-d3d9-448.md). All 515 focused and 4,450 full masked matches passed. The 8,616 new bytes bring the totals to 386,862 matched bytes (9.3963%) and 313,915 verified bytes across 3,731 functions. The dashboard retains 322 unproven and 397 failed; the verifier retains 340 unproven, 379 failed, 546 failed sites and 234 aliases.

All 416 headers and 173 units compiled with nine warnings and zero duplicate definitions. Standalone CI, paired comparison against pass 447 and the dashboard reported zero regressions. Resolved external names rise from 1,370 to 1,372 and unique unresolved names stay at 2,151. Type-registry errors drop from 1,370 to 1,367 (0 unchecked headers), confirmed ABI conflicts stay at 39 (9 safe, 930 uncertain), and UB findings stay at 0 critical, 0 high, 83 medium and 262 low (0 parse errors). All 221 size boundaries, 165 steering entries, 15 pointer reviews and both compact baselines passed verification. Private evidence is in `build/spike/integration448/`.

The full offline suite passed.
## Pass 449

Commit `8051a6e` adds [30 vehicle deformation, felony and minimap marker functions and lands `MinimapMarkerManager::DeleteWorldMarker`](vehicle-felony-markers-449.md). All 232 focused and 4,480 full masked matches passed. The 4,576 new bytes bring the totals to 391,438 matched bytes (9.5074%) and 318,491 verified bytes across 3,761 functions. The dashboard retains 322 unproven and 397 failed; the verifier retains 340 unproven, 379 failed, 546 failed sites and 234 aliases.

All 416 headers and 173 units compiled with nine warnings and zero duplicate definitions. Standalone CI and paired comparison against pass 448 passed with zero findings. Resolved external names rise from 1,372 to 1,373 and unique unresolved external names drop from 2,151 to 2,150 (-1: `?DeleteWorldMarker@MinimapMarkerManager@@QAEXI_N@Z` resolved; the dashboard flags `matched_va_mismatch` moving from 27 to 28 for the secondary caller spelling `?DeleteWorldMarker@MinimapMarkerManager@@QAEXHE@Z` on `0x008149C0`). Type-registry errors stay at 1,367 (0 unchecked headers), confirmed ABI conflicts stay at 39 (9 safe, 945 uncertain), and UB findings stay at 0 critical, 0 high, 83 medium and 262 low (0 parse errors). All 223 size boundaries, 165 steering entries, 15 pointer reviews and both compact baselines passed verification. Private evidence is in `build/spike/integration449/`.

The full offline suite passed.

## Pass 450

Commit `b1e0e63` adds [40 vehicle functions and aligns the route marker caller](vehicle-dynamics-markers-450.md). The 366 focused and 4,520 full masked matches passed. The new 4,988 bytes bring the total to 396,426 matched bytes (9.6286%) and 323,479 verified bytes across 3,801 functions. The dashboard counts 322 unproven and 397 failed. The verifier counts 340 unproven, 379 failed and 546 failed sites.

The pass 449 marker mismatch is resolved. Mismatched names fell to 27, unresolved names to 2,149 and relocation aliases to 233. All 417 headers and 173 units compiled with nine warnings and zero duplicates. Standalone CI, paired comparisons and the dashboard found no regressions. Confirmed ABI conflicts remained at 39, registry errors at 1,367 and medium UB findings at 83 with none high or critical. All 225 size boundaries, 165 steering entries, 15 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration450/`.

The full offline suite passed.

## Pass 451

Commit `cd0374a` adds [20 road scoring, math and provider functions](road-scoring-providers-451.md). The 456 focused and 4,540 full masked matches passed. The new 2,201 bytes bring the total to 398,627 matched bytes (9.6821%) and 325,917 verified bytes across 3,822 functions. Resolving the backward copy also verified all four sites of the existing 237-byte caller at 0x00730970. The dashboard counts 321 unproven and 397 failed. The verifier counts 339 unproven, 379 failed and 546 failed sites.

Four references resolved, leaving 2,145 unresolved names and 27 mismatches at landed addresses. All 417 headers and 174 units compiled with nine warnings and zero duplicates. Standalone CI, paired comparisons and the dashboard found no regressions. Confirmed ABI conflicts remained at 39, registry errors at 1,367 and medium UB findings at 83 with none high or critical. All 228 size boundaries, 166 steering entries, 15 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration451/`.

The full offline suite passed.

## Pass 452

Commit `363ad72` adds [11 replay, flow and resource providers](replay-flow-providers-452.md). All 423 focused and 4,551 full relocation-masked matches passed. The 1,474 new bytes bring the total to 400,101 (9.7179%). Verification covers 327,445 bytes across 3,834 functions, including the existing 54-byte replay effects caller. The dashboard counts 320 unproven and 397 failed. The verifier counts 338 unproven, 379 failed and 546 failed sites.

The link remains incomplete with 2,134 unresolved names and 27 landed address mismatches. All 417 headers and 174 units compiled with nine warnings and zero duplicates. Standalone CI, paired comparisons and the dashboard found no regressions. The shared flow state layout cleared three registry errors, leaving 1,364. The audits recorded 39 confirmed ABI conflicts and 83 medium UB findings with none high or critical. All 229 size boundaries, 166 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration452/`.

The full offline suite passed.

## Pass 453

Commit `bd5695e` adds [four transform, bounds and service functions](transform-and-service-providers-453.md). All 282 focused and 4,555 full relocation-masked matches passed. The 1,686 new bytes bring the total to 401,787 (9.7588%). Verification covers 329,131 bytes across 3,838 functions. The dashboard counts 320 unproven and 397 failed. The verifier counts 338 unproven, 379 failed and 546 failed sites.

The link still has 2,130 unresolved names and 27 landed address mismatches. All 418 headers and 174 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Consolidating the OBB declarations removed 12 repeated errors. The remaining 1,352 registry errors include four disagreements between the shared class and the ledger. Confirmed ABI conflicts stayed at 39 and medium UB findings at 83 with none high or critical. All 229 size boundaries, 167 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration453/`.

The full offline suite passed.

## Pass 454

Commit `ed36ee5` adds [seven input, package and cutscene functions](input-spool-and-upgrades-454.md). All 222 focused and 4,562 full relocation-masked matches passed. The 271 new bytes bring the total to 402,058 (9.7654%). Verification covers 329,402 bytes across 3,845 functions. The dashboard counts 320 unproven and 397 failed. The verifier counts 338 unproven, 379 failed and 546 failed sites.

Four external names resolved, leaving 2,126 unresolved names and 27 landed address mismatches. All 418 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors stayed at 1,352 and confirmed ABI conflicts at 39. Five new uncertain ABI findings bring the count to 988. Medium UB findings stayed at 83 with none high or critical. All 229 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration454/`.

The full offline suite passed.

## Pass 455

Commit `b7cb5f9` adds [six vehicle and eviction functions](vehicle-state-and-eviction-455.md). All 142 focused and 4,568 full relocation-masked matches passed. The 161 new bytes bring the total to 402,219 (9.7693%). Verification covers 329,563 bytes across 3,851 functions. The dashboard counts 320 unproven and 397 failed. The verifier counts 338 unproven, 379 failed and 546 failed sites.

Three external names resolved, leaving 2,123 unresolved names and 27 landed address mismatches. All 418 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors stayed at 1,352 and confirmed ABI conflicts at 39. Four new uncertain ABI findings bring the count to 992. Medium UB findings stayed at 83 with none high or critical. All 229 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. The separate grid review traced the dynamic package index through the active cell to a valid package. Shutdown still assumes drained requests. Private evidence is in `build/spike/integration455r/`.

The full offline suite passed.

## Pass 456

Commit `635fa7e` adds [four race and tracker functions and shares replay, tracker and RNG declarations](replay-race-and-tracker-456.md). All 424 focused and 4,572 full relocation-masked matches passed. The 380 new bytes bring the total to 402,599 (9.7785%). Verification covers 329,943 bytes across 3,855 functions. The dashboard counts 320 unproven and 397 failed. The verifier counts 338 unproven, 379 failed and 546 failed sites.

Two external names resolved, leaving 2,121 unresolved names and 27 landed address mismatches. All 422 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors fell by eight to 1,344. Confirmed ABI conflicts stayed at 39. A new equal-range signature question and removal of a tracker alignment finding left 992 uncertain. Medium UB findings stayed at 83 with none high or critical. All 230 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration456/`.

The full offline suite passed.

## Pass 457

Commit `f7fcd40` adds [six trail, animation and packed lookup functions](trails-animation-and-glut-457.md). All 164 focused and 4,578 full relocation-masked matches passed. The 183 new bytes bring total coverage to 402,782 bytes (9.7830%). Verification covers 330,126 bytes across 3,861 functions. The dashboard counts 320 unproven and 397 failed. The verifier counts 338 unproven, 379 failed and 546 failed sites.

Three external names resolved, leaving 2,118 unresolved names, 2,901 unresolved file and name pairs and 27 landed address mismatches. All 423 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors stayed at 1,344. Confirmed ABI conflicts stayed at 39. Four new uncertainties about vehicle identity, the predicate result and index widths bring the uncertain count to 996. Medium UB findings stayed at 83 with none high or critical. All 230 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration457/`.

The full offline suite passed.

## Pass 458

Commit `a8e2589` adds [the intercepted trail color loop and reconciles vehicle and lookup types](trail-color-and-layouts-458.md). All 411 focused and 4,579 full relocation-masked matches passed. The 88 new bytes bring total coverage to 402,870 bytes (9.7851%). Verification covers 330,214 bytes across 3,862 functions. The dashboard counts 320 unproven and 397 failed. The verifier counts 338 unproven, 379 failed and 546 failed sites.

The link still has 2,118 unresolved names, 2,901 unresolved file and name pairs and 27 landed address mismatches. All 425 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors fell by five to 1,339. Uncertain ABI findings fell by five to 991, with 39 confirmed conflicts unchanged. Medium UB findings stayed at 83 with none high or critical. All 231 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration458/trial04/` and `build/spike/integration458/`.

The full offline suite passed.

## Pass 459

Commit `d069c60` adds [three vehicle deletion queries and shared camera and route types](vehicle-deletion-listeners-459.md). All 112 focused and 4,582 full relocation-masked matches passed. The 149 new bytes bring coverage to 403,019 bytes (9.7887%). Verification covers 330,363 bytes across 3,865 functions. The dashboard counts 320 unproven and 397 failed. The verifier counts 338 unproven, 379 failed and 546 failed sites.

Resolving the listener query in two files leaves 2,117 unresolved names, 2,899 unresolved file and name pairs and 27 landed address mismatches. All 426 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors fell by seven to 1,332. Three signature questions and two resolved alignment findings leave 992 uncertain ABI findings and 39 confirmed conflicts. Medium UB findings stayed at 83 with none high or critical. All 232 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration459/trial03/` and `build/spike/integration459/`.

The full offline suite passed.

## Pass 460

Commit `40f18dc` adds [racer queries, wheel contact and shared render layouts](racer-queries-and-wheel-contact-460.md). All 439 focused and 4,591 full relocation-masked matches passed. The nine additions bring coverage to 403,447 bytes (9.7991%). Verification covers 330,791 bytes across 3,874 functions. The dashboard counts 320 unproven and 397 failed. The verifier counts 338 unproven, 379 failed and 546 failed sites.

Six resolved names leave 2,111 unresolved names and 2,893 file and name pairs. The 27 landed address mismatches remain. All 428 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors fell by six to 1,326. Two signature questions and one resolved alignment finding leave 993 uncertain ABI findings and 39 confirmed conflicts. Medium UB findings stayed at 83 with none high or critical. All 233 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration460/trial03/` and `build/spike/integration460/`.

The full offline suite passed.

## Pass 461

Commit `a3a332c` adds [racer removal, driven tire heat and shared HUD and lighting layouts](racer-removal-and-wheel-heat-461.md). All 292 focused and 4,596 full relocation-masked matches passed. The five additions bring coverage to 403,731 bytes (9.8060%). Verification covers 331,075 bytes across 3,879 functions. The dashboard counts 320 unproven and 397 failed. The verifier counts 338 unproven, 379 failed and 546 failed sites.

The link has 2,109 unresolved names, 2,891 file and name pairs and 27 landed address mismatches. All 429 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors fell by nine to 1,317 and warnings fell by 13 to 2,589. Uncertain ABI findings fell by three to 990. The 39 confirmed conflicts and 83 medium UB findings remain, with none high or critical. All 233 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration461/trial02/` and `build/spike/integration461/`.

The full offline suite passed.

## Pass 462

Commit `14bca36` adds [input pools, traffic lookup, vehicle lights and surface release](input-pools-traffic-lights-462.md). All 360 focused and 4,602 full relocation-masked matches passed. Six additions bring coverage to 404,151 bytes (9.8162%). Verification covers 331,495 bytes across 3,885 functions. The dashboard counts 320 unproven and 397 failed. The raw verifier counts 338 unproven, 379 failed and 546 failed sites.

The link has 2,105 unresolved names, 2,885 file and name pairs and 27 landed address mismatches. All 433 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors fell by five to 1,312 and warnings rose by two to 2,591. Uncertain ABI findings rose by three to 993. There are 39 confirmed conflicts and 83 medium UB findings, with none high or critical. All 235 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration462/trial05/` and `build/spike/integration462/`.

The full offline suite passed.

## Pass 463

Commits `067111a`, `317db69` and `396035b` cover [listener cleanup, input and rendering](listener-input-and-queue-463.md). The second excludes a menu setter outside the native bands. The third completes listener cleanup and adds logical AND evaluation. The focused checks covered 683 and 156 functions respectively. All 4,611 full relocation-masked matches passed, totaling 404,628 bytes (9.8278%). Verification covers 331,977 bytes across 3,895 functions. The dashboard counts 320 unproven and 396 failed. The raw verifier counts 338 unproven, 378 failed and 544 failed sites, down two.

The link has 2,104 unresolved names, 2,884 file and name pairs and 26 landed address mismatches. All 435 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions against pass 462. Registry errors fell by two to 1,310 with 2,591 warnings. There are 994 uncertain ABI findings, 39 confirmed conflicts and 83 medium UB findings, with none high or critical. All 235 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration463/trial11/` and `build/spike/integration463/verified/`.

The full offline suite passed.

## Pass 464

Commit `fed69a0` adds [drift thresholds, ribbon bounds, HINF unload and evaluator ownership](drift-evaluators-and-listeners-464.md) and checks the platform listener sentinel. All 185 focused and 4,624 full relocation-masked matches passed. Thirteen additions bring coverage to 404,859 bytes (9.8334%). Verification covers 332,208 bytes across 3,908 functions. The dashboard counts 320 unproven and 396 failed. The raw verifier counts 338 unproven, 378 failed and 544 failed sites.

The link has 2,104 unresolved names, 2,884 file and name pairs and 26 landed address mismatches. All 437 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors remain at 1,310 and warnings rose by one to 2,592. There are 39 confirmed and 994 uncertain ABI findings, 83 medium UB findings and none high or critical. All 235 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration464/trial07/` and `build/spike/integration464/`.

The full offline suite passed.

## Pass 465

Commit `84f37b0` adds [camera actions, vehicle controls, behaviour tree methods and bank pools](camera-controls-and-bank-pools-465.md). All 453 focused and 4,698 full relocation-masked matches passed. The 74 additions bring coverage to 406,134 bytes (9.8644%). Verification covers 333,483 bytes across 3,982 functions. The dashboard counts 320 unproven and 396 failed. The raw verifier counts 338 unproven, 378 failed and 544 failed sites.

The two commentary pool constructors now resolve. The link still has 2,102 unresolved names, 2,882 file and name pairs and 26 landed address mismatches. All 443 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Sharing GearArray reduced registry errors to 1,309. There are 2,605 registry warnings, 39 confirmed and 1,006 uncertain ABI findings, 83 medium and 270 low UB findings and none high or critical. All 237 size boundaries, 168 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration465/trial07/` and `build/spike/integration465/`.

The full offline suite passed.

## Pass 466

Commit `f4a6487` adds [road scoring, network state and lighting](road-scoring-and-shared-layouts-466.md). All 283 focused and 4,729 full relocation-masked matches passed. The 31 additions bring coverage to 406,584 bytes (9.8753%). Verification covers 333,933 bytes across 4,013 functions. The dashboard counts 320 unproven and 396 failed. The raw verifier counts 338 unproven, 378 failed and 544 failed sites.

Both simulation score predicates now resolve. The link still has 2,100 unresolved names, 2,880 file and name pairs and 26 landed address mismatches. All 445 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. Registry errors fell to 1,307 and warnings to 2,603. The audit reports 39 confirmed and 1,010 uncertain ABI findings. Six new uncertain signatures and two removed alignment findings account for the change in uncertain findings. UB counts remain at 83 medium, 270 low and none high or critical. All 239 size boundaries, 169 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration466/trial05/` and `build/spike/integration466/`.

The full offline suite passed.

## Pass 467

Commit `94ea6a7` adds [profile, race and powertrain methods and fixes prop bindings](profile-race-and-prop-bindings-467.md). All 388 focused and 4,778 full relocation-masked matches passed. The 49 additions bring coverage to 407,839 bytes (9.9058%). The existing Lua prop-detachment wrapper is now verified at all eleven sites. Total verification covers 335,422 bytes across 4,063 functions. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

The link still has 2,097 unresolved names, 2,875 file and name pairs and 25 landed address mismatches. All 446 headers and 175 units compiled with nine warnings and zero duplicates. CI, paired comparisons and the dashboard found no regressions. The registry reports 1,307 errors and 2,610 warnings. ABI findings include 39 confirmed and 1,022 uncertain. There are 83 medium and 273 low UB findings and none high or critical. All 239 size boundaries, 169 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration467/trial03/` and `build/spike/integration467/`.

The full offline suite passed.

## Pass 468

Commit `87ad789` adds [stunt scoring, minimap, junction, collision and surface methods](scoring-minimap-and-audio-layouts-468.md) and unifies locale and pending-load declarations. The focused gate matched 378 functions. The full gate matched all 4,841, covering 409,266 bytes (9.9405%). All 63 additions passed relocation verification. Verified coverage is 4,126 functions and 336,849 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 451 headers and 175 units compiled with nine existing warnings and zero duplicates. There are 2,097 unresolved names, 2,875 file and name pairs and 25 landed address mismatches. CI, paired comparisons and the dashboard found no regressions. Two layout conflicts and one interface conflict were removed. The registry reports 1,304 errors and 2,660 warnings. The ABI audit counts 39 confirmed and 1,064 uncertain findings. UB findings comprise 83 medium and 276 low, none high or critical. All 263 size boundaries, 169 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration468/trial03/` and `build/spike/integration468/`.

The full offline suite passed.

## Pass 469

Commit `d767344` adds [traffic events, party flags, marker controls and render resources](traffic-events-and-render-resources-469.md). All 368 focused functions and all 4,882 tracked functions matched. The 41 additions bring coverage to 409,656 bytes (9.9499%). Relocation verification covers 4,167 functions and 337,239 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 453 headers and 175 units compiled with nine existing warnings and zero duplicates. Four traffic methods remove seven unresolved file and name pairs, leaving 2,093 names, 2,868 pairs and 25 landed address mismatches. CI, paired comparisons and the dashboard found no regressions. The registry reports 1,303 errors and 2,667 warnings after sharing the sound progression service. ABI findings include 39 confirmed and 1,079 uncertain. UB findings include 83 medium and 280 low, none high or critical. All 270 size boundaries, 169 steering entries, 17 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration469/trial04/` and `build/spike/integration469/`.

The full offline suite passed.

## Pass 470

Commit `903c9e0` adds [character events, viewport and ability methods, cutscene controls and sound bank callbacks](particle-layout-and-character-events-470.md). All 559 focused functions and all 4,912 tracked functions matched. The 30 additions bring coverage to 410,107 bytes (9.9609%). Relocation verification covers 4,197 functions and 337,690 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 458 headers and 175 units compiled with nine existing warnings and zero duplicates. Three providers remove three unresolved file and name pairs, leaving 2,090 names, 2,865 pairs and 25 landed address mismatches. CI, paired comparisons and the dashboard found no regressions. The shared particle and shadow layouts leave 1,287 registry errors and 2,667 warnings. ABI findings include 39 confirmed and 1,084 uncertain. UB findings include 83 medium and 281 low, none high or critical. All 272 size boundaries, 169 steering entries, 18 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration470/trial02/` and `build/spike/integration470/`.

The full offline suite passed.

## Pass 471

Commit `940f242` adds [scripted buffers, zap state, profile queries and vehicle methods](scripted-buffer-and-zap-471.md). All 521 focused functions and all 4,936 tracked functions matched. The 24 additions bring coverage to 410,976 bytes (9.9820%). Relocation verification covers 4,221 functions and 338,559 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 462 headers and 175 units compiled with nine existing warnings and zero duplicates. Three zap providers remove four unresolved file and name pairs, leaving 2,087 names, 2,861 pairs and 25 landed address mismatches. CI, paired comparisons and the dashboard found no regressions. Shared layouts and corrected embedded buffer extents leave 1,274 registry errors and 2,665 warnings. ABI findings include 39 confirmed and 1,082 uncertain. UB findings include 83 medium and 281 low, none high or critical. All 276 size boundaries, 170 steering entries, 18 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration471/trial05/` and `build/spike/integration471/`.

The full offline suite passed.

## Pass 472

Commit `962d105` adds [road link queries, vehicle detail slots and shared reservations](road-links-and-traffic-reservations-472.md). All 656 focused functions and all 4,951 tracked functions matched. The 15 additions bring coverage to 411,269 bytes (9.9891%). Relocation verification covers 4,236 functions and 338,852 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 469 headers and 175 units compiled with nine existing warnings and zero duplicates. The dynamic light comparator resolves one external, leaving 2,086 names, 2,860 pairs and 25 landed address mismatches. CI, paired comparisons and the dashboard found no regressions. Shared layouts leave 1,268 registry errors and 2,671 warnings. ABI findings include 39 confirmed and 1,082 uncertain. UB findings include 83 medium and 280 low, none high or critical. All 277 size boundaries, 170 steering entries, 18 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration472/trial06/` and `build/spike/integration472/`.

The full offline suite passed.

## Pass 473

Commit `084c19b` adds [shared deformation snapshots and carrier control](vehicle-snapshots-and-carriers-473.md). All 657 focused functions and all 4,960 tracked functions matched. The nine additions bring coverage to 411,461 bytes (9.9938%). Relocation verification covers 4,245 functions and 339,044 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 475 headers and 175 units compiled with nine existing warnings and zero duplicates. The deformation constructor and damage reset resolve two externals, leaving 2,084 names, 2,858 pairs and 25 landed address mismatches. CI, paired comparisons and the dashboard found no regressions. Shared layouts leave 1,256 registry errors and 2,662 warnings. ABI findings include 39 confirmed and 1,079 uncertain. UB findings include 83 medium and 281 low, none high or critical. All 277 size boundaries, 170 steering entries, 18 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration473/trial14/` and `build/spike/integration473/`.

The full offline suite passed.

## Pass 474

Commit `dcf6293` adds [streaming, input, audio and supporting methods](streaming-input-and-audio-474.md). All 351 focused functions and all 5,000 tracked functions matched. The 40 additions bring coverage to 412,672 bytes (10.0232%). Relocation verification covers 4,285 functions and 340,255 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 480 headers and 175 units compiled with nine existing warnings and zero duplicates. The link still has 2,084 names, 2,858 pairs and 25 landed address mismatches. CI, paired comparisons and the dashboard found no regressions. Shared layouts leave 1,256 registry errors and 2,666 warnings. ABI findings include 39 confirmed and 1,081 uncertain. UB findings include 83 medium and 281 low, none high or critical. All 277 size boundaries, 170 steering entries, 18 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration474/trial03/` and `build/spike/integration474/`.

The full offline suite passed.

## Pass 475

Commit `ffef416` adds [shared traffic and LOD layouts and imposter rendering](traffic-and-imposter-rendering-475.md). All 702 focused functions and all 5,031 tracked functions matched. The 31 additions bring coverage to 414,086 bytes (10.0575%). Relocation verification covers 4,316 functions and 341,669 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 487 headers and 175 units compiled with nine existing warnings and zero duplicates. The link still has 2,084 names, 2,858 pairs and 25 landed address mismatches. CI, paired comparisons and the dashboard found no regressions. Shared layouts leave 1,253 registry errors and 2,671 warnings. ABI findings include 39 confirmed and 1,083 uncertain. UB findings include 83 medium and 281 low, none high or critical. All 277 size boundaries, 170 steering entries, 18 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration475/trial04/` and `build/spike/integration475/`.

The full offline suite passed.

## Pass 476

Commit `61a333a` adds [the network directory, packet readers and matchmaking methods](network-directory-and-packets-476.md). All 304 focused functions and all 5,066 tracked functions matched. The 35 additions bring coverage to 415,258 bytes (10.0860%). Relocation verification covers 4,351 functions and 342,841 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 492 headers and 175 units compiled with nine existing warnings and zero duplicates. The link still has 2,084 names, 2,858 pairs and 25 landed address mismatches. CI, paired comparisons and the dashboard found no regressions. Shared layouts leave 1,250 registry errors and 2,678 warnings. ABI findings include 39 confirmed and 1,082 uncertain. UB findings include 83 medium and 281 low, none high or critical. All 277 size boundaries, 170 steering entries, 18 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration476/trial03/` and `build/spike/integration476/`.

The full offline suite passed.

## Pass 477

Commit `97f8ff2` adds [player lookups, statistics and traffic lane reset](player-lookups-and-statistics-477.md). All 384 focused functions and all 5,096 tracked functions matched. The 30 additions bring coverage to 416,772 bytes (10.1228%). Relocation verification covers 4,381 functions and 344,355 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 493 headers and 176 units compiled with nine existing warnings and zero duplicates. The link has 2,082 unresolved names across 2,856 pairs, including 24 mismatches for already matched addresses. The reset now calls the existing pool getter and defines the metadata count, resolving two names. CI, paired comparisons and the dashboard found no regressions. The registry reports 1,250 errors and 2,682 warnings. ABI findings include 39 confirmed and 1,093 uncertain. UB findings include 83 medium and 282 low, none high or critical. All 285 size boundaries, 171 steering entries, 18 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration477/trial02/` and `build/spike/integration477/`.

The full offline suite passed.

## Pass 478

Commit `484cb36` adds [vehicle state, AI and global storage](vehicle-state-and-global-storage-478.md). All 1,338 focused functions and all 5,133 tracked functions matched. The 37 additions bring coverage to 417,342 bytes (10.1366%). Relocation verification covers 4,418 functions and 344,925 bytes. The dashboard counts 319 unproven and 396 failed. The raw verifier counts 337 unproven, 378 failed and 544 failed sites.

All 495 headers and 176 units compiled with nine existing warnings and zero duplicates. Defining 31 zero-filled scalars removed 40 unresolved unit and symbol pairs. The link still has 2,051 unresolved names across 2,816 pairs, including 24 mismatches for already matched addresses. Both comparisons and the dashboard reported no regressions. The registry reports 1,249 errors and 2,680 warnings. The ABI report has 39 confirmed and 1,101 uncertain findings. Nine uncertain findings concern the packed damage fields, buffer types, follow controller parameters and Boolean returns. Unifying the pulse declarations cleared one alignment finding. The UB report lists 83 medium and 282 low, none high or critical. All 285 size boundaries, 171 steering entries, 18 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration478/trial05/` and `build/spike/integration478/`.

The full offline suite passed.

## Pass 479

Commit `4afaff7` unifies [occupant, camera directory and static prop layouts](shared-occupant-camera-prop-layouts-479.md). The nine focused units matched 378/378. The full tree matched 5,133/5,133 and the byte ledger is unchanged at 417,342 bytes (10.1366%). All 14,871 relocation sites agree with pass 478, with 4,418 verified functions covering 344,925 bytes. The dashboard counts 319 unproven and 396 failed functions. The raw verifier counts 337 unproven and 378 failed functions with 544 failed sites.

All 498 headers and 176 units compiled with nine existing warnings and zero duplicates. There are 2,051 unresolved names across 2,816 pairs, including 24 mismatches for already matched addresses. No comparison reported a regression. The registry dropped five errors and two warnings to 1,244 errors and 2,678 warnings. ABI findings include 39 confirmed and 1,099 uncertain. The UB audit reports 83 medium and 282 low, none high or critical. All 285 size boundaries, 171 steering rows, 18 pointer reviews and both compact baselines passed. Private evidence is in `build/spike/integration479/trial07/` and `build/spike/integration479/`.

The full offline suite and all 105 tests across the two optional live suites passed.

## Pass 480

Commit `5aecff0` [unifies road segments and adds UI state and global storage](road-segments-ui-storage-480.md). The focused run matched 1,273/1,273 functions in 27 units. All 5,166 tracked functions matched. The 33 new functions add 490 bytes, bringing the total to 417,832 (10.1485%). All 22 added relocation sites verified. Verified coverage is 4,451 functions and 345,415 bytes. Of 14,893 sites, 544 still fail verification. The raw verifier reports 337 unproven and 378 failed functions. The dashboard reports 319 unproven and 396 failed.

All 498 headers and 176 units compiled with nine existing warnings and no duplicates. The 51 global definitions and the endpoint lookup reduce the unresolved totals to 2,014 names and 2,778 pairs. There are 24 mismatches for matched addresses. No baseline regressions were reported. The registry has 1,243 errors and 2,674 warnings. The ABI report has 39 confirmed and 1,105 uncertain findings, including six new MmDk uncertainties. The UB audit reports 83 medium and 282 low, none high or critical. All 285 size boundaries, 171 steering rows, 18 pointer reviews and both compact baselines passed. Evidence is in `build/spike/integration480/trial04/` and `build/spike/integration480/`.

The full offline suite and all 105 tests across the two optional live suites passed.

## Pass 481

Commit `5f6b789` [adds behaviour tree execution, vehicle controls, replay byte swaps and audio methods](behaviour-controls-and-replay-481.md). The focused gate matched 563/563 functions in 11 units. The full gate matched all 5,206 functions. The 40 additions contribute 1,490 bytes, bringing coverage to 419,322 bytes (10.1847%). All 53 new relocation sites verified. Verified coverage is 4,491 functions and 346,905 bytes. Of 14,946 sites, 544 still fail verification. The raw verifier reports 337 unproven and 378 failed functions. The dashboard reports 319 unproven and 396 failed.

All 498 headers and 176 units compiled with nine existing warnings and no duplicates. Nine global definitions reduced the unresolved totals to 2,005 names and 2,767 pairs. There are 24 mismatches for matched addresses. The dashboard recorded no regressions. The registry has 1,243 errors and 2,675 warnings, including one new warning for the more specific vehicle control pointer. The ABI report has 39 confirmed and 1,105 uncertain findings. The UB audit reports 83 medium and 282 low, none high or critical. All 285 size boundaries, 171 steering rows, 18 pointer reviews and both compact baselines passed. Evidence is in `build/spike/integration481/trial06/` and `build/spike/integration481/`.

The full offline suite and all 105 tests across the two optional live suites passed.

## Pass 482

Commit `1605c0f` [consolidates draw-list storage and pedestrian layouts](draw-list-and-pedestrians-482.md). The focused gate matched 764/764 functions in 17 units. All 5,236 tracked functions matched. The 30 additions contributed 1,423 bytes, bringing coverage to 420,745 bytes (10.2193%). All 30 new relocation sites verified. Verified coverage is 4,521 functions and 348,328 bytes. Of 14,976 sites, 544 still fail verification. The raw verifier reports 337 unproven and 378 failed functions. The dashboard reports 319 unproven and 396 failed.

All 499 headers and 176 units compiled with nine existing warnings and no duplicates. Shared storage reduced unresolved externals to 1,996 names and 2,756 pairs, with 24 mismatches for matched addresses. The dashboard reported no regressions. The registry has 1,243 errors and 2,677 warnings, up two warnings. The ABI report has 39 confirmed and 1,110 uncertain findings, including five new uncertainties for Gear and array helper signatures. The UB audit reports 83 medium and 282 low, none high or critical. All 285 size boundaries, 171 steering rows, 18 pointer reviews and both compact baselines passed. Evidence is in `build/spike/integration482/trial05/` and `build/spike/integration482/`.

The full offline suite and all 105 tests across the two optional live suites passed.

## Pass 483

Commit `2fda6df` [consolidates road lanes, route weights and renderer state](road-lanes-and-route-weights-483.md). The focused gate matched 749/749 functions across 18 units. The 31 additions contributed 1,144 bytes. The full gate matched 5,267/5,267 functions covering 421,889 bytes (10.2471%). All 29 new relocation sites verified. The route weight corrections cleared four failed sites. Verified coverage is 4,554 functions and 349,697 bytes. Of 15,005 sites, 540 still fail. The raw verifier reports 337 unproven and 376 failed functions. The dashboard reports 319 unproven and 394 failed.

All 502 headers and 176 units compiled with nine existing warnings and no duplicate definitions. The link still has 1,972 unresolved names and 2,731 file/name pairs, including 24 names with mismatched addresses. Type registry errors fell by three to 1,240 and warnings by six to 2,671. ABI findings remain at 39 confirmed and 1,110 uncertain. The UB audit remains at 83 medium and 282 low. All 285 size boundaries, 171 steering rows, 18 pointer reviews and both compact baselines passed. The dashboard reported no regressions. Evidence is in `build/spike/integration483/trial06/` and `build/spike/integration483/`.

The full offline suite and all 105 tests across the two optional live suites passed.

## Pass 484

Commit `878d3aa` [matches Gear callbacks and separates Lua storage](gear-and-lua-storage-484.md). The focused gate matched 556/556 functions across 13 units. The 31 additions contributed 1,609 bytes. The full gate matched 5,298/5,298 functions covering 423,498 bytes (10.2861%). Both new relocation sites verified. Separating Lua entry caches from registry references and identifying the shared empty property table cleared all 48 failed global sites and 77 unproven sites. Verified coverage is 4,614 functions and 356,011 bytes. Of 15,007 sites, 492 still fail. The raw verifier reports 320 unproven and 364 failed functions. The dashboard reports 302 unproven and 382 failed.

All 503 headers and 176 units compiled with nine existing warnings and no duplicate definitions. The link still has 1,921 unresolved names and 2,680 file/name pairs, including 24 names with mismatched addresses. Type registry counts remain at 1,240 errors and 2,671 warnings. ABI uncertainties fell by seven to 1,103 with 39 confirmed findings unchanged. The UB audit remains at 83 medium and 282 low. All 285 size boundaries, 171 steering rows, 18 pointer reviews and both compact baselines passed. The dashboard reported no regressions. Evidence is in `build/spike/integration484/trial07/` and `build/spike/integration484/`.

The full offline suite and all 105 tests across the two optional live suites passed.

## Pass 485

Commit `ec3a819` [matches 33 functions and verifies engine cache and graphics storage](engine-cache-and-network-layouts-485.md). The focused gate matched 729/729 functions in 19 units. The additions contributed 1,910 bytes. The full gate matched 5,331/5,331 functions covering 425,408 bytes (10.3325%). All six new string references verified. Independent PC operands established 352 engine cache references and verified 143 additional graphics and constant references. Verified coverage is 4,687 functions and 364,412 bytes. Of 15,013 sites, 1,061 remain unproven and 492 still fail. The raw verifier reports 280 unproven and 364 failed functions. The dashboard reports 262 unproven and 382 failed.

All 504 headers and 176 units compiled with nine existing warnings and no duplicate definitions. The link still has 1,917 unresolved names and 2,673 file/name pairs, including 24 names with mismatched addresses. The type registry reports 1,240 errors and 2,670 warnings. ABI counts remain at 39 confirmed and 1,103 uncertain. The UB audit remains at 83 medium and 282 low. All 286 size boundaries, 171 steering rows, 18 pointer reviews and both compact baselines passed. The dashboard reported no regressions. Evidence is in `build/spike/integration485/trial08/` and `build/spike/integration485/`.

The full offline suite and all 105 tests across the two optional live suites passed.

## Pass 486

Commit `333dd9c` [matches 31 functions and unifies garage, Orbit and render storage](profile-garages-and-shared-storage-486.md). The focused gate matched 585/585 functions in 14 units. The additions contributed 1,889 bytes. The full gate matched 5,362/5,362 functions covering 427,297 bytes (10.3784%). All 31 additions passed relocation verification. Shared storage and array operator evidence verified 35 previously unproven sites. Of 15,038 sites, 13,520 verify, 1,026 remain unproven and 492 fail. Verified coverage is 4,729 functions and 367,094 bytes. The raw verifier reports 269 unproven and 364 failed functions. The dashboard reports 251 unproven and 382 failed.

All 505 headers and 176 units compiled with nine existing warnings and no duplicate definitions. The link still has 1,911 unresolved names and 2,666 file/name pairs, including 24 names with mismatched addresses. The type registry reports 1,240 errors and 2,667 warnings. Confirmed ABI findings fell by two to 37, with 1,103 uncertain. The UB audit remains at 83 medium and 282 low. All 286 size boundaries, 171 steering rows, 18 pointer reviews and both compact baselines passed. The dashboard reported no regressions. Evidence is in `build/spike/integration486/trial11/` and `build/spike/integration486/`.

The v4 snapshot test now counts 11 Orbit pointer observations and six render list observations per caller alongside the shared vtable providers. It retains the zero count for the reviewed 93-unit snapshot and rejects unproven or failed initializer references. The full offline suite and all 105 tests across the two optional live suites passed.

## Pass 487

Commit `d5a1d70` [matches 32 functions and verifies Gear forwarding, entry thunks and shared data](gear-proxy-and-verified-thunks-487.md). The focused gate matched 579/579 functions in 11 units. The full gate matched 5,394/5,394 functions covering 428,761 bytes (10.4140%). All 32 additions passed relocation verification and contributed 1,464 bytes. The entry thunks resolved eight failed calls and the data definitions verified seven unproven references. Of 15,042 sites, 13,539 verify, 1,019 remain unproven and 484 fail. Verified coverage reached 4,768 functions and 369,636 bytes. The raw verifier reports 267 unproven and 359 failed functions. The dashboard reports 249 unproven and 377 failed.

All 506 headers and 176 units compiled with nine existing warnings and no duplicate definitions. The link still has 1,901 unresolved names and 2,656 file/name pairs, down ten each. There are 24 matched address mismatches. The type registry reports 1,240 errors and 2,666 warnings. The ABI audit reports 37 confirmed and 1,103 uncertain findings. The UB audit remains at 83 medium and 282 low. All 286 size boundaries, 171 steering rows, 18 pointer reviews and both compact baselines passed. The dashboard reported no regressions. Evidence is in `build/spike/integration487/trial12/` and `build/spike/integration487/`.

The full offline suite and all 105 tests across the two optional live suites passed.

## Pass 488

Commit `837a8a6` [matches 31 container and AI methods and unifies Shift levels and user IDs](character-pools-and-prediction-488.md). The focused gate matched 548/548 functions in 12 units. The full gate matched 5,425/5,425 functions covering 431,765 bytes (10.4869%). All 31 additions passed relocation verification and contributed 3,004 bytes. Seven previously unproven player ID references now verify. Of 15,042 sites, 13,546 verify, 1,012 remain unproven and 484 fail. Verified coverage reached 4,800 functions and 372,783 bytes. The raw verifier reports 266 unproven and 359 failed functions. The dashboard reports 248 unproven and 377 failed.

All 509 headers and 176 units compiled with nine existing warnings and no duplicate definitions. The link still has 1,882 unresolved names and 2,636 file/name pairs, down 19 and 20 respectively. There are 24 matched address mismatches. The type registry reports 1,240 errors and 2,665 warnings. The ABI audit reports 32 confirmed and 1,103 uncertain findings. The UB audit remains at 83 medium and 282 low. All 293 size boundaries, 171 steering rows, 18 pointer reviews and both compact baselines passed. The dashboard reported no regressions. Evidence is in `build/spike/integration488/trial18/` and `build/spike/integration488/`.

The full offline suite and all 105 tests across the two optional live suites passed.
