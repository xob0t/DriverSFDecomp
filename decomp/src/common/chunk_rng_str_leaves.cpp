#include "common/ChunkRngStrLeaves.h"

#pragma comment(linker, "/alternatename:?WStr_CopySafe@@YAHPA_WIPB_W@Z=?WStr_CopySafe@@YAHPAGIPBG@Z")
#pragma comment(linker, "/alternatename:?GetPayloadPtr@ChunkReader@@QBEPAXI@Z=?GetPtr@ChunkReader@@QBEPAXI@Z")
#pragma comment(linker, "/alternatename:?GetPtr@ChunkReader@@QAEPAXI@Z=?GetPtr@ChunkReader@@QBEPAXI@Z")
#pragma comment(linker, "/alternatename:?Ptr@ChunkReader@@QAEPAXH@Z=?GetPtr@ChunkReader@@QBEPAXI@Z")
#pragma comment(linker, "/alternatename:?Size@ChunkReader@@QAEIH@Z=?GetSize@ChunkReader@@QAEII@Z")
#pragma comment(linker, "/alternatename:?StrCopySafe@@YAHPADIPBDI@Z=?Game_StrncpySafe@@YAHPADIPBDI@Z")


// =========================================================================
// Safe String Copy Utilities (TU-28)
// =========================================================================

// FUNCTION: DRIVER 0x00903B70
int32_t __cdecl Str_CopySafe(char *dst, uint32_t dstSize, const char *src) {
    if (dst == 0 || dstSize == 0) {
        return -1;
    }
    if (src == 0) {
        *dst = '\0';
        return -1;
    }
    while (--dstSize != 0 && *src != '\0') {
        *dst++ = *src++;
    }
    *dst = '\0';
    return 0;
}

// FUNCTION: DRIVER 0x00903BB0
int32_t __cdecl Game_StrncpySafe(char *dst, uint32_t dstSize, const char *src, uint32_t maxCount) {
    if (dst == 0 || dstSize == 0) {
        return -1;
    }
    if (src == 0) {
        *dst = '\0';
        return -1;
    }
    while (--dstSize != 0 && maxCount-- != 0 && *src != '\0') {
        *dst++ = *src++;
    }
    *dst = '\0';
    return 0;
}

// FUNCTION: DRIVER 0x00903CF0
int32_t __cdecl WStr_CopySafe(uint16_t *dst, uint32_t dstCount, const uint16_t *src) {
    if (dst == 0 || dstCount == 0) {
        return -1;
    }
    if (src == 0) {
        *dst = 0;
        return -1;
    }
    while (--dstCount != 0 && *src != 0) {
        *dst++ = *src++;
    }
    *dst = 0;
    return 0;
}

// =========================================================================
// ChunkReader (TU-28)
// =========================================================================

// FUNCTION: DRIVER 0x008FB330
uint32_t ChunkReader::GetEntryCount() const {
    return m_entryCount;
}

// FUNCTION: DRIVER 0x008FB340
uint32_t ChunkReader::GetTag(uint32_t entryIndex) const {
    return m_entries[entryIndex].m_tag;
}

// FUNCTION: DRIVER 0x008FB370
uint8_t ChunkReader::GetVersion(uint32_t entryIndex) const {
    return m_entries[entryIndex].m_version;
}

// FUNCTION: DRIVER 0x008FB3A0
void *ChunkReader::GetPtr(uint32_t entryIndex) const {
    return m_payloadPtrs[entryIndex];
}

// FUNCTION: DRIVER 0x008FB3C0
uint32_t ChunkReader::GetSize(uint32_t entryIndex) {
    return m_entries[entryIndex].m_size;
}


// =========================================================================
// LaggedFibRng (TU-26) - LFG(17, 5, +) PRNG
// =========================================================================

static __forceinline int32_t SelectZeroMask(int32_t cond, int32_t ifZero, int32_t ifNonZero) {
    return (((cond != 0) - 1) & (ifZero - ifNonZero)) + ifNonZero;
}

static __forceinline void LaggedFibRng_Step(LaggedFibRng *self) {
    self->m_index = static_cast<uint32_t>(SelectZeroMask(
        static_cast<int32_t>(self->m_index),
        16,
        static_cast<int32_t>(self->m_index) - 1));
    self->m_state[self->m_index] += self->m_state[(static_cast<int32_t>(self->m_index) + 5) % 17];
}

