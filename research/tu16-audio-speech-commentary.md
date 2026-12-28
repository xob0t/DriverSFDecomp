# TU-16 — OneShotSound, Speech, Commentary & Frontend UI Tail (`0x00728000–0x00738000`)

**Campaign D Wave D2 Exhaustive Closure:** `315 / 315` functions (`100%` across `tu16_part1` [158] and `tu16_part2` [157]).

## Architectural Overview
1. **Frontend UI Tail (`0x007284F0..0x0072D820`, 107 funcs):** `dsf_UiTextureAtlasCache` (vtable `0x00E28D60`), `dsf_Font`/`dsf_FontManager` (`"Media\fonts.fchunk"`), UTF-16 localization formatter, `dsf_ErrorMessageManager` (11 × `0x1968` priority slots), `dsf_VirtualKeyboardController` hosted on `Engine+0x71C` (`dsf_FrontendOverlayManager`), and `dsf_ChallengeLeaderboardController` (`Engine+0x720`, vtable `0x00E29348`).
2. **OneShotSound, Speech, Subtitles & Voice PCM (`0x0072D960..0x00730B60`, 67 funcs):**
   - `dsf_OneShotSoundManager` (`Engine+0x728`): confirmed `0x0072D9B0`/`0x0072DFA0`/`0x0072E0A0`/`0x0072EC40` operate on `Engine+0x728`, and `0x0072E000` is `OneShotSound_PlayMotionByEventId` (WwiseMotion mask `1 << (player_idx + 2)`).
   - `dsf_SpeechManager` (`Engine+0x72C`): corrected FLIRT false-positive `0x0072F520` (`CRgn::CreateRectRgn`) to **`Speech_Play`** (`GetIDFromString` -> `0x0072F250`); resolved `Engine+0x1E8` = `dsf_SubtitleManager` (`"SUB:subtitles.astd"`).
   - `dsf_VoiceAudioStream` (`Engine+0x734`, singleton `0x0124A7DC`, Wwise AudioInput PCM ring `0x18000` B, GameObj `0xFFFFFFF9`) and `dsf_ParticleSoundManager` (flagging false-positive vtable split at `0x0073003C` inside `0x0072FE90+0x1AC` caused by UTF-16LE `L"<s:Envelope"`).
3. **CommentaryManager (`0x00730D20..0x00736A70`, 104 funcs):** `dsf_CommentaryEventData` (`0x90` B), `dsf_CommentaryCharacterBank` (`0x39C` B, 210 slots), 4 contiguous bank pools (`+0x82C` 60-slot, `+0xE0C4`/`+0x128FC`/`+0x17134` 20-slot), embedded `0xC4`-byte `dsf_CommentaryLIABDebugger` (`+0x1C464`), and corrected `+0x1C52C/+0x1C530` to `pending_collision_state {event_type 0..4, delay_frames}`.
4. **Early Replay Core & `ReplayMemoryManager` (`0x00736A90..0x00737FA0`, 37 funcs):** Proved `Engine+0x230` = `dsf_ReplayMemoryManager` (`0xC6008` B: `0x80000` ring / split `2×0x40000` halves, `0x46000` ZLib scratch at `+0x80000`, `0x280004` refcounted save buffer at `+0xC6000`, 4 alloc flags at `+0xC6004..+0xC6007`).

*Detailed shard reports archived in `work/campaign_d/tu16_part{1..2}_report.md` and canonicalized in `symbols/*.jsonl`.*
