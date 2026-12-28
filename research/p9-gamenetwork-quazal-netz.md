# Wave 3 P9 Report — GameNetwork, Hermes, Quazal OSDK 1.3.6 & Net-Z Architecture

> **Build:** `Driver.exe` (`pc-1.04`, x86, MSVC 9.0)  
> **Source Slice:** `work/wave3/p9_network.c` (22 functions) + [`rtti-hierarchy.md`](rtti-hierarchy.md)  
> **Machine-Readable Findings:** `work/wave3/p9_findings.json`  
> **Scope:** Strictly benign game networking (sessions, lobbies, matchmaking, SNO/SNV replication, online race synchronization).

---

## 1. Three-Tier Networking Stack & `/GR-` vs `/GR` Compilation Boundary

Cross-referencing the 22 decompiled functions in `p9_network.c` with the MSVC RTTI vtable map in `rtti-hierarchy.md` and `symbols/vtables.jsonl` reveals a clean **three-tier networking architecture** with an exact compiler-flag boundary between Tier 2 and Tier 3:

```mermaid
flowchart TD
    subgraph T1["Tier 1 — Lua Scripting API (/GR-, Engine Singleton Services)"]
        L1["Network.* (125 fns) / PartyBusManager.*"]
        L2["SNO.* (23 fns) / SNV.* (28 fns)"]
        L3["PlayerGamePlay.* (18 fns) / OnlineRaceManager.*"]
        L4["OnlineGameConfigLua.GetIntConfig"]
    end

    subgraph T2["Tier 2 — Reflections GameNetwork & Ubisoft Kiev Hermes (/GR-, No RTTI)"]
        G1["Engine+0x65C SNOMgr & Engine+0x658 SNVMgr"]
        G2["Engine+0x73C PlayerGamePlay & Engine+0x6AC OnlineRaceManager"]
        G3["Engine+0x57C OnlineMatchmakingService / +0x5A8 MatchmakingSearchMgr"]
        G4["Engine+0x584 NetworkQuazalPulseMgr & +0x588 NetworkQuazalSyncMgr"]
        H1["Hermes::RDVInterface (RDVInterface.cpp)"]
        H2["Hermes::MatchmakingServiceRDV2 (MatchmakingServiceRDV2.cpp)"]
        H3["Hermes::SessionBase & TaskRDV2_*"]
    end

    subgraph T3["Tier 3 — Quazal OSDK 1.3.6 Rendez-Vous & Net-Z (/GR, 498 RTTI Classes)"]
        Q1["Quazal::ServiceClient Subclasses (MatchMaking, GameSession, Friends, NATTraversal, ...)"]
        Q2["Quazal::ClientProtocol (0x15 MatchMaking, 0x32 MatchMakingExt, + Hermes 0x73)"]
        Q3["Quazal Net-Z DOCore (Quazal::_DO_Station, _DS_ConnectionInfo, StationURLs)"]
    end

    L1 --> G3
    L2 --> G1
    L3 --> G2
    L4 --> G3
    G1 --> G4
    G2 --> G1
    G3 --> H2
    H2 --> H3
    H2 --> H1
    H1 --> Q1
    Q1 --> Q2
    G4 --> Q3
```

### Key Architectural Observations
1. **Compiler-Flag Split (`/GR-` vs `/GR`):**
   - **Reflections GameNetwork** (`0x004Axxxx`–`0x0083xxxx`) and **Ubisoft Kiev `Hermes` middleware** (`S:\DNG-Code\Kiev\Middleware\Hermes\Latest\...`, `0x009BDxxx`–`0x00A4xxxx`) were both compiled with **`/GR-` (no RTTI)**. `Hermes` instead uses custom allocation tagging (`(*DAT_016dd224)(size, "Class::Method(Ln N) - Type")`) and debug assertion strings (`"(ASSERT IN DEBUG) %s "`).
   - **Quazal OSDK 1.3.6** (`F:/src/OSDK/1.3.6/RendezVous/...` and `F:/src/OSDK/1.3.6/NetZ/...`) was statically linked with **`/GR` (RTTI enabled)**, emitting **498 `Quazal::*` RTTI classes** (456 under `Quazal::RootObject`, 16 under `Quazal::VirtualRootObject` / `Quazal::DuplicatedObject`).
