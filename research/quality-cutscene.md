# Cutscene pointer review at `d7d9741`

Keep **one debt and two layout operations** under the [REMATCH definitions](../docs/REMATCH.md#L222-L224). All three [original site digests](../tools/audit_decomp_quality.py#L746-L751) reproduced at `d7d9741`. The earlier report cited header line 629, now the signature. The [current review](../docs/QUALITY_AUDIT.md#pointer-review) locates the addition on line 630.

| Site and registry row | Decision and prior digest | Review rationale | Recorded function and bytes |
|---|---|---|---|
| [CutsceneDirectorAudio.h:630](../decomp/include/cutscene/CutsceneDirectorAudio.h#L630) · [228](../docs/REMATCH.md#L228) | `debt` · `cb7371bf8c19` | Keep the runtime byte stride. Use the entry's `m_values` member for the payload at +8. | [0x008278F0 · 112](../progress/matches.json#L29552-L29560) |
| [cutscene_director_audio.cpp:169](../decomp/src/cutscene/cutscene_director_audio.cpp#L169) · [234](../docs/REMATCH.md#L234) | `layout` · `78933a560c95` | Advance one 32-bit count word to the first offset in the preloaded file. | [0x00823D00 · 127](../progress/matches.json#L29262-L29270) |
| [cutscene_director_audio.cpp:292](../decomp/src/cutscene/cutscene_director_audio.cpp#L292) · [235](../docs/REMATCH.md#L235) | `layout` · `0e8dd95ae48d` | Add the selected byte offset to the file base. The following offset supplies the exclusive end. | [0x00824890 · 99](../progress/matches.json#L29382-L29390) |

The [PC x86](../builds/pc-1.04.json#L2-L5) progress rows report equal original and compiled lengths, `exact: true` and zero byte differences. The first row covers the inline helper's caller. This review used only tracked text and JSON.

## Keyframe payload

[GetEntry and GetKeyPayload](../decomp/include/cutscene/CutsceneDirectorAudio.h#L611-L635) both locate entry `i` at `data + i * stride`. The extra literal 8 in GetKeyPayload duplicates the offset of `CutsceneKeyframeEntry::m_values`. The [stream fields](../symbols/fields.jsonl#L2001-L2003) occupy four bytes each at +4 (stride), +8 (key count) and +0xC (data) after the virtual table pointer, giving a 0x10-byte view. The [track core](../decomp/include/cutscene/CutsceneTrackCore.h#L250-L270) and [track types](../decomp/include/cutscene/CutsceneTrackTypes.h#L323-L330) agree. [Type triage](../progress/type-triage.md#L87) treats the source's `uint8_t *` as a refinement of the ledger's `void *`.

[Channel initialization](../decomp/src/cutscene/cutscene_track_core.cpp#L111-L116) passes component count C at descriptor +0xC to [SetComponentCount](../decomp/src/cutscene/cutscene_track_core.cpp#L361-L370), which sets `stride = 8 + 4*C`. SetData stores the key count and pointer supplied during [scene load](../symbols/functions.jsonl#L14541-L14542) ([progress for both setters](../progress/matches.json#L29102-L29120)). The entry has float time at +0, a 32-bit word at +4 (`m_flags`, called interpolation mode in the ledger), then words at `+8 + 4*j`. The declared `m_values[1]` gives a nominal 12-byte view with 4-byte alignment. Advancing by that size would work only for C = 1. The stride preserves alignment if the supplied base has it.

- [FlushRemainingOneShotEvents](../decomp/src/cutscene/cutscene_director_audio.cpp#L529-L557) runs on deactivation and destruction. It checks [channel 3](../decomp/src/cutscene/cutscene_track_core.cpp#L280-L286) and its [stream at +8](../decomp/include/cutscene/CutsceneDirectorAudio.h#L638-L653), scans from the [cursor at +0x18](../symbols/fields.jsonl#L2000) to key count exclusive, then sets the cursor to count. It tests `payload[0]` at +8. Only type 2 reads `payload[2]` at +0x10 as the [event ID](../decomp/src/audio/speech_particle_commentary.cpp#L20-L30), agreeing with the [function ledger](../symbols/functions.jsonl#L14614).
- The [scanner](../decomp/src/cutscene/cutscene_director_audio.cpp#L61-L87) already uses `GetEntry(i)->m_values[j]` and `m_time` ([ledger](../symbols/fields.jsonl#L2052-L2054), [progress](../progress/matches.json#L29212-L29220)). [Character preload](../decomp/src/cutscene/cutscene_track_types.cpp#L458-L476) independently asserts +8 for a 16-bit ID ([progress](../progress/matches.json#L30002-L30010)). That supports the common prefix only.

### Keyframe limits

Word zero requires C ≥ 1. Type 2 needs C ≥ 3 and at least 0x14 bytes. The [factory](../decomp/src/cutscene/cutscene_director_audio.cpp#L487-L496) uses [five descriptors](../symbols/globals.jsonl#L229) of [0x14 bytes each](../decomp/include/cutscene/CutsceneDirectorAudio.h#L601-L609). The table description gives no value for channel 3's C. Neither setter checks data alignment, extent or 32-bit arithmetic overflow. The scanner assumes a valid first key and component. Using the existing member removes the duplicate offset, but its one-element declaration alone cannot justify indexing word two.

## Preloaded count and table

The [0xB48-byte director](../symbols/functions.jsonl#L14590) holds four consecutive 4-byte fields. The [declaration](../decomp/include/cutscene/CutsceneDirectorAudio.h#L860-L866) and [field ledger](../symbols/fields.jsonl#L1987-L1990) agree on buffer B at +0xB1C, byte size S at +0xB20, `uint32_t *` table T at +0xB24 and count N at +0xB28. [Assertions](../decomp/include/cutscene/CutsceneDirectorAudio.h#L905-L908) bracket this block at +0xB1C and +0xB2C.

[LoadPreloadedBin](../decomp/src/cutscene/cutscene_director_audio.cpp#L154-L171) requests S bytes with alignment 4 for `Media/CutscenesPreloaded.bin`. It reads N at B+0 and leaves T at B+4. Thus `hdr + 1` skips exactly one aligned word. [FreePreloadedBin](../decomp/src/cutscene/cutscene_director_audio.cpp#L173-L180) frees and nulls B and zeros N, leaving T and S unchanged ([ledger](../symbols/functions.jsonl#L14569-L14571), [progress](../progress/matches.json#L29272-L29280)). The loader assumes a completed read and at least four bytes before reading N.

## Scene range

[RegisterPreloaded](../decomp/src/cutscene/cutscene_director_audio.cpp#L287-L299) repeats the [index test](../decomp/src/cutscene/cutscene_director_audio.cpp#L148-L152) directly. For `i = -1 - cutsceneId` it requires `0 <= i < int32_t(N)`, otherwise returning a null handle. For positive signed N, IDs −1 through −N select entries 0 through N−1. The [Lua binding](../bindings/lua.jsonl#L356) and [demo caller](../symbols/functions.jsonl#L17595) identify the same [native operation](../symbols/functions.jsonl#L14585).

The [deserializer](../decomp/include/cutscene/CutsceneDirectorAudio.h#L160) receives `B + T[i]` in bytes and unsigned length `T[i+1] - T[i]`. [Registration](../decomp/src/cutscene/cutscene_director_audio.cpp#L257-L276) immediately uses the returned scene's [ID at +0x844](../decomp/include/cutscene/CutsceneDirectorAudio.h#L707), replacing any prior scene with that ID ([progress](../progress/matches.json#L29362-L29370)). The [64-node map](../symbols/fields.jsonl#L1986) limits resident entries only.

### File bounds and alignment

Serving every entry for N > 0 requires N+1 offset words, including a final end offset. The count and table fit only if `4*(N+2) <= S`. The caller checks neither table extent nor ordered in-file bounds `T[i] <= T[i+1] <= S`. Reversal wraps the unsigned length. Registration assumes a non-null scene. No check establishes that data starts past the table, the last offset equals S, or scene starts share the table's alignment.

The [header ledger](../symbols/functions.jsonl#L14473) describes a 16-byte minimum and `CTSN` magic. The [deserializer ledger](../symbols/functions.jsonl#L14479) attributes 32-byte alignment to embedded resources only. Its explicit output parameter and the [source's handle return](../decomp/include/cutscene/CutsceneDirectorAudio.h#L160) agree on the data pointer and 32-bit size. The return convention remains unverified. The dashboard lists the [deserializer](../progress/dashboard.json#L850) and [audio descriptors](../progress/dashboard.json#L2134) under [unmatched_native](../progress/dashboard.json#L473). The ledger provides static evidence only.
