#include "common/ZLibCoreLeaves.h"
#include "common/IoCodecLeaves.h"
#ifndef DSF_SPIKE_000F07DB_ZLIB_INFFIXED_H
#define DSF_SPIKE_000F07DB_ZLIB_INFFIXED_H

// Exact zlib 1.2.5 fixed Huffman tables verified against PC 1.04 .rdata
// (0x00E3D0C0 g_ZLibInflateLenFix[512] and 0x00E3D8C0 g_ZLibInflateDistFix[32]).

static const ZLibCode kZLibLenFix[512] = {
    {96u, 7u, 0u}, {0u, 8u, 80u}, {0u, 8u, 16u}, {20u, 8u, 115u},
    {18u, 7u, 31u}, {0u, 8u, 112u}, {0u, 8u, 48u}, {0u, 9u, 192u},
    {16u, 7u, 10u}, {0u, 8u, 96u}, {0u, 8u, 32u}, {0u, 9u, 160u},
    {0u, 8u, 0u}, {0u, 8u, 128u}, {0u, 8u, 64u}, {0u, 9u, 224u},
    {16u, 7u, 6u}, {0u, 8u, 88u}, {0u, 8u, 24u}, {0u, 9u, 144u},
    {19u, 7u, 59u}, {0u, 8u, 120u}, {0u, 8u, 56u}, {0u, 9u, 208u},
    {17u, 7u, 17u}, {0u, 8u, 104u}, {0u, 8u, 40u}, {0u, 9u, 176u},
    {0u, 8u, 8u}, {0u, 8u, 136u}, {0u, 8u, 72u}, {0u, 9u, 240u},
    {16u, 7u, 4u}, {0u, 8u, 84u}, {0u, 8u, 20u}, {21u, 8u, 227u},
    {19u, 7u, 43u}, {0u, 8u, 116u}, {0u, 8u, 52u}, {0u, 9u, 200u},
    {17u, 7u, 13u}, {0u, 8u, 100u}, {0u, 8u, 36u}, {0u, 9u, 168u},
    {0u, 8u, 4u}, {0u, 8u, 132u}, {0u, 8u, 68u}, {0u, 9u, 232u},
    {16u, 7u, 8u}, {0u, 8u, 92u}, {0u, 8u, 28u}, {0u, 9u, 152u},
    {20u, 7u, 83u}, {0u, 8u, 124u}, {0u, 8u, 60u}, {0u, 9u, 216u},
    {18u, 7u, 23u}, {0u, 8u, 108u}, {0u, 8u, 44u}, {0u, 9u, 184u},
    {0u, 8u, 12u}, {0u, 8u, 140u}, {0u, 8u, 76u}, {0u, 9u, 248u},
    {16u, 7u, 3u}, {0u, 8u, 82u}, {0u, 8u, 18u}, {21u, 8u, 163u},
    {19u, 7u, 35u}, {0u, 8u, 114u}, {0u, 8u, 50u}, {0u, 9u, 196u},
    {17u, 7u, 11u}, {0u, 8u, 98u}, {0u, 8u, 34u}, {0u, 9u, 164u},
    {0u, 8u, 2u}, {0u, 8u, 130u}, {0u, 8u, 66u}, {0u, 9u, 228u},
    {16u, 7u, 7u}, {0u, 8u, 90u}, {0u, 8u, 26u}, {0u, 9u, 148u},
    {20u, 7u, 67u}, {0u, 8u, 122u}, {0u, 8u, 58u}, {0u, 9u, 212u},
    {18u, 7u, 19u}, {0u, 8u, 106u}, {0u, 8u, 42u}, {0u, 9u, 180u},
    {0u, 8u, 10u}, {0u, 8u, 138u}, {0u, 8u, 74u}, {0u, 9u, 244u},
    {16u, 7u, 5u}, {0u, 8u, 86u}, {0u, 8u, 22u}, {64u, 8u, 0u},
    {19u, 7u, 51u}, {0u, 8u, 118u}, {0u, 8u, 54u}, {0u, 9u, 204u},
    {17u, 7u, 15u}, {0u, 8u, 102u}, {0u, 8u, 38u}, {0u, 9u, 172u},
    {0u, 8u, 6u}, {0u, 8u, 134u}, {0u, 8u, 70u}, {0u, 9u, 236u},
    {16u, 7u, 9u}, {0u, 8u, 94u}, {0u, 8u, 30u}, {0u, 9u, 156u},
    {20u, 7u, 99u}, {0u, 8u, 126u}, {0u, 8u, 62u}, {0u, 9u, 220u},
    {18u, 7u, 27u}, {0u, 8u, 110u}, {0u, 8u, 46u}, {0u, 9u, 188u},
    {0u, 8u, 14u}, {0u, 8u, 142u}, {0u, 8u, 78u}, {0u, 9u, 252u},
    {96u, 7u, 0u}, {0u, 8u, 81u}, {0u, 8u, 17u}, {21u, 8u, 131u},
    {18u, 7u, 31u}, {0u, 8u, 113u}, {0u, 8u, 49u}, {0u, 9u, 194u},
    {16u, 7u, 10u}, {0u, 8u, 97u}, {0u, 8u, 33u}, {0u, 9u, 162u},
    {0u, 8u, 1u}, {0u, 8u, 129u}, {0u, 8u, 65u}, {0u, 9u, 226u},
    {16u, 7u, 6u}, {0u, 8u, 89u}, {0u, 8u, 25u}, {0u, 9u, 146u},
    {19u, 7u, 59u}, {0u, 8u, 121u}, {0u, 8u, 57u}, {0u, 9u, 210u},
    {17u, 7u, 17u}, {0u, 8u, 105u}, {0u, 8u, 41u}, {0u, 9u, 178u},
    {0u, 8u, 9u}, {0u, 8u, 137u}, {0u, 8u, 73u}, {0u, 9u, 242u},
    {16u, 7u, 4u}, {0u, 8u, 85u}, {0u, 8u, 21u}, {16u, 8u, 258u},
    {19u, 7u, 43u}, {0u, 8u, 117u}, {0u, 8u, 53u}, {0u, 9u, 202u},
    {17u, 7u, 13u}, {0u, 8u, 101u}, {0u, 8u, 37u}, {0u, 9u, 170u},
    {0u, 8u, 5u}, {0u, 8u, 133u}, {0u, 8u, 69u}, {0u, 9u, 234u},
    {16u, 7u, 8u}, {0u, 8u, 93u}, {0u, 8u, 29u}, {0u, 9u, 154u},
    {20u, 7u, 83u}, {0u, 8u, 125u}, {0u, 8u, 61u}, {0u, 9u, 218u},
    {18u, 7u, 23u}, {0u, 8u, 109u}, {0u, 8u, 45u}, {0u, 9u, 186u},
    {0u, 8u, 13u}, {0u, 8u, 141u}, {0u, 8u, 77u}, {0u, 9u, 250u},
    {16u, 7u, 3u}, {0u, 8u, 83u}, {0u, 8u, 19u}, {21u, 8u, 195u},
    {19u, 7u, 35u}, {0u, 8u, 115u}, {0u, 8u, 51u}, {0u, 9u, 198u},
    {17u, 7u, 11u}, {0u, 8u, 99u}, {0u, 8u, 35u}, {0u, 9u, 166u},
    {0u, 8u, 3u}, {0u, 8u, 131u}, {0u, 8u, 67u}, {0u, 9u, 230u},
    {16u, 7u, 7u}, {0u, 8u, 91u}, {0u, 8u, 27u}, {0u, 9u, 150u},
    {20u, 7u, 67u}, {0u, 8u, 123u}, {0u, 8u, 59u}, {0u, 9u, 214u},
    {18u, 7u, 19u}, {0u, 8u, 107u}, {0u, 8u, 43u}, {0u, 9u, 182u},
    {0u, 8u, 11u}, {0u, 8u, 139u}, {0u, 8u, 75u}, {0u, 9u, 246u},
    {16u, 7u, 5u}, {0u, 8u, 87u}, {0u, 8u, 23u}, {64u, 8u, 0u},
    {19u, 7u, 51u}, {0u, 8u, 119u}, {0u, 8u, 55u}, {0u, 9u, 206u},
    {17u, 7u, 15u}, {0u, 8u, 103u}, {0u, 8u, 39u}, {0u, 9u, 174u},
    {0u, 8u, 7u}, {0u, 8u, 135u}, {0u, 8u, 71u}, {0u, 9u, 238u},
    {16u, 7u, 9u}, {0u, 8u, 95u}, {0u, 8u, 31u}, {0u, 9u, 158u},
    {20u, 7u, 99u}, {0u, 8u, 127u}, {0u, 8u, 63u}, {0u, 9u, 222u},
    {18u, 7u, 27u}, {0u, 8u, 111u}, {0u, 8u, 47u}, {0u, 9u, 190u},
    {0u, 8u, 15u}, {0u, 8u, 143u}, {0u, 8u, 79u}, {0u, 9u, 254u},
    {96u, 7u, 0u}, {0u, 8u, 80u}, {0u, 8u, 16u}, {20u, 8u, 115u},
    {18u, 7u, 31u}, {0u, 8u, 112u}, {0u, 8u, 48u}, {0u, 9u, 193u},
    {16u, 7u, 10u}, {0u, 8u, 96u}, {0u, 8u, 32u}, {0u, 9u, 161u},
    {0u, 8u, 0u}, {0u, 8u, 128u}, {0u, 8u, 64u}, {0u, 9u, 225u},
    {16u, 7u, 6u}, {0u, 8u, 88u}, {0u, 8u, 24u}, {0u, 9u, 145u},
    {19u, 7u, 59u}, {0u, 8u, 120u}, {0u, 8u, 56u}, {0u, 9u, 209u},
    {17u, 7u, 17u}, {0u, 8u, 104u}, {0u, 8u, 40u}, {0u, 9u, 177u},
    {0u, 8u, 8u}, {0u, 8u, 136u}, {0u, 8u, 72u}, {0u, 9u, 241u},
    {16u, 7u, 4u}, {0u, 8u, 84u}, {0u, 8u, 20u}, {21u, 8u, 227u},
    {19u, 7u, 43u}, {0u, 8u, 116u}, {0u, 8u, 52u}, {0u, 9u, 201u},
    {17u, 7u, 13u}, {0u, 8u, 100u}, {0u, 8u, 36u}, {0u, 9u, 169u},
    {0u, 8u, 4u}, {0u, 8u, 132u}, {0u, 8u, 68u}, {0u, 9u, 233u},
    {16u, 7u, 8u}, {0u, 8u, 92u}, {0u, 8u, 28u}, {0u, 9u, 153u},
    {20u, 7u, 83u}, {0u, 8u, 124u}, {0u, 8u, 60u}, {0u, 9u, 217u},
    {18u, 7u, 23u}, {0u, 8u, 108u}, {0u, 8u, 44u}, {0u, 9u, 185u},
    {0u, 8u, 12u}, {0u, 8u, 140u}, {0u, 8u, 76u}, {0u, 9u, 249u},
    {16u, 7u, 3u}, {0u, 8u, 82u}, {0u, 8u, 18u}, {21u, 8u, 163u},
    {19u, 7u, 35u}, {0u, 8u, 114u}, {0u, 8u, 50u}, {0u, 9u, 197u},
    {17u, 7u, 11u}, {0u, 8u, 98u}, {0u, 8u, 34u}, {0u, 9u, 165u},
    {0u, 8u, 2u}, {0u, 8u, 130u}, {0u, 8u, 66u}, {0u, 9u, 229u},
    {16u, 7u, 7u}, {0u, 8u, 90u}, {0u, 8u, 26u}, {0u, 9u, 149u},
    {20u, 7u, 67u}, {0u, 8u, 122u}, {0u, 8u, 58u}, {0u, 9u, 213u},
    {18u, 7u, 19u}, {0u, 8u, 106u}, {0u, 8u, 42u}, {0u, 9u, 181u},
    {0u, 8u, 10u}, {0u, 8u, 138u}, {0u, 8u, 74u}, {0u, 9u, 245u},
    {16u, 7u, 5u}, {0u, 8u, 86u}, {0u, 8u, 22u}, {64u, 8u, 0u},
    {19u, 7u, 51u}, {0u, 8u, 118u}, {0u, 8u, 54u}, {0u, 9u, 205u},
    {17u, 7u, 15u}, {0u, 8u, 102u}, {0u, 8u, 38u}, {0u, 9u, 173u},
    {0u, 8u, 6u}, {0u, 8u, 134u}, {0u, 8u, 70u}, {0u, 9u, 237u},
    {16u, 7u, 9u}, {0u, 8u, 94u}, {0u, 8u, 30u}, {0u, 9u, 157u},
    {20u, 7u, 99u}, {0u, 8u, 126u}, {0u, 8u, 62u}, {0u, 9u, 221u},
    {18u, 7u, 27u}, {0u, 8u, 110u}, {0u, 8u, 46u}, {0u, 9u, 189u},
    {0u, 8u, 14u}, {0u, 8u, 142u}, {0u, 8u, 78u}, {0u, 9u, 253u},
    {96u, 7u, 0u}, {0u, 8u, 81u}, {0u, 8u, 17u}, {21u, 8u, 131u},
    {18u, 7u, 31u}, {0u, 8u, 113u}, {0u, 8u, 49u}, {0u, 9u, 195u},
    {16u, 7u, 10u}, {0u, 8u, 97u}, {0u, 8u, 33u}, {0u, 9u, 163u},
    {0u, 8u, 1u}, {0u, 8u, 129u}, {0u, 8u, 65u}, {0u, 9u, 227u},
    {16u, 7u, 6u}, {0u, 8u, 89u}, {0u, 8u, 25u}, {0u, 9u, 147u},
    {19u, 7u, 59u}, {0u, 8u, 121u}, {0u, 8u, 57u}, {0u, 9u, 211u},
    {17u, 7u, 17u}, {0u, 8u, 105u}, {0u, 8u, 41u}, {0u, 9u, 179u},
    {0u, 8u, 9u}, {0u, 8u, 137u}, {0u, 8u, 73u}, {0u, 9u, 243u},
    {16u, 7u, 4u}, {0u, 8u, 85u}, {0u, 8u, 21u}, {16u, 8u, 258u},
    {19u, 7u, 43u}, {0u, 8u, 117u}, {0u, 8u, 53u}, {0u, 9u, 203u},
    {17u, 7u, 13u}, {0u, 8u, 101u}, {0u, 8u, 37u}, {0u, 9u, 171u},
    {0u, 8u, 5u}, {0u, 8u, 133u}, {0u, 8u, 69u}, {0u, 9u, 235u},
    {16u, 7u, 8u}, {0u, 8u, 93u}, {0u, 8u, 29u}, {0u, 9u, 155u},
    {20u, 7u, 83u}, {0u, 8u, 125u}, {0u, 8u, 61u}, {0u, 9u, 219u},
    {18u, 7u, 23u}, {0u, 8u, 109u}, {0u, 8u, 45u}, {0u, 9u, 187u},
    {0u, 8u, 13u}, {0u, 8u, 141u}, {0u, 8u, 77u}, {0u, 9u, 251u},
    {16u, 7u, 3u}, {0u, 8u, 83u}, {0u, 8u, 19u}, {21u, 8u, 195u},
    {19u, 7u, 35u}, {0u, 8u, 115u}, {0u, 8u, 51u}, {0u, 9u, 199u},
    {17u, 7u, 11u}, {0u, 8u, 99u}, {0u, 8u, 35u}, {0u, 9u, 167u},
    {0u, 8u, 3u}, {0u, 8u, 131u}, {0u, 8u, 67u}, {0u, 9u, 231u},
    {16u, 7u, 7u}, {0u, 8u, 91u}, {0u, 8u, 27u}, {0u, 9u, 151u},
    {20u, 7u, 67u}, {0u, 8u, 123u}, {0u, 8u, 59u}, {0u, 9u, 215u},
    {18u, 7u, 19u}, {0u, 8u, 107u}, {0u, 8u, 43u}, {0u, 9u, 183u},
    {0u, 8u, 11u}, {0u, 8u, 139u}, {0u, 8u, 75u}, {0u, 9u, 247u},
    {16u, 7u, 5u}, {0u, 8u, 87u}, {0u, 8u, 23u}, {64u, 8u, 0u},
    {19u, 7u, 51u}, {0u, 8u, 119u}, {0u, 8u, 55u}, {0u, 9u, 207u},
    {17u, 7u, 15u}, {0u, 8u, 103u}, {0u, 8u, 39u}, {0u, 9u, 175u},
    {0u, 8u, 7u}, {0u, 8u, 135u}, {0u, 8u, 71u}, {0u, 9u, 239u},
    {16u, 7u, 9u}, {0u, 8u, 95u}, {0u, 8u, 31u}, {0u, 9u, 159u},
    {20u, 7u, 99u}, {0u, 8u, 127u}, {0u, 8u, 63u}, {0u, 9u, 223u},
    {18u, 7u, 27u}, {0u, 8u, 111u}, {0u, 8u, 47u}, {0u, 9u, 191u},
    {0u, 8u, 15u}, {0u, 8u, 143u}, {0u, 8u, 79u}, {0u, 9u, 255u}
};