2. **Engine Service Directory Mapping (`dsf_Engine`):**
   - `+0x3AC`: `online_party_mission_state` (`PartyBusManager`, `Network.findLAN`/`joinLAN`)
   - `+0x57C`: `online_matchmaking_service` (`+0x179` = `bool8_t is_host`)
   - `+0x584`: `network_quazal_pulse_manager` (`+0x0C` = `pulse_time_sec`, `+0x18` = `pulse_time_ms`)
   - `+0x588`: `network_quazal_sync_manager` (`Network_DBGSendMSG` `0x004E5490`)
   - `+0x5A8`: `matchmaking_search_attempt_manager` (TU `0x004B8910..0x004B99F0`)
   - `+0x630`: `online_session_base_manager` (`+0x3C` = `is_online_session_active`)
   - `+0x64C`: `online_lobby_welcome_service` (Engine slot ID `0x193` = 403; `Network_lobbySyncFailure` `0x004A2BC0`)
   - `+0x658`: `snv_manager` (`dsf_SNVMgr`, sentinel `+0x5030`)
   - `+0x65C`: `sno_manager` (`dsf_SNOMgr`, sentinel `+0x2A60`)
   - `+0x6AC`: `online_race_manager` (`dsf_OnlineRaceManager`, pool `+0x1C0C..+0x1DF8`)
   - `+0x73C`: `player_game_play_manager_73C` (`dsf_PlayerGamePlay`, 8 player slots at `+0x18`)

---

## 2. Complete Analysis of All 22 Functions in `p9_network.c`

