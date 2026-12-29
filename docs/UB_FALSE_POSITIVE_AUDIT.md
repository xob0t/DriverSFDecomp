# Undefined behavior and false-positive match audit

## Current PC 1.04 source review

At `8029259`, both strict reports agree on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 259 headers, 3,507 annotations and 160 size overrides.

The [ABI reporting review](../research/abi-report-395.md) changes report presentation and path handling. All UB observations are unchanged.

## Earlier review at `a40e7c0`

At `a40e7c0`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 259 headers, 3,507 annotations and 160 size overrides.

The [weak alias comparison](../research/weak-alias-replay-393.md) changes only offline verification. The source and the UB findings are unchanged.

## Earlier review at `0461f6e`

At `0461f6e`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 259 headers, 3,507 annotations and 160 size overrides.

The [service and platform review](../research/shared-service-declarations-391.md) accounts for the two additional union markers and three refreshed pointer reviews.

## Earlier review at `2f5bbf2`

At `2f5bbf2`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 248 headers, 3,507 annotations and 160 size overrides.

The [shared declaration review](../research/shared-file-render-hash-389.md) preserves all four pointer debt decisions, including the key payload now at line 424.

## Earlier review at `b40fbe2`

At `b40fbe2`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [Evidence Board review](../research/evidence-board-storage-387.md) verifies six pointer operands while leaving dynamic replacement unproven.

## Earlier review at `9b80fad`

At `9b80fad`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [callback audit regression](../research/callback-result-spelling-385.md) preserves all current repository findings.

## Earlier review at `4d2401b`

At `4d2401b`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [camera and replay review](../research/camera-replay-dispatch-383.md) adds 57 stack checks and exposes three identical CRC declarations as a consolidation candidate.

## Earlier review at `ad77e2d`

At `ad77e2d`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [replay storage review](../research/engine-slot-registry-381.md) establishes the four-byte registry layout. The medium wrapper observation now reports one field.

## Earlier review at `dd18e3f`

At `dd18e3f`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [transform and dispatch review](../research/transform-handle-dispatch-379.md) adds 41 cleanup checks while retaining the ambiguous declarations.

## Earlier review at `908e037`

At `908e037`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [receiver and result review](../research/receiver-and-result-checks-377.md) adds 45 stack checks and preserves the existing 14 on those rows.

## Earlier review at `a886b73`

At `a886b73`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [destructor review](../research/scalar-destructor-references-375.md) verifies six slot references while retaining every owner blocker.

## Earlier review at `0bdb00f`

At `0bdb00f`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [audio and graphics review](../research/audio-graphics-vehicle-abi-373.md) adds 54 stack checks and resolves 61 ABI findings.

## Earlier review at `5b1aaeb`

At `5b1aaeb`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [traffic, flow and cutscene review](../research/traffic-flow-player-cutscene-signatures.md) adds 103 cleanup checks with the strict return issues retained.

## Earlier review at `95eedb3`

At `95eedb3`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [scene, graphics and route review](../research/scene-graphics-route-destructors.md) verifies two constructors while retaining the other table and allocator conflicts.

## Earlier review at `7631ad5`

At `7631ad5`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [replay, grid and font review](../research/replay-grid-font-destructors.md) verifies four additional owners without changing executable source.

## Earlier review at `68605d4`

At `68605d4`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [menu, commentary and replay review](../research/menu-commentary-replay-signatures.md) adds 77 cleanup checks, preserving the page field hypothesis and both partial return paths.

## Earlier review at `16f3c06`

At `16f3c06`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [platform user alias review](../research/platform-user-deleting-destructor.md) verifies two additional owners without changing their code or layout.

## Earlier review at `62fbca6`

At `62fbca6`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [input, prop and Lua review](../research/input-prop-lua-signatures.md) adds 78 documented cleanup checks and preserves conflicting calls.

## Earlier review at `359c348`

At `359c348`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [device and timer review](../research/device-resource-timer-signatures.md) adds 84 cleanups and preserves the observed EAX results of two constructors.

## Earlier review at `e7c0c31`

At `e7c0c31`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [native declaration review](../research/native-convention-completion.md) distinguishes player indices at the Lua boundary from native receivers.

## Earlier review at `1116734`

At `1116734`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [road identifier and result review](../research/road-identifiers-result-widths.md) records 58 cleanups and retains the opaque versus typed junction pointer discrepancy.

## Earlier review at `7c188f3`

At `7c188f3`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [result checks](../research/prop-deleting-helper-results.md) preserve the distinction between a returned receiver and a constructor with no declared result.

## Earlier review at `e7b60f1`

At `e7b60f1`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [vehicle and route review](../research/vehicle-vector-result-arguments.md) covers 63 new stack checks and 23 changes to result types.

## Earlier review at `4c21421`

At `4c21421`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [camera and track review](../research/camera-track-vehicle-signatures.md) documents 74 more cleanups and the two matching signed handle declarations.

## Earlier review at `a8c686f`

At `a8c686f`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [argument review](../research/traffic-replay-allocation-abi.md) adds 71 stack checks and documents three conflicting traffic declarations.

## Earlier review at `a9e58ec`

At `a9e58ec`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [argument checks](../research/menu-audio-replay-arguments.md) document 61 additional cleanups. The external tail of FindObject remains open in the strict scan.

## Earlier review at `3a5260f`

At `3a5260f`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [calling convention review](../research/uncertain-identity-abi.md) checks nine more exits and retains eight uncertain identities.

## Earlier review at `be417f3`

At `be417f3`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [argument review](../research/sector-camera-argument-checks.md) adds 60 stack checks and retains three ambiguous signatures.

## Earlier review at `e522c01`

At `e522c01`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [argument review](../research/route-resource-render-parameters.md) adds 46 cleanup checks. No UB findings changed.

## Earlier review at `46cfa09`

At `46cfa09`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [vehicle and render review](../research/vehicle-cutscene-render-results.md) adds 33 local checks without changing UB findings. Scratch pass 333 was rejected before landing.

## Earlier review at `fcb7a10`

At `fcb7a10`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [result width review](../research/result-widths-and-constructors.md) adds 46 observed checks with no UB change.

## Earlier review at `f325b64`

At `f325b64`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [result review](../research/result-uses-replay-ui.md) adds 28 observed cleanup checks. UB findings are unchanged.

## Earlier review at `f6322c8`

At `f6322c8`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [member call review](../research/member-calls-and-tail-transfers.md) adds 40 local cleanup checks and preserves six tail-only wrappers. UB findings are unchanged.

## Earlier review at `63f848e`

At `63f848e`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [profile signature review](../research/profile-method-signatures.md) records five additional cleanup checks. No UB finding changed.

## Earlier review at `265d0a0`

At `265d0a0`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [VC9 iterator review](../research/vc9-iterator-cleanup.md) corrects five stack predictions in the audit. Both strict return scans still flag two Gear helpers. The UB audit and its independent parser inputs are unchanged.

## Earlier review at `4ffd10e`

At `4ffd10e`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [scheduler and service review](../research/scheduler-service-conventions.md) retains the opaque pedestrian context, UB and layout findings.

## Earlier review at `67e0141`

At `67e0141`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [profile and lighting review](../research/profile-lighting-arguments.md) retains all UB and layout observations. The 88-byte light record is passed by value.

## Earlier review at `53181fb`

At `53181fb`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [network and vehicle review](../research/network-vehicle-arguments.md) retains UB and layout findings. Neither outgoing jump is treated as a local exit.

## Earlier review at `a97402d`

At `a97402d`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [grid heap interface review](../research/grid-heap-type-arguments.md) preserves all UB and layout findings. Neither extra argument is accessed.

## Earlier review at `b1cf536`

At `b1cf536`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [iterator and grid review](../research/iterator-grid-arguments.md) leaves UB, layout and shared-entry evidence unchanged.

## Earlier review at `aff697f`

At `aff697f`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [sky binding review](../research/sky-binding-argument.md) retains all UB and layout findings. The supplied declaration uses the existing mood type without accessing its fields.

## Earlier review at `87ebc99`

At `87ebc99`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [prop, camera and HUD review](../research/prop-camera-hud-arguments.md) leaves all layout and UB findings intact. The scalar float store has a separate historical field annotation.

## Earlier review at `c60b928`

At `c60b928`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [ability audio review](../research/ability-audio-arguments.md) preserves all UB and layout findings. Neither empty method accesses its arguments.

## Earlier review at `d70be25`

At `d70be25`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [traffic and replay review](../research/traffic-replay-service-arguments.md) preserves all UB and layout observations. The seat specification and two audio interfaces remain under review.

## Earlier review at `2ffe671`

At `2ffe671`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [minimap argument correction](../research/minimap-road-tile-arguments.md) updates the declaration and definition together. The extra header line shifts later locations without changing any UB classification.

## Earlier review at `3ab41ee`

At `3ab41ee`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [bounded switch audit](../research/bounded-switch-paths.md) retained the existing UB classifications and all reachable return sites.

## Earlier review at `6bec9e6`

At `6bec9e6`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [reachable return checker](../research/reachable-return-operands.md) adds an independent measurement. The existing ABI and UB reports stayed unchanged.

## Earlier review at `8d363a7`

At `8d363a7`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [factory and argument review](../research/factory-dispatch-arguments.md) preserves the incomplete virtual layouts and every UB observation. No implementation changed.

## Earlier review at `b84c933`

At `b84c933`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [return storage review](../research/return-storage-cleanup.md) adds twenty checked stack observations. All prior UB findings and the file reader runtime attribution are retained.

## Earlier review at `2cc02a6`

At `2cc02a6`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [argument boundary review](../research/aggregate-argument-boundaries.md) retained all UB and layout observations. Only the signature ledger and its supporting evidence changed.

## Earlier review at `83726b9`

At `83726b9`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [aggregate results review](../research/aggregate-result-callers.md) corrects fifteen ledger signatures. No UB finding or implementation changed.

## Earlier review at `481e833`

At `481e833`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [W setter calls](../research/w-component-calls.md) now have independent address evidence. The cockpit row downcast and the vehicle output downcast still lack derived-object lifetime proof. No UB findings were reclassified.

## Earlier review at `fb98610`

At `fb98610`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [minimap declaration check](../research/minimap-result-and-caller-trials.md) left all 347 COFF records and all UB findings unchanged. The rejected pointer and Lua trials are excluded.

## Earlier review at `cddbace`

At `cddbace`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The [aggregate and identifier audit](../research/aggregate-returns-and-material-uids.md) touched signature metadata only. The strict UB reports agreed on every finding and location.

## Earlier review at `7c5b6d8`

At `7c5b6d8`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The thirteen [signature corrections](../research/lua-prop-traffic-signatures.md) change only the symbol ledger. All 1,156 UB findings reproduced without any change to layout or cast classification.

## Earlier review at `b8d9a81`

At `b8d9a81`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The additional adapter extents and two binding methods leave all 1,156 findings unchanged.

## Earlier review at `e832394`

At `e832394`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The shared Lua vector and traffic pool caller labels retain all 1,156 findings. The two vector name pairs remain separate COFF externals.

## Earlier review at `7fbe9ec`

At `7fbe9ec`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 242 headers, 3,507 annotations and 160 size overrides.

The five Lua consumers use one four-float definition. The component copy is local to the spool getter. All 1,156 findings are retained and no new cast is needed.

## Earlier review at `5ab288b`

At `5ab288b`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The receiver corrections leave the 1,156 findings unchanged. The matrix setter trial remains isolated.

## Earlier review at `1d28707`

At `1d28707`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

All 1,156 findings reproduce after the menu, Lua and storage changes. The separate vector reader trial stays outside the checkpoint.

## Earlier review at `7b850d4`

At `7b850d4`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The 21 controller and listener slot records leave all 1,156 findings unchanged.

## Earlier review at `4055369`

At `4055369`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The replay cache, slow getter and migration records leave all 1,156 findings and four outstanding pointer reviews unchanged. No shared Engine layout was inferred.

## Earlier review at `1bef3bf`

At `1bef3bf`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The scoped replay check anchors two read-only objects without changing the C++ source. All 1,156 UB findings remain unchanged. The speed selector return-type question and four outstanding pointer reviews remain open.

## Earlier review at `d01fd7e`

At `d01fd7e`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

Virtual address and slot records changed only the evidence database. The comparison tool uses archived observations. The source audit retains all 1,156 findings and four outstanding pointer reviews.

## Earlier review at `e24f2e5`

At `e24f2e5`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The render dispatcher and event result corrections changed no C++ inputs. All 1,156 UB findings and the four outstanding pointer reviews remain unchanged.

## Earlier review at `fa853f9`

At `fa853f9`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The stream, boot, CPRT and component bindings changed only static records. All 1,156 findings retained their locations and severity. The four pointer reviews carrying debt remain open.

## Earlier review at `17c2935`

At `17c2935`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The cutscene record now expresses a class return and preserves the prior machine-level signature as evidence. No C++ body or storage definition changed. All 1,156 findings and four pointer debts remain.

## Earlier review at `e04cc5d`

At `e04cc5d`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The local BSS check preserves all 1,156 findings and four pointer debts. The verifier now checks section size, scope, full spelling, zero initialization and displacement bounds for explicitly reviewed local storage. It introduces no C++ changes.

## Earlier review at `7508b73`

At `7508b73`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The registration table and three function identities add static evidence. Neither provider selection nor source layout changed. Both reports reproduce the existing 1,156 findings and all four pointer debts.

## Earlier review at `dbf4b88`

At `dbf4b88`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

Three event tables and five virtual targets change only the static ledger. Both audits reproduce all 1,156 findings. All four pointer debts and all 160 size overrides are unchanged.

## Earlier review at `98ba78c`

At `98ba78c`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The device field correction changes one ledger name and reconciles it during import. All 1,156 findings retain their identities and classifications. All 18 pointer candidates remain reviewed, including four open debts. The rejected OrbitString experiment contributes no change.

## Earlier review at `b30368d`

At `b30368d`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The nine vtable observations in pass 231 correspond to five original words. All prior findings, including the open deleting-destructor issues, are retained. No compiled definitions changed.

## Earlier review at `817de5e`

At `817de5e`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

Pass 229 reconciles ten function prototypes with observed x86 calls. The changes preserve the compiled sources. No UB finding, severity, or review exemption changed.

## Earlier review at `ec3a68c`

At `ec3a68c`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

Pass 227 corrects the Lua predicate prototype in the ledger and records three global storage views. The static observations establish no new runtime behavior. All 1,156 UB findings and the existing audits remain unchanged.

## Earlier review at `2f2453c`

At `2f2453c`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

Two Lua declarations now return the signed conversion observed at 005ED928. All three uses still assign to uint32_t. The declaration correction preserved the complete COFF snapshot and all 1,156 UB findings.

## Earlier review at `883efa2`

At `883efa2`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The eight read-only Lua arrays, two map keys and four call targets in pass 219 added no compiled storage and changed no source views. All 1,156 findings reproduced without any suppression.

## Earlier review at `20a6bf2`

At `20a6bf2`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

Pass 217 links 14 references to static evidence. The graphics pointer retains its original ledger type and the level-zero references use a single existing object. All 1,156 findings replayed unchanged.

## Earlier review at `a2ec4a6`

At `a2ec4a6`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

Pass 215 adds evidence for 18 direct calls. The compiled sources and all UB findings are unchanged. No suppression or severity change was needed.

## Earlier review at `e5a3095`

At `e5a3095`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

Adding enum storage evidence left the two audit runs identical. These names distinguish the read-only arrays and the writable registry receivers. No C++ declarations, reference counts or suppressions changed.

## Earlier review at `aedfb77`

At `aedfb77`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 241 headers, 3,507 annotations and 160 size overrides.

The five Lua modules now share the eight-byte enum table and the two original entry tags. A separate layout test verifies both signed registry fields and both Register declarations in each unit. The corrected reverse lookup signature and common declarations leave all 1,156 findings unchanged.

## Earlier review at `d6d7c15`

At `d6d7c15`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 240 headers, 3,507 annotations and 160 size overrides.

The additional alias pointers and direct transfers leave all findings unchanged. The instance table storage conflicts and the return and argument disputes remain open. No C++ implementation or suppression changed.

## Earlier review at `d5ba7d3`

At `d5ba7d3`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 240 headers, 3,507 annotations and 160 size overrides.

The Lua storage additions leave all 1,156 findings unchanged. The ledger records writable pointers separately from inline arrays and registry objects. No new object definitions, initializers or suppressions were introduced.

## Earlier review at `725a16e`

At `725a16e`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 240 headers, 3,507 annotations and 160 size overrides.

Twenty direct transfers gained labels without changing C++ code. Both review runs reproduce all 1,156 findings. Signed marker identifiers, original return spellings and the uncertain cache fields remain open.

## Earlier review at `3167986`

At `3167986`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 240 headers, 3,507 annotations and 160 size overrides.

Sharing the reflected entry across five Lua units and the integer table view across three left the 1,156 findings unchanged. The earlier race and spawn stores access separate addresses. Both conflicting declarations remain under review. No severity or suppression changed.

## Earlier review at `6ace3cd`

At `6ace3cd`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The [Gear manager and call review](../research/gear-and-caller-labels.md) changes two ledgers. The allocator layout remains unresolved. All 1,156 UB findings reproduce unchanged.

## Earlier review at `af30970`

At `af30970`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The [input and transform evidence](../research/input-transform-calls.md) leaves all 1,156 UB findings and all ABI findings intact. The null render receiver remains an open safety question.

## Earlier review at `4ee385d`

At `4ee385d`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The [marker and callback review](../research/marker-callback-operands.md) preserves the existing source types. All 1,156 UB findings reproduce without any changed access, layout or lifetime classification.

## Earlier review at `5ac7e27`

At `5ac7e27`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The [direct call review](../research/direct-call-evidence.md) changed the function ledger alone among audited inputs. All 1,156 UB findings reproduce, with no offsets, pointer accesses or object lifetime changes.

## Earlier review at `9be2e30`

At `9be2e30`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

Only the global ledger and its [storage evidence](../research/cache-storage.md) changed. All 1,156 UB findings and all ABI findings reproduce. Pointer type, layout and lifetime reviews remain open.

## Earlier review at `44d5095`

At `44d5095`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The UI and global storage evidence leaves existing declarations and the interior overlay record unchanged. Every UB finding reproduces with identical severity and location. No extra padding or layout claim follows from the graphics pool base.

## Earlier review at `3e9520c`

At `3e9520c`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

Resource registration and independent Lua and physics calls identify the external entries. The existing lifetime and layout findings reproduce unchanged. The two failing raw equality controls remain visible.

## Earlier review at `bd52680`

At `bd52680`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The constructor labels describe the original destinations. No field type, size or lifetime rule changed. The two UB reports agree on all 1,156 findings. The projection layout and competing definitions stay open.

## Earlier review at `e5157a7`

At `e5157a7`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

Ordinary destructor names rely on the recorded receiver lifetime. No source or layout changed. The two UB audits agree on every finding, and the allocation and definition conflicts remain visible.

## Earlier review at `cb4a578`

At `cb4a578`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The menu request, Lua release and 14 caller records change only destination evidence. All 1,156 findings agree across scratch and checkout. The separate three-routine Lua trial added signature questions and stayed outside this checkpoint.

## Earlier review at `d0f7eb4`

At `d0f7eb4`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The table and physics records leave the UB findings unchanged. All 1,547 virtual slot observations are identical. The three external table names without providers remain outside the ledger update.

## Earlier review at `924f808`

At `924f808`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

Three function signatures now express the map receiver, embedded hash slot and returned transform buffer. No field layouts, audited call-site findings, compiler steering, pointer reviews or stack checks changed.

## Earlier review at `a983244`

At `a983244`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The two Lua provider records and 30 labels preserve the ABI and UB findings. No type layout or compiler steering changed. The imported numeric predicate prototype remains disputed.

## Earlier review at `9a28b3f`

At `9a28b3f`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The lifetime, tracker and lookup labels leave all type, layout and pointer reviews unchanged. No deleting variant was added. The channel map receiver and the resource hash return type remain under review.

## Earlier review at `98df485`

At `98df485`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

The 23 caller labels affect only ledger evidence. The paired UB reports, ABI findings, alignment checks, stack checks and pointer reviews are unchanged. F5 and F6 Lua services remain distinct. The archive and matrix labels do not merge C++ types.

## Earlier review at `8e78593`

At `8e78593`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 953 LOW** findings with no parse errors. The audit covers 105 translation units, 238 headers, 3,507 annotations and 160 size overrides.

Sharing the city lock and AI service views removed four low findings. Six barrier support records and the two AI controller field discrepancies moved to shared headers. The tracked array still includes its count (+0xC88), and the 28-byte subcontroller at +0xC8C still differs from the four-byte field entry. The controller size assertion covers only the supplied prefix. The cutscene payload calculation still uses a runtime stride and +8. That pointer debt remains open.

## Earlier review at `65ebf2f`

At `65ebf2f`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 957 LOW** findings with no parse errors. The audit covers 105 translation units, 232 headers, 3,507 annotations and 160 size overrides.

The initial pass 165 moved the generation offset into a typedef assertion outside the layout checker?s recognized forms. The new shared header uses a named static assertion for both offset and size. The camera, loading and render headers also check sizes. Six low layout findings cleared with no new findings. The resource manager declaration remains a caller view only.

## Earlier review at `2e4588b`

At `2e4588b`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 963 LOW** findings with no parse errors. The audit covers 105 translation units, 223 headers, 3,507 annotations and 160 size overrides.

The additional VC9 function labels and three aliases do not alter any existing C++ body, size or layout. The strict reports agree and no risk level or finding changed.

