# Pass 487 - Gear forwarding, entry thunks and shared data

The PC 1.04 gate matched 579 functions across 11 affected translation units and all 5,394 tracked functions in the full build. The 32 additions cover 1,464 bytes and bring coverage to 428,761 bytes (10.4140%). All 32 passed relocation verification.

## Gear proxy

The table at 0x00EE1CD8 dispatches through the target at object offset +8. The companion table at 0x00EE1D18 gives the callee cleanup sizes. In slot order from +0x04 through +0x3C they correspond to 8, 9, 5, 6, 5, 3, 4, 3, 1, 1, 0, 1, 1, 1 and 1 stack words. These widths establish the stack layout. Original parameter types and semantic return values remain uncertain.

Fourteen methods match when VC9 keeps the frame pointer and the proxy passes every argument word through to the corresponding virtual slot. Keeping the frame pointer alone with empty parameter lists changed the dispatch register. The zero-argument slot +0x2C at 0x004081A0 uses a different register sequence and stays outside the matched set.

## Direct calls and data references

Six calls to AIRoute::Clear enter at 0x0044FDB0 and jump to 0x0044F6F0. Two calls to NetZSessionManager::ShutdownSession enter at 0x004DC8A0 and jump to 0x004DC7C0. Registering the decorated entry symbols separately from the implementation bodies verifies all eight calls. The callers at 0x004A67C0 and 0x004A6D80 still have unproven references to [the engine getter](replay-cache-and-engine-getter.md).

The map A and B bindings push 0x00E186B8 at 0x006C39A2 and 0x00E186A0 at 0x006C3A32. Their read-only 64-bit payloads are 0x2AC6B99EF4491250 and 0x2AC6B924F2491250 respectively. The new names describe the shader bindings. The earlier cloud texture interpretation remains speculative.

The speed loads at 0x00775D92 and 0x00775DA0 use the minimum of 20.0f at 0x00F2A6DC and maximum of 100.0f at 0x00F2A6D8. The Lua diagnostics reset clears three zero-filled words at 0x0123BD64, 0x0123BD54 and 0x0123BD5C. Their individual meanings remain unknown. Together these definitions verify seven previously unproven references.

## Other matches and holds

Five vector operations and seven pathfinding methods cover lane selection, route endpoints, search costs, obstacle gathering and iterator access. Three billboard methods update blending. The prompt constructor stays out of line to preserve the caller at 0x00792F90. Both track searches live with the track code to preserve CutsceneClock::StepSimTick. The camera search prefers type 1 before considering an evaluated type 0. [Rematch notes](../docs/REMATCH.md) record the compiler details.

The 37 AI behavior name getters in trial 04 matched bytes but introduced 38 unresolved memcpy_s sites including the generated constructor. They remain in scratch.

## Verification

The seven globals and three methods (BlendBillBoardOut, FindWorldTrack and the prompt constructor) removed ten unresolved names and ten file/name pairs. All 506 headers and 176 units compiled with nine existing warnings and zero duplicates. The link remains incomplete with 1,901 unresolved names, 2,656 file/name pairs and 24 matched address mismatches.

The verifier confirmed 13,539 of 15,042 sites. Another 1,019 are unproven and 484 fail (188 calls, 264 function pointers and 32 vtable entries). Verified coverage reached 4,768 functions and 369,636 bytes. The raw audit reports 267 unproven and 359 failed functions. The dashboard reports 249 unproven and 377 failed.

The type registry reports 1,240 errors and 2,666 warnings. The ABI audit reports 37 confirmed and 1,103 uncertain findings. The undefined behavior audit remains at 83 medium and 282 low findings. The isolated and private audits agree, with link timings and anonymous identifiers normalized. Evidence is in build/spike/integration487/trial12/ and build/spike/integration487/, including forward.json, gear.json, direct.json and map.json.