| VA | RVA | Size | Ghidra Name | Canonical Name | Tier / Owner | Summary |
|---|---|---:|---|---|---|---|
| `0x004A3690` | `0x0A3690` | 161 | `FUN_004a3690` | `NetworkEventListeners_Broadcast` | GameNetwork | Safe re-entrant intrusive list dispatch over `0x00F035A4` (used by `findLAN`, `joinLAN`, `PartyBusManager.Launch`). |
| `0x004B8910` | `0x0B8910` | 188 | `FUN_004b8910` | `MatchmakingBandConfig_LoadFromLua` | GameNetwork (`+0x5A8`) | Loads `MatchBanding_NumBands`/`Band4`/`Band5`/`SubSort` via `OnlineGameConfigLua`; hardcodes bands 1–3 = `100/200/400`. |
| `0x009231D0` | `0x5231D0` | 485 | `FUN_009231d0` | `Quazal::_DS_ConnectionInfo::FormatVariable` | Quazal Net-Z | DDL reflection formatter for `m_bURLInitialized`, `m_strStationURL1..5`, and input/output bandwidth & latency. |
| `0x009BD2C0` | `0x5BD2C0` | 2259 | `FUN_009bd2c0` | `Hermes::RDVInterface::initClients` | Hermes | Allocates & binds 12 Rendez-Vous service/protocol clients onto `RDVInterface+0x0E4..+0x110` + global `0x016E16C4`. |
| `0x009C9FE0` | `0x5C9FE0` | 458 | `FUN_009c9fe0` | `Quazal::MatchMakingClient::MatchMakingClient` | Quazal OSDK | Constructs `0x88`-byte client with protocols `0x15` & `0x32`; registers `Gathering`/`DynamicGathering` DDL factories. |
| `0x009D2380` | `0x5D2380` | 488 | `FUN_009d2380` | `Hermes::MatchmakingServiceRDV2::addMember` | Hermes | Adds single member to `SessionBase`, emits `OnlineEventData(0x15)` if local, queues `TaskRDV2_AddParticipant` (`0x310`B). |
| `0x009D2570` | `0x5D2570` | 658 | `FUN_009d2570` | `Hermes::MatchmakingServiceRDV2::addGroupMembers` | Hermes | Transactional group join with rollback via `0x009D2810` on failure; queues batch `TaskRDV2_AddParticipant`. |
| `0x009D29D0` | `0x5D29D0` | 351 | `FUN_009d29d0` | `Hermes::MatchmakingServiceRDV2::removeMember` | Hermes | Removes member locally (`0x009D2810`), queues `TaskRDV2_RemoveParticipant` (`0x240`B), emits trace `(0x20, 0x19)`. |
| `0x009D3520` | `0x5D3520` | 408 | `FUN_009d3520` | `Hermes::SessionBase::addMember` | Hermes | Roster mutator with 4 debug assertions (owner consistency, duplicate join, owner coherence); sets state=`2` (Joined). |
| `0x007A3320` | `0x3A3320` | 57 | `SNO_canBeDeleted` | **`SNOMgr_FindById`** *(corrected)* | `SNOMgr` (`+0x65C`) | Linearly walks `SNOMgr+0x2A64..+0x2A60`, matches `node+0x18 == sno_id`, returns `node+0x08` (`dsf_SNO*`). |
| `0x007A3360` | `0x3A3360` | 51 | `SNO_isLocal` | `SNOMgr_IsLocal` | `SNOMgr` (`+0x65C`) | Finds SNO by ID and returns `SNO+0x04` (`node+0x0C`, `is_local`). |
| `0x007A33A0` | `0x3A33A0` | 57 | `SNO_setMigrationType` | `SNOMgr_SetMigrationType` | `SNOMgr` (`+0x65C`) | Finds SNO by ID and invokes virtual `SNO->vftable[5]` (`+0x14`, `SetMigrationType`). |
| `0x007A3BA0` | `0x3A3BA0` | 357 | `SNO_sendMessage` | `SNOMgr_SendMessage` | `SNOMgr` (`+0x65C`) | Packs opcode `0x17` SNO packet (max 64B payload via `memcpy_s` `0x00903BB0`), resolves owner/host, sends via `0x004E5490`. |
| `0x007A3E50` | `0x3A3E50` | 128 | `SNO_deleteSNO` | `SNOMgr_DeleteSNO` | `SNOMgr` (`+0x65C`) | Broadcasts deletion (`0x007A3A70`) if `SNO->is_local`, passing `online_matchmaking_service+0x179`, then destroys locally. |
| `0x007A3ED0` | `0x3A3ED0` | 140 | `SNO_createSNO` | `SNOMgr_CreateSNO` | `SNOMgr` (`+0x65C`) | Appends `0x64`-byte `dsf_SNO` to pool/list (`0x007A4110`), binds buffer, registers local objects with Net-Z (`tag=4`). |
| `0x007A54D0` | `0x3A54D0` | 57 | `FUN_007a54d0` | `SNVMgr_FindById` | `SNVMgr` (`+0x658`) | Twin of `SNOMgr_FindById`; walks `SNVMgr+0x5034..+0x5030`, matches `node+0x18 == snv_id`, returns `node+0x08` (`dsf_SNV*`). |
| `0x007A56C0` | `0x3A56C0` | 46 | `SNV_isLocal` | `SNVMgr_IsLocal` | `SNVMgr` (`+0x658`) | Finds SNV by ID and returns `SNV+0x04` (`node+0x0C`, `is_local`; lacks null check on miss). |
| `0x007A5B50` | `0x3A5B50` | 110 | `SNV_setFlashColour` | `SNVMgr_SetFlashColour` | `SNVMgr` (`+0x658`) | Applies RGBA flash colour to bound `GameVehicle` (`0x008D2CC0`) and caches `dsf_vec4f` at `SNV+0xCC..+0xDB`. |
| `0x007A6AD0` | `0x3A6AD0` | 204 | `FUN_007a6ad0` | `SNVMgr_CreateSNV` | `SNVMgr` (`+0x658`) | Appends `0x138`-byte `dsf_SNV`, sets `+0xB8`, registers local vehicles with Net-Z (`tag=2`), stamps `+0xB4` (`pulse_time_ms`). |
| `0x007823D0` | `0x3823D0` | 25 | `PlayerGamePlay_getPlayerZapLevel` | `PlayerGamePlay_GetPlayerZapLevel` | `PlayerGamePlay` (`+0x73C`) | Reads `players[id].zap_level` at `this + 0x1C + id * 0x78`. |
| `0x00783130` | `0x383130` | 385 | `FUN_00783130` | `PlayerGamePlay_SetPlayerVehicleSNV` | `PlayerGamePlay` (`+0x73C`) | Updates `players[id]` SNV/Zap state, triggers `Unlock/LockLocalPlayerZapOut` Lua callbacks, attaches/detaches `GameVehicle`. |
| `0x007DE8B0` | `0x3DE8B0` | 86 | `OnlineRaceManager_RemovePlayer` | `OnlineRaceManager_RemovePlayer` | `OnlineRaceManager` (`+0x6AC`) | Unlinks player node from active list (`+0x1DF8`), pushes to free-list (`+0x1C0C`), updates free/active counts. |

