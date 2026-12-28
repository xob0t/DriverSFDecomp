# Four pointer operations on PC 1.04

**Keep all four as `layout`** under the [pointer review criteria](../docs/REMATCH.md#L222-L226). The source identifies the table, array, relocation slot or local value behind each operation. These decisions describe how the bytes are used. They do not establish that every input stays in bounds.

This offline review uses the supplied `d7d9741` snapshot and the [Windows x86 target](../builds/pc-1.04.json#L2-L11). The linked progress rows record `exact: true` and `byte_diffs: 0` for each owner. Lengths below are the recorded original and compiled function sizes in bytes. No new build or match check was run.

| Source site | Owning definition | VA | Original / compiled | Pointer review row and prior digest |
|---|---|---|---:|---|
| [cockpit_occupant.cpp:352](../decomp/src/cockpit/cockpit_occupant.cpp#L352) | [`AnimOffsetTable::GetEntryPtr`](../decomp/src/cockpit/cockpit_occupant.cpp#L348-L355) | `0x00564400` | [28 / 28](../progress/matches.json#L7502-L7511) | [`99cc7d1494ba`](../docs/REMATCH.md#L232) |
| [renderer_math_params.cpp:354](../decomp/src/render/renderer_math_params.cpp#L354) | [`ShaderParamBlock_AllocFromFrameArena_00BA96B0`](../decomp/src/render/renderer_math_params.cpp#L346-L365) | `0x00BA96B0` | [100 / 100](../progress/matches.json#L33882-L33891) | [`b25ec80fc6b5`](../docs/REMATCH.md#L237) |
| [scene_render_view.cpp:205](../decomp/src/render/scene_render_view.cpp#L205) | [`RenderRelocList::PatchOffsets`](../decomp/src/render/scene_render_view.cpp#L201-L210) | `0x006C1820` | [49 / 49](../progress/matches.json#L13352-L13361) | [`a3bd1d12f317`](../docs/REMATCH.md#L238) |
| [player_gameplay.cpp:203](../decomp/src/scoring/player_gameplay.cpp#L203) | [`PackedPosAndZapLevel::Pack`](../decomp/src/scoring/player_gameplay.cpp#L195-L204) | `0x007822B0` | [190 / 190](../progress/matches.json#L22302-L22311) | [`98846b3f358b`](../docs/REMATCH.md#L239) |

## Animation table

> Resolve the selected signed 32-bit byte offset from the start of the animation table. Zero returns null.

[`m_offsets[1][4]`](../decomp/include/cockpit/CockpitOccupant.h#L443-L446) starts at +0. The [function ledger](../symbols/functions.jsonl#L5543) gives the four-byte cell address as `this + 16*row + 4*col` in bytes. The [lookup](../decomp/src/cockpit/cockpit_occupant.cpp#L349-L354) adds the cell's **value** to the same table base only when nonzero. It returns a pointer without reading the target.

The declaration covers row 0 and columns 0 through 3. The stride gives no resource row count or payload length. The function does not validate the indices, the sign of the displacement or the target extent. Additional rows would exceed the declared array bound.

## Frame-arena shader parameters

> Advance by one 0x24-byte ShaderParamBlock, then align the value array to 16 bytes. Align the keys after the full value array.

The earlier report cited line 351. The [current review](../docs/QUALITY_AUDIT.md#pointer-review) identifies line 354. [Line 351](../decomp/src/render/renderer_math_params.cpp#L348-L355) rounds the arena cursor down. Line 354 rounds the address `block + 1` up to a 16-byte boundary. The [block size assertion and helper](../decomp/include/render/RendererMathParams.h#L118-L148) give `(block_address + 0x24 + 0xF) & ~0xF`. With a 16-byte-aligned block the values start at +0x30 after 12 bytes of padding. The [matching note](../docs/REMATCH.md#L117) explains the former 0x33 bias.

For capacity `n`, the [value and key types](../decomp/include/render/RendererMathParams.h#L95-L112) occupy `16*n` and `8*n` bytes respectively. The [field ledger](../symbols/fields.jsonl#L7145-L7150) puts their **pointers** at +0x08 and +0x0C. The [allocator](../decomp/src/render/renderer_math_params.cpp#L355-L364) sets count to zero, leaves the auxiliary pointer null and positions keys at the aligned end of the values. The [function ledger](../symbols/functions.jsonl#L18148) agrees with the rounded reservation of `(24*n + 0x3F) & ~0xF` bytes.

The [arena](../decomp/include/render/RendererMathParams.h#L81-L88) has a byte base and two cursors. Aligning the high cursor at [arena +0x10](../symbols/fields.jsonl#L2963-L2967) alone cannot establish base alignment. The allocator has no check for 32-bit size wrap, subtraction underflow or overlap with the low cursor. The recorded initial arena size is no guarantee of available space.

## Render relocation chain

> Use the nonzero 16-bit head offset from the list base to locate the current four-byte entry. Save its next link before replacing the entry with the rebased pointer.

[`PushReloc`](../decomp/include/render/SceneRenderView.h#L277-L295) stores two different byte distances. The list head at list +2 holds `entry - this`. The [four-byte union](../decomp/include/render/SceneRenderView.h#L268-L275) holds `resolvedPtr - basePtr` at entry +0 and the previous head at entry +2, each as a `uint16_t`. [Line 205](../decomp/src/render/scene_render_view.cpp#L201-L210) finds the **current** entry. Line 206 advances the head, then lines 207–208 replace both halfwords with the 32-bit sum `baseAddr + m_relOffset`. The [function ledger](../symbols/functions.jsonl#L9461) confirms the head location and patch operation.

For example, [AppendDrawRecord](../decomp/src/render/scene_render_view.cpp#L281-L289) links the parameter slot at [record +0xB0 in a 0xB8-byte record](../decomp/include/render/SceneRenderView.h#L320-L328) using the parameter region as the payload base. The [append](../symbols/functions.jsonl#L9471) and [flush](../symbols/functions.jsonl#L9474) records corroborate this use.

Each distance must fit 16 bits to survive narrowing. Links encode 1 through 0xFFFF, with zero ending the chain. A payload offset of zero resolves to `baseAddr`. Neither the narrowing nor the walk checks storage bounds, alignment or cycles. The link width alone gives no safe record count.

## Packed position and zap level

> Copy bytes 1–3 of the local 32-bit `hi` into payload bytes 4–6. On little-endian x86 these carry the low 24 bits of `v` after `hi = v * 256`.

The [packing code](../decomp/src/scoring/player_gameplay.cpp#L195-L204) writes `m_word0` at +0 through +3, then copies exactly three bytes from `reinterpret_cast<const uint8_t *>(&hi) + 1` into [`m_bytes4[3]`](../decomp/include/scoring/PlayerGamePlay.h#L304-L311). The [byte type](../decomp/include/common/dsf_integer_types.h#L4-L9) is `unsigned char`, so the source range [1, 4) fits within the four-byte local. The seven written bytes establish the payload length. The header gives no assertion that `sizeof(PackedPosAndZapLevel) == 7`, so tail padding remains possible.

The [ledger name `PlayerGamePlay_PackPosAndZapLevel`](../symbols/functions.jsonl#L12085) describes the operation. The C++ receiver is the packed output. The first word holds two low zap bits, 13 Y bits and 17 X bits. The remaining 24 bits hold the third zap bit, six sequence bits and 17 Z bits, in low-to-high order. The [broadcast caller](../symbols/functions.jsonl#L12121), [modulo-64 counter](../symbols/fields.jsonl#L5716) and [unpacker](../symbols/functions.jsonl#L12136) support that interpretation. The [matching note](../docs/REMATCH.md#L42) preserves the signed/unsigned split. The [signed range findings](../docs/UB_FALSE_POSITIVE_AUDIT.md#L575-L577) remain open for `z << 6` and the products. The bounded copy gives no guarantee that the preceding arithmetic is defined for every position.
