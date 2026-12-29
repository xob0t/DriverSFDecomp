# Verified global storage and Lua metadata identities

Pass 399 adds 16 confirmed-static global rows and 12 alias updates in [globals.jsonl](../symbols/globals.jsonl), verifying 77 additional `.text` global operands and promoting 11 whole functions covering 1,710 bytes (reaching 2,511 verified functions and 201,204 bytes).

## Evidence groups

- **Render and graphics storage (5 VAs, 22 operands):** `0x016ED740` (`g_DrawListSyncObj1`), `0x016ED76C` (`g_DrawListSyncObj2` / `g_FrameSyncObj`), and `0x016ED798` (`g_RenderQueueFacade` / `g_RenderViewTable`) form a zero-gap sequence constructed by adjacent CRT startup slots `0x00DD628C`, `0x00DD6290`, and `0x00DD6294` with matching `atexit` registrations (`0x00DC7EF0`, `0x00DC7F00`, `0x00DC7F10`). `0x019B6444` (`g_GpuQueryTracker`) is right-bounded by CRT slot `0x00DD62A8`. `0x019B6434` (`g_ShiftRenderQueueHolder`) and `0x019BBA74` (`g_DrspStreamer`) alias existing `confirmed-runtime` render globals (`g_DrawQueueHolder`, `g_SubmodelOwner`). `0x016F49A0` (`g_RenderFrameCounter64`) remains excluded per the Pass 360 hold.
- **Intrusive circular list sentinels (6 VAs, 24 operands):** `0x00F0359C`, `0x00F035A4`, `0x00F03754`, `0x00F2C39C`, `0x00F0507C` (`g_TaskNodeListHead`), and `0x00F05080` (`g_TaskNodeListTail`), each backed by CRT `atexit` chains and scoped link-pair aliases without colliding `g_Head` labels or extending storage beyond the link pair.
- **Read-only, Gear, and VC9 STL cells (5 VAs, 16 operands):** `0x00E2915C` (`g_DialogStr_Ok`, zero-gap between confirmed `0x00E29158` and `0x00E29160`), `0x00DDF8D0` (`k_EmptyWideString`), `0x01D726F0` (`g_GearAllocatorTable`), `0x01224910` (`std__Raise_handler`), and `0x0118DE50` (`_Stinit`).
- **Lua reflection metadata (11 VAs, 11 operands):** Nine `*_s_metatableReg` 24-byte `luaL_Reg[3]` arrays initialized by their module metadata initializers (`0x00F0DD84`, `0x00F0DDBC`, `0x00F0DE68`, `0x00F0DE80`, `0x00F0DEB8`, `0x00F0FE54`, `0x00F1008C`, `0x00F100A4`, `0x00F100CC`), `0x0123C354` (`SpoolSystemLuaModule_s_properties`), and `0x0123BDE0` (`PvsDiagnosticsLuaModule_s_instanceMethodEntries`).

## Verification

Reproduce the independent binary checks with `python -B build/spike/000F0742/verify_proofs.py` and `python -B build/spike/000F0760/verify_proofs.py`. Running `python tools/check_ledger_delta.py build/spike/integration398 build/spike/integration399` verified all 32 added labels and 77 newly verified operands with zero unrelated changes (`908` failed observations and `2,617` unresolved linker names unchanged). No source file, ABI finding, or UB finding changed.