> **Symbol Corrections Discovered:**
> - `0x007A3320` was labeled `SNO_canBeDeleted` in Wave 1, but decompilation proves it is **`SNOMgr_FindById`** (shared lookup helper invoked by `LuaWrap_SNO_createBuffer` `0x0061B6C0` and `0x004E7F40`).
> - `0x00903BB0` is labeled `movie_Open` in Ghidra, but its 4-argument call signature `0x00903BB0(local_41, 0x40, param_4, param_3)` inside `SNO_sendMessage` (`0x007A3BA0`) proves it is MSVC CRT **`memcpy_s(dst, dstSize, src, count)`**.

---

## 3. Session, Lobby & Matchmaking Member Lifecycle

### 3.1 `Hermes::RDVInterface::initClients` (`0x009BD2C0`) — Service Client Roster
Guarded by `RDVInterface+0x1DC == 0`, `initClients` instantiates and binds up to 12 Rendez-Vous clients (validated via `0x009599A0` -> `0x004AA610` -> `0x0099C000`, freeing on failure via `0x0095A6D0`):

| Offset | Field | Quazal / Hermes Class | Alloc Size | Ctor VA | Feature Guard | Notes |
|---|---|---|---:|---|---|---|
| `+0x0E4` | `ubi_account_mgmt_client` | `Quazal::UbiAccountManagementClient` | `0x14` | `0x009A8BB0` | always | Ln 485 |
| `+0x0E8` | `matchmaking_client` | `Quazal::MatchMakingClient` | `0x88` | `0x009C9FE0` | `+0x1DD` | Ln 498; embeds protocols `0x15` (`+0x10`) & `0x32` (`+0x4C`) |
| `DAT_016e16c4` | `g_HermesMatchMakingClient2` | `Hermes::MatchMakingClient2` | `0x78` | `0x009C0B90` | `+0x1DD` | Global RDV2 singleton (Ln 509 / `0x1FD`), init `0x009C9D30` |
| `+0x10C` | `matchmaking_protocol_client_rdv2` | `Hermes::MatchmakingProtocolClient` | `0x3C` | `0x009EC9F0` | `+0x1DD` | Ln 525/547; `RegisterExtraProtocol(client, 0x73)` (`0x0099D7E0`) |
| `+0x110` | `party_client_2` | `Hermes::PartyClient2` | `0x3C` | `0x009C0C80` | `+0x1DD` & `+0x1E6` | Ln 534 (`0x216`), init `0x009C9D30` |
| `+0x0EC` | `game_session_client` | `Quazal::GameSessionClient` | `0x4C` | `0x009B0C50` | `+0x1DD` | Ln 554 |
| `+0x0F0` | `friends_client` | `Quazal::FriendsClient` | `0x4C` | `0x009EBDD0` | `+0x1DE` | Ln 566; broadcasts to listener array (`vtable+4`) |
| `+0x0F4` | `persistent_store_client` | `Quazal::PersistentStoreClient` | `0x4C` | `0x009EAE60` | `+0x1E2` | Ln 586 |
| `+0x0F8` | `ubi_news_client` | `Quazal::UbiNewsClient` | `0x4C` | `0x009BBE90` | always | Ln 596 |
| `+0x0FC` | `news_client` | `Quazal::NewsClient` | `0x4C` | `0x009BB5D0` | always | Ln 606 |
| `+0x100` | `localization_client` | `Quazal::LocalizationClient` | `0x4C` | `0x009BC300` | always | Ln 616 |
| `+0x104` | `privileges_client` | `Quazal::PrivilegesClient` | `0x40` | `0x009C6C80` | always | Ln 635; initialized with locale `"en-US"` |
| `+0x108` | `nat_traversal_client` | `Quazal::NATTraversalClient` | `0xF4` | `0x009A40E0` | always | Ln 625; embeds `RVNATEcho`, `RVNATRelay`, `NATTraversalRelayClient` |

