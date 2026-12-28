# TU-05 Complete Closure — ProfileManager, Input Control Sets & Vehicle Light/Debris Effects (`0x00500000–0x00514000`)

**Coverage:** **304 / 304 functions (`100.0%`)** across Campaign C Band 6 (`0x00503B00–0x0050B200`) and Campaign E Wave E1 (`TU-05_p01`, `TU-05_p02`).

## Key Architectural Recoveries (Wave E1 Closure)
- **`TU-04:PlayerGamePlayMgr` Tail (`0x005001B0–0x00500C10`):** `thunk_PlayerGamePlayMgr_ReservePartyTeamSlots` (`0x005001B0 -> 0x004FFCB0` on `Engine+0x644`) and MSVC9 STL `std::sort` on 20-byte `dsf_PartyTeamBalanceEntry` records.
- **`dsf_InputControlSetManager` (`0x160` B, `0x00500D90–0x005034C0`):** Two adjacent static singletons (`0x01209E98` / `0x01209FF8`), `InputControlSet*.txt` text parser (`0x005024A0`), 10-language keyboard scan-code glyph remappers, `ControlRemapper` query/rebind APIs, 6-slot per-player compiled table builder (`0x00501730`), and binary `actions.ctrl` `std::stringstream` serializer (`0x00502FE0–0x005034C0`).
- **`dsf_ProfileManager` (`0x00503B00–0x0050B190`):** `0x4CF8`-byte `ProfileBlob`, `10× 0x278A106F` sentinels, `ForceFeedback.ini`, progression & statistics tables (reconstructed in `src/dsf_profile.c`).
- **`dsf_VehicleLightFlareRenderer` (`ClassFactory 0x8A`, `Engine+0x2F0 -> +0x08`, `0x0050B300–0x0050C9A0`):** 2 viewport snapshots (`0x74` B each), 3-knot Emergency/DRL distance curve evaluator (`0x0050B6C0`), embedded `dsf_QuadBatchRenderer128` (`+0xE8`), and 128-entry sorted flare key table (`+0x5158`).
- **`dsf_DynamicLightPoolManager` (`Engine+0x314`, `ClassFactory 0xC5`, vtable `0x00DE23D4`, `0x0050D0A0–0x0050FD80`):** 3 buckets × 16 dynamic lights feeding explosions, vehicle lights, beacons, and fire FX.
- **`dsf_DebrisManager` (`Engine+0x310`, `0x0050FD90–0x00513F10`):** Pooled world/vehicle debris rigid-body & render lifecycle.
