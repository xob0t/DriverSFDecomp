# TU-23 Complete Closure — Felony/Chase, VehiclePossessor, Markers & Outdoor Audio (`0x007F0000–0x00820000`)

**Coverage:** **684 / 684 functions (`100.0%`)** across Campaign C Band 5 (`0x007F1240–0x0080AE10`) and Campaign E Wave E1 (`TU-23_p01` residual, `TU-23_p03`, `TU-23_p04`).

## Key Architectural Recoveries (Wave E1 Closure)
- **`dsf_CheckpointTracker` (`0x0080B0B0–0x0080B740`):** Lifecycle (`Construct`/`Init`/`Reset`/`Destruct`) and 23-bucket / 11-bucket fixed-pool map helpers.
- **`dsf_VehiclePossessor` (`Engine+0x6D0`, vtables `0x00E30A08`/`0x00E30A00`, `0x0080B900–0x0080C6A0`):** Role-6 attacker AI vehicle possession manager and deletion listener.
- **`dsf_MinimapMarkerManager` (`Engine+0x764`, vtable `0x00E30AE8`, `0x008145A0–0x00819E80`):** Complete 5-pool unified marker manager (`Minimap` 400, `World` 200, `Target` 32, `Shift` 200, `Checkpoint`/`Willpower` 64) cross-verified against reflected Lua `Marker` tables (`0x00E06C90–0x00E06F84`), correcting `minimap_SetPlayerMarkerColour` (`0x008145A0`) to `Engine+0x764` Pool 0.
- **`dsf_WorldMarkerRenderer` (`Engine+0x768`, vtable `0x00EA7058`):** 3D world-space icon & numeric glyph renderer (`g_WorldNumberGlyphModelIndices` @ `0x00F30410`, `g_MarkerAnimPhaseStartTimes` @ `0x0143AF54`).
- **`dsf_ScorePrompt` (`Engine+0x76C`, vtable `0x00E30B28`, `0x00819F60–0x0081A430`):** 20-slot floating HUD score prompt manager (`scoreprompt_set`).
- **`dsf_AlleyChaser` (`Engine+0x7BC`, vtables `0x00E30B5C`/`0x00E30B54`, `0x0081A4D0–0x0081AF90`):** Alleyway kinematic pursuit controller + 9 `.data` tuning globals (`0x00F305E4–0x00F30604`).
- **`dsf_OutdoorAudioManager` (`Engine+0x7DC`, `0x0081AFB0–0x0081D470`):** Manages up to 16 24-byte ATRD outdoor ambient audio sources sorted by XZ distance via MSVC `std::sort` Introsort, keeping live Wwise emitters for the 3 closest groups.
- **`dsf_BillboardManager` (`Engine+0x7D8`) & `TU-17` Replay Tail:** Closed remaining billboard/marker helpers through `0x0081FFB0`; `TU-17` also reached `533/533 (100.0%)` via `e1_residuals` (including `ReplaySystem` construct/save-buffer lifecycle, collision/deform serialization, and Doug Lea `dlmalloc 2.7.2` `dsf_Mspace`).
