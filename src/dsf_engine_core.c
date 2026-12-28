#include "dsf_reconstructions.h"

#include <math.h>
#include <string.h>

/* =========================================================================
 * Campaign D Wave D2/D3 Deterministic Engine Core Reconstructions:
 *   - ByteSwap_StructByFormat (0x00859640, TU-25)
 *   - CollisionDamageCurve / Inverse (0x0089E9B0 / 0x0089EA40, TU-26)
 *   - framework.random LFG(17, 5, +) PRNG (0x00866260, TU-26)
 * ========================================================================= */

static void swap16_at(uint8_t *p) {
    uint8_t t = p[0];
    p[0] = p[1];
    p[1] = t;
}

static void swap32_at(uint8_t *p) {
    uint8_t t0 = p[0], t1 = p[1];
    p[0] = p[3]; p[1] = p[2]; p[2] = t1; p[3] = t0;
}

static void swap64_at(uint8_t *p) {
    for (int i = 0; i < 4; ++i) {
        uint8_t t = p[i];
        p[i] = p[7 - i];
        p[7 - i] = t;
    }
}

/* Mirrors ByteSwap_StructByFormat (0x00859640, TU-25):
 * Format chars: 'b'=skip 1B, 'c'=skip 4B, 's'=swap 2B, 't'=swap 4B,
 *               'd'=swap 8B, 'v'=swap 4x4B (16B), 'm'=swap 16x4B (64B).
 * Audit E0 D4-01 fix: pre-validates total byte span without integer overflow
 * BEFORE mutating `buf`, so truncated calls return 0u cleanly without partial corruption. */
size_t dsf_byteswap_struct_by_format(uint8_t *buf, size_t buf_len, const char *fmt, uint32_t count) {
    if (!buf || !fmt || count == 0u) {
        return 0u;
    }
    size_t elem_stride = 0u;
    for (const char *p = fmt; *p != '\0'; ++p) {
        size_t step = 0u;
        switch (*p) {
            case 'b': step = 1u;  break;
            case 's': step = 2u;  break;
            case 'c':
            case 't': step = 4u;  break;
            case 'd': step = 8u;  break;
            case 'v': step = 16u; break;
            case 'm': step = 64u; break;
            default:  step = 0u;  break;
        }
        if (step > buf_len - elem_stride) {
            return 0u;
        }
        elem_stride += step;
    }
    if (elem_stride > 0u && (size_t)count > buf_len / elem_stride) {
        return 0u;
    }

    size_t pos = 0u;
    for (uint32_t elem = 0u; elem < count; ++elem) {
        for (const char *p = fmt; *p != '\0'; ++p) {
            switch (*p) {
                case 'b': pos += 1u; break;
                case 'c': pos += 4u; break;
                case 's': swap16_at(buf + pos); pos += 2u; break;
                case 't': swap32_at(buf + pos); pos += 4u; break;
                case 'd': swap64_at(buf + pos); pos += 8u; break;
                case 'v':
                    for (size_t i = 0u; i < 4u; ++i) swap32_at(buf + pos + i * 4u);
                    pos += 16u;
                    break;
                case 'm':
                    for (size_t i = 0u; i < 16u; ++i) swap32_at(buf + pos + i * 4u);
                    pos += 64u;
                    break;
                default:
                    break;
            }
        }
    }
    return pos;
}

/* Mirrors VehicleCollisionConfigMgr_SpeedToDamage (0x0089E9B0, TU-26; Audit E0 D4-02/D4-03):
 * Converts impact speed (m/s) via 0.074568f (~1 / 13.410578 m/s = 30 MPH knee)
 * into linear (<= knee) or quadratic (> knee) normalized damage scaled by damage_scale. */
float dsf_collision_damage_curve(float speed_mps, float min_speed_mps, float knee_scaled, float damage_scale) {
    if (speed_mps < min_speed_mps) {
        return 0.0f;
    }
    float x = speed_mps * 0.074568f;
    if (knee_scaled > 0.0f && knee_scaled < x) {
        x = (x / knee_scaled) * x;
    }
    return damage_scale * x;
}

/* Mirrors VehicleCollisionConfigMgr_DamageToSpeed (0x0089EA40, TU-26; Audit E0 D4-02/D4-03) */
float dsf_collision_damage_inverse(float damage, float knee_scaled, float damage_scale) {
    if (damage_scale == 0.0f) {
        return 0.0f;
    }
    float x = damage / damage_scale;
    if (knee_scaled > 0.0f && knee_scaled < x) {
        return sqrtf(knee_scaled * x) * 13.410578f;
    }
    return x * 13.410578f;
}

/* Mirrors framework_random (0x00866260, TU-26; Audit E0 D4-04: bounds-checks signed index in [0, 16]) */
uint32_t dsf_lfg17_next_u32(dsf_c11_Lfg17State *rng) {
    if (!rng || rng->index < 0 || rng->index >= 17) {
        return 0u;
    }
    int32_t idx = (rng->index == 0) ? 16 : (rng->index - 1);
    rng->index = idx;
    uint32_t tap = (uint32_t)((idx + 5) % 17);
    rng->state[idx] = rng->state[idx] + rng->state[tap];
    return rng->state[idx];
}
