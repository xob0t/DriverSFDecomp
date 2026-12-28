# TU-19 — ScoringSystem, PlayerGamePlay, Pause/Flow FSM & SimTime (`0x00780000–0x007A0000`)

**Campaign D Wave D2 Exhaustive Closure:** `419 / 419` functions (`100%` across `tu19_part1..3`: 140 + 140 + 139).

## Architectural Overview
1. **Online Player Managers & 7-Byte Replication Codec (`0x00781C80..0x00787650`)**
   - Shared `0x18`-byte `dsf_OnlinePlayerManagerBase` across `Engine+0x738` (`dsf_NetworkController`, `8 × 0x18` B + `+0xD8 replay_mp_client`), `Engine+0x73C` (`dsf_PlayerGamePlay`, `8 × 0x78` B `dsf_OnlinePlayerSlot`, 18-opcode dispatcher `0x00785512`, 7-byte `0.125m` position+seq+zap codec `0x007822B0`/`0x00786F50`, cached 3D/2D positions `+0x438..+0x578`), and `Engine+0x740` (`dsf_PlayerCoreStats`, `0x80` B). `Engine+0x744` = `dsf_LocalPlayerCountMgr` (ClassFactory `0x5B`).
2. **Byte-Exact Stunt & Overtaking Scoring Systems (`0x007876E0..0x0078DF00`)**
   - `dsf_ScoringSystemStunts` (`Engine+0x2DC`, exact `0x644` B, vtable `0x00E2BFFC`): `2 × JumpOver` (`0x170` B) + `2 × Jump` (`0x78` B) + `2 × Drift` (`0xA8` B) + `2 × StuntManeuver` (`0x80` B: JTurn, HandbrakeTurn, SpinTurn 180/360, BarrelRoll, Boost, Burnout, UnderTrailer).
   - `dsf_TrafficOvertakingScoring` (`Engine+0x2D8`, exact `0x66C` B, vtable `0x00E2BFA0`): all 6 Lua `trafficOvertaking*` tuning fields, `2 × 0x314` B `Pool24` lists, 3.0s Willpower combo accumulators. Corrected Wave 1 `0x0078A5B0` (`TrafficOvertakingScoring_ClearPlayer`) vs `0x0078A650` (`TrafficOvertakingScoring_SetEnabled`).
   - Identified 6 `dsf_ProfileStatistics` stunt counters (`+0xA54..+0xA6C`: handbrake turns, 180/360 spin turns, J-turns, under-trailer, barrel rolls) plus jump/drift stats (`+0x2BA0..+0x2BCC`).
3. **Hierarchical Game Flow FSM, `GameSim` (`Engine+0x0CC`), PauseGuard & DFAdManager (`0x0078DF70..0x0079FFA0`)**
   - Closed `CreditsFlowState`, `FrontEndFlowState`, `LuaSessionFlowState`, `FrontEndMenuFlowState`, `TitleScreenFlowState`, `PauseMenuFlowState` (`0x204` B, `triggergarage`/`GoToShopMenu` `0x00792B60`), `EvidenceBoardFlowState`, `PauseMapFlowState`, `SplitScreenFlowState`, `ReplayDirectorFlowState`, `FmvFlowState`, `Online*FlowState`, `LegalScreenFlowState`, and `MainFlowState`.
   - Proved `Engine+0x0CC` (`TimeMgr`) is the `GameSim` FlowState embedding `FlowStateBase`, pause listener (`+0x160`), and 120 Hz `dsf_ScaledScheduledTask` (`+0x168..+0x197`); proved `FlowStateFlags5_Clear` (`0x0079DB50`) initializes the 5-byte `dsf_WorldPauseGuard` (`0x0079E460`/`0x0079E640`/`0x0079E910`, `g_WorldPauseRefCount @ 0x0143673C`).
   - Identified `Engine+0x75C` = `dsf_DFAdManager` (Double Fusion In-Game Advertising SDK, title `"126059"`) and `dsf_GameModeManager` (`0x0079FC30..0x0079FD40`).

*Detailed shard reports archived in `work/campaign_d/tu19_part{1..3}_report.md` and canonicalized in `symbols/*.jsonl`.*