### 3.2 Matchmaking Quality Banding & Net-Z Station Connection Info
- **Matchmaking Banding (`0x004B8910`):** Reads dynamic thresholds from `OnlineGameConfigLua` (`"Matchmaking"`) using missing-key sentinel `-0x41414142` (`0xBEBEBEBE`). Bands 1–3 (`+0x468..+0x470`) are fixed at `100`, `200`, `400`, while `MatchBanding_Band4` (`+0x474`), `MatchBanding_Band5` (`+0x478`), `MatchBanding_NumBands` (`+0x47C`), and `MatchBandSortingSubSort` (`+0x480`) are live-configurable.
- **Net-Z Station Endpoints (`Quazal::_DS_ConnectionInfo`, `0x009231D0`):** Replicated as `m_dsConnectionInfo` on `Quazal::_DO_Station` (dispatched by `0x0093A420` alongside `m_dsIdentification`, `m_dsInfo`, `m_dsStationState`). Carries `m_bURLInitialized` (`+0x04`), five candidate station URLs `m_strStationURL1..5` (`+0x08..+0x18`, supporting LAN, NAT-mapped, and relay URLs), and QoS telemetry (`m_uiInputBandwidth` `+0x1C`, `m_uiInputLatency` `+0x20`, `m_uiOutputBandwidth` `+0x24`, `m_uiOutputLatency` `+0x28`).

### 3.3 Session Roster State Machine (`MatchmakingServiceRDV2` & `SessionBase`)
```mermaid
sequenceDiagram
    participant Caller as GameNetwork / Party
    participant MM as Hermes::MatchmakingServiceRDV2
    participant SB as Hermes::SessionBase
    participant Task as TaskRDV2_* (Async RMC)

    Caller->>MM: addMember / addGroupMembers (0x009D2380 / 0x009D2570)
    MM->>MM: Check ready (0x009D3150); allocate bool[N] for group
    MM->>SB: 0x009D20D0 -> SessionBase::addMember (0x009D3520)
    Note over SB: Insert or validate 4 owner/joined invariants;<br/>set state=2 (Joined), slotType, owner
    alt Group member fails (status != 4)
        MM->>SB: Rollback 0..i-1 via 0x009D2810
    else Success (status == 4)
        opt Member == Local Player
            MM->>Caller: Emit Hermes::OnlineEventData(0x15) + trace (0x8000, 0x2E)
        end
        opt Online backend sync active (0x009D3340)
            MM->>Task: Queue TaskRDV2_AddParticipant (0x310B, this+0x154)
        end
    end

    Caller->>MM: removeMember (0x009D29D0)
    MM->>SB: Local removal (0x009D2810)
    opt Online backend sync active (0x009D3340)
        MM->>Task: Queue TaskRDV2_RemoveParticipant (0x240B, this+0x154)
    end
    MM->>Caller: Emit trace (0x20, 0x19) & notify listeners
```