## Earlier review at `f0ee49e`

At `f0ee49e`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 963 LOW** findings with no parse errors. The audit covers 105 translation units, 223 headers, 3,507 annotations and 160 size overrides.

New CRT entry evidence changes the symbol ledger. The two strict scans reproduce every preceding finding, with the same boundaries and no change to any C++ record or body.

## Earlier review at `ddfb7e7`

At `ddfb7e7`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 963 LOW** findings with no parse errors. The audit covers 105 translation units, 223 headers, 3,507 annotations and 160 size overrides.

The caller-only graphics, audio, overlay and replay declarations preserve the layouts consumed by each unit. The two dynamic mesh parameter lists and both streamed bank argument types remain distinct. The two strict reports reproduce every finding from the preceding pass.

## Earlier review at `a664e05`

At `a664e05`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 963 LOW** findings with no parse errors. The audit covers 105 translation units, 218 headers, 3,507 annotations and 160 size overrides.

The two callback tracker records now check the pool and sentinel positions. The animated prop manager and instance have explicit size checks, and both handle consumers use the same pointer and generation fields. Four low layout findings cleared. No medium finding changed. This review leaves the distinct callback destructor declarations separate.

## Earlier review at `9beca44`

At `9beca44`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 967 LOW** findings with no parse errors. The audit covers 105 translation units, 214 headers, 3,507 annotations and 160 size overrides.

Eleven unchecked layout findings cleared and none were added. The shared sector descriptor, physics and list types are size checked. The proxy class and struct views retain their original VC9 decorations. The Hinf list increment was checked against its original body and remains a layout operation.

## Earlier review at `03fb867`

At `03fb867`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 978 LOW** findings with no parse errors. The audit covers 105 translation units, 209 headers, 3,507 annotations and 160 size overrides.

Eleven low findings cleared through size and offset checks and sharing. Six remaining low reports follow existing route, shader and fragment types. Both renderer copies of the ShaderParamValue union were textually identical. Their single shared definition preserves the 8-byte texture UID alignment. The camera system and fragment offsets are also checked independently with Clang.

## Earlier review at `de99eb0`

At `de99eb0`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 989 LOW** findings with no parse errors. The audit covers 105 translation units, 201 headers, 3,507 annotations and 160 size overrides.

Seven low findings cleared through shared overlay and reader declarations and checked audio and bill layouts. The 324-byte emitter array still conflicts with the 320-byte ledger span. Its final four bytes store the count. The Orbit string and ATRD offset expressions were reviewed in place and retain their layout verdicts.

## Earlier review at `954ceec`

At `954ceec`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 203 MEDIUM and 996 LOW** findings with no parse errors. The audit covers 105 translation units, 194 headers, 3,507 annotations and 160 size overrides.

One duplicate NonTrivialPtrArg report and ten low layout reports cleared after sharing and checking the camera records. The camera spline field conflict remains at +0x254 with 8,004 bytes in the source versus 7,920 in the ledger. The iterator and pointer wrapper concerns remain open. The two relocated pointer expressions retained their original bodies and verdicts.

## Earlier review at `c70de0f`

At `c70de0f`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 204 MEDIUM and 1,006 LOW** findings with no parse errors. The audit covers 105 translation units, 188 headers, 3,507 annotations and 160 size overrides.

The shared motion, vehicle provider, tracker and tile layouts cleared six low findings. The existing event map and tile list span discrepancies moved with the declarations and remain medium. The key payload stride and intrusive list increment were checked against their original bodies and retain the debt and layout verdicts respectively.

## Earlier review at `91b6de5`

At `91b6de5`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 204 MEDIUM and 1,012 LOW** findings with no parse errors. The audit covers 105 translation units, 183 headers, 3,507 annotations and 160 size overrides.

NetBitStream now checks its six fields and size, clearing one low layout finding. The deferred free count and trajectory bitset findings follow the same expressions to shared headers and remain open. The new GameVehicle offsets are verified by VC9 and independent x86 Clang layout tests.

## Earlier review at `dc73fda`

At `dc73fda`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 204 MEDIUM and 1,013 LOW** findings with no parse errors. The audit covers 105 translation units, 179 headers, 3,507 annotations and 160 size overrides.

Sharing TextureSlot, ProjectedQuadPool and SoundAudioStateService and typing the online listener removed two medium and six low findings. The paired audit found no new findings. The runtime stride in GetKeyPayload remains pointer arithmetic debt after the header move.

## Earlier review at `7468adc`

At `7468adc`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 206 MEDIUM and 1,019 LOW** findings with no parse errors. The audit covers 105 translation units, 176 headers, 3,507 annotations and 160 size overrides.

The profile, vehicle grid, Zap camera movement and Zap settings extents now agree with their field records. VC9 verifies member offsets on non-standard-layout objects, and the offline tests check the same layouts using Clang's x86 field offsets. The profile STL layout still requires VC9. The two world fragment views now share the UID at +0x78. The cockpit copy and node lifetime remain unresolved.

## Earlier review at `03035c0`

At `03035c0`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 210 MEDIUM and 1,038 LOW** findings with no parse errors. The audit covers 105 translation units, 171 headers, 3,507 annotations and 160 size overrides.

The prop provider now shares the registry layout with the runtime query. The three provider headers retain both offset checks. Only the include changed in the ATRD header. The same two accesses still require a normalized type index no higher than 18. The position getter retains its existing result-buffer signature discrepancy.

## Earlier review at `50c98bb`

At `50c98bb`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 210 MEDIUM and 1,038 LOW** findings with no parse errors. The audit covers 105 translation units, 166 headers, 3,507 annotations and 160 size overrides.

The high-level route manager spans 0x10200 bytes from AI manager +0x550. The two HUD layouts agree through the three unlock lists. The vehicle actor view covers only its first 0x58 bytes. Moving the two replicated object definitions preserved all stack checks and the outstanding component handle discrepancy.

## Earlier review at `cfd7a94`

At `cfd7a94`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 211 MEDIUM and 1,045 LOW** findings with no parse errors. The audit covers 105 translation units, 164 headers, 3,507 annotations and 160 size overrides.

QuadBatcher, the profile blob, the two physics fragment views and the prop spawn record now use their supported natural alignments. The 0x54 Zap level stride and full table offsets are checked separately from the short player view. The intrusive prop pool operation moved by 28 lines without changing its context or review.

## Earlier review at `36f66dc`

At `36f66dc`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 211 MEDIUM and 1,063 LOW** findings with no parse errors. The audit covers 105 translation units, 160 headers, 3,507 annotations and 160 size overrides.

The shared declarations preserve the recorded AI, road, traffic, particle, animation and party offsets. The two reviewed ATRD pointer operations moved by 17 lines. Their context, verdict and bound requirement did not change.

## Earlier review at `99cb7fb`

At `99cb7fb`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 211 MEDIUM and 1,070 LOW** findings with no parse errors. The audit covers 105 translation units, 153 headers, 3,507 annotations and 160 size overrides.

The new speech, mood and traffic headers preserve the existing class layouts. The callback queue still has a 64-byte array and a separate count. The independent ledger concerns about the blended state, queue and traffic AI map remain visible under their new source paths.

## Earlier review at `8492019`

At `8492019`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 211 MEDIUM and 1,081 LOW** findings with no parse errors. The audit covers 105 translation units, 150 headers, 3,507 annotations and 160 size overrides.

The two arrays of eight wheel vectors start at +0x3800 and +0x3880. Both layouts require an index below eight. Three forwarding sites lack proven bounds. The connector has a measured 24-byte stride. Checks for the bank wrapper, uploader, simulation clock and cloud renderer cover observed members without estimating full allocation sizes.

## Earlier review at `e5fe487`

At `e5fe487`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 212 MEDIUM and 1,087 LOW** findings with no parse errors. The audit covers 105 translation units, 142 headers, 3,507 annotations and 160 size overrides.

All 11 split-field findings have cleared. The two local IDs and eight active flags are separate in the HUD. Zap only models the first 12 bytes. The trajectory buffer includes its count. The runtime prop list compares links before accessing a live object. The demo map still uses end-marker casts. Two existing pointer reviews moved with the source and retain the same operations and verdicts.

## Earlier input and index review

At `8b31bd1`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 226 MEDIUM and 1,095 LOW** findings with no parse errors. The audit covers 105 translation units, 141 headers, 3,507 annotations and 160 size overrides.

Replay, sector, atlas and traffic hash maps clear one index containing the buckets and iteration head. The garage copy now targets one 84-byte list. Insertion still requires space in that 20-element list. Both count-index observations remain at the same addresses. The input manager size checks agree at 352 bytes. The world and profile declarations still have different type names.

## Earlier placement review

At `968d6cc`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 227 MEDIUM and 1,103 LOW** findings with no parse errors. The audit covers 105 translation units, 140 headers, 3,507 annotations and 160 size overrides.

VC9 emits the placement checks without explicit member address comparisons. The pathfinder saves the road ID before reusing the destination. The atlas source must remain live outside the selected free slot. Vehicle model lookup now passes a zero-initialized 16-bit index to the supplied output parameter.

## Earlier typed pool review

At `65d5342`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 252 MEDIUM and 1,103 LOW** findings with no parse errors. The audit covers 105 translation units, 140 headers, 3,507 annotations and 160 size overrides.

The packed input table and cutscene time readers use fixed-size copies. The renderer saves the next link before rewriting the packed word and constructs the destination draw record in its slot. The list changes separate links from payloads. Pool capacities, valid indices, source lengths and scratch alignment remain caller obligations. The four pointer debt decisions remain unchanged.

## Earlier scene and pool review

At `67e8d1d`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 274 MEDIUM and 1,109 LOW** findings with no parse errors. The audit covers 105 translation units, 140 headers, 3,507 annotations and 160 size overrides.

The scene map uses the same live link prefix for both insertion APIs. The iterator is constructed in the former key slot. The scoped lookup result expires before the final store through the selected entry. Typed lists distinguish payloads from sentinels in the audio, minimap and world code. The preload reader copies the two-byte character ID from its verified offset. Particle positions now use one Vec4f member. The separate physics callback change failed the slot check and remains in scratch.

## Earlier copy bounds review

At `ca0f8a9`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 285 MEDIUM and 1,111 LOW** findings with no parse errors. The audit covers 105 translation units, 139 headers, 3,507 annotations and 160 size overrides.

The tile grid stores 841 handles in one array. Initialization no longer increments a pointer past the first row. Two signed-range observations disappeared when the initializer used the array extent and tile numbering used the named grid side. The numbering remains column-first.

## Earlier endpoint and mood review

At `7986927`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 285 MEDIUM and 1,113 LOW** findings with no parse errors. The audit covers 105 translation units, 139 headers, 3,507 annotations and 160 size overrides.

The road junction list uses an eight-endpoint specialization with size and offset checks. The mood constructor and assignment copy nested prefixes of one 20-byte object. The old five-initializer union overlay no longer applies. The OrbitString read at line 730 remains debt.

## Earlier UI and leaderboard review

At `4b21a2d`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 287 MEDIUM and 1,113 LOW** findings with no parse errors. The audit covers 105 translation units, 139 headers, 3,507 annotations and 160 size overrides.

The leaderboard friend list and atlas page list no longer treat their sentinels as payload nodes. The separate road junction allocator trial stays in scratch because the cross-unit audit reported a new return type conflict.

## Earlier typed link review

At `d46f4b3`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 289 MEDIUM and 1,113 LOW** findings with no parse errors. The audit covers 105 translation units, 139 headers, 3,507 annotations and 160 size overrides.

Five medium alias findings cleared. The AI road list keeps its next pointer first. Traffic and Zap lists keep the previous pointer first. The empty sentinel stores only links in both layouts. Payload access requires a real node. The separate warning at `007712B0` moved four source lines and still refers to the same anonymous struct conversion.

## Earlier profile and vector review

At `98a2dea`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 294 MEDIUM and 1,113 LOW** findings with no parse errors. The audit covers 105 translation units, 137 headers, 3,507 annotations and 160 size overrides.

Five medium alias findings cleared. Barrier direction copies now stay within one vector type. Player position copies use individual components and zero the vertical component. The input service reads the declared Engine member at offset 0x68.

## Earlier rendering and replay review

At `5fa0682`, both strict reports agreed on **0 CRITICAL, 0 HIGH, 299 MEDIUM and 1,113 LOW** findings with no parse errors. The audit covers 105 translation units, 137 headers, 3,507 annotations and 160 size overrides.

Seven medium alias findings cleared. Replay map nodes now contain the key and value pair at offset 8. The effects list writes the free link through the same member it reads. Rendering uses the address of a real holder field or a local null holder. It reads a tagged UID's low pointer word with memcpy and uses the same holder type in the release queue and hash table. AddRef still requires a live resource. The replay pool still uses byte storage, so these static checks do not establish object lifetime.

## Earlier transform and free list review

At `269a0a9`, the strict check passed in both trees with **0 CRITICAL, 0 HIGH, 306 MEDIUM and 1,113 LOW** findings. The reports agree exactly and contain no parse errors. The scope remains 105 translation units, 137 headers, 3,507 annotations and 160 size overrides.

Five medium findings cleared. The transform at `00593B70` binds its temporary through the call. The vector normalization at `004154A0` reads the declared type and copies the product into an initialized vector. The free lists at `0074B120` and `0074B410` read their declared link members. The separate payload cast at `0074B120` still needs review.

## Earlier priority vector review

At `aaa4e28`, the audit covered 105 translation units, 137 headers, 3,507 annotations and 160 size overrides. The strict check passed with no parse errors, **0 CRITICAL, 0 HIGH, 311 MEDIUM and 1,113 LOW** findings. The canonical and isolated reports agree exactly.

[SetSimPrioritySqrt](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L693) now uses two FloatInVec objects. The scalar constructor fills all four lanes and the copy supplies the input to Vec4_SafeSqrt. This removes four inactive union reads and two pointer casts while retaining all 128 bytes under relocation masking. The check covers static findings only.

## Earlier 3,485-function review

The earlier audit covered 93 translation units, 110 headers, 3,485 annotations and 160 size overrides. Clang reported zero parse errors. There are **0 CRITICAL, 4 HIGH, 309 MEDIUM and 1,135 LOW** findings. These are static review sites. No runtime behavior was tested.

All four HIGH findings refer to [one function at `0x008F8BB0`](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L715). After the writes to `tmp.f` ending at line 718, lines 720–723 read `tmp.u[0..3]`. Tracking stores through array elements exposed the change of union member. None of the 16 HIGH expressions from Wave 2E remains in its original form.

Running the detector from `023b1ea` on the same checkout yielded 0 HIGH and 276 MEDIUM findings. The [comparison](../tools/compare_ub_audits.py) retained 1,389 identical findings. It identified 16 casts with newly traced uses, six other changes at existing locations and 37 additions. The older report predates input fingerprints. The checkout used for that run is recorded by the operator.

