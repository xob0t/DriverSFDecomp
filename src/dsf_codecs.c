#include "dsf_reconstructions.h"
#include <string.h>

/*
 * Campaign E deterministic codec & runtime reconstructions verified directly
 * against Driver.exe (PC v1.04) binary tables and Ghidra AOT decompiles:
 *   - Hash_ComputeCrc32 / Hash_ComputeCrc32Folded16 (0x00BA6DE0 / 0x00BA6E10, table 0x00E97C20)
 *   - MmDk_TypeId_IsDerivedFrom (0x006D3FE0, TU-15_p02)
 *   - NetBitStream_WriteBits / ReadBits (0x004EDF70 / 0x004EDFD0, TU-04_p09)
 *   - ImaAdpcm_DecodeBuffer (0x004A1530, tables 0x00F033D8 & 0x00F03418, TU-04_p01/TU-15_p05)
 */

static uint32_t g_dsf_crc32_table[256];
static bool g_dsf_crc32_ready = false;

static void dsf_crc32_ensure_table(void) {
    if (g_dsf_crc32_ready) {
        return;
    }
    /*
     * Driver.exe .rdata table @ 0x00E97C20 stores pre-inverted IEEE 802.3 CRC-32:
     *   table[i] == ieee_crc32_table[i] ^ 0xD202EF8Du
     *            == ieee_crc32_table[i ^ 0xFFu] ^ 0xFF000000u
     * Starting with seed = 0 produces standard IEEE 802.3 CRC-32 without ~0 pre/post XOR.
     */
    for (uint32_t i = 0u; i < 256u; ++i) {
        uint32_t c = i;
        for (int b = 0; b < 8; ++b) {
            c = (c >> 1) ^ ((c & 1u) ? 0xEDB88320u : 0u);
        }
        g_dsf_crc32_table[i] = c ^ 0xD202EF8Du;
    }
    g_dsf_crc32_ready = true;
}

uint32_t dsf_crc32_reflections(const uint8_t *data, size_t len, uint32_t seed) {
    dsf_crc32_ensure_table();
    if (!data && len > 0u) {
        return seed;
    }
    uint32_t crc = seed;
    for (size_t i = 0u; i < len; ++i) {
        crc = (crc >> 8) ^ g_dsf_crc32_table[(uint8_t)(data[i] ^ (crc & 0xFFu))];
    }
    return crc;
}

uint32_t dsf_crc32_folded16(const uint8_t *data, size_t len, uint32_t seed) {
    /* Mirrors 0x00BA6E10 (TU-35_p01.c): returns (crc >> 16) ^ crc */
    uint32_t crc = dsf_crc32_reflections(data, len, seed);
    return (crc >> 16) ^ crc;
}

bool dsf_mmdk_typeid_is_derived_from(uint32_t derived_id, uint32_t base_id) {
    /*
     * Mirrors MmDk_TypeId_IsDerivedFrom (0x006D3FE0, TU-15_p02.c):
     * Top 4 bits encode hierarchy depth (0..7); low 28 bits encode 7 x 4-bit path nibbles.
     * Note: x86 shr masks shift count by 0x1F, matching `((7 - depth) * 4) & 0x1F`.
     */
    uint32_t depth = (base_id >> 28) & 0xFu;
    uint32_t shift = ((7u - depth) * 4u) & 0x1Fu;
    uint32_t mask = 0xFFFFFFFFu >> shift;
    return (((derived_id & mask) ^ base_id) & 0x0FFFFFFFu) == 0u;
}

void dsf_netbitstream_init(dsf_c11_NetBitStream *bs, uint32_t *words, size_t word_capacity) {
    if (!bs) {
        return;
    }
    bs->words = words;
    bs->word_capacity = word_capacity;
    bs->write_bit_in_word = 0u;
    bs->read_bit_in_word = 0u;
    bs->write_word_index = 0u;
    bs->read_word_index = 0u;
    bs->total_bits_written = 0u;
    if (words && word_capacity > 0u) {
        memset(words, 0, word_capacity * sizeof(uint32_t));
    }
}

bool dsf_netbitstream_write_bits(dsf_c11_NetBitStream *bs, uint32_t value, uint32_t bit_count) {
    /*
     * Mirrors NetBitStream_WriteBits (0x004EDF70, TU-04_p09.c):
     * Masks `value` to `bit_count` bits, shifts by `write_bit_in_word` into a 64-bit
     * sliding window spanning words[i] and words[i+1], ORs low 32 bits into words[i]
     * and writes high 32 bits into words[i+1].
     */
    if (!bs || !bs->words || bit_count == 0u || bit_count > 32u) {
        return false;
    }
    if (bs->write_word_index + 1u >= bs->word_capacity) {
        return false;
    }
    uint64_t val_mask = (bit_count == 32u) ? 0xFFFFFFFFull : ((1ull << bit_count) - 1ull);
    uint64_t shifted = ((uint64_t)value & val_mask) << bs->write_bit_in_word;
    bs->words[bs->write_word_index] |= (uint32_t)(shifted & 0xFFFFFFFFull);
    bs->words[bs->write_word_index + 1u] = (uint32_t)(shifted >> 32);
    bs->write_bit_in_word += bit_count;
    bs->total_bits_written += bit_count;
    if (bs->write_bit_in_word > 31u) {
        bs->write_word_index += 1u;
        bs->write_bit_in_word &= 31u;
    }
    return true;
}