- **Re-entrant Game-Side Event Broadcast (`0x004A3690`):** High-level LAN/party transitions (`Network.findLAN`, `Network.joinLAN`, `PartyBusManager.Launch`) broadcast event codes over a global circular intrusive list at `0x00F035A4`. By splicing a stack cursor node `{next, prev, 0}` into the list and walking it forward across callbacks, listeners can safely add or remove themselves during dispatch.

---

## 4. SNO / SNV Replication, Migration & Online Gameplay Model

### 4.1 Unified `SNO` / `SNV` Container & Object Layout
Both `SNOMgr` (`Engine+0x65C`, sentinel `+0x2A60`) and `SNVMgr` (`Engine+0x658`, sentinel `+0x5030`) use identical intrusive circular doubly-linked lists embedding each object inline immediately after `{prev, next}` (`node + 0x08`), sharing an identical base header (`dsf_SNO` / `dsf_SNV`):

| Node Offset | Object Offset | `dsf_SNO` (`0x64`B) | `dsf_SNV` (`0x138`B) | Verified By |
|---|---|---|---|---|
| `+0x00` | — | `prev` (`dsf_SNOListNode*`) | `prev` (`dsf_SNVListNode*`) | `0x007A3ED0`, `0x007A6AD0` |
| `+0x04` | — | `next` (`dsf_SNOListNode*`) | `next` (`dsf_SNVListNode*`) | `0x007A3320`, `0x007A54D0` |
| `+0x08` | `+0x00` | `vftable` (slot 5 `+0x14` = `SetMigrationType`) | `vftable` | `0x007A33A0` |
| `+0x0C` | `+0x04` | `bool8_t is_local` | `bool8_t is_local` | `0x007A3360`, `0x007A3E50`, `0x007A56C0` |
| `+0x0E` | `+0x06` | `int8_t owner_player_id` (`-1` = host/unassigned) | *(inherited)* | `0x007A3BA0` |
| `+0x18` | `+0x10` | `int32_t sno_id` | `int32_t snv_id` | `0x007A3320`–`0x007A5B50` |
| `+0xBC` | `+0xB4` | — | `uint32_t creation_pulse_time_ms` (`PulseMgr+0x18`) | `0x007A6AD0` |
| `+0xC0` | `+0xB8` | — | `bool8_t is_scripted_or_local_init` | `0x007A6AD0` |
| `+0xD4..+0xE3` | `+0xCC..+0xDB` | — | `dsf_vec4f flash_colour` (RGBA) | `0x007A5B50` |

### 4.2 Replication Registration, Buffer Commit & Migration
1. **Creation & Net-Z Binding (`SNOMgr_CreateSNO` `0x007A3ED0` & `SNVMgr_CreateSNV` `0x007A6AD0`):**
   - Both functions construct a stack template (`0x64`B for SNO, `0x138`B for SNV), append it into the manager's pool/list (`0x007A4110` / `0x007A72E0`), and retrieve the new tail payload via `*(sentinel.prev) + 8`.
   - If an initial script buffer is supplied, `0x004EF4A0(init_buffer)` attaches it (gated by `param_4 != 0` for SNV).
   - For locally created objects (`is_remote_replica == 0`), both register with the Net-Z sync layer via `0x004E9340(type_tag, obj, param)` using **type tag `4` for SNO** and **type tag `2` for SNV**. Local SNVs also stamp `+0xB4` with `NetworkQuazalPulseMgr+0x18` (`pulse_time_ms`).
   - Both finalize/flush their replication buffers via `0x004EF000()`.
