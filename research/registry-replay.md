# Replay and input registry at `3fb451e`

From `type_registry_methods17.json`, [triage](../tools/triage_registry.py#L267) grouped 144 original rows by [canonical owner or reported spelling](../tools/triage_registry.py#L64). Each cell gives **rows / groups**.

| Owner | Errors | Warnings | Total |
|---|---:|---:|---:|
| `ReplayStream` | 29 / 23 | 38 / 28 | 67 / 51 |
| `ReplaySystem` | 12 / 11 | 37 / 34 | 49 / 45 |
| `InputActionMap` | 14 / 7 | 14 / 10 | 28 / 17 |
| **Total** | **55 / 41** | **89 / 72** | **144 / 113** |

Totals include `dsf_ReplayStream` (6 errors, 4 warnings) and `dsf_ReplaySystem` (3, 15). Each owner has one [`odr.layout`](../tools/type_registry.py#L441) error. All eleven C++ definitions have measured sizes and alignments. Six forward declarations contribute no issues. Eight [`assert.missing`](../tools/type_registry.py#L692) warnings form three spelling-only groups. Of 25 repeated [field or layout comparisons](../tools/triage_registry.py#L245), 18 span two recorded layouts (14 stream, 3 system, 1 input).

## ReplayStream

[GameState](../decomp/include/replay/ReplayGameState.h#L141) defines a one-byte method-only class for [`WriteEvent`](../decomp/src/replay/replay_game_state.cpp#L291). [Core](../decomp/include/replay/ReplayCore.h#L17) covers a `0x14` prefix. [System](../decomp/include/replay/ReplaySystem.h#L167) and the [polymorphic class](../decomp/include/replay/ReplayStream.h#L159) both reach [`0x8598`](../types/include/ReplayAndProfile.h#L308) with incompatible definitions.

Core and System repeat `m_vftable` (`void **` versus [`void*`](../symbols/fields.jsonl#L6491)). Both split [`header_page`](../types/include/ReplayAndProfile.h#L162) into `m_endianFlag` at `+0x8`, `m_validEndOffset` at `+0xC` and `m_header` at `+0x10`. Comparing the first word against the [whole `0x8000` page](../symbols/fields.jsonl#L6493) yields eight size/type errors and four name warnings across both references. Both `ReplayStreamHeader` definitions start with `m_version`, matching [`header_version`](../symbols/fields.jsonl#L6495). [Core's](../decomp/include/replay/ReplayCore.h#L13) occupies four bytes. [System's](../decomp/include/replay/ReplaySystem.h#L159) occupies `0x7FF8` and exposes [seek points and metadata](../decomp/src/replay/replay_system.cpp#L10).

[`m_seekTracker` and `m_clientMap`](../decomp/include/replay/ReplayStream.h#L207) start at `+0x8008` and `+0x841C`. Symbols describe their first pointers [`seek_pool_alloc_or_free`](../symbols/fields.jsonl#L6500) and [`client_map_pool_ptr`](../symbols/fields.jsonl#L6506). The [portable arrays](../types/include/ReplayAndProfile.h#L163) cover `0x414` and `0x134` bytes. The `0x138` C++ map includes [`m_pad_134`](../decomp/include/replay/ReplayStream.h#L127), equivalent to external `_pad_8550`. Both place the queue head at `+0x8554`. [`m_pendingIOBytes`](../decomp/src/replay/replay_stream.cpp#L125) and [`m_pendingIoBytes`](../decomp/src/replay/replay_system.cpp#L139) occupy [`+0x8584`](../symbols/fields.jsonl#L6524) but group separately. Both views declaring [the final flags](../decomp/include/replay/ReplayStream.h#L226) use `bool8_t` against [`bool`](../symbols/fields.jsonl#L6528).

## ReplaySystem

[Particles](../decomp/include/fx/ParticleExplosions.h#L736) and [Flow](../decomp/include/scoring/FlowStatesTail.h#L805) define one-byte method-only classes. [Core](../decomp/include/replay/ReplayCore.h#L39) and [System](../decomp/include/replay/ReplaySystem.h#L282) cover `0x4E9A8` and `0x4EA10` of [`dsf_ReplaySystem`](../types/include/ReplayAndProfile.h#L180) (`0x4EA18`). Both repeat `m_mode` at `+0x4E588` (`int32_t` versus [`dsf_ReplayMode`](../symbols/fields.jsonl#L6545)) and `m_saveStream` at `+0x4E9A4` (pointer refinement against [`save_stream`](../symbols/fields.jsonl#L6548), name against `save_output_stream`). Portable `mode` reports separately.

At `+0x4E9B8`, `m_saveBufferRef` uses a [one-pointer wrapper](../decomp/include/replay/ReplaySystem.h#L130) against [`void *`](../symbols/fields.jsonl#L6551) and [`ptr32_t`](../types/include/ReplayAndProfile.h#L196). [`m_pauseRefCount`, `m_trimStartSeekIdx` and `m_trimEndSeekIdx`](../decomp/include/replay/ReplaySystem.h#L303) are unsigned against [signed fields](../types/include/ReplayAndProfile.h#L199). Both [references](../symbols/fields.jsonl#L6561) flag the pause counter. Only the portable header lists the trim indices.

At `+0x4EA10`, [`film_director_cur_state`](../types/include/ReplayAndProfile.h#L205) denotes one `int32_t` or the [entire `dsf_FilmDirectorUI`](../symbols/fields.jsonl#L6569). [`m_curState`, `m_nextState`, `m_inputActionMap`](../decomp/include/replay/FilmDirectorUI.h#L448) explain the two exposed words and first omitted pointer. The [last callback](../decomp/include/replay/FilmDirectorUI.h#L477) ends at UI offset `0x4754`, matching the symbol span. Registry alignment 8 rounds `FilmDirectorUI` to `0x4758`. Neither establishes total system size.

## InputActionMap

[FilmDirectorUI](../decomp/include/replay/FilmDirectorUI.h#L43) and [HinfPropSystem](../decomp/include/world/HinfPropSystem.h#L303) use `uint8_t m_data[0x1E5C]`, alignment 1. Comparing each whole object to [`action_pool_0`](../types/include/PhysicsAndInput.h#L221) (`0xA14`) and its [symbol](../symbols/fields.jsonl#L3782) yields eight size/type errors and four name warnings. [Zap](../decomp/include/zap/ZapInputController.h#L30) aligns to 4 and declares `Init` and `FindAction`, omitting `Update`. All three exceed [`dsf_InputActionMap`](../types/include/PhysicsAndInput.h#L220) by `0x408`.

Zap fills `_pad_1A4C` with `m_actionRemapService` ([`action_remap_service`](../symbols/fields.jsonl#L3786)). Beyond `input_pad_handle`, [`m_ownedDigitalEvals` and `m_ownedAnalogEvals`](../decomp/include/zap/ZapInputController.h#L41) each hold 128 pointers at `+0x1A54` and `+0x1C58` respectively. [Count rows](../symbols/fields.jsonl#L3788) at `+0x1C54` and `+0x1E58` document both arrays only in notes. This explains seven unmapped warnings (five against the header, two against symbols) and supports an extent of at least `0x1E5C`.
