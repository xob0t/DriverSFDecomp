# Cutscene format evidence at `dad7517`

Keep the [prior verdict](quality-cutscene.md#L3-L9) of **one payload debt and two file layout operations**. The search found no independent PC 1.04 schema, writer, validator or decoded record establishing audio channel 3's component count, numeric key stride, readable stream extent or the number of stored scene offsets. These remain [open questions](../docs/VERIFICATION_BACKLOG.md#L22-L24).

## What the additional records establish

- **Descriptor identity.** Of [20 channel descriptor globals](../symbols/globals.jsonl#L229-L262), only [one](../symbols/globals.jsonl#L229) describes audio. Its sole static source is [the factory at `0x008276B0`](../symbols/functions.jsonl#L14610). Both rows and the [channel 3 EVENT annotation](../symbols/functions.jsonl#L14614) share `ghidra-decompile:campaign-d-tu24_part1` and empty runtime evidence. The factory's partial name list gives no indexed values.
- **Count location.** The [five-element extern](../decomp/include/cutscene/CutsceneDirectorAudio.h#L771), [factory loop](../decomp/src/cutscene/cutscene_director_audio.cpp#L492-L495) and [descriptor layout](../decomp/include/cutscene/CutsceneDirectorAudio.h#L601-L609) locate slot 3 at `0x00E310B4` and its count at `0x00E31078 + 3*0x14 + 0x0C = 0x00E310C0` (RVA `0xA310C0`). Only the table base appears in the address search. The [dashboard](../progress/dashboard.json#L2134), embedded HTML report and [baseline](../progress/baselines/ci-baseline.json#L3148) repeat the unresolved name. The baseline's [18 identifies the referring translation unit](../progress/baselines/ci-baseline.json#L4078).
- **Stream extent.** The [TU-24 setters](../symbols/functions.jsonl#L14541-L14542) and [fields](../symbols/fields.jsonl#L2001-L2003) describe the same stride calculation `D = 8 + 4*C`, key count and pointer. The 20-byte descriptor size cannot fix `D`. The [TU-03 streamed loader](../symbols/functions.jsonl#L1946) identifies a version `0x20` path to the same [TU-23 scene parser](../symbols/functions.jsonl#L14479) and a [header-only path](../symbols/functions.jsonl#L14473). Neither record gives a per-stream end. The parser's track count and embedded-resource alignment concern different data.
- **Outer file.** The [TU-24 summary](tu24-cutscene-partybus-evidenceboard.md#L7) names `CutscenesPreloaded.bin`. The [director fields](../symbols/fields.jsonl#L1987-L1990) cite the same [loader](../symbols/functions.jsonl#L14570) and [registration path](../symbols/functions.jsonl#L14585). [Lua](../bindings/lua.jsonl#L356) and [Demo](../symbols/functions.jsonl#L17595) identify callers. Neither caller nor the streamed chunk record describes the outer directory's terminal word.

## Evidence that would change the assessment

For the [payload](quality-cutscene.md#keyframe-limits), obtain an indexed descriptor or equivalent producer rule for `C`, plus an independently bounded, aligned key span of `E` bytes. For each accessed key `i`, verify `C >= 1` and `i*D + 12 <= E` without overflow. Type 2 requires `C >= 3` and `i*D + 20 <= E`. Preserve the stride and use a typed view that covers the third word before retiring the duplicate +8. The [one-word member](../decomp/include/cutscene/CutsceneDirectorAudio.h#L611-L615) alone cannot do that.

For [scene ranges](quality-cutscene.md#file-bounds-and-alignment), a writer, specification or validator must distinguish scene count `N` from offset count and establish storage through `T[N]` for `N > 0`. Check `4*(N+2) <= S` and ordered file-relative endpoints within file size `S`. The [successor read](../decomp/src/cutscene/cutscene_director_audio.cpp#L290-L294) requires at least `N+1` words to serve all scenes. It proves neither exact cardinality nor `T[N] = S`. One independently delimited sample can settle only that instance.

## Reproduce from the repository root at `dad7517`

PowerShell counts are files / matching lines per search, with overlaps. All nine crossmatch hits in the first search have null Xbox 360 addresses, including the [director seed](../crossmatch/pc104-to-x360.jsonl#L39). The counts use the `dad7517` tree and its [ignore rules](../.gitignore#L1-L5). Later reports and tests add search hits.

```powershell
$s = @('--hidden','-g','!.git','-g','!work/**','-g','!research/evidence-cutscene.md')
(rg @s --files).Count                                               # 480 including .gitignore
rg @s -ic 'cut.?scene|\bctsn\b' .                                   # 95 / 2801
rg @s -ic 'CutsceneAudioTrack_ChannelDescs' .                        # 6 / 6
rg @s -ic '[ea]310(7[89a-f]|[89abc][a-f0-9]|d[0-9ab])|148809(48|60)|106866(44|56)' . # 2 / 2
rg @s -ic 'channel.?desc|component.?count|key.?frame.?stream|entry.?stride|key.?(data|count|payload)|stream.?extent|channel.?3\b|GetChannel\(3\)|FlushRemainingOneShot|CutsceneEventChannel' . # 26 / 232
rg @s -ic '(key.?frame|stream).?(size|bytes|length|extent|end)|key.?buffer|(end|final|terminal|sentinel).?offset|offset.?(table|count)' . # 29 / 109
rg @s -ic 'CutscenesPreloaded' .                                    # 5 / 9
rg @s -ic 'preloaded_?(bin|offset|cutscene|scene|index)|register_?preloaded|cutscenes.?preload' . # 8 / 51
rg @s -ic '\b(CTSN|NSTC)\b|4e535443|4354534e|1314083907|1129599822|DeserializeCtsn|81ED10|81E730|494CF0' . # 9 / 17
rg -ic 'dsf_CutsceneChannelDesc' symbols/globals.jsonl                # 20 rows
```