2. **Ownership, Deletion & Migration:**
   - **Migration policy** is configured virtually via `SNOMgr_SetMigrationType` (`0x007A33A0` -> `vftable+0x14`) and Lua `SNO.migrateToLocal` / `SNV.enableDistanceMigration` / `SNV.disableDistanceMigration`.
   - **Deletion (`0x007A3E50`):** Only the local owner (`SNO+0x04 != 0`) broadcasts a network deletion notification (`0x007A3A70(sno, online_matchmaking_service->is_host)`); remote replicas only tear down locally (`0x007A38A0`).
   - **SNO Script Messaging (`0x007A3BA0`):** Constructs an inline stack packet (`vftable 0x00DDE60C`, opcode `0x17`, `sno_id`, `sender_player_id` from `PlayerGamePlay+0x04`, `script_msg_type`, `payload_len`, `payload[64]` via `memcpy_s`). Messages route to `SNO+0x06` (`owner_player_id`). When `owner_player_id == -1`:
     - If `DAT_011904e4 != 0`, routes to the lowest Net-Z station ID (`0x004F21F0` -> `0x00787470`), skipping send if local machine already holds the lowest station ID (`Network_isLowestStationID` `0x004F2180`).
     - If `DAT_011904e4 == 0` and local machine is not host (`online_matchmaking_service+0x179 == 0`), fetches `Engine+0x64C` (`Engine_GetSlot(0x193)`) and escalates to `Network_lobbySyncFailure(0x17)` (`0x004A2BC0`).
     - Transmits via `Network_DBGSendMSG` (`0x004E5490` on `Engine+0x588`) with reliability flag `reliable ? 2 : 0`.

### 4.3 `PlayerGamePlay` (`Engine+0x73C`) & `OnlineRaceManager` (`Engine+0x6AC`)
- **`PlayerGamePlay` (`0x007823D0`, `0x00783130`):** Tracks up to **`8` online players** (`players[8]` at `+0x18..+0x3D7`, exact stride `0x78` = 120 bytes; `8 * 0x78 = 0x3C0`):
  - Per-slot fields: `zap_state` (`+0x00`), `zap_level` (`+0x04`), `current_snv_id` (`+0x14`), `vehicle_attach_param` (`+0x18`), `is_ghost_or_remote_detached` (`+0x74`).
  - On every vehicle/SNV transition (`0x00783130`), resets per-player float metrics at `+0x438 + id*4` and `+0x4D8 + id*4` to `FLT_MAX` (`0x7F7FFFFF`).
  - For the local player (`player_id == +0x04`) entering a vehicle (`zap_state == 0`), snapshots the previous SNV/param to `+0x3D8`/`+0x3DC` and consumes `pending_zap_out_lock_action` (`+0x3E0`) by calling Lua `"UnlockLocalPlayerZapOut"` (`0`) or `"LockLocalPlayerZapOut"` (`2`).
  - Detaches the old vehicle (`0x004934F0`) and, when binding a live non-ghost SNV, resolves `SNVMgr_FindById` (`0x007A54D0`) -> `SNV::GetGameVehicle` (`0x007A4290`) and links player-to-`GameVehicle` via `0x00493460`. This is the exact bridge invoked by `SNV_TransferOwnershipOnZap` (`0x00784750`) during online Shift possession!
- **`OnlineRaceManager` (`0x007DE8B0`):** Manages active online racers in a fixed-capacity pool (`+0x1C0C` singly-linked `free_head`, `+0x1C10` `free_count`, `+0x1C14` `active_count`, `+0x1DF8` circular doubly-linked active-list sentinel; `0x1E0` = 480 bytes between `+0x1C18` and `+0x1DF8`, matching `8` players × `60` bytes/node). `RemovePlayer` unlinks the matched racer node from `+0x1DF8`, returns it to `+0x1C0C`, and updates both counters in O(1) after lookup (`0x007DF510`).