static const ZLibCode kZLibDistFix[32] = {
    {16u, 5u, 1u}, {23u, 5u, 257u}, {19u, 5u, 17u}, {27u, 5u, 4097u},
    {17u, 5u, 5u}, {25u, 5u, 1025u}, {21u, 5u, 65u}, {29u, 5u, 16385u},
    {16u, 5u, 3u}, {24u, 5u, 513u}, {20u, 5u, 33u}, {28u, 5u, 8193u},
    {18u, 5u, 9u}, {26u, 5u, 2049u}, {22u, 5u, 129u}, {64u, 5u, 0u},
    {16u, 5u, 2u}, {23u, 5u, 385u}, {19u, 5u, 25u}, {27u, 5u, 6145u},
    {17u, 5u, 7u}, {25u, 5u, 1537u}, {21u, 5u, 97u}, {29u, 5u, 24577u},
    {16u, 5u, 4u}, {24u, 5u, 769u}, {20u, 5u, 49u}, {28u, 5u, 12289u},
    {18u, 5u, 13u}, {26u, 5u, 3073u}, {22u, 5u, 193u}, {64u, 5u, 0u}
};

#endif // DSF_SPIKE_000F07DB_ZLIB_INFFIXED_H


// =========================================================================
// ZLib 1.2.5 Core Leaves (TU-28)
// =========================================================================

