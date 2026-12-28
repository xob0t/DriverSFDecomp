# TU-20 — SNO/SNV Replication, PlayerVehicleMgr, Abilities & ZapAutoPilot (`0x007A0000–0x007B0000`)

**Campaign D Wave D2 Exhaustive Closure:** `317 / 317` functions (`100%` across `tu20_part1` [159] and `tu20_part2` [158]).

## Architectural Overview
1. **Unified Net-Z Replicated Object Hierarchy (`0x007A0050..0x007A7400`)**
   - Shared `dsf_NetReplicatedObject` (`0x44` B, vtable `0x00E2D2F0`) and `dsf_NetObjectMgrBase` (`0x24` B, vtable `0x00E2D3BC`) across:
     - `Engine+0x658`: `dsf_SNVMgr` (64 slots; `SNV_popString`, `SNVMgr_CreateSNVFromGameVehicle`; Audit E0 `D2-01` corrected from `+0x66C`).
     - `Engine+0x65C`: `dsf_SNOMgr` (100 slots, exact `0x2A68` B; `SNO_popString`, `SNOMgr_SetSNOInitialised`, `SNOMgr_MigrateToLocal`; Audit E0 `D2-01` corrected from `+0x668`).
     - `Engine+0x664`: `dsf_NetworkEventMgr` (80 pooled `dsf_TrafficEventNetObj` nodes, 40 claim entries `+0x2668`).
   - Additional newly resolved Engine slots: `Engine+0x654` (`network_buffer_pool`, stride `0xE8` at `+0xC08`, 24-slot `ScriptedBufferContainer`), `Engine+0x674` (`dsf_TrafficPromotionArbiter`, opcodes `0x69`/`0x6A`), `Engine+0x7C4` & `Engine+0x7C8` (SNV transform/physics & collision replication managers).
2. **`PlayerVehicleMgr` (`Engine+0x684`), `PlayerControlMgr` (`Engine+0x688`) & Abilities (`0x007A7480..0x007AE140`)**
   - Zero-gap closure of `dsf_PlayerControlMgr` (`+0x000..+0x54D`), embedding two `0x26C`-byte `dsf_PlayerAbilityController` instances at `+0x48..+0x51F` immediately before `controller_obj[2]` (`+0x520`), containing `dsf_NitroAbility` (`0x58` B), `dsf_RamAbility` (`0x148` B, 4-state FSM), and `dsf_AbilityPhysicsSnapshot` (`0xA0` B).
   - Closed `dsf_GhostCarManager` (`Engine+0x6C0`, secondary pre-collision filter vtable `0x00E2D97C` -> `0x007AC2E0`) and `dsf_VehicleProximityList` (`0x33C` B).
3. **`ZapSettings` Setters & `ZapAutoPilot` (`Engine+0x67C`, `0x007AE150..0x007AFF70`)**
   - Mapped all 13 `LuaWrap_zapcontroller_ZapSettings` setters (`0x007AE150..0x007AE420`), resolving 6 previously padded `dsf_ZapLevelSettings` fields (`+0x08`, `+0x34`, `+0x38`, `+0x4A`, `+0x4E`, `+0x50`) and 2 `dsf_PlayerZapController` fields (`+0xE68`, `+0xE6C`).
   - Resolved `Engine+0x67C` (`ClassFactory 0x19F`, 15 funcs `0x007AEF70..0x007AFF70`) as `dsf_ZapAutoPilot` (automated road-network/junction/vehicle-following Zap camera autopilot).

*Detailed shard reports archived in `work/campaign_d/tu20_part{1..2}_report.md` and canonicalized in `symbols/*.jsonl`.*
