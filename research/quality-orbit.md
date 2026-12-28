# OrbitString pointer review at `d7d9741`

Keep **two layout operations and one debt item**. The [scanner](../tools/audit_decomp_quality.py#L440-L463) identifies a pointer inside an annotated body. Recomputing the [original site digests](../tools/audit_decomp_quality.py#L746-L751) at `d7d9741` reproduced [`15ff399a8c55` for the header pair](../docs/REMATCH.md#L229) and [`f3e516f6b1bd` for the separate read](../docs/REMATCH.md#L236).

| Enclosing function and source line | Scanner VA | Decision | Review rationale |
|---|---|---|---|
| [OrbitStringHeader::Allocate, L46](../decomp/include/network/OrbitStringOnlineAccess.h#L39-L49) | None | Layout | `header + 1` advances one size-checked four-byte header from a fresh allocation to character storage. |
| [OrbitString::Header, L53](../decomp/include/network/OrbitStringOnlineAccess.h#L51-L71) | None | Layout | Subtracting one header recovers the allocation base. `GetCapacityInline`, `SetCapacity` and `DestroyInline` exclude the sentinel before reading, writing or freeing the header. |
| [OrbitString::GetCapacity, L704](../decomp/src/network/mood_loading_online_error.cpp#L701-L707) | `0x004A3420`, agrees with the definition | Debt | The getter returns zero for the sentinel. Otherwise `reinterpret_cast<const uint32_t *>(m_data)[-1]` duplicates the four-byte capacity read outside the typed header. |

## Allocation and callers

All five constructors start with `g_OrbitStringEmptyBuf`. The [buffer constructor](../decomp/src/network/orbit_string_online_access.cpp#L113-L120) calls `AllocZeroed` for non-null input of positive length. The [wide, ANSI and copy constructors](../decomp/src/network/orbit_string_online_access.cpp#L194-L212) delegate to [AssignWide or AssignAnsi](../decomp/src/network/orbit_string_online_access.cpp#L122-L178). Both assignments call `ResizePreserve` for nonempty, distinct input and repeat `GetCapacityInline()` on the clamp path. The [matching note](../docs/REMATCH.md#L116) records that caching capacity shortened each body by 16 bytes.

On growth, [ResizePreserve and AllocZeroed](../decomp/src/network/orbit_string_online_access.cpp#L18-L57) request `4 + newLen + 1` bytes through `Orbit_Alloc` and store `newLen + 1` including the terminator. The former preserves text and calls `Destroy` for non-null old data. The latter calls `DestroyInline` before allocation. [DestroyInline](../decomp/include/network/OrbitStringOnlineAccess.h#L86-L92) calls `Orbit_Free(Header())` and restores the sentinel, so the following `SetCapacity(0)` skips the write. [ClearToEmpty](../decomp/include/network/OrbitStringOnlineAccess.h#L61-L78) retains allocated storage and clears only its first character. An empty value can still have a header.

## Cross-TU evidence and limits

[GetCharPtr at 0x004A3440](../decomp/src/network/orbit_string_online_access.cpp#L7-L16) calls the out-of-line getter for the nonzero-index check. [Orbit](../decomp/include/network/OrbitStringOnlineAccess.h#L56-L65) declares a signed return and mutable character data. [Mood](../decomp/include/network/MoodLoadingOnlineError.h#L699-L704) uses an unsigned return and const character data. The [earlier ABI review](abi-profile-returns.md#L7-L17) marks the call reference at `0x004A3458` as address-only. The [sentinel declarations](abi-scalar-globals.md#L37) also differ in pointee constness. [0x00FD1610](../symbols/globals.jsonl#L1082) is a proposed pointer slot. Its contents and buffer writability remain unverified.

The [getter and storage](../progress/matches.json#L3492-L3551), [assignments and buffer constructor](../progress/matches.json#L3582-L3611), and [other constructors](../progress/matches.json#L3622-L3651) total 12 recorded functions and 839 bytes with zero reported differences. [Relocation masking](../progress/dashboard.json#L12) leaves linkage and original types open. The source review used saved text and JSON only.