// FUNCTION: DRIVER 0x008FCC30
static __declspec(noinline) uint32_t ZLib_Adler32Combine(
    uint32_t adler1, uint32_t adler2, int32_t len2)
{
    uint32_t sum1;
    uint32_t sum2;
    uint32_t rem;

    rem = static_cast<uint32_t>(static_cast<uint32_t>(len2) % 65521u);
    sum1 = adler1 & 0xFFFFu;
    sum2 = rem * sum1;
    sum2 %= 65521u;
    sum1 += (adler2 & 0xFFFFu) + 65521u - 1u;
    sum2 += ((adler1 >> 16) & 0xFFFFu) + ((adler2 >> 16) & 0xFFFFu) + 65521u - rem;
    if (sum1 >= 65521u) {
        sum1 -= 65521u;
    }
    if (sum1 >= 65521u) {
        sum1 -= 65521u;
    }
    if (sum2 >= (65521u << 1)) {
        sum2 -= (65521u << 1);
    }
    if (sum2 >= 65521u) {
        sum2 -= 65521u;
    }
    return sum1 | (sum2 << 16);
}

// FUNCTION: DRIVER 0x008FD7B0
static __declspec(noinline) void ZLib_PutShortMSB(ZLibDeflateState *s, uint32_t b) {
    s->pending_buf[s->pending++] = static_cast<uint8_t>(b >> 8);
    s->pending_buf[s->pending++] = static_cast<uint8_t>(b & 0xFFu);
}