// FUNCTION: DRIVER 0x00866260
uint32_t LaggedFibRng::Random() {
    LaggedFibRng_Step(this);
    return m_state[m_index];
}

// FUNCTION: DRIVER 0x008662E0
uint32_t LaggedFibRng::NextUInt32() {
    LaggedFibRng_Step(this);
    return m_state[m_index];
}

// FUNCTION: DRIVER 0x00866320
float LaggedFibRng::NextFloat01() {
    LaggedFibRng_Step(this);
    return static_cast<float>(m_state[m_index]) * (1.0f / 4294967296.0f);
}

// FUNCTION: DRIVER 0x00866370 SIZE 0x10F
void LaggedFibRng::Seed(uint32_t seed) {
    seed |= 1u;
    m_index = 0;
    for (int32_t i = 0; i < 17; ++i) {
        m_state[i] = seed;
        seed = seed * 123123u + 2354254u;
    }
    for (int32_t i = 0; i < 20; ++i) {
        LaggedFibRng_Step(this);
    }
}

// FUNCTION: DRIVER 0x00866500
LaggedFibRng::LaggedFibRng() {
    Seed(0x1E22Bu);
}

// =========================================================================
// FixedArray8Cap48 (TU-28)
// =========================================================================

// FUNCTION: DRIVER 0x008F8CF0
ActiveScoreIter FixedArray8Cap48::EraseAt(SimScorePair * volatile pos) {
    SimScorePair *dst = pos;
    SimScorePair *src = dst + 1;
    SimScorePair *end = m_data + m_count;
    if (src != end) {
        do {
            *dst = *src;
            ++src;
            ++dst;
        } while (src != end);
        dst = pos;
    }
    --m_count;
    return ActiveScoreIter(dst);
}

// FUNCTION: DRIVER 0x004977D0
int32_t __cdecl Str_AsciiToUtf16Copy(uint16_t *dst, int32_t capacity, const char *src) {
    if (!dst || !capacity) return -1;
    if (!src) {
        *dst = 0;
        return -1;
    }
    char c = *src;
    while (c && --capacity) {
        ++src;
        *dst++ = c;
        c = *src;
    }
    *dst = 0;
    return 0;
}

#include "common/SafeString.h"

extern "C" int __cdecl _vsnprintf(char *buffer, size_t count, const char *format, va_list argptr);
extern "C" int __cdecl _vsnwprintf(uint16_t *buffer, size_t count, const uint16_t *format, va_list argptr);

// FUNCTION: DRIVER 0x00903E90
int32_t __cdecl Game_Snprintf(char *buf, size_t bufSize, const char *fmt, ...) {
    if (buf == 0 || bufSize == 0) {
        return -1;
    }
    if (fmt == 0) {
        *buf = '\0';
        return -1;
    }
    va_list args;
    va_start(args, fmt);
    int32_t ret = _vsnprintf(buf, bufSize, fmt, args);
    buf[bufSize - 1] = '\0';
    return ret;
}

// FUNCTION: DRIVER 0x00903F20
int32_t __cdecl Game_Vsnprintf(char *buf, size_t bufSize, const char *fmt, va_list args) {
    if (buf == 0 || bufSize == 0) {
        return -1;
    }
    if (fmt == 0) {
        *buf = '\0';
        return -1;
    }
    int32_t ret = _vsnprintf(buf, bufSize, fmt, args);
    buf[bufSize - 1] = '\0';
    return ret;
}

static __forceinline int32_t Game_Vsnwprintf_Inline(
    uint16_t *buf,
    size_t bufCount,
    const uint16_t *fmt,
    va_list args)
{
    if (buf == 0 || bufCount == 0) {
        return -1;
    }
    if (fmt == 0) {
        *buf = 0;
        return -1;
    }
    int32_t ret = _vsnwprintf(buf, bufCount, fmt, args);
    buf[bufCount - 1] = 0;
    return ret;
}

// FUNCTION: DRIVER 0x00903F60
int32_t __cdecl Game_Snwprintf(uint16_t *buf, size_t bufCount, const uint16_t *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    return Game_Vsnwprintf_Inline(buf, bufCount, fmt, args);
}