- Method receivers count as pointer uses. Passing a receiver to an empty method does not establish a storage read. The checker excludes a sentinel cast only on a branch where the comparison rejects that same stable address.
- Of 34 count-index findings, the [128-slot listener append](../decomp/src/camera/camera_controller_scene.cpp#L113) and [temporary light push](../decomp/src/fx/dynamic_light_pool.cpp#L477) lack local capacity checks. External invariants remain relevant. The [unsigned guard](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L545) does prove the index range. The checker still flags unproved range ends, where an exclusive end pointer can legally be one past the array.
- Forming an unused pointer to a union member preserves the known active member. A pointer passed to an external writer can change it. In particular, the output of `QueryPerformanceCounter` in [QpcTimer](../decomp/include/ui/SingleplayerHudOnline.h#L1001) remains uncertain.

The [camera](../decomp/include/camera/CameraControllerScene.h#L69) and [render](../decomp/include/render/SceneRenderView.h#L135) declarations agree on 128 listener entries. Six references to the registry share the base `0x016ED53C`. The constructor's null check cannot establish that fewer than 128 entries are occupied. The removal paths provide no simultaneous occupancy bound.

The [light queue](../decomp/src/fx/dynamic_light_pool.cpp#L444) copies a whole stack into one of eight pending slots. The [drain](../decomp/src/fx/dynamic_light_pool.cpp#L490) passes that snapshot to two draws, then clears the queue count. The queue index must be below eight at enqueue. Separately, the [nine-entry stack](../decomp/include/fx/DynamicLightPool.h#L272) needs a signed count in the range 0 through 8 at each temporary push. Restoring the count after submission cannot prove either precondition. The saved audit has no mapped transfer named `QueueViewAndDrawFlares` to establish a producer bound.

Use separate output paths for successive runs. With `--check`, any CRITICAL or HIGH findings or recorded parse errors produce exit 1. Input or parser setup failures produce exit 2. The comparison requires compatible coverage, complete boundaries, matching executable hashes and zero parse errors. When both reports carry an input digest, it must match. Otherwise the comparison labels source identity unverified.

```powershell
python -c "import subprocess,sys; f=open(sys.argv[1],'xb'); sys.exit(subprocess.call([sys.executable,'-B','tools/audit_ub_false_positives.py','--check','--json'],stdout=f))" build/ub_next.json
if ($LASTEXITCODE -notin 0,1) { throw 'UB audit failed' }
python tools/compare_ub_audits.py build/ub_previous.json build/ub_next.json
```

Two consecutive scans produced SHA-256 `801a86d81ea54ee2a468d4901547ea047beb3d655aad96c8b1b9254eac204a43`. The input digest covers source files, observed includes, portable headers, field evidence, effective AOT sizes and progress records. Parser overlays and detector rules are excluded so that changes to the checker can be measured on the same inputs.

## Historical Wave 2E audit

**All 93 translation units parse with zero Clang errors.** The audit found 16 HIGH sites across 12 functions, including two inline helpers. There are no CRITICAL results. Seven unpadded boundaries still need independent evidence.

The two columns below use the same 93 sources, 95 headers and 3,485 markers. The baseline is `f39896a`. Wave 2E includes the three rematches and the parser changes in this revision. The earlier Track 4B report at `3eca1e3` covered 82 sources including Batch 14 and recorded 20 HIGH sites.

| Measure | Baseline | Wave 2E | Explanation |
| --- | ---: | ---: | --- |
| CRITICAL | 0 | 0 | No overlapping or unreadable range, duplicate marker or changed COFF identity. |
| HIGH | 23 | 16 | Three alias findings and four inactive union reads removed. |
| MEDIUM | 319 | 289 | The VC9 declarations resolved 32 COFF signature discrepancies. Two source compatibility issues are now explicit findings. |
| LOW | 1,146 | 1,146 | Includes 986 records without a detected layout assertion. |
| Clang errors | 135 | 0 | Reported across 22 files before the parser changes. |

Counts refer to detector sites. Multiple sites can share one cause or VA. No compiler diagnostic identified a definite uninitialized read, missing return, invalid constant shift, signed constant overflow, arithmetic on `void *` or constant fixed-array overrun. The data-flow limitations below still apply.

## Rematched functions

The audit reads the manifest-pinned PC 1.04 executable as data. Separate `tools/match.py` runs on dsf-build using VC9 SP1 reported **48/48 EXACT MATCH** in each of the three translation units, 144 functions in total. Each changed function had zero byte differences.

| VA | Location under `decomp/src/` | HIGH removed | Bytes | Change and code generation |
| --- | --- | ---: | ---: | --- |
| 0x006CC640 | `ui/menu_controller_ops.cpp:500–509` | 1 | 164 | Keep a `uint64_t *` to the UID for the deferred reference. Narrow the low word and copy the upper four bytes after the barrier. VC9 emitted a helper for `>> 32`. Using the typed local for `memcpy` preserves the load through `[esi+4]` at `0x006CC668`. |
| 0x00765340 | `minimap/traffic_lane_movie.cpp:41–51` | 4 | 135 | Copy the origin into four actual words, retain the first two volatile stores and copy the matrix row into the word array at `+0x08`. This preserves the float spill and integer reload at `0x0076535E`. Direct float assignments lost the 16-byte temporary. |
| 0x0084C740 | `audio/audio_subsystems.cpp:502–504` | 2 | 200 | A separate volatile float rounds the SSE sum before `sqrtf`. VC9 reuses the stack slot at `[esp+0x10]` for the `movss` and `fld` at `0x0084C7A9` without accessing a pointer as a float. |

`tools/verify_relocs.py` produced 370 identical site records before and after, with 217 verified, 151 unproven and two failed. The menu TU still exits 1 for the existing vtable at `0x006CB3F0`. Slot `0x00E190A0` points to `0x006CC230` for `RegisterCallbacks` (database `0x006CA230`). Slot `0x00E190A4` points to `0x006CB460` for `UnregisterCallbacks` (database `0x006CA280`). The minimap and audio checks had zero failures. Relocation-masked byte equality alone cannot settle target identity.

## Batches 14–17

The range `15f4b8b..1b42970` adds 14 sources. The associated headers are included in the counts below. Only Batch 16 contributes HIGH sites. The HIGH review gives the original byte windows at `0x006D2FA0` and `0x00828620`.

| Batch | Translation units (file stems) | HIGH | CRITICAL |
| --- | --- | ---: | ---: |
| 14 | `ai_path_manager_stuck`, `lua_spawn_routes_modules`, `runtime_prop_fragments` | 0 | 0 |
| 15 | `commentary_manager_core`, `traffic_road_selector`, `graphics_resource_mgr`, `multiplayer_online_hud`, `vehicle_sim_arbiter`, `chunk_providers_audio` | 0 | 0 |
| 16 | `cutscene_track_types` (1), `lua_race_atlas_modules`, `online_session_base`, `singleplayer_hud_online` (2 in the header) | 3 | 0 |
| 17 | `skydome_animated_prop` | 0 | 0 |

## High priority

The location column is relative to `decomp/`. Each byte sample gives the address of the relevant window in the original file. The bytes establish the operation to preserve. They cannot determine a C++ object's type or lifetime.

| VA | Location | PE evidence | Finding and suggested experiment |
| --- | --- | --- | --- |
| 0x00515B00 | `src/fx/particle_explosions.cpp:111–112` | `00515B19  8b 86 c4 94 00 00 8b 96 c0 94 00 00` | Both words of a 64-bit mesh handle are read through 32-bit lvalues. Copy the representation into two words or extract by unsigned shifts. Preserve high-word-first load order if required. |
| 0x00668550 | `src/lua/lua_markers_props.cpp:777,788` | `00668572  8d 46 10` and `006685A7  83 c0 10` | Both paths return a 64-bit reference starting at a 32-bit member. The low and high members do not create a 64-bit object. Verify the pool alignment and replace the pair with one real UID object or change the accessor to load and store words. |
| 0x00669E00 | `src/lua/lua_spool_props_modules.cpp:95` | `00669E64  8b 41 10 8b 51 14` | The lookup reads the same split UID through a 64-bit pointer. Compose the value from two unsigned words. Coordinate with both definitions in `include/lua/LuaMarkersProps.h:420` and `include/lua/LuaSpoolPropsModules.h:393`. |
| 0x006C2000 | `include/render/SceneRenderView.h:291–293` inlined at `src/render/scene_render_view.cpp:289` | `006C204B  66 89 38 66 8b 51 02 66 89 50 02` | `PushReloc` writes a pointer slot as two 16-bit elements. Represent the encoded relocation separately, then copy its four bytes or use an explicit packed integer until resolution. |
| 0x006D2FA0 | `include/ui/SingleplayerHudOnline.h:1016–1017` inlined at `src/ui/singleplayer_hud_online.cpp:445` | `006D2FB1  8b 46 10` and `006D2FB8  8b 4e 14` | `QpcTimer::GetElapsedSeconds` reads a signed 64-bit timestamp through two incompatible 32-bit lvalues. Use a typed timestamp or copy both words, preserving the low-word load and the subtract with borrow. |
| 0x00828620 | `src/cutscene/cutscene_track_types.cpp:75` | `008286E1  83 7c ab 0c 00` | `StepShakeLayer` reads the fourth word of a float sequence as an integer. Copy the representation into a word for the zero test. A floating-point comparison would treat negative zero differently. |
| 0x00BA6BA0 | `src/render/renderer_math_params.cpp:118` | `00BA6BC4  89 0c 24 d9 04 24` | The random mantissa/exponent bits are read as a float. Copy four bytes into a float with `memcpy`, then subtract one. |
| 0x00BA6FE0 | `src/render/renderer_math_params.cpp:162–165` | `00BA6FEB  d9 00 d9 40 04 d9 40 08` | `vf` points at `v->x`. The reads at indices 1 and 2 traverse separate members defined at `include/render/RendererMathParams.h:11–15`. Use named components through a volatile-qualified vector view. The detector counts this as one pointer origin. |
| 0x00BA9760 | `src/render/renderer_math_params.cpp:366` | `00BA976F  f3 0f 11 04 10` | A float lvalue writes the integer field `d0`. Copy its representation to `d0`. |
| 0x00BA9FD0 | `src/render/graphics_manager_core.cpp:91,98–101` | `00BA9FE3  89 14 08 8b 57 04 89 54 08 04` | A 64-bit store overlays two fields and a 32-bit pointer then indexes across them. Write and read `d0` and `d1` separately. Keep the pending destination address stable. |
| 0x00BAA290 | `src/render/graphics_manager_core.cpp:188–191` | `00BAA2BE  89 3e 89 5e 04` | The pending queue treats `uid` as a word array. Extract both halves from the assigned value and preserve the deferred reference and barriers. |
| 0x00BAA300 | `src/render/graphics_manager_core.cpp:207–210` | `00BAA32E  89 3e 23 fb 89 5e 04` | Apply the same change to `material_uid`, retaining the all-ones test. |

The returned-reference case deserves special care. A temporary copy cannot satisfy a mutable reference that the caller assigns through. Verify the replacement storage, offsets, alignment and callers together. Keep any experiments in separate spikes and use the existing remote matching process before landing changes.

## Boundary and symbol review

The appendix has byte windows for all **160** overrides. The comparison uses the next greater VA in the union of the 18,242-entry AOT index and the progress ledger. The general symbol database also contains instruction sites such as `0x006CC661` inside `0x006CC640`. Treating every such site as a function start creates false overlap reports.

- **150** overrides extend the AOT length, **five** have no AOT length and **five** shorten it. The missing lengths at `0x0086C500`, `0x0086C540`, `0x0086C600`, `0x0086C670` and `0x0088CFB0` each have an immediate padding boundary.
- **143** overrides are followed by `CC` or `90`, **ten** end exactly at the next indexed start and **seven** have no immediate pad. In 35 padded gaps the pad stops before the next indexed start. Do not charge the rest of such a gap to the preceding function.
- All five shortened ranges end with a relative jump signature and adjacent `CC` bytes. See `0x00488F00`, `0x00488F90`, `0x0048E440`, `0x004A6C10` and `0x00BAB020`. The windows support standalone tail transfers. They do not prove reachability of every byte in the larger AOT regions.
- The seven unpadded endpoints are 16-byte aligned. `0x004A3DB0`, `0x004A4060`, `0x006628E0`, `0x00663180` and `0x008229D0` end after referenced tables. `0x00782540` and `0x007A3940` end with `C2 04 00` and `C3` respectively. All seven grew relative to AOT. Check incoming references to each candidate successor on dsf-build before changing boundaries.
- The 48 functions with referenced tables account for 8,176 recorded bytes. Their pointers consume 1,924 bytes, their byte maps 492 and their alignment 81. The remaining 5,679 bytes equal the sum of their AOT lengths. Subtracting 2,497 identified non-code bytes from the ledger's 299,951 gives **297,454 bytes** as an upper estimate of instruction coverage.
- The 32 functions of one to three bytes total 56 bytes. Their full bytes are listed under `tiny`. Retain them in the byte inventory and independently verify ownership with callers, ABI or vtable slots.

The source files and lengths for all 3,485 markers agree with the ledger. Comparing the following definition with the saved VC9 COFF symbol gives 3,375 identical decorated names and 110 qualified-name comparisons, all complete-destructor spellings (`??_D` versus `??1`). No `coff-signature` row remains. The parser models the VC9 template types used in these signatures. The ledger alone cannot independently certify a rematch.

## Medium priority and original behavior

### Bounds, arithmetic and object lifetimes

- **Preserve the original index for matching.** At `src/cutscene/cutscene_director_audio.cpp:318`, `0x00824A70` reads `m_hiddenVehicles[m_hiddenVehicleCount].m_savedControlMode` inside the loop over `i`. The bytes at `0x00824AAC` are `8b 8d e4 01 00 00 39 84 cd ec 01 00 00`. They use the count at `+0x1E4` with stride 8 and field displacement `+0x1EC`. The header defines 32 entries at `include/cutscene/CutsceneDirectorAudio.h:852–853`. Counts 1–31 select an unused slot. At 32 the read starts at `+0x2EC`, in the next map. The writer at `0x00823EA0` checks against 32 before inserting and incrementing (`83 be e4 01 00 00 20 72 06` at `0x00823EA3`). This corroborates the existing observation in `docs/REMATCH.md:68`. A behavior-corrected implementation should read the current element and test counts 0, 1, 31 and 32 separately.
- **Check producer limits.** `src/ui/mmdk_menu_controller.cpp:256–259`, `0x006CA060`, indexes four 32-entry queues by a volatile counter. `8b 15 e8 56 24 01` and `89 04 95 e8 54 24 01` show the load and first scaled store. `src/fx/dynamic_light_pool.cpp:446–447`, `0x0050FFB0`, fills two eight-entry arrays using `8b 43 0c` and `89 4c 83 10` before incrementing the count. Establish a per-frame maximum or check capacity before appending. No overflowing input was demonstrated. Count-index rows also include valid end-pointer formation and bounded loops such as `src/citylock/citylock_barriers.cpp:249–253`.
- **Check assumptions at call sites.** `src/ui/garage_frontend.cpp:161`, `0x006C3AA0`, assumes a live simulation clock before dereferencing it. Verify initialization order or express a checked precondition. A non-null check on the address of an array element cannot establish that the element is within capacity.
- **Audit cross-function union use separately.** `src/world/world_streaming.cpp:320–322`, `0x005830D0`, populates `SectorIdKey.parts` and copies it. Equality at `include/world/WorldStreaming.h:244–245` reads `packed`, including the call at `src/world/world_streaming.cpp:338`, `0x00583150`. The latter has `8b 46 0c 3b 44 24 0c`. If the active member is still `parts`, compare the fields or form a packed unsigned key explicitly. This is a manual lifetime question outside the intraprocedural count.
- **Verify range constraints before changing math.** `src/scoring/player_gameplay.cpp:198–199`, `0x007822B0`, uses signed `z << 6` and `v * 256`. The original contains `c1 e0 06 0b c2`. Negative quantized positions and overflowing products require explicit unsigned packing or a documented range. For `src/vehicle/vehicle_spec_vsct.cpp:372`, `0x0088D540`, establish `1 <= type <= 32` before using `1u << (type - 1)`. The low-priority range list records expressions without a proof of failure.
- **Inspect raw storage separately.** `src/world/world_streaming.cpp:210`, `0x00582B40`, writes a vtable address through `void **` (`c7 46 20 f8 5c ea 00`). Check whether a real base destructor can express the transition. For casts from byte buffers, verify allocation alignment, offset, stride and active lifetime before loading a typed value. A sentinel cast used solely for comparison is weaker evidence and is filtered out.

### Producer evidence for the two reversed field pairs

**Both pairs in `symbols/fields.jsonl` are correct.** The copy routines preserve bytes at the same offsets even when field names are reversed. The following conclusions use the producers in the local AOT corpus and a separate Capstone check on dsf-build against the same PC 1.04 SHA-256 as the appendix. The headers and database retain their original contents, so the four `field-conflict` rows remain visible.

#### LineSegmentQuery

`symbols/fields.jsonl:4021,4023` places **`clamped_t` at `+0x40`** and **`closest_point` at `+0x60`**. The names in `include/citylock/CityLockBarriers.h:355,357` are reversed.

- `0x00419A00` clamps four lanes to the range [0, 1] (`TU-02_p01.c:7367–7398`). The AOT declaration says `void`. The instructions at `0x00419A9E–0x00419ABF` load the output pointer into EAX, write all four lanes there and return with EAX intact.
- `0x007C12E0` computes `D = B - A` and replicates `dot(D, P - A) / dot(D, D)`. After the call at `0x007C141D`, the caller copies the four output words to `[esi+0x40..0x4C]` beginning with `89 4e 40` at `0x007C1424`. The AOT's `float *` indices `0x10..0x13` are byte offsets `0x40..0x4C` (`TU-21_p02.c:1194–1213`).
- `A + D * clamped_t` goes to indices `0x18..0x1B`, starting with `89 4e 60` at `0x007C1492`. The subtraction at `0x007C14DC` (`f3 0f 5c 46 60`) uses this point to form `P - closest_point` at `+0x50`. Its squared length goes to `+0x70` (`TU-21_p02.c:1214–1224`). The copy at `0x007D2350` alone could not distinguish these two vectors.

#### SectorCallbackPalette

`symbols/fields.jsonl:7110–7111` places **`last_callback_ptr` at `+0x400`** and **`palette_count` at `+0x181C`**. The names and types in `include/world/WorldStreaming.h:309,311` are reversed.

- `0x00584220` calls `0x005840F0`, which passes `param_2 + 0x8B` in four-byte words to `0x00583FF0`. That is the palette at `SceneResource+0x22C`. The copy moves words `0x100` and `0x607` around the hash map (`TU-09_p01.c:2825–2855,2898–2934`). `WorldSector_Register` at `0x006B69A0` passes the same `+0x22C` subobject, an instance index and a callback address to `0x006B6070` (`TU-14_p04.c:1895–1926`).
- Reset at `0x006B6000` writes zero to `[esi+0x400]` at `0x006B6009` and one to `[esi+0x181C]` at `0x006B6013`, reserving entry zero for null (`TU-14_p04.c:1561–1588`).
- Bind compares EDI, the incoming pointer, against `[esi+0x400]` at `0x006B607B` and stores it back at `0x006B60DD`. On insertion, `0x006B60C6` loads EDX from `[esi+0x181C]`, `0x006B60CC` stores EDI to `[esi+edx*4]`, and `0x006B60CF` increments the count (`ff 86 1c 18 00 00`). The byte at `+0x2820` is the cached palette index reused on a pointer hit (`0x006B6083`, `0x006B60E6`), despite the current `m_dirtyFlag` name. See `TU-14_p04.c:1594–1625`.

### Other layout and ABI checks

| Evidence | Assessment and next step |
| --- | --- |
| `include/audio/SpeechParticleCommentary.h:550–551` and `symbols/fields.jsonl:1790` | `CommentaryEventData` exposes one byte of the two-byte flags field. Check high-byte readers before declaring it padding. For other width and split differences, distinguish a container's accounting fields from its payload and compare the actual reads before changing a partial view. |
| `include/audio/SpeechParticleCommentary.h:255`, `include/world/ChunkProvidersAsync.h:81`, `include/world/HinfPropSystem.h:44` and `include/world/WorldStreaming.h:29` | `ZeroInitFlag` supplies a one-byte constructor, `PodHandle` wraps a four-byte pointer and `NonTrivialPtrArg` adds a user-defined copy constructor. Document the ABI consequence and compare by-value callers. These are candidates for source-level aids. The declarations alone cannot establish the original class names. No declaration named `VolatilePtrSlot` was present. |

For unchecked layouts, prioritize records used by a high-priority access. Add size and field-offset assertions for verified offsets, and keep genuinely unknown byte ranges opaque. Tiny stand-alone objects have a nonzero size in C++. The empty-wrapper test counts fields separately from object size and filters known database types and virtual interfaces.

## Clang coverage and limitations

Track 4B recorded 121 recoverable errors in 17 files at 82 TUs. The full baseline adds 14 diagnostics in five files, including the header and source for `TrafficRoadSelector`, `graphics_resource_mgr.cpp`, `singleplayer_hud_online.cpp` and `skydome_animated_prop.cpp`. The 22 affected files comprise 19 sources and three headers. Most diagnostics came from differences between VC9 and the host SDK, with 75 in `profile_ext.cpp` alone.

The audit uses libclang's in-memory files and `-nostdinc`. It parses function and template bodies with C++14 syntax, the 32-bit Microsoft ABI and VC9 compatibility. These declarations have no effect on VC9 builds.

- The virtual headers model the CRT, Win32 calls, compiler barriers, checked iterator tags and algorithms, string and vector adapters and stream operations used here. The private names, template parameters and class versus struct distinctions affect decorated symbols. Modeled library layout tails remain excluded from field comparisons.
- Parser-only forward declarations place 16 explicit specializations before their first uses. One must precede an inline network copy constructor. The physical road iterator header now supplies postfix increment. The parser no longer adds a declaration for it.
- In older snapshots VC9 accepts `MoodEntryMeta` initializing five alternatives of a single union (`0x004A09B0`). Clang rejects four initializers. For this exact constructor, the in-memory source expresses the same ten accesses as assignments, preserving their order, line numbers and byte positions. The original union layout is unchanged. Assignment can differ from construction, so the audit explicitly reports `union-init` at MEDIUM. The current constructor and assignment at `0x004A0C90` use the typed copy path described above.
- `0x00593B70` takes the address of a temporary matrix. Clang parses that extension as a warning and the audit records `temporary-address` at MEDIUM. Verify the callee does not retain the pointer beyond the full expression.

The first translation unit containing a header supplies its AST for source findings. Standalone headers are parsed as needed. All error diagnostics count, including errors in a reused header or a parser declaration. The zero error count applies to this compatibility model. Macro expansion, uninstantiated templates, aliases across calls, runtime alignment and full path or range analysis remain limitations.

## Reproduction

Run from the repository root with Python 3.14.7, `libclang==18.1.1` and `pefile==2024.8.26` as used for this snapshot. The tests cover synthetic inputs and parse the landed sources without the game image, host development headers or AOT corpus.

```powershell
python tests/test_audit_ub_false_positives.py
python tools/audit_ub_false_positives.py
python tools/audit_ub_false_positives.py --check --json
python tools/audit_ub_false_positives.py --markdown
.\tests\run_all.ps1
```

`--check` returns 1 for a partial parse or any CRITICAL or HIGH result. The 16 remaining HIGH sites trigger that exit status here. Bad or absent primary inputs fail with status 2. Without the gate, findings do not change the success exit status. `--markdown` prints the appendix below. `--json` includes all individual records and unabridged boundary metadata. Override `--exe` and `--aot` to relocate the default inputs `orig/Driver.exe` and `work/aot\index.json`. The executable must match `builds/pc-1.04.json`. To reproduce a byte window, subtract the preferred image base from the VA, map that RVA through the PE section's raw file offset, and read only the requested length.

The PE checks use byte signatures and the index. A nominal terminal byte, padding or an in-range table pointer alone cannot prove a control-flow boundary. Table classification requires an indexed absolute reference with at least two consecutive in-function targets. An index map needs a matching reference and in-range selector bytes. The report counts only recognized tables. AOT and the saved progress data remain external evidence, and the result will change if those inputs or the parser declarations change.

## Offline audit evidence

Executable SHA-256 `847224a7df8536e653a6d39c65d9a242e7a42f4e9d87f14a3d02dcabcf5dc34b`

Examined 93 sources, 95 headers and 3485 markers. Read 160 of 160 overrides. Clang reported 0 errors in 0 files.

```text
CRITICAL 0
HIGH 16  alias 15, member-index 1
MEDIUM 289  alias 27, alignment 1, assume 22, cast-view 29, count-index 21, field-conflict 65, no-pad 7, null-contract 36, original-index 1, split-field 13, temporary-address 1, union-init 1, wrapper 65
LOW 1146  jump-table 48, padded-shrink 5, shift-range 35, signed-range 34, stl-layout 3, tiny 32, unchecked-layout 986, wrapper 3
```

### Findings by severity

Locations below are relative to `decomp/` unless stated otherwise. The layout index groups unchecked records by file. JSON includes individual record names and offsets.

#### HIGH

| Rule | Location | VA | Evidence |
| --- | --- | --- | --- |
| alias | `include/render/SceneRenderView.h:291` | - | `void * -> unsigned short in reinterpret_cast<uint16_t *>(ptrSlot) indexed at line 293` |
| alias | `include/ui/SingleplayerHudOnline.h:1016` | - | `long long -> unsigned int in reinterpret_cast<const uint32_t *>(&m_startQpc)` |
| alias | `include/ui/SingleplayerHudOnline.h:1017` | - | `long long -> int in reinterpret_cast<const int32_t *>(&m_startQpc)` |
| alias | `src/cutscene/cutscene_track_types.cpp:75` | 0x00828620 | `float -> int in reinterpret_cast<const int32_t *>(vals)` |
| alias | `src/fx/particle_explosions.cpp:111` | 0x00515B00 | `unsigned long long -> unsigned int in (uint32_t *)&m_templateMeshHandle` |
| alias | `src/fx/particle_explosions.cpp:112` | 0x00515B00 | `unsigned long long -> unsigned int in (volatile uint32_t *)&m_templateMeshHandle` |
| alias | `src/lua/lua_markers_props.cpp:777` | 0x00668550 | `unsigned int -> unsigned long long in reinterpret_cast<uint64_t *>(&pos->entry.m_valueLo)` |
| alias | `src/lua/lua_markers_props.cpp:788` | 0x00668550 | `unsigned int -> unsigned long long in reinterpret_cast<uint64_t *>(&node->entry.m_valueLo)` |
| alias | `src/lua/lua_spool_props_modules.cpp:95` | 0x00669E00 | `unsigned int -> unsigned long long in reinterpret_cast<uint64_t *>(&first->entry.m_valueLo)` |
| alias | `src/render/graphics_manager_core.cpp:91` | 0x00BA9FD0 | `ShaderParamValue -> unsigned long long in reinterpret_cast<uint64_t *>(&values_array[count])` |
| alias | `src/render/graphics_manager_core.cpp:98` | 0x00BA9FD0 | `ShaderParamValue -> unsigned int in reinterpret_cast<uint32_t *>(&values_array[count]) indexed at line 101` |
| alias | `src/render/graphics_manager_core.cpp:188` | 0x00BAA290 | `unsigned long long -> unsigned int in reinterpret_cast<uint32_t *>(&uid) indexed at line 191` |
| alias | `src/render/graphics_manager_core.cpp:207` | 0x00BAA300 | `unsigned long long -> unsigned int in reinterpret_cast<uint32_t *>(&material_uid) indexed at line 210` |
| alias | `src/render/renderer_math_params.cpp:118` | 0x00BA6BA0 | `unsigned int -> float in reinterpret_cast<float *>(&bits)` |
| alias | `src/render/renderer_math_params.cpp:366` | 0x00BA9760 | `unsigned int -> float in reinterpret_cast<float *>(&values_array[count].d0)` |
| member-index | `src/render/renderer_math_params.cpp:165` | 0x00BA6FE0 | `vf from &v->x at line 162` |

#### MEDIUM

| Rule | Location | VA | Evidence |
| --- | --- | --- | --- |
| alias | `include/ai/AIVehiclePathfinder.h:613` | - | `unsigned char -> int in reinterpret_cast<const int32_t *>(m_manoeuvreRunner.m_data + 4)` |
| alias | `include/citylock/CityLockBarriers.h:34` | - | `Vec4fInit -> Vec4fCopy in reinterpret_cast<Vec4fCopy *>(this)` |
| alias | `include/citylock/CityLockBarriers.h:35` | - | `Vec4fInit -> Vec4fCopy in reinterpret_cast<const Vec4fCopy *>(this)` |
| alias | `include/cutscene/CutsceneDirectorAudio.h:633` | - | `unsigned char -> float in reinterpret_cast<const float *>(m_keyData + index * m_entryStride)` |
| alias | `include/cutscene/CutsceneTrackCore.h:276` | - | `unsigned char -> float in reinterpret_cast<const float *>(m_keyData + index * m_entryStride)` |
| alias | `include/network/OrbitStringOnlineAccess.h:47` | - | `char -> int in reinterpret_cast<const int32_t *>(m_data)` |
| alias | `include/network/OrbitStringOnlineAccess.h:54` | - | `char -> int in reinterpret_cast<int32_t *>(m_data)` |
| alias | `include/profile/ProfileExt.h:388` | - | `Engine -> void * in reinterpret_cast<void **>(Engine::GetSingleton()) indexed at line 389` |
| alias | `include/replay/ReplayVehicle.h:268` | - | `IntrusiveNode<ReplayVehicleEffect> -> void * in reinterpret_cast<void **>(node)` |
| alias | `include/scoring/PlayerGamePlay.h:228` | - | `Vec4fRaw -> Vec4f in reinterpret_cast<const Vec4f *>(&r)` |
| alias | `include/world/HinfPropSystem.h:558` | - | `Vec4f -> Vec4fOps in reinterpret_cast<const Vec4fOps *>(&row3)` |
| alias | `src/ai/ai_path_manager_stuck.cpp:86` | 0x004154A0 | `AIVec4 -> Vec4f in reinterpret_cast<Vec4f *>(&out)` |
| alias | `src/core/gear_core.cpp:22` | - | `GearHashDevice -> unsigned int in reinterpret_cast<uint32_t *>(self) indexed at line 24` |
| alias | `src/cutscene/cutscene_track_types.cpp:481` | 0x0082B670 | `unsigned char -> unsigned short in reinterpret_cast<uint16_t *>(ch->m_keyframeStream->m_keyData + 8)` |
| alias | `src/minimap/traffic_road_selector.cpp:102` | 0x007712B0 | `(unnamed struct at decomp\src\minimap\traffic_road_selector.cpp:91:9) -> KeyedMap16Entry in reinterpret_cast<const KeyedMap16Entry *>(&u.entry)` |
| alias | `src/minimap/traffic_road_selector.cpp:151` | 0x00771620 | `TrafficRoad -> TrafficRoadCopyAnchor in reinterpret_cast<const TrafficRoadCopyAnchor &>(val)` |
| alias | `src/network/mood_loading_online_error.cpp:704` | 0x004A3420 | `char -> unsigned int in reinterpret_cast<const uint32_t *>(m_data)` |
| alias | `src/network/orbit_string_online_access.cpp:137` | 0x004A3810 | `char -> int in reinterpret_cast<const int32_t *>(dst)` |
| alias | `src/network/orbit_string_online_access.cpp:139` | 0x004A3810 | `char -> int in reinterpret_cast<const int32_t *>(dst)` |
| alias | `src/network/orbit_string_online_access.cpp:166` | 0x004A38B0 | `char -> int in reinterpret_cast<const int32_t *>(dst)` |
| alias | `src/network/orbit_string_online_access.cpp:168` | 0x004A38B0 | `char -> int in reinterpret_cast<const int32_t *>(dst)` |
| alias | `src/replay/replay_game_state.cpp:49` | 0x0074B120 | `FixedHashNode<unsigned int, ReplayVehicleRecord> -> void * in reinterpret_cast<void **>(node)` |
| alias | `src/replay/replay_game_state.cpp:108` | 0x0074B410 | `IntrusiveNode<ReplayVehicleEffect> -> void * in reinterpret_cast<void **>(node)` |
| alias | `src/ui/ui_font_dialog.cpp:448` | - | `char -> VaListHelper in reinterpret_cast<VaListHelper *>(args)` |
| alias | `src/ui/ui_font_dialog.cpp:453` | - | `char -> VaListHelper in reinterpret_cast<VaListHelper *>(args)` |
| alias | `src/vehicle/game_vehicle_kinematics.cpp:108` | 0x008D41E0 | `Vec4f -> Vec4fCtor in reinterpret_cast<const Vec4fCtor *>(targetPos)` |
| alias | `src/world/world_streaming.cpp:210` | 0x00582B40 | `SceneResourcePhysicsBlock -> void * in reinterpret_cast<void **>(&m_physics)` |
| alignment | `src/network/online_session_base.cpp:16` | 0x004A5B40 | `OnlineDialogCallbackHandle.m_memberFn +0x4, natural alignment 8` |
| assume | `include/citylock/CityLockBarriers.h:124` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/citylock/CityLockBarriers.h:130` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/citylock/CityLockBarriers.h:136` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/CityLockAutoPilot.h:35` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/CityLockAutoPilot.h:41` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/CityLockAutoPilot.h:47` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:190` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:298` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:349` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:355` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:361` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:367` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:373` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:379` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:385` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:395` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:401` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:411` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:543` | - | `DSF_ASSERT(p != 0);` |
| assume | `include/zap/ZapCoreExtended.h:1035` | - | `DSF_ASSERT(p != 0);` |
| assume | `src/minimap/traffic_road_selector.cpp:295` | 0x00772270 | `__assume(0);` |
| assume | `src/ui/garage_frontend.cpp:161` | 0x006C3AA0 | `__assume(clk != 0);` |
| cast-view | `include/ai/AIPathManagerStuck.h:554` | - | `VehicleQueryList700::Node * -> VehicleQueryList700::Node in reinterpret_cast<Node *>(&m_sentPrev)` |
| cast-view | `include/audio/DialogsLeaderboardOneShot.h:388` | - | `void * -> ErrorMessageManager in reinterpret_cast<ErrorMessageManager *>(&m_vftable + 1)` |
| cast-view | `include/scoring/PlayerGamePlay.h:223` | - | `Vec4f -> Vec4fRaw in reinterpret_cast<const Vec4fRaw *>(&pos)` |
| cast-view | `include/ui/UiFontDialog.h:550` | - | `unsigned int -> ErrorMessageManager in reinterpret_cast<ErrorMessageManager *>(&m_pad00 + 1)` |
| cast-view | `src/ai/ai_path_manager_stuck.cpp:81` | 0x004154A0 | `AIVec4 -> Vec4f in reinterpret_cast<const Vec4f *>(this)` |
| cast-view | `src/audio/sim120hz_audio_bridge.cpp:108` | 0x0053A460 | `IntrusiveListSentinel<StaticPropEntry> -> IntrusiveNode<StaticPropEntry> in reinterpret_cast<const IntrusiveNode<StaticPropEntry> *>(&m_staticPropList)` |
| cast-view | `src/audio/speech_particle_commentary.cpp:388` | 0x0072FAD0 | `Vec4Union -> Vec4f in reinterpret_cast<const Vec4f *>(&m_worldPos)` |
| cast-view | `src/cutscene/cutscene_director_audio.cpp:263` | 0x00824610 | `KeyedMap16<int, PtrHandle<CutsceneScene>, 64> -> KeyedMap16SceneExtern in reinterpret_cast<KeyedMap16SceneExtern *>(&m_loadedCutsceneMap)` |
| cast-view | `src/lua/lua_spool_props_modules.cpp:47` | 0x00669A10 | `void ** -> void * in reinterpret_cast<void **>(&vehHandle)` |
| cast-view | `src/render/graphics_resource_mgr.cpp:51` | - | `void ** -> ResourceSlotNode in reinterpret_cast<ResourceSlotNode *>(&null_holder)` |
| cast-view | `src/render/graphics_resource_mgr.cpp:479` | 0x00BADFB0 | `void ** -> ResourceSlotNode in reinterpret_cast<ResourceSlotNode *>(&null_holder)` |
| cast-view | `src/render/graphics_resource_mgr.cpp:674` | 0x00BAE9B0 | `unsigned long long -> void * in reinterpret_cast<void **>(&uid)` |
| cast-view | `src/render/graphics_resource_mgr.cpp:680` | 0x00BAE9B0 | `void ** -> ResourceSlotNode in reinterpret_cast<ResourceSlotNode *>(&null_holder)` |
| cast-view | `src/render/graphics_resource_mgr.cpp:692` | 0x00BAECA0 | `void * -> GraphicsResource * in reinterpret_cast<GraphicsResource **>(slot->holder)` |
| cast-view | `src/render/renderer_math_params.cpp:349` | 0x00BA96B0 | `unsigned char -> ShaderParamBlock in reinterpret_cast<ShaderParamBlock *>(g_FrameArenaCurrent->base + newCursor)` |
| cast-view | `src/render/scene_render_view.cpp:204` | 0x006C1820 | `unsigned char -> RenderRelocEntry in reinterpret_cast<RenderRelocEntry *>( reinterpret_cast<uint8_t *>(this) + m_headOffset)` |
| cast-view | `src/render/scene_render_view.cpp:285` | 0x006C2000 | `unsigned char -> RenderDrawRecord in reinterpret_cast<RenderDrawRecord *>(m_scratchHeader->m_drawRecordCursor)` |
| cast-view | `src/replay/replay_game_state.cpp:47` | 0x0074B120 | `unsigned int -> FixedHashPair<unsigned int, ReplayVehicleRecord> in reinterpret_cast<ValuePair *>(&node->m_key)` |
| cast-view | `src/vehicle/felony_events_lists.cpp:144` | 0x007F2450 | `PoolListNode<GameVehicle *> * -> PoolListNode<GameVehicle *> in reinterpret_cast<PoolListNode<GameVehicle *> *>(&m_trackedVehicles.prev)` |
| cast-view | `src/vehicle/player_analysis_felony.cpp:271` | 0x007F5440 | `PoolListNode<KeyedMapPair<int, float>> * -> PoolListNode<KeyedMapPair<int, float>> in reinterpret_cast<Node *>(&this->prev)` |
| cast-view | `src/vehicle/player_analysis_felony.cpp:302` | 0x007F5540 | `PoolListNode<KeyedMapPair<int, PlayerAnalysisChannel>> * -> PoolListNode<KeyedMapPair<int, PlayerAnalysisChannel>> in reinterpret_cast<Node *>(&m_channelsMap.prev)` |
| cast-view | `src/vehicle/player_analysis_felony.cpp:393` | 0x007F5B70 | `PoolListNode<KeyedMapPair<int, float>> * -> PoolListNode<KeyedMapPair<int, float>> in reinterpret_cast<Node *>(&this->prev)` |
| cast-view | `src/vehicle/player_analysis_felony.cpp:397` | 0x007F5B70 | `PoolListNode<KeyedMapPair<int, float>> * -> PoolListNode<KeyedMapPair<int, float>> in reinterpret_cast<const Node *>(&rhs.prev)` |
| cast-view | `src/vehicle/player_analysis_felony.cpp:425` | 0x007F5C20 | `PoolListNode<KeyedMapPair<int, float>> * -> PoolListNode<KeyedMapPair<int, float>> in reinterpret_cast<Node *>(&this->prev)` |
| cast-view | `src/vehicle/player_analysis_felony.cpp:429` | 0x007F5C20 | `PoolListNode<KeyedMapPair<int, float>> * -> PoolListNode<KeyedMapPair<int, float>> in reinterpret_cast<const Node *>(&rhs.prev)` |
| cast-view | `src/vehicle/vehicle_sim_arbiter.cpp:724` | 0x008F8BB0 | `FloatInVecU -> FloatInVec in reinterpret_cast<FloatInVec *>(&tmp)` |
| cast-view | `src/vehicle/vehicle_sim_arbiter.cpp:724` | 0x008F8BB0 | `FloatInVecU -> FloatInVec in reinterpret_cast<const FloatInVec *>(&copy)` |
| cast-view | `src/vehicle/vehicle_spec_vsct.cpp:82` | 0x0086C5B0 | `unsigned int -> unsigned short in (uint16_t *)&index` |
| cast-view | `src/world/orphanage_assist.cpp:331` | 0x00487540 | `TrafficSpawnListSentinel -> IntrusiveNode<TrafficSpawnSlot> in reinterpret_cast<IntrusiveNode<TrafficSpawnSlot> *>(this)` |
| count-index | `include/minimap/TrafficRoadSelector.h:630` | - | `m_data[m_count], capacity 512` |
| count-index | `include/render/GraphicsResourceMgr.h:107` | - | `items[count], capacity 32768` |
| count-index | `include/render/GraphicsResourceMgr.h:313` | - | `items[count], capacity 128` |
| count-index | `include/vehicle/LaneTrackTrajectory.h:421` | - | `m_data[m_count], capacity 1` |
| count-index | `src/citylock/citylock_barriers.cpp:251` | 0x007D2600 | `m_barriers[m_count], capacity 200` |
| count-index | `src/fx/dynamic_light_pool.cpp:446` | 0x0050FFB0 | `pending_views[pending_view_count], capacity 8` |
| count-index | `src/fx/dynamic_light_pool.cpp:447` | 0x0050FFB0 | `pending_param_stacks[pending_view_count], capacity 8` |
| count-index | `src/minimap/minimap_mspace.cpp:289` | 0x00760EE0 | `m_regularVehicleMatrices[m_regularVehicleCount], capacity 512` |
| count-index | `src/network/mood_loading_online_error.cpp:33` | 0x004A0950 | `m_items[m_count], capacity 16` |
| count-index | `src/replay/replay_vehicle.cpp:57` | 0x00749800 | `outBuf->m_entries[count], capacity 64` |
| count-index | `src/ui/garage_frontend.cpp:244` | 0x006C7B40 | `m_vehicleIds[m_vehicleCount], capacity 20` |
| count-index | `src/ui/garage_frontend.cpp:270` | 0x006C7BB0 | `m_groups[m_count], capacity 40` |
| count-index | `src/ui/garage_frontend.cpp:271` | 0x006C7BB0 | `m_groups[m_count], capacity 40` |
| count-index | `src/ui/garage_frontend.cpp:279` | 0x006C7BB0 | `m_groups[m_count], capacity 40` |
| count-index | `src/ui/mmdk_menu_controller.cpp:256` | 0x006CA060 | `g_MenuDeferredEventTargets[g_MenuDeferredEventCount], capacity 32` |
| count-index | `src/ui/mmdk_menu_controller.cpp:257` | 0x006CA060 | `g_MenuDeferredEventParamA[g_MenuDeferredEventCount], capacity 32` |
| count-index | `src/ui/mmdk_menu_controller.cpp:258` | 0x006CA060 | `g_MenuDeferredEventKind[g_MenuDeferredEventCount], capacity 32` |
| count-index | `src/ui/mmdk_menu_controller.cpp:259` | 0x006CA060 | `g_MenuDeferredEventParamB[g_MenuDeferredEventCount], capacity 32` |
| count-index | `src/ui/ui_font_dialog.cpp:79` | 0x007288F0 | `m_pendingEntries[m_pendingCount], capacity 300` |
| count-index | `src/world/world_streaming.cpp:167` | 0x00581490 | `m_data[m_size], capacity 256` |
| count-index | `src/world/world_streaming.cpp:168` | 0x00581490 | `m_data[newSize], capacity 256` |
| field-conflict | `include/ai/AIPathManagerStuck.h:150` | - | `VehicleSpec.m_wheelRestPositions +0x3800/256 B vs wheel_rest_positions +0x3800/128 B at symbols/fields.jsonl:8766` |
| field-conflict | `include/ai/AIPathManagerStuck.h:379` | - | `HighLevelAIRouteManager.m_activeRequests +0x4/104 B vs active_requests +0x4/96 B at symbols/fields.jsonl:3599` |
| field-conflict | `include/ai/AIPathManagerStuck.h:393` | - | `LowLevelAIPathManager.m_pendingTasks +0x4/100 B vs pending_tasks +0x4/96 B at symbols/fields.jsonl:4125` |
| field-conflict | `include/ai/AIPathManagerStuck.h:410` | - | `LowLevelAIDynamicManager.m_activeRequests +0x4/100 B vs active_requests +0x4/96 B at symbols/fields.jsonl:4083` |
| field-conflict | `include/ai/AIVehiclePathfinder.h:642` | - | `AIVehicleController.m_trackedTargets +0xbc0/204 B vs tracked_targets +0xbc0/200 B at symbols/fields.jsonl:848` |
| field-conflict | `include/ai/AIVehiclePathfinder.h:643` | - | `AIVehicleController.m_behaviourSubcontroller +0xc8c/28 B vs behaviour_subcontroller +0xc8c/4 B at symbols/fields.jsonl:850` |
| field-conflict | `include/audio/AudioManager.h:201` | - | `AudioEmitter.m_activeEvents +0x2c/324 B vs active_events +0x2c/320 B at symbols/fields.jsonl:1151` |
| field-conflict | `include/audio/AudioManager.h:398` | - | `AudioManager.m_deferredEmitterPool +0xa4c/1100 B vs deferred_emitter_pool +0xa4c/1096 B at symbols/fields.jsonl:1198` |
| field-conflict | `include/audio/AudioSubsystems.h:198` | - | `ProfileManager.m_activeBlob +0xa4/168 B vs active_blob +0xa4/19704 B at symbols/fields.jsonl:5942` |
| field-conflict | `include/audio/AudioSubsystems.h:445` | - | `AudioEmitter.m_activeEvents +0x2c/324 B vs active_events +0x2c/320 B at symbols/fields.jsonl:1151` |
| field-conflict | `include/audio/CommentaryManagerCore.h:414` | - | `CommentaryManager.m_liabDebugState +0x1c3e8/20 B vs liab_debug_state +0x1c3e8/18 B at symbols/fields.jsonl:1836` |
| field-conflict | `include/audio/DialogsLeaderboardOneShot.h:372` | - | `ErrorMessageManager.m_activePriorityQueue +0x11778/48 B vs active_priority_queue +0x11778/44 B at symbols/fields.jsonl:2580` |
| field-conflict | `include/audio/Sim120HzAudioBridge.h:445` | - | `SoundAmbienceOverrideService.m_spatialZones +0x30/516 B vs spatial_zones +0x30/512 B at symbols/fields.jsonl:7519` |
| field-conflict | `include/audio/SpeechParticleCommentary.h:550` | - | `CommentaryEventData.m_flags +0x80/1 B vs flags +0x80/2 B at symbols/fields.jsonl:1790` |
| field-conflict | `include/camera/CameraControllerScene.h:518` | - | `CameraSceneManager.m_splineNodes +0x254/8004 B vs spline_nodes +0x254/7920 B at symbols/fields.jsonl:1460` |
| field-conflict | `include/citylock/CityLockBarriers.h:355` | - | `LineSegmentQuery.m_closestPoint +0x40/16 B vs closest_point +0x60/16 B at symbols/fields.jsonl:4023` |
| field-conflict | `include/citylock/CityLockBarriers.h:357` | - | `LineSegmentQuery.m_clampedT +0x60/16 B vs clamped_t +0x40/16 B at symbols/fields.jsonl:4021` |
| field-conflict | `include/citylock/RouteArrowsTracking.h:455` | - | `GameplayTracking.m_eventNameMap +0x2254/200 B vs event_name_map +0x2254/196 B at symbols/fields.jsonl:3233` |
| field-conflict | `include/core/VehicleShadowEngineSlots.h:263` | - | `VehicleShadowManager.m_instances +0x18/260 B vs instances +0x18/256 B at symbols/fields.jsonl:8680` |
| field-conflict | `include/core/VehicleShadowEngineSlots.h:264` | - | `VehicleShadowManager.m_renderTargets +0x11c/516 B vs render_targets +0x11c/512 B at symbols/fields.jsonl:8682` |
| field-conflict | `include/core/VehicleShadowEngineSlots.h:309` | - | `ScriptedBufferPool.m_buffers +0xc08/59160 B vs buffers +0xc08/4 B at symbols/fields.jsonl:7108` |
| field-conflict | `include/cutscene/CutsceneTrackTypes.h:670` | - | `CutsceneMoodTrack.m_moodInstanceName +0x88/32 B vs mood_instance_name +0x88/28 B at symbols/fields.jsonl:2006` |
| field-conflict | `include/minimap/MinimapMspace.h:408` | - | `MinimapViewport.m_highlightedVehicleModels +0x1091c/516 B vs highlighted_vehicle_models +0x1091c/512 B at symbols/fields.jsonl:4347` |
| field-conflict | `include/minimap/MinimapMspace.h:474` | - | `MinimapManager.m_deletionListenerVehicles +0x34274/260 B vs deletion_listener_vehicles +0x34274/256 B at symbols/fields.jsonl:4305` |
| field-conflict | `include/minimap/PipCivilianTraffic.h:358` | - | `RoadLane.m_offsetCurve +0x0/12 B vs offset_curve +0x0/4 B at symbols/fields.jsonl:6700` |
| field-conflict | `include/minimap/TrafficRoadSelector.h:640` | - | `TrafficRoadSelector.m_wantedRoads +0x0/4100 B vs wanted_roads +0x0/4096 B at symbols/fields.jsonl:8052` |
| field-conflict | `include/minimap/TrafficRoadSelector.h:911` | - | `TrafficVehicle.m_trajectorySamples +0x100/420 B vs trajectory_samples +0x100/424 B at symbols/fields.jsonl:8122` |
| field-conflict | `include/network/MoodLoadingOnlineError.h:201` | - | `PlayerMoodStack.blended_state +0x2954/588 B vs blended_state +0x2954/4 B at symbols/fields.jsonl:5742` |
| field-conflict | `include/network/MoodLoadingOnlineError.h:604` | - | `MoodManager.m_pendingLuaCallbacks +0x4/68 B vs pending_lua_callbacks +0x4/64 B at symbols/fields.jsonl:4435` |
| field-conflict | `include/network/MoodLoadingOnlineError.h:745` | - | `OnlineErrorManager.m_dialogCallbackTracker +0xc/68 B vs dialog_callback_tracker +0xc/4 B at symbols/fields.jsonl:4755` |
| field-conflict | `include/network/OrbitStringOnlineAccess.h:575` | - | `OnlineAccessManager.m_requestQueue +0x98/100 B vs request_queue +0x98/4 B at symbols/fields.jsonl:4728` |
| field-conflict | `include/network/OrbitStringOnlineAccess.h:576` | - | `OnlineAccessManager.m_dialogCallbackTracker +0xfc/68 B vs dialog_callback_tracker +0xfc/4 B at symbols/fields.jsonl:4730` |
| field-conflict | `include/render/GraphicsManagerCore.h:373` | - | `GraphicsManager.backbuffer_target +0x937c8/424 B vs backbuffer_target +0x937c8/4 B at symbols/fields.jsonl:3460` |
| field-conflict | `include/render/GraphicsResourceMgr.h:126` | - | `ResourceManager.release_list +0x15e090/131076 B vs release_list +0x15e090/131072 B at symbols/fields.jsonl:6652` |
| field-conflict | `include/render/GraphicsResourceMgr.h:505` | - | `GraphicsManager.backbuffer_target +0x937c8/504 B vs backbuffer_target +0x937c8/4 B at symbols/fields.jsonl:3460` |
| field-conflict | `include/render/RendererMathParams.h:71` | - | `FrustumCuller.polyhedron +0x0/132 B vs polyhedron +0x0/4 B at symbols/fields.jsonl:3019` |
| field-conflict | `include/replay/ReplaySpoolerSnap.h:226` | - | `PropSystem.m_disabledPropTypes +0x120/40 B vs disabled_prop_types +0x120/8 B at symbols/fields.jsonl:6075` |
| field-conflict | `include/replay/ReplayStream.h:208` | - | `ReplayStream.m_clientMap +0x841c/312 B vs client_map +0x841c/308 B at types/include/ReplayAndProfile.h:164` |
| field-conflict | `include/replay/ReplayVehicle.h:332` | - | `ReplayVehicleManager.m_destroyedSamples +0x28778/33796 B vs destroyed_samples +0x28778/33792 B at symbols/fields.jsonl:6617` |
| field-conflict | `include/ui/FrontendSingleplayerHud.h:491` | - | `FrontEndMenuController.m_menuVars +0x30/68 B vs menu_vars +0x30/4 B at symbols/fields.jsonl:2977` |
| field-conflict | `include/ui/FrontendSingleplayerHud.h:683` | - | `SingleplayerHUD.m_menuVars +0x30/104 B vs menu_vars +0x30/100 B at symbols/fields.jsonl:7389` |
| field-conflict | `include/ui/MultiplayerOnlineHud.h:140` | - | `PlayerGamePlay.m_localPlayerIds +0x4/10 B vs local_player_ids +0x4/2 B at symbols/fields.jsonl:5702` |
| field-conflict | `include/ui/SingleplayerHudOnline.h:300` | - | `Engine.m_localPlayerMgr +0x744/4 B vs localPlayerMgr +0x568/4 B at symbols/fields.jsonl:301` |
| field-conflict | `include/ui/UiFontDialog.h:301` | - | `Font.m_pageTextures +0x2c/12 B vs page_textures +0x2c/4 B at symbols/fields.jsonl:2925` |
| field-conflict | `include/ui/UiFontDialog.h:336` | - | `FontManager.m_fonts +0x8/44 B vs fonts +0x8/40 B at symbols/fields.jsonl:2936` |
| field-conflict | `include/vehicle/FelonyEventsLists.h:229` | - | `TrafficEvent.m_vehicleAiStateMap +0xe0/184 B vs vehicle_ai_state_map +0xe0/180 B at symbols/fields.jsonl:7913` |
| field-conflict | `include/vehicle/FelonyEventsLists.h:320` | - | `TrafficEventSpawner.m_eventWeightsMap +0x2c/120 B vs event_weights_map +0x2c/4 B at symbols/fields.jsonl:7935` |
| field-conflict | `include/vehicle/GameVehicleKinematics.h:281` | - | `GameVehicleManager.m_spatialGrid +0x18/1 B vs spatial_grid +0x18/28072 B at symbols/fields.jsonl:3164` |
| field-conflict | `include/vehicle/LaneTrackTrajectory.h:324` | - | `LaneTrackData.m_entries +0x14/3124 B vs entries +0x14/3120 B at symbols/fields.jsonl:3966` |
| field-conflict | `include/vehicle/PlayerAnalysisFelony.h:424` | - | `TrafficEventSpawner.m_eventWeightsMap +0x2c/120 B vs event_weights_map +0x2c/4 B at symbols/fields.jsonl:7935` |
| field-conflict | `include/vehicle/PlayerAnalysisFelony.h:632` | - | `PlayerAnalysisChannel.m_ignoredVehicleRoles +0xe0/16 B vs ignored_vehicle_roles +0xe0/12 B at symbols/fields.jsonl:5683` |
| field-conflict | `include/vehicle/PlayerAnalysisFelony.h:690` | - | `PlayerAnalysis.m_channelsMap +0xc0/1048 B vs channels_map +0xc0/1044 B at symbols/fields.jsonl:5672` |
| field-conflict | `include/vehicle/VehicleSimArbiter.h:637` | - | `VehicleSimulationArbiter.m_anchors +0xbc0/104 B vs anchors +0xbc0/100 B at symbols/fields.jsonl:8700` |
| field-conflict | `include/world/ChunkProvidersAsync.h:339` | - | `ShiftAsrdAtrdOwner.m_asrdWrappers +0x0/80 B vs asrd_wrappers +0x0/76 B at symbols/fields.jsonl:7181` |
| field-conflict | `include/world/ChunkProvidersAsync.h:340` | - | `ShiftAsrdAtrdOwner.m_atrdWrappers +0x50/80 B vs atrd_wrappers +0x50/76 B at symbols/fields.jsonl:7183` |
| field-conflict | `include/world/HinfPropSystem.h:779` | - | `PropSystem.m_disabledPropTypes +0x120/40 B vs disabled_prop_types +0x120/8 B at symbols/fields.jsonl:6075` |
| field-conflict | `include/world/RuntimePropFragments.h:342` | - | `PropSystem.m_disabledPropTypes +0x120/40 B vs disabled_prop_types +0x120/8 B at symbols/fields.jsonl:6075` |
| field-conflict | `include/world/WorldStreaming.h:309` | - | `SectorCallbackPalette.m_paletteCount +0x400/4 B vs palette_count +0x181c/4 B at symbols/fields.jsonl:7111` |
| field-conflict | `include/world/WorldStreaming.h:311` | - | `SectorCallbackPalette.m_lastCallbackPtr +0x181c/4 B vs last_callback_ptr +0x400/4 B at symbols/fields.jsonl:7110` |
| field-conflict | `include/world/WorldStreaming.h:592` | - | `ShiftSceneTracking.m_grtdTiles +0x4/80 B vs grtd_tiles +0x4/76 B at symbols/fields.jsonl:7322` |
| field-conflict | `include/zap/CityLockAutoPilot.h:270` | - | `ZapAIPresenceMgr.m_config +0x180/56 B vs config +0x180/54 B at symbols/fields.jsonl:9187` |
| field-conflict | `include/zap/PlayerZapController.h:195` | - | `PlayerZapController.m_settings +0xb58/756 B vs settings +0xb58/896 B at symbols/fields.jsonl:5813` |
| field-conflict | `include/zap/ZapCoreExtended.h:245` | - | `PlayerGamePlay.m_localPlayerIds +0x4/8 B vs local_player_ids +0x4/2 B at symbols/fields.jsonl:5702` |
| field-conflict | `include/zap/ZapEventsTasks.h:196` | - | `PlayerZapController.m_cameraMovementCtrl +0x3cc/124 B vs camera_movement_ctrl +0x3cc/136 B at symbols/fields.jsonl:5788` |
| field-conflict | `include/zap/ZapTransitionEnterL0.h:304` | - | `AIManager.m_highLevelRouteManager +0x550/1 B vs high_level_route_manager +0x550/66048 B at symbols/fields.jsonl:702` |
| no-pad | `src/cutscene/cutscene_director_audio.cpp:21` | 0x008229D0 | `SIZE 64, AOT 40, next +128, 82 00 ef 29 82 00 / d9 44 24 04 83 ec` |
| no-pad | `src/lua/lua_markers_props.cpp:275` | 0x006628E0 | `SIZE 256, AOT 237, next +1344, 66 00 a4 29 66 00 / a1 28 72 fe 00 85` |
| no-pad | `src/lua/lua_markers_props.cpp:313` | 0x00663180 | `SIZE 256, AOT 237, next +544, 66 00 44 32 66 00 / 53 8b 5c 24 08 56` |
| no-pad | `src/network/orbit_string_online_access.cpp:328` | 0x004A3DB0 | `SIZE 80, AOT 27, next +112, 4a 00 c1 3d 4a 00 / c3 cc cc cc cc cc` |
| no-pad | `src/network/orbit_string_online_access.cpp:479` | 0x004A4060 | `SIZE 112, AOT 60, next +288, 4a 00 7e 40 4a 00 / 8a 44 24 08 8b 4c` |
| no-pad | `src/network/sno_snv_managers.cpp:153` | 0x007A3940 | `SIZE 96, AOT 93, next +304, 30 5c ea 00 5b c3 / a1 28 72 fe 00 53` |
| no-pad | `src/scoring/player_gameplay.cpp:241` | 0x00782540 | `SIZE 64, AOT 58, next +320, ff 5f 5e c2 04 00 / 0f b6 44 24 08 8b` |
| null-contract | `include/replay/ReplayStream.h:135` | - | `comparison of array 'this->m_buckets' not equal to a null pointer is always true` |
| null-contract | `include/vehicle/PlayerAnalysisFelony.h:246` | - | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `include/vehicle/PlayerAnalysisFelony.h:252` | - | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/ai/ai_vehicle_pathfinder.cpp:245` | 0x00412A90 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/ai/ai_vehicle_pathfinder.cpp:251` | 0x00412A90 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/audio/dialogs_leaderboard_oneshot.cpp:412` | 0x0072D820 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/audio/dialogs_leaderboard_oneshot.cpp:418` | 0x0072D820 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/minimap/minimap_mspace.cpp:317` | 0x00760F50 | `reference cannot be bound to dereferenced null pointer in well-defined C++ code; comparison may be assumed to always evaluate to true` |
| null-contract | `src/minimap/traffic_lane_movie.cpp:70` | 0x00766130 | `reference cannot be bound to dereferenced null pointer in well-defined C++ code; comparison may be assumed to always evaluate to true` |
| null-contract | `src/minimap/traffic_road_selector.cpp:25` | 0x00771150 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/minimap/traffic_road_selector.cpp:31` | 0x00771150 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/minimap/traffic_road_selector.cpp:63` | 0x00771200 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/minimap/traffic_road_selector.cpp:69` | 0x00771200 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/minimap/traffic_road_selector.cpp:154` | 0x00771620 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/minimap/traffic_road_selector.cpp:160` | 0x00771620 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/network/mood_loading_online_error.cpp:589` | 0x004A28D0 | `comparison of address of 'overlayMgr->m_dialogHost' not equal to a null pointer is always true` |
| null-contract | `src/network/online_session_base.cpp:404` | 0x004A69A0 | `comparison of address of 'overlay->m_errorMsgMgr' not equal to a null pointer is always true` |
| null-contract | `src/network/orbit_string_online_access.cpp:601` | 0x004A44B0 | `comparison of address of 'overlay->m_errorMsgMgr' not equal to a null pointer is always true` |
| null-contract | `src/replay/film_director_ui.cpp:333` | 0x00742950 | `comparison of address of 'ovl->m_errorMessageManager' not equal to a null pointer is always true` |
| null-contract | `src/replay/film_director_ui.cpp:348` | 0x007429F0 | `comparison of address of 'ovl->m_errorMessageManager' not equal to a null pointer is always true` |
| null-contract | `src/replay/film_director_ui.cpp:365` | 0x00742AB0 | `comparison of address of 'ovl->m_errorMessageManager' not equal to a null pointer is always true` |
| null-contract | `src/replay/film_director_ui.cpp:549` | 0x007435F0 | `comparison of address of 'ovl->m_errorMessageManager' not equal to a null pointer is always true` |
| null-contract | `src/ui/ui_font_dialog.cpp:13` | 0x00728720 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/ui/ui_font_dialog.cpp:19` | 0x00728720 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/ui/ui_font_dialog.cpp:38` | 0x00728870 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/ui/ui_font_dialog.cpp:44` | 0x00728870 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/ui/ui_font_dialog.cpp:209` | 0x00729240 | `comparison of address of 'node->kv' not equal to a null pointer is always true` |
| null-contract | `src/ui/ui_font_dialog.cpp:217` | 0x00729240 | `comparison of address of 'node->kv' not equal to a null pointer is always true` |
| null-contract | `src/ui/ui_font_dialog.cpp:231` | 0x007293B0 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/ui/ui_font_dialog.cpp:237` | 0x007293B0 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/vehicle/player_analysis_felony.cpp:401` | 0x007F5B70 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/vehicle/player_analysis_felony.cpp:407` | 0x007F5B70 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/vehicle/player_analysis_felony.cpp:433` | 0x007F5C20 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/vehicle/player_analysis_felony.cpp:439` | 0x007F5C20 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/vehicle/player_analysis_felony.cpp:464` | 0x007F5CD0 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| null-contract | `src/vehicle/player_analysis_felony.cpp:470` | 0x007F5CD0 | `comparison of address of 'node->value' not equal to a null pointer is always true` |
| original-index | `src/cutscene/cutscene_director_audio.cpp:318` | 0x00824A70 | `m_hiddenVehicles[m_hiddenVehicleCount], capacity 32, count load and scaled access at 0x00824AAC` |
| split-field | `include/audio/CommentaryManagerCore.h:408` | - | `CommentaryManager.m_disabledTrigger +0x1c3dd inside disable_flags +0x1c3dc/2 B at symbols/fields.jsonl:1831` |
| split-field | `include/audio/CommentaryManagerCore.h:423` | - | `CommentaryManager.m_felonyLimit +0x1c530 inside pending_collision_event_type +0x1c52c/8 B at symbols/fields.jsonl:1842` |
| split-field | `include/audio/SpeechParticleCommentary.h:551` | - | `CommentaryEventData.m_pad81 +0x81/4 B cuts flags +0x80/2 B at symbols/fields.jsonl:1790` |
| split-field | `include/network/OnlineSessionBase.h:299` | - | `PartyBusManager.m_pad_7A4 +0x7a1/3108 B cuts selected_tutorial_idx +0x13c4/4 B at symbols/fields.jsonl:5338` |
| split-field | `include/render/GraphicsManagerCore.h:164` | - | `SubmodelGeometry.pad_18 +0x18/4 B cuts vertex_buffers +0x14/8 B at symbols/fields.jsonl:7783` |
| split-field | `include/replay/ReplaySystem.h:246` | - | `ReplayDirectorTrack.m_recListHead +0xa010 inside rec_list_sentinel +0xa00c/8 B at symbols/fields.jsonl:6366` |
| split-field | `include/vehicle/GameVehicleExt.h:193` | - | `PhysicsVehicle.m_pad_0000 +0x0/4540 B cuts lifecycle_and_crush_flags +0x11ba/4 B at symbols/fields.jsonl:5600` |
| split-field | `include/vehicle/GameVehicleExt.h:195` | - | `PhysicsVehicle.m_pad_11BD +0x11bd/19 B cuts lifecycle_and_crush_flags +0x11ba/4 B at symbols/fields.jsonl:5600` |
| split-field | `include/vehicle/LaneTrackTrajectory.h:649` | - | `VehicleCarrierCallbackMgr.m_mountCallbacksNext +0x40 inside mount_callbacks_sentinel +0x3c/8 B at symbols/fields.jsonl:8293` |
| split-field | `include/vehicle/VehicleSimArbiter.h:366` | - | `DemoVehiclePathFollowerMgr.m_sentinelNext +0x128 inside active_map_sentinel +0x124/8 B at symbols/fields.jsonl:2334` |
| split-field | `include/world/HinfPropSystem.h:441` | - | `CollisionSeverityTracker.m_tier1 +0xf8 inside tier_thresholds +0xf4/8 B at symbols/fields.jsonl:1770` |
| split-field | `include/world/HinfPropSystem.h:671` | - | `RuntimeProp.m_prev +0x4 inside list_links +0x0/8 B at symbols/fields.jsonl:6855` |
| split-field | `include/world/RuntimePropFragments.h:227` | - | `RuntimeProp.m_prev +0x4 inside list_links +0x0/8 B at symbols/fields.jsonl:6855` |
| temporary-address | `src/world/skydome_animated_prop.cpp:150` | 0x00593B70 | `taking the address of a temporary object of type 'Mat44fEx'` |
| union-init | `src/network/mood_loading_online_error.cpp:52` | 0x004A09B0 | `MoodEntryMeta initializes five alternatives of one union` |
| wrapper | `include/ai/AIPathManagerStuck.h:43` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/ai/AIVehiclePathfinder.h:32` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/ai/AIVehiclePathfinder.h:548` | - | `ZeroInitPtr, 4 B, fields 1` |
| wrapper | `include/audio/DialogsLeaderboardOneShot.h:205` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/audio/Sim120HzAudioBridge.h:56` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/audio/SpeechParticleCommentary.h:169` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/audio/SpeechParticleCommentary.h:255` | - | `ZeroInitFlag, 1 B, fields 1` |
| wrapper | `include/common/dsf_base.h:19` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/core/GearCore.h:309` | - | `UninitTag, 1 B, fields 0` |
| wrapper | `include/core/VehicleShadowEngineSlots.h:333` | - | `TrivialServiceSlot, 1 B, fields 1` |
| wrapper | `include/core/VehicleShadowEngineSlots.h:361` | - | `EngineSlot2F4Service, 1 B, fields 0` |
| wrapper | `include/cutscene/CutsceneDirectorAudio.h:78` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/cutscene/CutsceneDirectorAudio.h:545` | - | `KeyedMapSceneIterPod, 4 B, fields 1` |
| wrapper | `include/cutscene/CutsceneTrackTypes.h:59` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/fx/DynamicLightPool.h:177` | - | `DynamicLightPodIter, 4 B, fields 1` |
| wrapper | `include/lua/LuaHost.h:31` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/lua/LuaMarkersProps.h:127` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/lua/LuaModulesFelonyShop.h:72` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/lua/LuaRaceAtlasModules.h:98` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/lua/LuaSpawnRoutesModules.h:160` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/lua/LuaSpoolPropsModules.h:149` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/minimap/PipCivilianTraffic.h:75` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/minimap/TrafficLaneMovie.h:37` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/network/MoodLoadingOnlineError.h:524` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/network/NetworkEventSNO.h:106` | - | `NoInitTag, 1 B, fields 0` |
| wrapper | `include/network/NetworkEventSNO.h:278` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/network/NetworkEventSNO.h:446` | - | `SNOInitTag, 1 B, fields 0` |
| wrapper | `include/network/OnlineSessionBase.h:254` | - | `PeerSlotRef, 1 B, fields 1` |
| wrapper | `include/network/OnlineSessionBase.h:439` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/network/OrbitStringOnlineAccess.h:432` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/network/SnoSnvManagers.h:57` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/network/SnoSnvManagers.h:78` | - | `NoInitTag, 1 B, fields 0` |
| wrapper | `include/render/GraphicsManagerCore.h:97` | - | `ResourceSlotNode, 4 B, fields 1` |
| wrapper | `include/render/GraphicsResourceMgr.h:162` | - | `MaterialPassSlotHolder, 4 B, fields 1` |
| wrapper | `include/replay/ReplayGameState.h:173` | - | `EngineSlotRegistry, 1 B, fields 0` |
| wrapper | `include/replay/ReplayGameState.h:189` | - | `ReplaySystemPodRef, 4 B, fields 1` |
| wrapper | `include/scoring/FlowStatesTail.h:59` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/ui/GarageFrontend.h:85` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/ui/MenuControllerOps.h:135` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/ui/MultiplayerOnlineHud.h:73` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/ui/MultiplayerOnlineHud.h:85` | - | `TextureSlotRef, 4 B, fields 1` |
| wrapper | `include/ui/MultiplayerOnlineHud.h:257` | - | `TextureSlot, 1 B, fields 0` |
| wrapper | `include/ui/SingleplayerHudOnline.h:124` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/ui/SingleplayerHudOnline.h:359` | - | `TextureSlot, 1 B, fields 0` |
| wrapper | `include/vehicle/LaneTrackTrajectory.h:526` | - | `VehicleTrajectoryKeyframeCtorAnchor, 1 B, fields 0` |
| wrapper | `include/vehicle/PlayerAnalysisFelony.h:35` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/vehicle/PlayerAnalysisFelony.h:386` | - | `SpawnerHandleSlot, 4 B, fields 1` |
| wrapper | `include/vehicle/VehicleSimArbiter.h:99` | - | `PodVehicleHandle, 4 B, fields 1` |
| wrapper | `include/vehicle/VehicleSimArbiter.h:150` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/vehicle/VehicleSimArbiter.h:401` | - | `VehicleSimAnchorHandle, 4 B, fields 1` |
| wrapper | `include/vehicle/VehicleSimArbiter.h:563` | - | `AnchorPtrIter, 4 B, fields 1` |
| wrapper | `include/vehicle/VehicleSimArbiter.h:573` | - | `AnchorPtrPod, 4 B, fields 1` |
| wrapper | `include/vehicle/VehicleSimArbiter.h:622` | - | `AnchorHandlePod, 4 B, fields 1` |
| wrapper | `include/world/ChunkProvidersAsync.h:64` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/world/ChunkProvidersAsync.h:81` | - | `PodHandle, 4 B, fields 1` |
| wrapper | `include/world/ChunkProvidersAsync.h:111` | - | `PodPtrIter, 4 B, fields 1` |
| wrapper | `include/world/ChunkProvidersAsync.h:523` | - | `PodServiceSlot, 1 B, fields 1` |
| wrapper | `include/world/ChunkProvidersAudio.h:51` | - | `VolatilePtrSlot, 4 B, fields 1` |
| wrapper | `include/world/ChunkProvidersPropBill.h:73` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/world/HinfPropSystem.h:44` | - | `NonTrivialPtrArg, 4 B, fields 1` |
| wrapper | `include/world/HinfPropSystem.h:87` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/world/RuntimePropFragments.h:72` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/world/SkyDomeAnimatedProp.h:120` | - | `ServiceSlotRef, 4 B, fields 1` |
| wrapper | `include/world/WorldStreaming.h:29` | - | `NonTrivialPtrArg, 4 B, fields 1` |
| wrapper | `include/zap/ZapCoreExtended.h:260` | - | `TextureSlotHandle, 4 B, fields 1` |

#### LOW

| Rule | Location | VA | Evidence |
| --- | --- | --- | --- |
| padded-shrink | `src/network/online_session_base.cpp:459` | 0x004A6C10 | `SIZE 37, AOT 38, next +48, 00 e9 eb 0e 05 00 / cc cc cc cc cc cc` |
| padded-shrink | `src/render/graphics_manager_core.cpp:423` | 0x00BAB020 | `SIZE 10, AOT 11, next +64, 01 e9 86 4f 00 00 / cc cc cc cc cc cc` |
| padded-shrink | `src/world/chunk_providers_async.cpp:52` | 0x00488F00 | `SIZE 30, AOT 158, next +32, 00 e9 92 fd ff ff / cc cc` |
| padded-shrink | `src/world/chunk_providers_async.cpp:68` | 0x00488F90 | `SIZE 30, AOT 171, next +192, 00 e9 82 fd ff ff / cc cc 56 68 f4 91` |
| padded-shrink | `src/world/chunk_providers_audio.cpp:204` | 0x0048E440 | `SIZE 30, AOT 160, next +144, 00 e9 c2 fe ff ff / cc cc 6a 5c e8 19` |
| shift-range | `include/ui/MenuControllerOps.h:124` | - | `1u << layer` |
| shift-range | `include/ui/MultiplayerOnlineHud.h:319` | - | `0xFFFFFFFFu >> ((7u - (typeId >> 28)) * 4u)` |
| shift-range | `include/vehicle/GameVehicleExt.h:119` | - | `1u << bit` |
| shift-range | `include/vehicle/GameVehicleExt.h:123` | - | `m_bits >> bit` |
| shift-range | `include/vehicle/GameVehicleExt.h:128` | - | `1 << bit` |
| shift-range | `include/vehicle/GameVehicleExt.h:128` | - | `v << bit` |
| shift-range | `include/vehicle/GameVehicleExt.h:132` | - | `1u << bit` |
| shift-range | `include/vehicle/GameVehicleExt.h:136` | - | `1u << bit` |
| shift-range | `include/vehicle/GameVehicleKinematics.h:138` | - | `1u << bit` |
| shift-range | `include/vehicle/GameVehicleKinematics.h:142` | - | `m_bits >> bit` |
| shift-range | `src/audio/audio_manager.cpp:224` | 0x008497A0 | `1u << (i + 2)` |
| shift-range | `src/audio/audio_manager.cpp:224` | 0x008497A0 | `1u << i` |
| shift-range | `src/audio/audio_manager.cpp:332` | 0x0084A320 | `1u << i` |
| shift-range | `src/audio/dialogs_leaderboard_oneshot.cpp:595` | 0x0072E000 | `1 << (playerIndex + 2)` |
| shift-range | `src/audio/sim120hz_audio_bridge.cpp:530` | 0x0053CF60 | `1u << i` |
| shift-range | `src/audio/sim120hz_audio_bridge.cpp:547` | 0x0053CFE0 | `1u << i` |
| shift-range | `src/audio/sim120hz_audio_bridge.cpp:566` | 0x0053D060 | `1u << i` |
| shift-range | `src/audio/sim120hz_audio_bridge.cpp:578` | 0x0053D0B0 | `1u << stateIdx` |
| shift-range | `src/audio/sim120hz_audio_bridge.cpp:602` | 0x0053D120 | `1u << stateIdx` |
| shift-range | `src/core/calibration_core.cpp:42` | 0x006D3FE0 | `0xFFFFFFFFu >> ((7u - (baseTypeId >> 28)) * 4u)` |
| shift-range | `src/ui/garage_frontend.cpp:455` | 0x006C84F0 | `1u << layer` |
| shift-range | `src/ui/garage_frontend.cpp:464` | 0x006C84F0 | `1u << layer` |
| shift-range | `src/ui/menu_controller_ops.cpp:125` | 0x006CB220 | `1 << buttonIdx` |
| shift-range | `src/ui/menu_controller_ops.cpp:133` | 0x006CB260 | `1 << buttonIdx` |
| shift-range | `src/vehicle/game_vehicle_core.cpp:21` | 0x008CF0E0 | `static_cast<uint16_t>(static_cast<uint8_t>(draw) & 1) << shift` |
| shift-range | `src/vehicle/game_vehicle_core.cpp:22` | 0x008CF0E0 | `1 << shift` |
| shift-range | `src/vehicle/vehicle_spec_vsct.cpp:265` | 0x0088D100 | `1ULL << bitIndex` |
| shift-range | `src/vehicle/vehicle_spec_vsct.cpp:372` | 0x0088D540 | `1u << (type - 1)` |
| shift-range | `src/world/chunk_providers_audio.cpp:302` | 0x0048E860 | `1ULL << surfaceA` |
| shift-range | `src/world/chunk_providers_audio.cpp:303` | 0x0048E860 | `1ULL << surfaceB` |
| shift-range | `src/world/chunk_providers_audio.cpp:325` | 0x0048E930 | `1ULL << surfaceA` |
| shift-range | `src/world/chunk_providers_audio.cpp:326` | 0x0048E930 | `1ULL << surfaceB` |
| shift-range | `src/world/chunk_providers_audio.cpp:533` | 0x0048F470 | `1ULL << surfaceIndex` |
| shift-range | `src/world/world_streaming.cpp:73` | 0x00580C70 | `(uint8_t)bitVal << shift` |
| shift-range | `src/world/world_streaming.cpp:73` | 0x00580C70 | `1 << shift` |
| signed-range | `src/audio/speech_particle_commentary.cpp:530` | 0x00730480 | `2 * hole` |
| signed-range | `src/audio/speech_particle_commentary.cpp:531` | 0x00730480 | `2 * idx` |
| signed-range | `src/citylock/route_arrows_tracking.cpp:152` | 0x007D5A70 | `2 * hole` |
| signed-range | `src/citylock/route_arrows_tracking.cpp:154` | 0x007D5A70 | `2 * idx` |
| signed-range | `src/fx/dynamic_light_pool.cpp:72` | 0x0050CB60 | `2 * hole` |
| signed-range | `src/fx/dynamic_light_pool.cpp:73` | 0x0050CB60 | `2 * idx` |
| signed-range | `src/fx/dynamic_light_pool.cpp:107` | 0x0050CC40 | `2 * step` |
| signed-range | `src/fx/dynamic_light_pool.cpp:109` | 0x0050CC40 | `2 * step` |
| signed-range | `src/fx/dynamic_light_pool.cpp:286` | 0x0050F410 | `2 * hole` |
| signed-range | `src/fx/dynamic_light_pool.cpp:287` | 0x0050F410 | `2 * idx` |
| signed-range | `src/fx/dynamic_light_pool.cpp:319` | 0x0050F8D0 | `2 * step` |
| signed-range | `src/fx/dynamic_light_pool.cpp:321` | 0x0050F8D0 | `2 * step` |
| signed-range | `src/minimap/traffic_lane_movie.cpp:130` | 0x00768610 | `29 * 29` |
| signed-range | `src/minimap/traffic_lane_movie.cpp:162` | 0x007689C0 | `j * 29` |
| signed-range | `src/minimap/traffic_road_selector.cpp:180` | 0x00771690 | `static_cast<int32_t>(pair->first - g_TrafficSettingsTable->m_roadSegments) * 2` |
| signed-range | `src/minimap/traffic_road_selector.cpp:284` | 0x00772270 | `static_cast<int32_t>(pair->first - g_TrafficSettingsTable->m_roadSegments) * 2` |
| signed-range | `src/minimap/traffic_road_selector.cpp:404` | 0x00772DA0 | `2 * hole` |
| signed-range | `src/minimap/traffic_road_selector.cpp:405` | 0x00772DA0 | `2 * idx` |
| signed-range | `src/minimap/traffic_road_selector.cpp:456` | 0x00773350 | `2 * step` |
| signed-range | `src/minimap/traffic_road_selector.cpp:458` | 0x00773350 | `2 * step` |
| signed-range | `src/minimap/traffic_road_selector.cpp:472` | 0x007733F0 | `2 * step` |
| signed-range | `src/minimap/traffic_road_selector.cpp:474` | 0x007733F0 | `2 * step` |
| signed-range | `src/minimap/traffic_road_selector.cpp:713` | 0x00774570 | `(a + 1) * (b + 1) * 0x3067` |
| signed-range | `src/minimap/traffic_road_selector.cpp:741` | 0x00775D10 | `i * 2` |
| signed-range | `src/minimap/traffic_road_selector.cpp:742` | 0x00775D10 | `i * 2` |
| signed-range | `src/minimap/traffic_road_selector.cpp:743` | 0x00775D10 | `i * 2` |
| signed-range | `src/minimap/traffic_road_selector.cpp:744` | 0x00775D10 | `i * 2` |
| signed-range | `src/minimap/traffic_road_selector.cpp:745` | 0x00775D10 | `i * 2` |
| signed-range | `src/scoring/player_gameplay.cpp:198` | 0x007822B0 | `((z << 6) \| (param2 & 0x3F)) * 2` |
| signed-range | `src/scoring/player_gameplay.cpp:198` | 0x007822B0 | `z << 6` |
| signed-range | `src/scoring/player_gameplay.cpp:199` | 0x007822B0 | `v * 256` |
| signed-range | `src/ui/garage_frontend.cpp:158` | 0x006C3AA0 | `(t.minute + t.hour * 60) * 60` |
| signed-range | `src/ui/garage_frontend.cpp:158` | 0x006C3AA0 | `t.hour * 60` |
| signed-range | `src/world/world_streaming.cpp:149` | 0x00580F40 | `slotIndex * 0x20` |
| stl-layout | `include/profile/ProfileExt.h:400` | - | `ProfileManager from +0x50, verify with VC9` |
| stl-layout | `include/profile/ProfileManager.h:194` | - | `ProfileManager from +0x50, verify with VC9` |
| stl-layout | `include/vehicle/LaneTrackTrajectory.h:565` | - | `VehicleTrajectoryBuffer from +0x24, verify with VC9` |
| tiny | `src/audio/audio_subsystems.cpp:20` | 0x0084B040 | `c3` |
| tiny | `src/audio/sim120hz_audio_bridge.cpp:165` | 0x0053AC30 | `c3` |
| tiny | `src/audio/sim120hz_audio_bridge.cpp:192` | 0x0053AD20 | `c3` |
| tiny | `src/audio/sim120hz_audio_bridge.cpp:399` | 0x0053C050 | `c3` |
| tiny | `src/audio/sim120hz_audio_bridge.cpp:417` | 0x0053C0A0 | `c3` |
| tiny | `src/audio/sim120hz_audio_bridge.cpp:421` | 0x0053C0B0 | `c2 0c 00` |
| tiny | `src/audio/sim120hz_audio_bridge.cpp:428` | 0x0053C0C0 | `c2 04 00` |
| tiny | `src/audio/sim120hz_audio_bridge.cpp:515` | 0x0053CF30 | `c3` |
| tiny | `src/cockpit/cockpit_occupant.cpp:14` | 0x005624F0 | `c3` |
| tiny | `src/cockpit/cockpit_occupant.cpp:37` | 0x00562DC0 | `c3` |
| tiny | `src/cutscene/cutscene_track_core.cpp:97` | 0x008203B0 | `32 c0 c3` |
| tiny | `src/fx/particle_explosions.cpp:51` | 0x00514A00 | `c3` |
| tiny | `src/minimap/traffic_lane_movie.cpp:393` | 0x0076BF20 | `c3` |
| tiny | `src/network/network_event_sno.cpp:494` | 0x007A2DE0 | `c3` |
| tiny | `src/network/sno_snv_managers.cpp:400` | 0x007A52D0 | `c2 04 00` |
| tiny | `src/render/renderer_math_params.cpp:97` | 0x00BA6B50 | `c3` |
| tiny | `src/render/renderer_math_params.cpp:101` | 0x00BA6B60 | `c3` |
| tiny | `src/render/renderer_math_params.cpp:105` | 0x00BA6B70 | `32 c0 c3` |
| tiny | `src/render/renderer_math_params.cpp:110` | 0x00BA6B80 | `c3` |
| tiny | `src/render/scene_render_view.cpp:478` | 0x006C32D0 | `c3` |
| tiny | `src/scoring/flow_states_scoring.cpp:75` | 0x0078E2F0 | `c3` |
| tiny | `src/ui/ui_font_dialog.cpp:66` | 0x007288E0 | `c3` |
| tiny | `src/vehicle/felony_events_lists.cpp:203` | 0x007F3B60 | `c2 80 00` |
| tiny | `src/vehicle/lane_track_trajectory.cpp:52` | 0x008F0AE0 | `c3` |
| tiny | `src/vehicle/lane_track_trajectory.cpp:247` | 0x008F1750 | `c3` |
| tiny | `src/vehicle/lane_track_trajectory.cpp:289` | 0x008F1830 | `c2 04 00` |
| tiny | `src/vehicle/lane_track_trajectory.cpp:455` | 0x008F4530 | `8b c1 c3` |
| tiny | `src/vehicle/lane_track_trajectory.cpp:476` | 0x008F6290 | `c3` |
| tiny | `src/world/chunk_providers_async.cpp:508` | 0x0048BD60 | `c2 04 00` |
| tiny | `src/world/hinf_prop_system.cpp:260` | 0x00588650 | `c2 10 00` |
| tiny | `src/world/orphanage_assist.cpp:547` | 0x00488A40 | `c2 04 00` |
| tiny | `src/world/world_streaming.cpp:330` | 0x00583110 | `c2 08 00` |
| wrapper | `include/cockpit/CockpitOccupant.h:41` | - | `Mat44IdentityTag, 1 B, fields 0` |
| wrapper | `include/network/SnoSnvManagers.h:224` | - | `OrphanageService, 4 B, fields 1` |
| wrapper | `include/vehicle/VehicleSimArbiter.h:138` | - | `ClassFactoryHandle, 4 B, fields 1` |

### Unchecked layouts (LOW)

These types have a field at offset 16 or beyond, or a multi-byte filler, and no recognized size or offset assertion in the same file.

| File | Definition lines |
| --- | --- |
| `include/ai/AIPathManagerStuck.h` | 120 |
| `include/ai/AIVehiclePathfinder.h` | 97, 286, 307, 487 |
| `include/audio/AudioManager.h` | 30, 153, 169, 177, 193, 248, 273, 284, 340, 367 |
| `include/audio/AudioSubsystems.h` | 70, 185, 190, 195, 214, 242, 269, 298, 332, 373, 390, 437 |
| `include/audio/CommentaryManagerCore.h` | 41, 55, 135, 179, 267, 327, 342, 348, 361 |
| `include/audio/DialogsLeaderboardOneShot.h` | 68, 95, 130, 171, 217, 265, 286, 311, 335, 351, 369, 401, 473, 492, 569 |
| `include/audio/Sim120HzAudioBridge.h` | 139, 160, 165, 178, 200, 215, 299, 376, 389, 409, 420, 430, 496, 521 |
| `include/audio/SpeechParticleCommentary.h` | 110, 147, 174, 217, 238, 261, 307, 340, 369, 392, 451, 468, 548, 564 |
| `include/camera/CameraControllerScene.h` | 78, 113, 174, 274, 280, 369, 408, 425, 434, 456, 473, 494 |
| `include/camera/CameraSystem.h` | 33, 83, 102, 132 |
| `include/citylock/CityLockBarriers.h` | 38, 60, 79, 84, 109, 180, 189, 199, 211, 232, 248, 287, 350, 363, 373, 384, 391, 419 |
| `include/citylock/RouteArrowsTracking.h` | 30, 96, 106, 122, 186, 208, 356, 436, 452 |
| `include/cockpit/CockpitOccupant.h` | 35, 91, 102, 107, 190, 222, 246, 258, 272, 326, 355, 457, 484, 509, 522 |
| `include/core/GearCore.h` | 57, 63, 83, 97, 162, 177, 207, 227, 268, 286, 353, 380, 415 |
| `include/core/VehicleShadowEngineSlots.h` | 159, 166, 178, 196, 257, 286, 306, 319 |
| `include/cutscene/CutsceneDirectorAudio.h` | 43, 165, 180, 234, 549, 637, 649, 803 |
| `include/cutscene/CutsceneTrackCore.h` | 142, 152, 213, 257, 280, 302, 319, 355, 388, 404, 483, 491 |
| `include/cutscene/CutsceneTrackTypes.h` | 340, 603, 743 |
| `include/dsf_decomp.h` | 21 |
| `include/fx/DynamicLightPool.h` | 65, 125, 139, 278, 292, 301, 313, 329, 337, 353, 366, 375, 390, 396 |
| `include/fx/ParticleExplosions.h` | 25, 470, 535, 550, 566, 583, 597, 614, 662, 671, 682, 741 |
| `include/lua/LuaHost.h` | 130 |
| `include/lua/LuaMarkersProps.h` | 313, 420 |
| `include/lua/LuaModulesFelonyShop.h` | 399 |
| `include/lua/LuaSpoolPropsModules.h` | 393 |
| `include/minimap/MinimapMspace.h` | 101, 107, 172, 327, 334, 350, 358, 376, 402, 460, 540 |
| `include/minimap/PipCivilianTraffic.h` | 39, 103, 201, 212, 242, 259, 327, 345, 356, 375, 389, 415, 423, 516 |
| `include/minimap/TrafficLaneMovie.h` | 77, 200, 220, 229, 237, 263, 268, 282, 295, 327, 346, 354, 361, 383, 393, 427, 440, 461, 474, 496 |
| `include/minimap/TrafficRoadSelector.h` | 86, 159, 166, 180, 478, 618, 623, 675, 697, 707, 711, 716, 794, 813, 819, 887 |
| `include/network/MoodLoadingOnlineError.h` | 38, 75, 108, 127, 136, 199, 239, 435, 484, 509, 515, 536, 596, 632, 637, 644, 695, 736 |
| `include/network/NetworkEventSNO.h` | 238, 246, 252, 282, 317, 346, 377, 400, 405, 448, 512, 543, 564, 577 |
| `include/network/OnlineSessionBase.h` | 96, 146, 179, 189, 221, 244, 279, 295, 321, 342, 351, 361, 372, 386, 401, 443, 517 |
| `include/network/OrbitStringOnlineAccess.h` | 154, 165, 181, 216, 262, 313, 340, 366, 401, 437, 494, 538, 564 |
| `include/network/SnoSnvManagers.h` | 228, 234, 267, 356, 407, 420, 427, 474, 488, 535 |
| `include/profile/InputControlSets.h` | 21, 97, 120 |
| `include/profile/ProfileBlob.h` | 8 |
| `include/profile/ProfileExt.h` | 28, 67, 288, 309, 317, 349, 363, 396 |
| `include/profile/ProfileManager.h` | 20, 46, 126, 146, 152, 189 |
| `include/render/GraphicsManagerCore.h` | 46, 101, 110, 118, 126, 142, 161, 170, 199, 232, 243, 264, 278, 303, 320, 337, 353 |
| `include/render/GraphicsResourceMgr.h` | 73, 91, 102, 118, 146, 153, 166, 176, 194, 201, 230, 236, 244, 281, 286, 291, 296, 302, 308, 368, 383, 407, 420, 442, 448, 469, 476, 568 |
| `include/render/RendererMathParams.h` | 34, 50, 58, 70, 81, 111, 133, 139 |
| `include/render/SceneRenderView.h` | 90, 135, 148, 175, 183, 200, 224, 255, 309, 322, 330, 347, 366, 389, 411, 492, 529 |
| `include/replay/FilmDirectorUI.h` | 38, 112, 180, 219, 259, 276, 289, 296, 384, 436, 457 |
| `include/replay/ReplayCore.h` | 6, 17, 39 |
| `include/replay/ReplayGameState.h` | 75, 87, 108, 119, 123, 146, 161, 199, 204, 214, 231 |
| `include/replay/ReplaySpoolerSnap.h` | 111, 131, 146, 191, 200, 223, 234 |
| `include/replay/ReplayStream.h` | 17, 41, 64, 81, 98, 106, 112, 159, 231 |
| `include/replay/ReplaySystem.h` | 43, 63, 73, 159, 167, 184, 191, 203, 242, 274, 282 |
| `include/replay/ReplayVehicle.h` | 64, 72, 81, 95, 111, 239, 285, 318, 357 |
| `include/scoring/FlowStatesScoring.h` | 67, 239, 257, 273, 295, 338, 366, 398, 412, 428, 439, 445, 451, 488, 592, 619, 640, 651, 671, 682, 696, 721, 742, 781, 807, 817, 841 |
| `include/scoring/FlowStatesTail.h` | 132, 197, 218, 398, 403, 415, 439, 583, 604, 637, 643, 649, 674, 716, 732, 804, 813, 849, 863, 885, 935 |
| `include/scoring/PlayerGamePlay.h` | 123, 137, 166, 237, 260, 277, 313, 338 |
| `include/ui/FrontendSingleplayerHud.h` | 147, 153, 178, 243, 258, 285, 305, 339, 356, 413, 451, 459, 479, 489, 541, 553, 566, 579, 613, 619, 631, 645, 654, 662, 670, 681 |
| `include/ui/GarageFrontend.h` | 184, 251, 327, 371, 386, 398, 415, 428, 442, 511, 516, 541, 565, 607, 680, 689, 699, 710 |
| `include/ui/MenuControllerOps.h` | 46, 112, 139, 168, 200, 220, 237, 249, 254, 276, 290, 314, 376 |
| `include/ui/MmDkMenuController.h` | 17, 26, 33, 68, 79, 85, 112, 118, 124, 130, 136, 142, 148, 154, 160, 166, 172, 178, 184, 290, 300, 332, 388 |
| `include/ui/MultiplayerOnlineHud.h` | 98, 109, 137, 171, 181, 191, 272, 287, 330, 341, 350, 378, 395, 436, 444, 474, 496, 502 |
| `include/ui/SingleplayerHudOnline.h` | 135, 171, 177, 286, 374, 386, 429, 442, 757, 784, 799, 805, 813, 819, 828, 837, 860, 966, 973, 993, 1024, 1059, 1070 |
| `include/ui/UiFontDialog.h` | 129, 144, 165, 217, 246, 270, 288, 332, 352, 374, 385, 440, 449, 468, 508, 524, 530, 538 |
| `include/vehicle/FelonyAndVehicle.h` | 8 |
| `include/vehicle/FelonyEventsLists.h` | 23, 223, 245, 253, 269, 288, 297, 318, 333, 350, 377, 398, 408, 418 |
| `include/vehicle/GameVehicleCore.h` | 58, 72, 96, 112, 143 |
| `include/vehicle/GameVehicleExt.h` | 150, 155, 169, 371 |
| `include/vehicle/GameVehicleKinematics.h` | 413, 440, 461, 480 |
| `include/vehicle/LaneTrackTrajectory.h` | 606, 616 |
| `include/vehicle/PlayerAnalysisFelony.h` | 422 |
| `include/vehicle/VehicleCollisionConfig.h` | 6 |
| `include/vehicle/VehicleSimArbiter.h` | 266, 472, 478, 484 |
| `include/vehicle/VehicleSpecVsct.h` | 6, 32, 51, 56, 132, 137, 144, 174, 195, 202, 214, 219, 226, 235, 244, 249, 260, 270, 360 |
| `include/world/ChunkProvidersAsync.h` | 307, 337, 375, 398, 441, 482, 527 |
| `include/world/ChunkProvidersAudio.h` | 175, 238, 247, 288, 329, 350, 413, 419, 447, 466, 489, 555, 586, 593, 601, 608, 663 |
| `include/world/ChunkProvidersPropBill.h` | 224, 238, 261, 311, 327, 396, 424, 434, 452, 506, 591, 597, 640 |
| `include/world/HinfPropSystem.h` | 109, 115, 125, 130, 135, 225, 235, 279, 284, 345, 394, 435, 489, 503, 515, 562, 590, 609, 628, 663, 669, 709, 772 |
| `include/world/OrphanageAssist.h` | 490 |
| `include/world/RuntimePropFragments.h` | 56, 95, 105, 149, 164, 186, 210, 225, 288, 300, 336, 405, 418, 427, 436, 514 |
| `include/world/SkyDomeAnimatedProp.h` | 87, 98, 144, 166, 179, 195, 258, 302, 314, 320, 334, 356, 414, 432, 514, 535 |
| `include/world/WorldStreaming.h` | 78, 128, 153, 205, 217, 230, 249, 270, 282, 307, 390, 395, 419, 433, 442, 484, 515, 548, 559, 572, 584, 589 |
| `include/zap/CityLockAutoPilot.h` | 23, 72, 120, 165, 227, 243, 267, 278 |
| `include/zap/PlayerZapController.h` | 21 |
| `include/zap/ZapAttackShield.h` | 46, 62, 70, 115, 147, 196, 232, 246 |
| `include/zap/ZapCameraCtrls.h` | 48, 71, 97, 103, 121, 134, 146, 161, 190 |
| `include/zap/ZapCore.h` | 9, 25, 40, 48, 64, 91, 103, 119, 128 |
| `include/zap/ZapCoreExtended.h` | 102, 150, 222, 242, 255, 276, 281, 444, 469, 615, 622, 649, 802, 944, 998, 1138 |
| `include/zap/ZapEventsTasks.h` | 36, 57, 86, 105, 125, 149, 154, 165, 174, 181, 186, 191, 230, 242, 253 |
| `include/zap/ZapInputController.h` | 22, 30, 93, 110 |
| `include/zap/ZapListsSettings.h` | 42, 65, 81, 146, 175, 209 |
| `include/zap/ZapSelectorSpawn.h` | 37, 44, 92, 106, 112, 125, 139, 145, 160, 200 |
| `include/zap/ZapState.h` | 26, 46, 119, 136, 144, 151, 160, 171, 178, 184, 215, 235 |
| `include/zap/ZapTransitionEnterL0.h` | 130, 301, 329, 370, 381, 392, 470, 609, 692, 994, 1027, 1109 |
| `include/zap/ZapVisualController.h` | 48, 94, 121, 134, 154, 161, 176, 183, 195, 242 |
| `src/core/gear_core.cpp` | 105, 122 |
| `src/minimap/traffic_road_selector.cpp` | 122 |
| `src/render/scene_render_view.cpp` | 244, 443 |
| `src/vehicle/felony_events_lists.cpp` | 40 |

### Override boundaries

48 referenced tables contain 1924 bytes of targets, 492 bytes of index maps and 81 bytes of observed alignment. The table column gives offset, target count, map bytes and alignment in that order. The gap is the distance from the end of SIZE to the next indexed start. Pad counts consecutive CC or 90 bytes at the beginning of that gap. Byte windows stop at the next indexed start. Lengths are decimal.

| VA | Source | SIZE | AOT | Next | Gap | Pad | Last bytes / following bytes | Table |
| --- | --- | ---: | ---: | --- | ---: | ---: | --- | --- |
| 0x00415C70 | `ai/ai_path_manager_stuck.cpp:147` | 216 | 213 | 0x00415D50 | 8 | 8 | `00 5b 83 c4 10 c3 / cc cc cc cc cc cc` | - |
| 0x00416E20 | `ai/ai_path_manager_stuck.cpp:261` | 84 | 57 | 0x00416E80 | 12 | 12 | `41 00 4d 6e 41 00 / cc cc cc cc cc cc` | +60, 6, 0, 3 |
| 0x00487540 | `world/orphanage_assist.cpp:329` | 206 | 196 | 0x00487610 | 2 | 2 | `5d 5b 83 c4 0c c3 / cc cc` | - |
| 0x00488990 | `world/orphanage_assist.cpp:516` | 152 | 73 | 0x00488A30 | 8 | 8 | `48 00 d0 89 48 00 / cc cc cc cc cc cc` | +76, 19, 0, 3 |
| 0x00488F00 | `world/chunk_providers_async.cpp:52` | 30 | 158 | 0x00488F20 | 2 | 2 | `00 e9 92 fd ff ff / cc cc` | - |
| 0x00488F90 | `world/chunk_providers_async.cpp:68` | 30 | 171 | 0x00489050 | 162 | 2 | `00 e9 82 fd ff ff / cc cc 56 68 f4 91` | - |
| 0x00489B00 | `world/chunk_providers_async.cpp:132` | 212 | 133 | 0x00489BE0 | 12 | 12 | `48 00 7c 9b 48 00 / cc cc cc cc cc cc` | +136, 19, 0, 3 |
| 0x00489BE0 | `world/chunk_providers_async.cpp:158` | 212 | 133 | 0x00489CC0 | 12 | 12 | `48 00 5c 9c 48 00 / cc cc cc cc cc cc` | +136, 19, 0, 3 |
| 0x0048C630 | `world/chunk_providers_prop_bill.cpp:224` | 117 | 111 | 0x0048C790 | 235 | 11 | `83 c4 0c 5f 5e c3 / cc cc cc cc cc cc` | - |
| 0x0048D060 | `world/chunk_providers_prop_bill.cpp:385` | 180 | 177 | 0x0048D420 | 780 | 12 | `98 29 de 00 5b c3 / cc cc cc cc cc cc` | - |
| 0x0048E440 | `world/chunk_providers_audio.cpp:204` | 30 | 160 | 0x0048E4D0 | 114 | 2 | `00 e9 c2 fe ff ff / cc cc 6a 5c e8 19` | - |
| 0x004A0AC0 | `network/mood_loading_online_error.cpp:94` | 209 | 206 | 0x004A0BA0 | 15 | 15 | `f4 5e 83 c4 18 c3 / cc cc cc cc cc cc` | - |
| 0x004A0D60 | `network/mood_loading_online_error.cpp:153` | 95 | 92 | 0x004A0DC0 | 1 | 1 | `5f 5b 83 c4 10 c3 / cc` | - |
| 0x004A2340 | `network/mood_loading_online_error.cpp:437` | 300 | 193 | 0x004A2470 | 4 | 4 | `4a 00 54 23 4a 00 / cc cc cc cc` | +196, 26, 0, 3 |
| 0x004A2470 | `network/mood_loading_online_error.cpp:469` | 152 | 45 | 0x004A2510 | 8 | 8 | `4a 00 80 24 4a 00 / cc cc cc cc cc cc` | +48, 26, 0, 3 |
| 0x004A2510 | `network/mood_loading_online_error.cpp:501` | 120 | 69 | 0x004A25A0 | 24 | 8 | `03 03 02 02 04 02 / cc cc cc cc cc cc` | +72, 6, 24, 3 |
| 0x004A2B00 | `network/mood_loading_online_error.cpp:650` | 192 | 168 | 0x004A2BC0 | 0 | 0 | `4a 00 a4 2b 4a 00 / -` | +168, 6, 0, 0 |
| 0x004A3CC0 | `network/orbit_string_online_access.cpp:268` | 80 | 27 | 0x004A3D10 | 0 | 0 | `4a 00 d6 3c 4a 00 / -` | +28, 13, 0, 1 |
| 0x004A3D10 | `network/orbit_string_online_access.cpp:288` | 80 | 27 | 0x004A3D60 | 0 | 0 | `4a 00 21 3d 4a 00 / -` | +28, 13, 0, 1 |
| 0x004A3D60 | `network/orbit_string_online_access.cpp:308` | 80 | 27 | 0x004A3DB0 | 0 | 0 | `4a 00 71 3d 4a 00 / -` | +28, 13, 0, 1 |
| 0x004A3DB0 | `network/orbit_string_online_access.cpp:328` | 80 | 27 | 0x004A3E20 | 32 | 0 | `4a 00 c1 3d 4a 00 / c3 cc cc cc cc cc` | +28, 13, 0, 1 |
| 0x004A3E20 | `network/orbit_string_online_access.cpp:348` | 80 | 27 | 0x004A3E70 | 0 | 0 | `4a 00 36 3e 4a 00 / -` | +28, 13, 0, 1 |
| 0x004A3E70 | `network/orbit_string_online_access.cpp:368` | 80 | 27 | 0x004A3EC0 | 0 | 0 | `4a 00 86 3e 4a 00 / -` | +28, 13, 0, 1 |
| 0x004A3EC0 | `network/orbit_string_online_access.cpp:388` | 80 | 27 | 0x004A3F10 | 0 | 0 | `4a 00 d1 3e 4a 00 / -` | +28, 13, 0, 1 |
| 0x004A3F10 | `network/orbit_string_online_access.cpp:408` | 80 | 27 | 0x004A3F60 | 0 | 0 | `4a 00 26 3f 4a 00 / -` | +28, 13, 0, 1 |
| 0x004A3F60 | `network/orbit_string_online_access.cpp:428` | 80 | 27 | 0x004A3FB0 | 0 | 0 | `4a 00 76 3f 4a 00 / -` | +28, 13, 0, 1 |
| 0x004A3FB0 | `network/orbit_string_online_access.cpp:448` | 156 | 102 | 0x004A4060 | 20 | 4 | `4a 00 e9 3f 4a 00 / cc cc cc cc 8b 44` | +104, 13, 0, 2 |
| 0x004A4060 | `network/orbit_string_online_access.cpp:479` | 112 | 60 | 0x004A4180 | 176 | 0 | `4a 00 7e 40 4a 00 / 8a 44 24 08 8b 4c` | +60, 13, 0, 0 |
| 0x004A4180 | `network/orbit_string_online_access.cpp:499` | 84 | 30 | 0x004A41E0 | 12 | 12 | `4a 00 91 41 4a 00 / cc cc cc cc cc cc` | +32, 13, 0, 2 |
| 0x004A4420 | `network/orbit_string_online_access.cpp:568` | 131 | 104 | 0x004A44B0 | 13 | 13 | `01 02 00 00 00 00 / cc cc cc cc cc cc` | +104, 4, 11, 0 |
| 0x004A6C10 | `network/online_session_base.cpp:459` | 37 | 38 | 0x004A6C40 | 11 | 11 | `00 e9 eb 0e 05 00 / cc cc cc cc cc cc` | - |
| 0x00500E00 | `profile/input_control_sets.cpp:18` | 322 | 214 | 0x00500F50 | 14 | 14 | `0f 0f 0b 0c 0d 0e / cc cc cc cc cc cc` | +216, 16, 42, 2 |
| 0x00500F50 | `profile/input_control_sets.cpp:39` | 222 | 138 | 0x00501030 | 2 | 2 | `09 09 09 09 09 08 / cc cc` | +140, 10, 42, 2 |
| 0x00501030 | `profile/input_control_sets.cpp:54` | 258 | 166 | 0x00501140 | 14 | 14 | `0b 0b 0b 0b 0b 0a / cc cc cc cc cc cc` | +168, 12, 42, 2 |
| 0x00501140 | `profile/input_control_sets.cpp:71` | 206 | 126 | 0x00501210 | 2 | 2 | `08 08 08 08 08 07 / cc cc` | +128, 9, 42, 2 |
| 0x00501210 | `profile/input_control_sets.cpp:85` | 222 | 138 | 0x005012F0 | 2 | 2 | `09 09 09 09 09 08 / cc cc` | +140, 10, 42, 2 |
| 0x005012F0 | `profile/input_control_sets.cpp:100` | 222 | 138 | 0x005013D0 | 2 | 2 | `09 09 09 09 09 08 / cc cc` | +140, 10, 42, 2 |
| 0x005013D0 | `profile/input_control_sets.cpp:115` | 222 | 138 | 0x005014B0 | 2 | 2 | `09 09 09 09 09 08 / cc cc` | +140, 10, 42, 2 |
| 0x005014B0 | `profile/input_control_sets.cpp:130` | 222 | 138 | 0x00501590 | 2 | 2 | `09 09 09 09 09 08 / cc cc` | +140, 10, 42, 2 |
| 0x00501590 | `profile/input_control_sets.cpp:145` | 206 | 126 | 0x00501660 | 2 | 2 | `08 08 08 08 08 07 / cc cc` | +128, 9, 42, 2 |
| 0x00501660 | `profile/input_control_sets.cpp:160` | 206 | 126 | 0x00501730 | 2 | 2 | `08 08 08 08 08 07 / cc cc` | +128, 9, 42, 2 |
| 0x00501D80 | `profile/input_control_sets.cpp:262` | 212 | 206 | 0x00501E60 | 12 | 12 | `00 5f 5e c2 04 00 / cc cc cc cc cc cc` | - |
| 0x00501EF0 | `profile/input_control_sets.cpp:308` | 184 | 181 | 0x00501FB0 | 8 | 8 | `ef 5f 5e c2 04 00 / cc cc cc cc cc cc` | - |
| 0x005028D0 | `profile/input_control_sets.cpp:404` | 308 | 260 | 0x00502A10 | 12 | 12 | `50 00 b0 29 50 00 / cc cc cc cc cc cc` | +260, 12, 0, 0 |
| 0x0050F410 | `fx/dynamic_light_pool.cpp:282` | 260 | 254 | 0x0050F520 | 12 | 12 | `68 5f 5e 5d 5b c3 / cc cc cc cc cc cc` | - |
| 0x00535ED0 | `core/vehicle_shadow_engine_slots.cpp:89` | 92 | 83 | 0x00535F30 | 4 | 4 | `5e 89 42 04 5b c3 / cc cc cc cc` | - |
| 0x005361A0 | `core/vehicle_shadow_engine_slots.cpp:94` | 63 | 55 | 0x005361E0 | 1 | 1 | `00 00 00 00 5b c3 / cc` | - |
| 0x00536490 | `core/vehicle_shadow_engine_slots.cpp:130` | 118 | 110 | 0x00536510 | 10 | 10 | `00 5f 5d c2 08 00 / cc cc cc cc cc cc` | - |
| 0x0053A330 | `audio/sim120hz_audio_bridge.cpp:65` | 107 | 104 | 0x0053A3D0 | 53 | 5 | `c4 04 5e c2 04 00 / cc cc cc cc cc 6a` | - |
| 0x0053C060 | `audio/sim120hz_audio_bridge.cpp:403` | 40 | 31 | 0x0053C090 | 8 | 8 | `7c ec c6 01 01 c3 / cc cc cc cc cc cc` | - |
| 0x00563EC0 | `cockpit/cockpit_occupant.cpp:230` | 106 | 103 | 0x00563F30 | 6 | 6 | `5e 89 42 04 5b c3 / cc cc cc cc cc cc` | - |
| 0x00564330 | `cockpit/cockpit_occupant.cpp:339` | 171 | 161 | 0x00564400 | 37 | 5 | `5b 5f 5d c2 08 00 / cc cc cc cc cc 8b` | - |
| 0x005668E0 | `cockpit/cockpit_occupant.cpp:421` | 171 | 161 | 0x005669B0 | 37 | 5 | `5b 5f 5d c2 08 00 / cc cc cc cc cc 8b` | - |
| 0x005669B0 | `cockpit/cockpit_occupant.cpp:430` | 177 | 174 | 0x00566A90 | 47 | 15 | `5b 5f 5d c2 08 00 / cc cc cc cc cc cc` | - |
| 0x00566BE0 | `cockpit/cockpit_occupant.cpp:439` | 182 | 179 | 0x00566CC0 | 42 | 10 | `5b 5f 5d c2 0c 00 / cc cc cc cc cc cc` | - |
| 0x00566CC0 | `cockpit/cockpit_occupant.cpp:448` | 171 | 161 | 0x00566D90 | 37 | 5 | `5b 5f 5d c2 08 00 / cc cc cc cc cc 8b` | - |
| 0x00566D90 | `cockpit/cockpit_occupant.cpp:457` | 177 | 174 | 0x00566E70 | 47 | 15 | `5b 5f 5d c2 08 00 / cc cc cc cc cc cc` | - |
| 0x00567840 | `cockpit/cockpit_occupant.cpp:518` | 95 | 92 | 0x005678A0 | 1 | 1 | `33 c0 5b c2 14 00 / cc` | - |
| 0x005805F0 | `world/world_streaming.cpp:7` | 85 | 82 | 0x00580810 | 459 | 11 | `5f 5e 5b c2 04 00 / cc cc cc cc cc cc` | - |
| 0x00583E70 | `world/world_streaming.cpp:406` | 183 | 180 | 0x00583F30 | 9 | 9 | `83 c4 08 c2 04 00 / cc cc cc cc cc cc` | - |
| 0x00583F30 | `world/world_streaming.cpp:440` | 76 | 73 | 0x00583F80 | 4 | 4 | `49 08 5e c2 04 00 / cc cc cc cc` | - |
| 0x00588550 | `world/hinf_prop_system.cpp:204` | 116 | 97 | 0x005885D0 | 12 | 12 | `58 00 9c 85 58 00 / cc cc cc cc cc cc` | +100, 4, 0, 3 |
| 0x005892E0 | `world/hinf_prop_system.cpp:430` | 97 | 90 | 0x00589350 | 15 | 15 | `32 c0 5b c2 08 00 / cc cc cc cc cc cc` | - |
| 0x00592080 | `world/runtime_prop_fragments.cpp:610` | 116 | 110 | 0x00592100 | 12 | 12 | `5b 5f 5e c2 08 00 / cc cc cc cc cc cc` | - |
| 0x00592100 | `world/runtime_prop_fragments.cpp:632` | 97 | 91 | 0x00592170 | 15 | 15 | `5b 5e 5d c2 08 00 / cc cc cc cc cc cc` | - |
| 0x00592400 | `world/skydome_animated_prop.cpp:49` | 76 | 73 | 0x00592460 | 20 | 4 | `49 10 5e c2 04 00 / cc cc cc cc 83 e9` | - |
| 0x00596060 | `world/skydome_animated_prop.cpp:363` | 80 | 77 | 0x005960B0 | 0 | 0 | `eb c4 5f 5e 5b c3 / -` | - |
| 0x00596130 | `world/skydome_animated_prop.cpp:379` | 140 | 130 | 0x005961C0 | 4 | 4 | `44 de 00 5e 5b c3 / cc cc cc cc` | - |
| 0x005AC500 | `camera/camera_controller_scene.cpp:163` | 52 | 43 | 0x005AC540 | 12 | 12 | `75 f0 5e c2 04 00 / cc cc cc cc cc cc` | - |
| 0x006628E0 | `lua/lua_markers_props.cpp:275` | 256 | 237 | 0x00662E20 | 1088 | 0 | `66 00 a4 29 66 00 / a1 28 72 fe 00 85` | +240, 4, 0, 3 |
| 0x00663180 | `lua/lua_markers_props.cpp:313` | 256 | 237 | 0x006633A0 | 288 | 0 | `66 00 44 32 66 00 / 53 8b 5c 24 08 56` | +240, 4, 0, 3 |
| 0x00664420 | `lua/lua_markers_props.cpp:529` | 268 | 252 | 0x00664650 | 292 | 4 | `66 00 ed 44 66 00 / cc cc cc cc 51 53` | +252, 4, 0, 0 |
| 0x00668500 | `lua/lua_markers_props.cpp:752` | 73 | 70 | 0x00668550 | 7 | 7 | `48 04 5e c2 08 00 / cc cc cc cc cc cc` | - |
| 0x006C81D0 | `ui/garage_frontend.cpp:397` | 63 | 60 | 0x006C8220 | 17 | 1 | `5f 5e 5b c2 04 00 / cc c7 81 7c 27 01` | - |
| 0x006C8460 | `ui/garage_frontend.cpp:429` | 104 | 101 | 0x006C84F0 | 40 | 8 | `f1 ff 83 c4 10 c3 / cc cc cc cc cc cc` | - |
| 0x006C9D40 | `ui/mmdk_menu_controller.cpp:177` | 94 | 88 | 0x006C9DA0 | 2 | 2 | `5a 24 01 5f 5e c3 / cc cc` | - |
| 0x006CC4F0 | `ui/menu_controller_ops.cpp:439` | 210 | 207 | 0x006CC5D0 | 14 | 14 | `c3 5b 5e c2 08 00 / cc cc cc cc cc cc` | - |
| 0x006CC7C0 | `ui/menu_controller_ops.cpp:561` | 156 | 126 | 0x006CC860 | 4 | 4 | `6c 00 34 c8 6c 00 / cc cc cc cc` | +128, 7, 0, 2 |
| 0x006CC860 | `ui/frontend_singleplayer_hud.cpp:7` | 140 | 113 | 0x006CC930 | 68 | 4 | `6c 00 b3 c8 6c 00 / cc cc cc cc 8b 49` | +116, 6, 0, 3 |
| 0x006CF070 | `ui/frontend_singleplayer_hud.cpp:533` | 69 | 66 | 0x006CF0C0 | 11 | 11 | `d8 0c 00 00 5e c3 / cc cc cc cc cc cc` | - |
| 0x006D0450 | `ui/singleplayer_hud_online.cpp:204` | 228 | 219 | 0x006D0540 | 12 | 12 | `5b 5f 83 c4 0c c3 / cc cc cc cc cc cc` | - |
| 0x006D2890 | `ui/singleplayer_hud_online.cpp:349` | 172 | 169 | 0x006D2940 | 4 | 4 | `8b c1 5b c2 08 00 / cc cc cc cc` | - |
| 0x006D60F0 | `ui/multiplayer_online_hud.cpp:365` | 134 | 130 | 0x006D6180 | 10 | 10 | `5b 5f 5e c2 0c 00 / cc cc cc cc cc cc` | - |
| 0x00729130 | `ui/ui_font_dialog.cpp:155` | 184 | 181 | 0x007291F0 | 8 | 8 | `89 08 5e c2 08 00 / cc cc cc cc cc cc` | - |
| 0x0072B800 | `audio/dialogs_leaderboard_oneshot.cpp:187` | 105 | 95 | 0x0072B870 | 7 | 7 | `79 bb 5f 5e 5b c3 / cc cc cc cc cc cc` | - |
| 0x0072BA20 | `audio/dialogs_leaderboard_oneshot.cpp:198` | 133 | 130 | 0x0072BAB0 | 11 | 11 | `40 1d 00 5b 5f c3 / cc cc cc cc cc cc` | - |
| 0x0072D9B0 | `audio/dialogs_leaderboard_oneshot.cpp:447` | 121 | 118 | 0x0072DA70 | 71 | 7 | `5e 5d 5b c2 08 00 / cc cc cc cc cc cc` | - |
| 0x0072DC90 | `audio/dialogs_leaderboard_oneshot.cpp:486` | 151 | 148 | 0x0072DD30 | 9 | 9 | `5e 5d 5b c2 08 00 / cc cc cc cc cc cc` | - |
| 0x0072DD80 | `audio/dialogs_leaderboard_oneshot.cpp:519` | 101 | 98 | 0x0072DDF0 | 11 | 11 | `b0 01 5b c2 04 00 / cc cc cc cc cc cc` | - |
| 0x00730480 | `audio/speech_particle_commentary.cpp:521` | 213 | 207 | 0x00730560 | 11 | 11 | `3c 5f 5e 5d 5b c3 / cc cc cc cc cc cc` | - |
| 0x00730970 | `audio/speech_particle_commentary.cpp:558` | 237 | 226 | 0x00730A70 | 19 | 3 | `5d 5b 83 c4 2c c3 / cc cc cc e9 8b f3` | - |
| 0x00731690 | `audio/commentary_manager_core.cpp:219` | 92 | 84 | 0x00731750 | 100 | 4 | `4c 95 e2 00 5b c3 / cc cc cc cc 53 55` | - |
| 0x00731750 | `audio/commentary_manager_core.cpp:228` | 92 | 84 | 0x007317B0 | 4 | 4 | `4c 95 e2 00 5b c3 / cc cc cc cc` | - |
| 0x00732520 | `audio/commentary_manager_core.cpp:446` | 889 | 29 | 0x007328A0 | 7 | 7 | `5d 5b 83 c4 08 c3 / cc cc cc cc cc cc` | - |
| 0x00741B80 | `replay/film_director_ui.cpp:183` | 118 | 115 | 0x00741C00 | 10 | 10 | `7c f9 ff 5e 59 c3 / cc cc cc cc cc cc` | - |
| 0x0074A4F0 | `replay/replay_vehicle.cpp:133` | 47 | 44 | 0x0074A520 | 1 | 1 | `75 e5 5e c2 04 00 / cc` | - |
| 0x0075C9F0 | `minimap/minimap_mspace.cpp:213` | 83 | 77 | 0x0075CA50 | 13 | 13 | `75 e1 5f 5e 5b c3 / cc cc cc cc cc cc` | - |
| 0x00768670 | `minimap/traffic_lane_movie.cpp:138` | 118 | 106 | 0x007686F0 | 10 | 10 | `75 be 5f 5e 5b c3 / cc cc cc cc cc cc` | - |
| 0x0076FDF0 | `minimap/pip_civilian_traffic.cpp:399` | 198 | 191 | 0x0076FEC0 | 10 | 10 | `00 00 00 c2 08 00 / cc cc cc cc cc cc` | - |
| 0x0076FFE0 | `minimap/pip_civilian_traffic.cpp:419` | 233 | 209 | 0x007700D0 | 7 | 7 | `83 c4 14 c2 08 00 / cc cc cc cc cc cc` | - |
| 0x00770FD0 | `minimap/pip_civilian_traffic.cpp:547` | 69 | 66 | 0x00771020 | 11 | 11 | `89 08 5e c2 08 00 / cc cc cc cc cc cc` | - |
| 0x00771020 | `minimap/pip_civilian_traffic.cpp:558` | 213 | 207 | 0x00771100 | 11 | 11 | `83 c4 24 c2 04 00 / cc cc cc cc cc cc` | - |
| 0x00771100 | `minimap/pip_civilian_traffic.cpp:585` | 73 | 70 | 0x00771150 | 7 | 7 | `48 04 5e c2 08 00 / cc cc cc cc cc cc` | - |
| 0x00772B80 | `minimap/traffic_road_selector.cpp:375` | 167 | 159 | 0x00772CF0 | 201 | 9 | `5d 89 50 04 5b c3 / cc cc cc cc cc cc` | - |
| 0x00772DA0 | `minimap/traffic_road_selector.cpp:400` | 209 | 206 | 0x00772E80 | 15 | 15 | `1c 5e 83 c4 08 c3 / cc cc cc cc cc cc` | - |
| 0x00772F30 | `minimap/traffic_road_selector.cpp:419` | 75 | 73 | 0x00772F80 | 5 | 5 | `f6 7f d8 5f 5e c3 / cc cc cc cc cc` | - |
| 0x00773EC0 | `minimap/traffic_road_selector.cpp:575` | 72 | 66 | 0x00773F10 | 8 | 8 | `5d 5e 5b c2 0c 00 / cc cc cc cc cc cc` | - |
| 0x00773FC0 | `minimap/traffic_road_selector.cpp:596` | 109 | 102 | 0x00774030 | 3 | 3 | `00 5e 5b c2 10 00 / cc cc cc` | - |
| 0x00781CC0 | `scoring/player_gameplay.cpp:106` | 92 | 75 | 0x00781D30 | 20 | 4 | `78 00 01 1d 78 00 / cc cc cc cc c3 cc` | +76, 4, 0, 1 |
| 0x00781DA0 | `scoring/player_gameplay.cpp:139` | 84 | 81 | 0x00781E00 | 12 | 12 | `d1 5f 8b c6 5e c3 / cc cc cc cc cc cc` | - |
| 0x00782540 | `scoring/player_gameplay.cpp:241` | 64 | 58 | 0x00782680 | 256 | 0 | `ff 5f 5e c2 04 00 / 0f b6 44 24 08 8b` | - |
| 0x007A1320 | `network/network_event_sno.cpp:152` | 73 | 67 | 0x007A1430 | 199 | 7 | `01 75 e0 5f 5e c3 / cc cc cc cc cc cc` | - |
| 0x007A15F0 | `network/network_event_sno.cpp:211` | 84 | 81 | 0x007A1650 | 12 | 12 | `89 08 5b c2 0c 00 / cc cc cc cc cc cc` | - |
| 0x007A1760 | `network/network_event_sno.cpp:249` | 104 | 101 | 0x007A1800 | 56 | 8 | `00 5d 5b c2 04 00 / cc cc cc cc cc cc` | - |
| 0x007A3940 | `network/sno_snv_managers.cpp:153` | 96 | 93 | 0x007A3A70 | 208 | 0 | `30 5c ea 00 5b c3 / a1 28 72 fe 00 53` | - |
| 0x007A5630 | `network/sno_snv_managers.cpp:455` | 90 | 87 | 0x007A5690 | 6 | 6 | `89 08 5b c2 0c 00 / cc cc cc cc cc cc` | - |
| 0x007B5070 | `zap/zap_core_extended.cpp:166` | 252 | 227 | 0x007B5170 | 4 | 4 | `7b 00 4b 51 7b 00 / cc cc cc cc` | +228, 6, 0, 1 |
| 0x007BB1E0 | `zap/zap_state.cpp:56` | 136 | 131 | 0x007BB270 | 8 | 8 | `75 ec 5e c2 04 00 / cc cc cc cc cc cc` | - |
| 0x007D5360 | `citylock/route_arrows_tracking.cpp:70` | 86 | 77 | 0x007D53C0 | 10 | 10 | `79 ee 5f 5e 5b c3 / cc cc cc cc cc cc` | - |
| 0x007D5A70 | `citylock/route_arrows_tracking.cpp:143` | 180 | 174 | 0x007D5B30 | 12 | 12 | `34 5f 5e 5d 5b c3 / cc cc cc cc cc cc` | - |
| 0x007D7220 | `citylock/route_arrows_tracking.cpp:458` | 73 | 70 | 0x007D7270 | 7 | 7 | `48 04 5e c2 08 00 / cc cc cc cc cc cc` | - |
| 0x007F1DA0 | `vehicle/felony_events_lists.cpp:96` | 166 | 158 | 0x007F1E50 | 10 | 10 | `5f 5e 5d 5b 59 c3 / cc cc cc cc cc cc` | - |
| 0x007F2F80 | `vehicle/player_analysis_felony.cpp:99` | 90 | 87 | 0x007F30F0 | 278 | 6 | `75 ea 5f 5e 5b c3 / cc cc cc cc cc cc` | - |
| 0x007F5330 | `vehicle/player_analysis_felony.cpp:243` | 91 | 88 | 0x007F5390 | 5 | 5 | `de 5f 5e 5b 59 c3 / cc cc cc cc cc` | - |
| 0x00821BF0 | `cutscene/cutscene_track_core.cpp:197` | 106 | 103 | 0x00821C60 | 6 | 6 | `8b 40 0c c2 04 00 / cc cc cc cc cc cc` | - |
| 0x008223A0 | `cutscene/cutscene_track_core.cpp:353` | 123 | 120 | 0x00822420 | 5 | 5 | `89 43 20 5b 59 c3 / cc cc cc cc cc` | - |
| 0x00822990 | `cutscene/cutscene_director_audio.cpp:3` | 56 | 39 | 0x008229D0 | 8 | 8 | `00 00 00 01 01 01 / cc cc cc cc cc cc` | +40, 2, 8, 1 |
| 0x008229D0 | `cutscene/cutscene_director_audio.cpp:21` | 64 | 40 | 0x00822A50 | 64 | 0 | `82 00 ef 29 82 00 / d9 44 24 04 83 ec` | +40, 6, 0, 0 |
| 0x00823C10 | `cutscene/cutscene_director_audio.cpp:112` | 204 | 178 | 0x00823CE0 | 4 | 4 | `82 00 53 3c 82 00 / cc cc cc cc` | +180, 6, 0, 2 |
| 0x008267A0 | `cutscene/cutscene_director_audio.cpp:410` | 73 | 70 | 0x008267F0 | 7 | 7 | `48 04 5e c2 08 00 / cc cc cc cc cc cc` | - |
| 0x00829A90 | `cutscene/cutscene_track_types.cpp:199` | 86 | 80 | 0x00829AF0 | 10 | 10 | `bf 33 c0 5e 5b c3 / cc cc cc cc cc cc` | - |
| 0x00849D70 | `audio/audio_manager.cpp:289` | 146 | 110 | 0x00849E10 | 14 | 14 | `03 03 03 03 03 00 / cc cc cc cc cc cc` | +112, 4, 18, 2 |
| 0x0084BAD0 | `audio/audio_subsystems.cpp:245` | 141 | 138 | 0x0084BC00 | 163 | 3 | `5b 5f 5e c2 04 00 / cc cc cc 8b c1 c7` | - |
| 0x0084C330 | `audio/audio_subsystems.cpp:461` | 59 | 53 | 0x0084C3B0 | 69 | 5 | `3b c2 75 e7 5e c3 / cc cc cc cc cc 8d` | - |
| 0x0086C500 | `vehicle/vehicle_spec_vsct.cpp:46` | 6 | - | 0x0086C540 | 58 | 10 | `b8 56 53 43 54 c3 / cc cc cc cc cc cc` | - |
| 0x0086C540 | `vehicle/vehicle_spec_vsct.cpp:51` | 13 | - | 0x0086C550 | 3 | 3 | `c3 0f b7 40 06 c3 / cc cc cc` | - |
| 0x0086C600 | `vehicle/vehicle_spec_vsct.cpp:88` | 33 | - | 0x0086C670 | 79 | 15 | `44 91 08 c2 04 00 / cc cc cc cc cc cc` | - |
| 0x0086C670 | `vehicle/vehicle_spec_vsct.cpp:97` | 45 | - | 0x0086CC00 | 1379 | 3 | `2c 00 00 00 00 c3 / cc cc cc 8b c1 8d` | - |
| 0x0088CFB0 | `vehicle/vehicle_spec_vsct.cpp:231` | 18 | - | 0x0088CFD0 | 14 | 14 | `8d d0 ed f3 00 c3 / cc cc cc cc cc cc` | - |
| 0x0088D3B0 | `vehicle/vehicle_spec_vsct.cpp:356` | 131 | 128 | 0x0088D540 | 269 | 13 | `5b 5f 5e c2 0c 00 / cc cc cc cc cc cc` | - |
| 0x0088D930 | `vehicle/vehicle_spec_vsct.cpp:393` | 98 | 88 | 0x0088D9A0 | 14 | 14 | `45 00 00 5e 5b c3 / cc cc cc cc cc cc` | - |
| 0x008D3700 | `vehicle/game_vehicle_ext.cpp:409` | 57 | 49 | 0x008D3740 | 7 | 7 | `04 7c da 5e 5b c3 / cc cc cc cc cc cc` | - |
| 0x008F0870 | `vehicle/lane_track_trajectory.cpp:34` | 60 | 57 | 0x008F08B0 | 4 | 4 | `00 00 5f 5e 5b c3 / cc cc cc cc` | - |
| 0x008F4420 | `vehicle/lane_track_trajectory.cpp:438` | 97 | 88 | 0x008F4490 | 15 | 15 | `5f 5e 8b c3 5b c3 / cc cc cc cc cc cc` | - |
| 0x008F6A10 | `vehicle/vehicle_sim_arbiter.cpp:127` | 73 | 70 | 0x008F6A60 | 7 | 7 | `48 04 5e c2 08 00 / cc cc cc cc cc cc` | - |
| 0x008F7B50 | `vehicle/vehicle_sim_arbiter.cpp:404` | 118 | 115 | 0x008F7BD0 | 10 | 10 | `5e 5d 5b c2 04 00 / cc cc cc cc cc cc` | - |
| 0x008F7BD0 | `vehicle/vehicle_sim_arbiter.cpp:419` | 195 | 192 | 0x008F7CA0 | 13 | 13 | `5d 5b 83 c4 08 c3 / cc cc cc cc cc cc` | - |
| 0x008F7CA0 | `vehicle/vehicle_sim_arbiter.cpp:446` | 135 | 132 | 0x008F7D30 | 9 | 9 | `5d 5b 59 c2 08 00 / cc cc cc cc cc cc` | - |
| 0x008F7D30 | `vehicle/vehicle_sim_arbiter.cpp:462` | 195 | 192 | 0x008F7E00 | 13 | 13 | `5d 5b 83 c4 08 c3 / cc cc cc cc cc cc` | - |
| 0x008F7E90 | `vehicle/vehicle_sim_arbiter.cpp:504` | 195 | 192 | 0x008F7F60 | 13 | 13 | `5d 5b 83 c4 08 c3 / cc cc cc cc cc cc` | - |
| 0x00BA9A90 | `render/renderer_math_params.cpp:432` | 207 | 204 | 0x00BA9B60 | 1 | 1 | `83 c4 08 c2 14 00 / cc` | - |
| 0x00BA9D90 | `render/graphics_manager_core.cpp:24` | 242 | 239 | 0x00BA9E90 | 14 | 14 | `83 c4 08 c2 0c 00 / cc cc cc cc cc cc` | - |
| 0x00BA9EC0 | `render/graphics_manager_core.cpp:49` | 259 | 234 | 0x00BA9FD0 | 13 | 13 | `00 01 00 01 01 00 / cc cc cc cc cc cc` | +236, 3, 11, 2 |
| 0x00BAACB0 | `render/graphics_manager_core.cpp:315` | 232 | 208 | 0x00BAADB0 | 24 | 8 | `ba 00 50 ad ba 00 / cc cc cc cc cc cc` | +208, 6, 0, 0 |
| 0x00BAB020 | `render/graphics_manager_core.cpp:423` | 10 | 11 | 0x00BAB060 | 54 | 6 | `01 e9 86 4f 00 00 / cc cc cc cc cc cc` | - |
| 0x00BAC3A0 | `render/graphics_resource_mgr.cpp:242` | 223 | 189 | 0x00BAC480 | 1 | 1 | `5d 5b 59 c2 08 00 / cc` | - |
| 0x00BAC530 | `render/graphics_resource_mgr.cpp:282` | 226 | 192 | 0x00BAC620 | 14 | 14 | `5d 5b 59 c2 08 00 / cc cc cc cc cc cc` | - |
| 0x00BAD410 | `render/graphics_resource_mgr.cpp:345` | 248 | 219 | 0x00BAD510 | 8 | 8 | `ba 00 b6 d4 ba 00 / cc cc cc cc cc cc` | +220, 7, 0, 1 |
| 0x00BAD8A0 | `render/graphics_resource_mgr.cpp:427` | 188 | 169 | 0x00BAD960 | 4 | 4 | `ba 00 bd d8 ba 00 / cc cc cc cc` | +172, 4, 0, 3 |
| 0x00BAE930 | `render/graphics_resource_mgr.cpp:652` | 125 | 122 | 0x00BAE9B0 | 3 | 3 | `27 00 8b c6 5e c3 / cc cc cc` | - |