// FUNCTION: DRIVER 0x008FDB30
static __declspec(noinline) uint32_t ZLib_LongestMatch(ZLibDeflateState *s, uint32_t cur_match) {
    uint32_t chain_length = s->max_chain_length;
    uint8_t *scan = s->window + s->strstart;
    uint8_t *match;
    int32_t len;
    int32_t best_len = static_cast<int32_t>(s->prev_length);
    int32_t nice_match = s->nice_match;
    uint32_t limit = s->strstart > (s->w_size - 262u)
        ? s->strstart - (s->w_size - 262u)
        : 0u;
    uint16_t *prev = s->prev;
    uint32_t wmask = s->w_mask;

    uint8_t *strend = s->window + s->strstart + 258;
    uint8_t scan_end1 = scan[best_len - 1];
    uint8_t scan_end = scan[best_len];

    if (s->prev_length >= s->good_match) {
        chain_length >>= 2;
    }
    if (static_cast<uint32_t>(nice_match) > s->lookahead) {
        nice_match = static_cast<int32_t>(s->lookahead);
    }

    do {
        match = s->window + cur_match;
        if (match[best_len] != scan_end ||
            match[best_len - 1] != scan_end1 ||
            *match != *scan ||
            *++match != scan[1]) {
            continue;
        }

        scan += 2;
        match++;

        do {
        } while (*++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 scan < strend);

        len = 258 - static_cast<int32_t>(strend - scan);
        scan = strend - 258;

        if (len > best_len) {
            s->match_start = cur_match;
            best_len = len;
            if (len >= nice_match) {
                break;
            }
            scan_end1 = scan[best_len - 1];
            scan_end = scan[best_len];
        }
    } while ((cur_match = prev[cur_match & wmask]) > limit && --chain_length != 0);

    if (static_cast<uint32_t>(best_len) <= s->lookahead) {
        return static_cast<uint32_t>(best_len);
    }
    return s->lookahead;
}

