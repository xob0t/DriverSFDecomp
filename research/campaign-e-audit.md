# Campaign E Stage E4 — Fresh-Context Adversarial Audit & 100% Native Engine Closure Report

**Scope:** Independent adversarial verification of all **16 Campaign E TU bands** (`TU-02`, `TU-03`, `TU-04`, `TU-05`, `TU-06`, `TU-08`, `TU-10`, `TU-13`, `TU-14`, `TU-15`, `TU-17`, `TU-21`, `TU-23`, `TU-27`, `TU-28`, `TU-35` — `9,582` newly analyzed functions across `62` shards) plus a full-database hygiene sweep across all **`32,196` canonical records** (`19,021` functions, `9,536` fields, `1,962` globals, `1,651` vtables, `2,597` Lua bindings, `855` X360 crossmatch seeds).

Four independent fresh-context reviewers (`E4-1` Wave E1, `E4-2` Wave E2, `E4-3` Wave E3a + `bindings/lua.jsonl`, `E4-4` Wave E3b `TU-04` + full-DB hygiene) audited canonical files directly against the pre-decompiled Ghidra C files in `work/aot\c\` and `Driver.exe` PE section bounds.

---

## Executive Fix Summary (Applied via [tools/fix_audit_campaign_e4.py](../tools/fix_audit_campaign_e4.py))

| Category | Verified Fixes Applied |
|---|---:|
| **`Engine` Service Slots Resolved / Corrected** (`symbols/fields.jsonl` + regenerated `types/include/Engine.h`) | **41** |
| **`bindings/lua.jsonl` Getter/Setter Polarity Fixes** (`9` property-table modules inverted in Wave 1) | **420** |
| **`bindings/lua.jsonl` Module Resolution** (`ui_sub_0x00638810` → `Menu`) + False-Positive `native_va` Cleanup | **89** |
| **Canonical Function Renames & `OnlineServicesManager_Dtor` Slot Corrections** | **22** |
| **Duplicate Function Names Disambiguated** (achieving **0** duplicates across all `19,021` functions) | **109** |
| **`.rdata` Vtables Migrated / Deduplicated out of `symbols/globals.jsonl` → `symbols/vtables.jsonl`** | **32** (`26` migrated, `6` deduped) |
| **Stale `FUN_` Vtable Slot Names Synced in `symbols/vtables.jsonl`** | **790** |
| **Colliding / Duplicate Struct Layouts Split or Merged** (`dsf_HeliCamBehavior`, `dsf_D3DRenderViewport`, `dsf_RenderConvexPolyhedron`, `dsf_NetworkPlayerDirectory`, `dsf_MatchmakingSearchMgr`, `dsf_NetZMessageChannelDO`, `MmDk_Menu`) | **45** |
| **Hardcoded `size=4` Scalar/Vector/Array Field Sizes Normalized** (`symbols/fields.jsonl`) | **775** |
| **Misclassified Globals & Phantom Fields Fixed** (`0x014551F0` `g_VehicleComponentMgr`, `0x011904E4` `g_NetZ_LocalStationDO`, phantom `dsf_ParticleSystemManager+0xA01F0`, redundant `dsf_ParticleSystemDesc+0x2A0`) | **4** |
| **Research Band Reports Updated for Exact Parity** (`tu03`, `tu04`, `tu06`, `tu10`, `tu15`, `tu35`) | **6** |

---

## High-Impact Discoveries & Corrections

1. **All `Engine+0x57C..0x654` Online Slots & Cross-TU Slot Conflicts Resolved (`41` slots):**
   - **`Engine+0x1BC` vs `Engine+0x1A4` (`E4-2-01`):** Binary xrefs proved all 5 reads of `Engine+0x1BC` belong to `dsf_DecalCompositeProvider` (`vftable 0x00E18184`, `'DECC'` chunks), while `dsf_VehicleSoundBankProvider` (`ClassFactory 0x69`) lives at **`Engine+0x1A4`**.
   - **`Engine+0x1D8` (`spol_provider`), `+0x1FC` (`sky_clouds_renderer`), `+0x320` (`vehicle_explosion_manager`), `+0x794` (`game_vehicle_manager`), `+0x7A4` (`vehicle_component_mgr`), `+0x00C` (`graphics_manager`), `+0x570/+0x574` (`preview_vehicle_manager_reflection` / `progression_system_reflection`):** All promoted from stale/generic names to binary-verified types.
   - **`Engine+0x57C..0x654` (`E4-4-01` & `E4-4-02`):** Grounded against `OnlineServicesManager_Ctor` (`0x004C4A70`), `OnlineServicesManager_Dtor` (`0x004C5CD0`), and `OnlineSession_BootstrapServices` (`0x004A9FB0`), resolving `+0x5B4` (`online_account_service`), `+0x5B8` (`online_friends_service`), `+0x5D4` (`online_locale_service`), `+0x5D8` (`uplay_win_services`), `+0x5DC` (`uplay_manager`), `+0x5E4` (`online_news_service`), `+0x5F4` (`peer_ping_receiver`), `+0x600` (`replay_cloud_uploader`), `+0x604` (`online_game_config`), `+0x624` (`online_pass_flow_controller`), `+0x628` (`online_friends_ui`), `+0x648` (`online_access_manager`), and correcting all 12 `OnlineServicesManager_Destroy*Slot` helper functions (`0x004C6570..0x004C6F90`).
2. **Exhaustive `bindings/lua.jsonl` Polarity Audit (`E4-3-01`):**
   - All **476** property-table bindings across 11 Lua modules were verified against `TU-13_p*.c`: **9 modules (420 entries)** (`particleSystem`, `scoringSystem`, `player`, `handlingAssists`, `sky`, `postprocess`, `vehicle`, `TrafficSystem`, `debugOptions`) had inverted `getter`/`setter` roles and signature suffixes — all **420** corrected; **2 modules (`AbilityController.nitroSettings`/`ramSettings`, 56 entries)** verified accurate.
   - All **87** `ui_sub_0x00638810` bindings renamed to **`Menu`**.
3. **Full-DB Section & Uniqueness Hygiene (`E4-4`):**
   - Verified **0** `.text` addresses in `globals.jsonl`, **0** non-`.rdata` vtables in `vtables.jsonl`, **0** `dsf_X` vs `X` struct splits, **0** duplicate function names across all `19,021` functions, **0** remaining `FUN_` entries in `functions.jsonl`, and **0** unsupported `confirmed-runtime` entries (`419/419` backed by runtime evidence).
4. **Campaign E Deterministic C11 Codec Reconstructions ([src/dsf_codecs.c](../src/dsf_codecs.c)):**
   - Binary-verified directly against `Driver.exe`: pre-inverted IEEE 802.3 CRC-32 (`0x00E97C20`, `table[i] == ieee[i] ^ 0xD202EF8D`, computing exact standard CRC-32 from seed `0` without `~0` pre/post XOR), `MmDk_TypeId_IsDerivedFrom` (`0x006D3FE0`), `NetBitStream_WriteBits`/`ReadBits` (`0x004EDF70`/`0x004EDFD0`), and `ImaAdpcm_DecodeBuffer` (`0x004A1530`, tables `0x00F033D8`/`0x00F03418` + 5-pass 10-sample click smoother).