bool dsf_netbitstream_read_bits(dsf_c11_NetBitStream *bs, uint32_t bit_count, uint32_t *out_value) {
    /* Mirrors NetBitStream_ReadBits (0x004EDFD0, TU-04_p09.c) */
    if (!bs || !bs->words || !out_value || bit_count == 0u || bit_count > 32u) {
        return false;
    }
    if (bs->read_word_index + 1u >= bs->word_capacity) {
        return false;
    }
    uint64_t window = ((uint64_t)bs->words[bs->read_word_index + 1u] << 32) |
                      (uint64_t)bs->words[bs->read_word_index];
    uint32_t raw = (uint32_t)(window >> bs->read_bit_in_word);
    uint32_t mask = (bit_count == 32u) ? 0xFFFFFFFFu : ((1u << bit_count) - 1u);
    *out_value = raw & mask;
    bs->read_bit_in_word += bit_count;
    if (bs->read_bit_in_word > 31u) {
        bs->read_word_index += 1u;
        bs->read_bit_in_word &= 31u;
    }
    return true;
}

static const int32_t g_dsf_ima_index_table[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8
};

static const int32_t g_dsf_ima_step_table[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
    34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143,
    157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
    724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024,
    3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
    15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
};

size_t dsf_ima_adpcm_decode_block(
    const uint8_t *in_bytes,
    size_t in_size,
    dsf_c11_ImaAdpcmState *state,
    int16_t *out_pcm,
    size_t out_capacity
) {
    /*
     * Mirrors ImaAdpcm_DecodeBuffer (0x004A1530 / 0x00708980):
     * - Caps sample_count at 0x2B11 (11,025 samples)
     * - Skips leading `step_index` bytes when non-zero (exact binary behavior at 0x004A1530)
     * - Decodes high nibble first, then low nibble, using step_index starting at 1 (step = 8)
     * - Runs 5 passes of 10-sample midpoint click-smoothing on out_pcm[1..10] when >= 12 samples exist
     * - Writes final predictor & clamped step_index back into *state
     */
    if (!in_bytes || !state || !out_pcm || state->sample_count <= 0) {
        return 0u;
    }
    size_t count = (size_t)state->sample_count;
    if (count > 0x2B11u) {
        count = 0x2B11u;
    }
    if (count > out_capacity) {
        count = out_capacity;
    }
    size_t skip = (size_t)state->step_index;
    if (skip > in_size) {
        return 0u;
    }
    const uint8_t *src = in_bytes + skip;
    size_t avail_bytes = in_size - skip;
    if ((count + 1u) / 2u > avail_bytes) {
        count = avail_bytes * 2u;
    }

    int32_t predictor = (int32_t)state->predictor;
    int32_t step_idx = 1;
    int32_t step = g_dsf_ima_step_table[1]; /* 8 */
    bool low_nibble = false;
    uint8_t cur_byte = 0u;

    for (size_t i = 0u; i < count; ++i) {
        uint32_t code;
        if (!low_nibble) {
            cur_byte = *src++;
            code = (uint32_t)(cur_byte >> 4) & 0xFu;
        } else {
            code = (uint32_t)cur_byte & 0xFu;
        }
        low_nibble = !low_nibble;

        step_idx += g_dsf_ima_index_table[code];
        if (step_idx < 0) {
            step_idx = 0;
        } else if (step_idx > 88) {
            step_idx = 88;
        }

        int32_t diff = (((int32_t)(code & 7u) * step) >> 2) + (step >> 3);
        if ((code & 8u) != 0u) {
            diff = -diff;
        }
        predictor += diff;
        if (predictor > 32767) {
            predictor = 32767;
        } else if (predictor < -32768) {
            predictor = -32768;
        }
        step = g_dsf_ima_step_table[step_idx];
        out_pcm[i] = (int16_t)predictor;
    }

    if (count >= 12u) {
        for (int pass = 0; pass < 5; ++pass) {
            for (int j = 0; j < 10; ++j) {
                float a = (float)(int32_t)out_pcm[j];
                float b = (float)(int32_t)out_pcm[j + 2];
                out_pcm[j + 1] = (int16_t)(int32_t)((b - a) * 0.5f + a);
            }
        }
    }

    state->predictor = (int16_t)predictor;
    state->step_index = (uint8_t)step_idx;
    return count;
}