// FUNCTION: DRIVER 0x008FE0E0
int32_t __cdecl ZLib_InflateReset(ZLibStream *strm) {
    ZLibInflateState *state;
    if (strm == 0 || strm->state == 0) {
        return -2;
    }
    state = strm->state;
    strm->total_in = strm->total_out = state->total = 0;
    strm->msg = 0;
    strm->adler = 1;
    state->mode = 0;
    state->last = 0;
    state->havedict = 0;
    state->dmax = 32768u;
    state->head = 0;
    state->wsize = 0;
    state->whave = 0;
    state->wnext = 0;
    state->hold = 0;
    state->bits = 0;
    state->lencode = state->distcode = state->next = state->codes;
    state->sane = 1;
    state->back = -1;
    return 0;
}


// FUNCTION: DRIVER 0x008FECA0
static __declspec(noinline) void ZLib_TreesInitBlock(ZLibDeflateState *s) {
    int32_t n;
    for (n = 0; n < 286; n++) {
        s->dyn_ltree[n].fc.freq = 0;
    }
    for (n = 0; n < 30; n++) {
        s->dyn_dtree[n].fc.freq = 0;
    }
    for (n = 0; n < 19; n++) {
        s->bl_tree[n].fc.freq = 0;
    }
    s->dyn_ltree[256].fc.freq = 1;
    s->opt_len = s->static_len = 0u;
    s->last_lit = s->matches = 0u;
}

#define ZLIB_SMALLER(tree, n, m, depth) \
    ((tree)[(n)].fc.freq < (tree)[(m)].fc.freq || \
     ((tree)[(n)].fc.freq == (tree)[(m)].fc.freq && (depth)[(n)] <= (depth)[(m)]))

// FUNCTION: DRIVER 0x008FED20
static __declspec(noinline) void ZLib_TreesPqDownHeap(ZLibDeflateState *s, const ZLibCtData *tree, int32_t k) {
    int32_t v = s->heap[k];
    int32_t j = k << 1;
    while (j <= s->heap_len) {
        if (j < s->heap_len && ZLIB_SMALLER(tree, s->heap[j + 1], s->heap[j], s->depth)) {
            j++;
        }
        if (ZLIB_SMALLER(tree, v, s->heap[j], s->depth)) {
            break;
        }
        s->heap[k] = s->heap[j];
        k = j;
        j <<= 1;
    }
    s->heap[k] = v;
}

// FUNCTION: DRIVER 0x008FEDF0 SIZE 0x213
static __declspec(noinline) void ZLib_TreesGenBitlen(ZLibDeflateState *s, ZLibTreeDesc *desc) {
    ZLibCtData *tree = desc->dyn_tree;
    int32_t max_code = desc->max_code;
    const ZLibCtData *stree = desc->stat_desc->static_tree;
    const int32_t *extra = desc->stat_desc->extra_bits;
    int32_t base = desc->stat_desc->extra_base;
    int32_t max_length = desc->stat_desc->max_length;
    int32_t h;
    int32_t n, m;
    int32_t bits;
    int32_t xbits;
    uint16_t f;
    int32_t overflow = 0;

    for (bits = 0; bits <= 15; bits++) {
        s->bl_count[bits] = 0;
    }

    tree[s->heap[s->heap_max]].dl.len = 0;

    for (h = s->heap_max + 1; h < 573; h++) {
        n = s->heap[h];
        bits = tree[tree[n].dl.dad].dl.len + 1;
        if (bits > max_length) {
            bits = max_length;
            overflow++;
        }
        tree[n].dl.len = static_cast<uint16_t>(bits);
        if (n > max_code) {
            continue;
        }
        s->bl_count[bits]++;
        xbits = 0;
        if (n >= base) {
            xbits = extra[n - base];
        }
        f = tree[n].fc.freq;
        s->opt_len += static_cast<uint32_t>(f) * static_cast<uint32_t>(bits + xbits);
        if (stree != 0) {
            s->static_len += static_cast<uint32_t>(f) * static_cast<uint32_t>(stree[n].dl.len + xbits);
        }
    }
    if (overflow == 0) {
        return;
    }

    do {
        bits = max_length - 1;
        while (s->bl_count[bits] == 0) {
            bits--;
        }
        s->bl_count[bits]--;
        s->bl_count[bits + 1] += 2;
        s->bl_count[max_length]--;
        overflow -= 2;
    } while (overflow > 0);

    for (bits = max_length; bits != 0; bits--) {
        n = s->bl_count[bits];
        while (n != 0) {
            m = s->heap[--h];
            if (m > max_code) {
                continue;
            }
            if (static_cast<uint32_t>(tree[m].dl.len) != static_cast<uint32_t>(bits)) {
                s->opt_len += static_cast<uint32_t>(bits - static_cast<int32_t>(tree[m].dl.len)) *
                              static_cast<uint32_t>(tree[m].fc.freq);
                tree[m].dl.len = static_cast<uint16_t>(bits);
            }
            n--;
        }
    }
}

// FUNCTION: DRIVER 0x008FF010
static __declspec(noinline) void ZLib_TreesScanTree(ZLibDeflateState *s, ZLibCtData *tree, int32_t max_code) {
    int32_t n;
    int32_t prevlen = -1;
    int32_t curlen;
    int32_t nextlen = tree[0].dl.len;
    int32_t count = 0;
    int32_t max_count = 7;
    int32_t min_count = 4;

    if (nextlen == 0) {
        max_count = 138;
        min_count = 3;
    }
    tree[max_code + 1].dl.len = 0xFFFFu;

    for (n = 0; n <= max_code; n++) {
        curlen = nextlen;
        nextlen = tree[n + 1].dl.len;
        if (++count < max_count && curlen == nextlen) {
            continue;
        } else if (count < min_count) {
            s->bl_tree[curlen].fc.freq = static_cast<uint16_t>(s->bl_tree[curlen].fc.freq + count);
        } else if (curlen != 0) {
            if (curlen != prevlen) {
                s->bl_tree[curlen].fc.freq++;
            }
            s->bl_tree[16].fc.freq++;
        } else if (count <= 10) {
            s->bl_tree[17].fc.freq++;
        } else {
            s->bl_tree[18].fc.freq++;
        }
        count = 0;
        prevlen = curlen;
        if (nextlen == 0) {
            max_count = 138;
            min_count = 3;
        } else if (curlen == nextlen) {
            max_count = 6;
            min_count = 3;
        } else {
            max_count = 7;
            min_count = 4;
        }
    }
}

// FUNCTION: DRIVER 0x008FFD00
static __declspec(noinline) int32_t ZLib_TreesDetectDataType(const ZLibDeflateState *s) {
    uint32_t black_mask = 0xF3FFC07Fu;
    int32_t n;

    for (n = 0; n <= 31; n++, black_mask >>= 1) {
        if ((black_mask & 1u) && (s->dyn_ltree[n].fc.freq != 0)) {
            return 0;
        }
    }

    if (s->dyn_ltree[9].fc.freq != 0 || s->dyn_ltree[10].fc.freq != 0 || s->dyn_ltree[13].fc.freq != 0) {
        return 1;
    }
    for (n = 32; n < 256; n++) {
        if (s->dyn_ltree[n].fc.freq != 0) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x008FFD90
static __declspec(noinline) void ZLib_TreesBiFlush(ZLibDeflateState *s) {
    if (s->bi_valid == 16) {
        s->pending_buf[s->pending++] = static_cast<uint8_t>(s->bi_buf & 0xFFu);
        s->pending_buf[s->pending++] = static_cast<uint8_t>(s->bi_buf >> 8);
        s->bi_buf = 0;
        s->bi_valid = 0;
    } else if (s->bi_valid >= 8) {
        s->pending_buf[s->pending++] = static_cast<uint8_t>(s->bi_buf);
        s->bi_buf >>= 8;
        s->bi_valid -= 8;
    }
}

// FUNCTION: DRIVER 0x008FFE10
static __declspec(noinline) void ZLib_TreesBiWindup(ZLibDeflateState *s) {
    if (s->bi_valid > 8) {
        s->pending_buf[s->pending++] = static_cast<uint8_t>(s->bi_buf & 0xFFu);
        s->pending_buf[s->pending++] = static_cast<uint8_t>(s->bi_buf >> 8);
    } else if (s->bi_valid > 0) {
        s->pending_buf[s->pending++] = static_cast<uint8_t>(s->bi_buf);
    }
    s->bi_buf = 0;
    s->bi_valid = 0;
}

static __forceinline uint32_t ZLib_BiReverse(uint32_t code, int32_t len) {
    uint32_t res = 0;
    do {
        res |= code & 1u;
        code >>= 1;
        res <<= 1;
    } while (--len > 0);
    return res >> 1;
}

// FUNCTION: DRIVER 0x009018D0
static __declspec(noinline) void ZLib_TreesGenCodes(ZLibCtData *tree, int32_t max_code, const uint16_t *bl_count) {
    uint16_t next_code[16];
    uint16_t code = 0;
    int32_t bits;
    int32_t n;

    for (bits = 1; bits <= 15; bits++) {
        next_code[bits] = code = static_cast<uint16_t>((code + bl_count[bits - 1]) << 1);
    }

    for (n = 0; n <= max_code; n++) {
        int32_t len = tree[n].dl.len;
        if (len == 0) {
            continue;
        }
        tree[n].fc.code = static_cast<uint16_t>(ZLib_BiReverse(next_code[len]++, len));
    }
}

// Anchor external caller so VC9 emits the internal static custom-CC zlib functions.
uint32_t ZLibCore_AnchorStaticCallers(
    uint32_t a1,
    uint32_t a2,
    int32_t len2,
    ZLibDeflateState *ds,
    ZLibInflateState *is,
    ZLibCtData *tree,
    ZLibTreeDesc *desc,
    int32_t k,
    uint32_t curMatch,
    const uint16_t *blCount)
{
    uint32_t r = ZLib_Adler32Combine(a1, a2, len2);
    ZLib_PutShortMSB(ds, a1);
    r += ZLib_LongestMatch(ds, curMatch);
    ZLib_TreesInitBlock(ds);
    ZLib_TreesPqDownHeap(ds, tree, k);
    ZLib_TreesGenBitlen(ds, desc);
    ZLib_TreesScanTree(ds, tree, k);
    r += static_cast<uint32_t>(ZLib_TreesDetectDataType(ds));
    ZLib_TreesBiFlush(ds);
    ZLib_TreesBiWindup(ds);
    ZLib_TreesGenCodes(tree, k, blCount);
    return r;
}

namespace {

__forceinline uint16_t Swap16(uint16_t v) {
    return static_cast<uint16_t>((v << 8) | (v >> 8));
}

__forceinline uint32_t Swap32(uint32_t v) {
    return (static_cast<uint32_t>(Swap16(static_cast<uint16_t>(v))) << 16) |
           static_cast<uint32_t>(Swap16(static_cast<uint16_t>(v >> 16)));
}

__forceinline uint32_t LzDict12_Hash3(const uint8_t *p) {
    uint32_t h = (((static_cast<uint32_t>(p[0]) << 4) ^ static_cast<uint32_t>(p[1])) << 4) ^ static_cast<uint32_t>(p[2]);
    return static_cast<uint32_t>(((static_cast<int32_t>(h) * -417) >> 4) & 0xFF);
}

} // namespace

// =========================================================================
// ByteSwap (3 functions: 0x00859560, 0x00859580, 0x008595A0)
// =========================================================================

// FUNCTION: DRIVER 0x00859560
uint32_t __cdecl ByteSwap_U32(uint32_t value) {
    return Swap32(value);
}

// FUNCTION: DRIVER 0x00859580
uint32_t __cdecl ByteSwap_U32_Alt(uint32_t value) {
    return Swap32(value);
}

// FUNCTION: DRIVER 0x008595A0
uint64_t __cdecl ByteSwap_U64(uint64_t value) {
    return (static_cast<uint64_t>(Swap32(static_cast<uint32_t>(value))) << 32) |
           static_cast<uint64_t>(Swap32(static_cast<uint32_t>(value >> 32)));
}

// =========================================================================
// LzDict12Decoder::DecompressChunk (0x00859D20)
// =========================================================================

// FUNCTION: DRIVER 0x00859D20
int32_t LzDict12Decoder::DecompressChunk(
    const uint8_t *inBase,
    uint32_t inLen,
    uint8_t *outBase,
    int32_t *outWritten,
    bool8_t isFinal)
{
    (void)inBase;
    (void)inLen;

    while ((isFinal && m_inPtr < m_inEnd) || (!isFinal && m_inPtr < m_inSafeEnd)) {
        if (m_bitBuf == 1) {
            m_bitBuf = static_cast<uint32_t>(*m_inPtr++) | 0x10000u;
            m_bitBuf |= static_cast<uint32_t>(*m_inPtr++) << 8;
        }
        if ((m_bitBuf & 1u) != 0) {
            uint32_t b0 = *m_inPtr++;
            uint8_t *matchStart = m_outPtr;
            uint32_t b1 = *m_inPtr++;
            uint32_t dictIdx = ((b0 & 0xF0u) << 4) | b1;
            const uint8_t *src = m_dict[dictIdx];

            *m_outPtr++ = *src++;
            *m_outPtr++ = *src++;
            *m_outPtr++ = *src;

            uint32_t extra = b0 & 0x0Fu;
            ++src;
            while (extra--) {
                *m_outPtr++ = *src++;
            }

            if (m_pendingLiterals > 0) {
                uint8_t *litPtr = matchStart - m_pendingLiterals;
                uint32_t h0 = LzDict12_Hash3(litPtr);
                m_dict[(h0 << 4) + m_slotCursor] = litPtr;
                m_slotCursor = (m_slotCursor + 1u) & 0x0Fu;
                if (m_pendingLiterals == 2) {
                    uint8_t *litPtr1 = litPtr + 1;
                    uint32_t h1 = LzDict12_Hash3(litPtr1);
                    m_dict[(h1 << 4) + m_slotCursor] = litPtr1;
                    m_slotCursor = (m_slotCursor + 1u) & 0x0Fu;
                }
                m_pendingLiterals = 0;
            }

            m_dict[(dictIdx & 0xFFFFFFF0u) + m_slotCursor] = matchStart;
            m_slotCursor = (m_slotCursor + 1u) & 0x0Fu;
        } else {
            *m_outPtr++ = *m_inPtr++;
            ++m_pendingLiterals;
            if (m_pendingLiterals == 3) {
                uint8_t *litPtr = m_outPtr - 3;
                uint32_t h = LzDict12_Hash3(litPtr);
                m_dict[(h << 4) + m_slotCursor] = litPtr;
                m_slotCursor = (m_slotCursor + 1u) & 0x0Fu;
                m_pendingLiterals = 2;
            }
        }
        m_bitBuf >>= 1;
    }

    *outWritten = static_cast<int32_t>(m_outPtr - outBase);
    return static_cast<int32_t>(m_inEnd - m_inPtr);
}

// =========================================================================
// Win32AsyncFile::SeekInternal (0x0085A970)
// =========================================================================

// FUNCTION: DRIVER 0x0085A970
int32_t Win32AsyncFile::SeekInternal(int32_t offset, int32_t origin) {
    if (m_isOpen == 0) {
        return -1;
    }
    if (m_isBusy != 0) {
        return -1;
    }
    switch (origin) {
    case 0:
        m_filePos = static_cast<uint32_t>(offset);
        break;
    case 1:
        m_filePos = static_cast<uint32_t>(static_cast<int32_t>(m_filePos) + offset);
        break;
    case 2:
        m_filePos = m_alignedFileSize - static_cast<uint32_t>(offset);
        break;
    default:
        return -1;
    }
    if (static_cast<int32_t>(m_filePos) < 0) {
        m_filePos = 0;
    }
    if (m_filePos > m_alignedFileSize) {
        if (m_openMode == 0) {
            m_filePos = m_alignedFileSize;
        } else {
            m_alignedFileSize = m_filePos;
            m_rawFileSize = m_filePos;
        }
    }
    return static_cast<int32_t>(m_filePos);
}

// FUNCTION: DRIVER 0x0085A9E0
uint32_t Win32AsyncFile::GetAlignedSize() const {
    if (!m_isOpen) return 0xFFFFFFFFu;
    return m_alignedFileSize;
}

#include <string.h>

// FUNCTION: DRIVER 0x008FD7E0
static __declspec(noinline) void ZLib_FlushPending(ZLibDeflateStream *strm) {
    ZLibDeflateState *s = strm->state;
    uint32_t len = s->pending;
    if (len > strm->avail_out) {
        len = strm->avail_out;
    }
    if (len == 0) {
        return;
    }
    memcpy(strm->next_out, s->pending_out, len);
    strm->next_out += len;
    strm->state->pending_out += len;
    strm->total_out += len;
    strm->avail_out -= len;
    strm->state->pending -= len;
    if (strm->state->pending == 0) {
        strm->state->pending_out = strm->state->pending_buf;
    }
}

void __cdecl ZLib_AnchorFlushPending(ZLibDeflateStream *strm) {
    ZLib_FlushPending(strm);
}
