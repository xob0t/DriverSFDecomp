#include "dsf_reconstructions.h"

#include <string.h>

static uint32_t read_u32_le(const uint8_t *p) {
    return ((uint32_t)p[0]) |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static uint32_t bswap32(uint32_t v) {
    return ((v & 0x000000FFu) << 24) |
           ((v & 0x0000FF00u) << 8)  |
           ((v & 0x00FF0000u) >> 8)  |
           ((v & 0xFF000000u) >> 24);
}

static uint32_t read_u32_endian(const uint8_t *p, bool is_be) {
    uint32_t v = read_u32_le(p);
    return is_be ? bswap32(v) : v;
}

static float u32_bits_to_f32(uint32_t bits) {
    float f = 0.0f;
    memcpy(&f, &bits, sizeof(f));
    return f;
}

/* 0x00747000: ReplayStream header initialization */
void dsf_replay_header_init(dsf_ReplayHeaderPage *hdr) {
    if (!hdr) {
        return;
    }
    memset(hdr, 0, sizeof(*hdr));
    hdr->endian_flag = 0u; /* Little-endian PC */
    hdr->valid_stream_end_offset = DSF_REPLAY_HEADER_PAGE_SIZE;
    hdr->format_version = DSF_REPLAY_STREAM_VERSION;
    hdr->seek_point_count = 0u;
    for (size_t i = 0; i < 4; ++i) {
        hdr->meta_floats[i] = -1.0f;
    }
}

/* 0x00747000 + 0x007393E0: Parse and validate 0x8000-byte replay header page */
dsf_ReplayStatus dsf_replay_header_parse(
    const uint8_t *raw_page,
    size_t raw_len,
    bool for_playback,
    dsf_ReplayHeaderPage *out_hdr,
    bool *out_was_big_endian
) {
    if (!raw_page || !out_hdr) {
        return DSF_REPLAY_ERR_NULL;
    }
    if (raw_len < DSF_REPLAY_HEADER_PAGE_SIZE) {
        return DSF_REPLAY_ERR_TRUNCATED;
    }

    uint32_t endian_raw = read_u32_le(raw_page + 0x0000);
    bool is_be = (endian_raw != 0u);
    if (out_was_big_endian) {
        *out_was_big_endian = is_be;
    }

    memset(out_hdr, 0, sizeof(*out_hdr));
    out_hdr->endian_flag = is_be ? bswap32(endian_raw) : endian_raw;
    out_hdr->valid_stream_end_offset = read_u32_endian(raw_page + 0x0004, is_be);
    out_hdr->format_version = read_u32_endian(raw_page + 0x0008, is_be);
    out_hdr->seek_point_count = read_u32_endian(raw_page + 0x000C, is_be);

    for (size_t i = 0; i < 4; ++i) {
        uint32_t bits = read_u32_endian(raw_page + 0x0010 + i * 4u, is_be);
        out_hdr->meta_floats[i] = u32_bits_to_f32(bits);
    }
    for (size_t i = 0; i < DSF_REPLAY_MAX_SEEK_POINTS; ++i) {
        size_t base = 0x0020u + i * 8u;
        uint32_t t_bits = read_u32_endian(raw_page + base, is_be);
        out_hdr->seek_points[i].time_key = u32_bits_to_f32(t_bits);
        out_hdr->seek_points[i].stream_offset = read_u32_endian(raw_page + base + 4u, is_be);
    }
    memcpy(out_hdr->metadata_payload, raw_page + 0x0220, sizeof(out_hdr->metadata_payload));

    if (out_hdr->format_version != DSF_REPLAY_STREAM_VERSION) {
        return DSF_REPLAY_ERR_BAD_VERSION;
    }
    if (out_hdr->seek_point_count > DSF_REPLAY_MAX_SEEK_POINTS) {
        return DSF_REPLAY_ERR_TOO_MANY_SEEKS;
    }
    if (out_hdr->valid_stream_end_offset < DSF_REPLAY_HEADER_PAGE_SIZE) {
        return DSF_REPLAY_ERR_BAD_END_OFFSET;
    }
    if (for_playback && out_hdr->seek_point_count == 0u) {
        return DSF_REPLAY_ERR_NO_SEEK_POINTS;
    }
    return DSF_REPLAY_OK;
}

int32_t dsf_replay_find_seek_point(const dsf_ReplayHeaderPage *hdr, float target_time) {
    if (!hdr || hdr->seek_point_count == 0u) {
        return -1;
    }
    uint32_t count = hdr->seek_point_count;
    if (count > DSF_REPLAY_MAX_SEEK_POINTS) {
        count = DSF_REPLAY_MAX_SEEK_POINTS;
    }
    int32_t best = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (hdr->seek_points[i].time_key <= target_time) {
            best = (int32_t)i;
        } else {
            break;
        }
    }
    return best;
}

/* 0x0073F2D0 / 0x0073F600: 8-byte ZLib block header (Audit A2-012: PC 1.04 always reads LE) */
dsf_ReplayStatus dsf_replay_block_header_read(
    const uint8_t *buf,
    size_t remaining,
    bool is_big_endian,
    dsf_ReplayBlockHeader *out_blk
) {
    (void)is_big_endian; /* PC 1.04 0x0073F2D0/0x0073F600 ignore is_big_endian and always read LE */
    if (!buf || !out_blk) {
        return DSF_REPLAY_ERR_NULL;
    }
    if (remaining < sizeof(dsf_ReplayBlockHeader)) {
        return DSF_REPLAY_ERR_TRUNCATED;
    }
    out_blk->block_size = read_u32_le(buf + 0);
    out_blk->uncompressed_size = read_u32_le(buf + 4);
    if (out_blk->block_size < sizeof(dsf_ReplayBlockHeader) || out_blk->block_size > remaining) {
        return DSF_REPLAY_ERR_BAD_BLOCK;
    }
    if (out_blk->uncompressed_size == 0u) {
        return DSF_REPLAY_ERR_BAD_BLOCK;
    }
    return DSF_REPLAY_OK;
}

/* 0x007467D0: ReplayStream_WriteEvent (16-byte envelope + payload) */
size_t dsf_replay_event_write(
    uint8_t *dst,
    size_t dst_cap,
    uint16_t client_id,
    bool is_keyframe,
    float timestamp,
    const uint8_t *payload,
    uint32_t payload_size
) {
    if (!dst || (payload_size > 0u && !payload)) {
        return 0u;
    }
    size_t total = sizeof(dsf_ReplayEventEnvelope) + (size_t)payload_size;
    if (total < sizeof(dsf_ReplayEventEnvelope) || total > dst_cap) {
        return 0u;
    }

    dsf_ReplayEventEnvelope env;
    env.client_id = client_id;
    env.flags = is_keyframe ? 1u : 0u;
    env.timestamp = timestamp;
    env.payload_size = payload_size;
    env.reserved = 0u;

    memcpy(dst, &env, sizeof(env));
    if (payload_size > 0u) {
        memcpy(dst + sizeof(env), payload, payload_size);
    }
    return total;
}

size_t dsf_replay_event_read(
    const uint8_t *src,
    size_t src_len,
    dsf_ReplayEventEnvelope *out_env,
    const uint8_t **out_payload
) {
    if (!src || !out_env) {
        return 0u;
    }
    if (src_len < sizeof(dsf_ReplayEventEnvelope)) {
        return 0u;
    }
    memcpy(out_env, src, sizeof(*out_env));
    size_t total = sizeof(dsf_ReplayEventEnvelope) + (size_t)out_env->payload_size;
    if (total < sizeof(dsf_ReplayEventEnvelope) || total > src_len) {
        return 0u;
    }
    if (out_payload) {
        *out_payload = (out_env->payload_size > 0u) ? (src + sizeof(dsf_ReplayEventEnvelope)) : NULL;
    }
    return total;
}

/* 0x00755140: ReplayVehicleEventClient_ApplyEvent opcode metadata table */
typedef struct dsf_VehicleOpcodeMeta {
    const char *name;
    uint32_t    min_payload;
    bool        gated;
    bool        valid;
} dsf_VehicleOpcodeMeta;

static const dsf_VehicleOpcodeMeta kVehicleOpcodes[0x1D] = {
    /* 0x00 */ { "VehicleSpawn",                    0x03Eu, false, true  },
    /* 0x01 */ { "VehicleDestroy",                  0x008u, false, true  },
    /* 0x02 */ { "VehicleSetTrail",                 0x025u, true,  true  },
    /* 0x03 */ { "VehicleClearTrail",               0x00Cu, true,  true  },
    /* 0x04 */ { "VehicleClearAllTrails",           0x008u, true,  true  },
    /* 0x05 */ { "VehicleSetTrailColour",           0x01Cu, true,  true  }, /* Audit A2-004 + Band 4C */
    /* 0x06 */ { NULL,                              0x000u, false, false }, /* explicitly absent */
    /* 0x07 */ { "VehicleApplyDamageAtPoint",       0x018u, false, true  },
    /* 0x08 */ { "VehicleResetDamage",              0x008u, false, true  },
    /* 0x09 */ { "VehicleSetPanelDetachState",      0x015u, false, true  }, /* Band 4C: 0x008D5580 */
    /* 0x0A */ { "VehicleSetIsGhost",               0x009u, false, true  },
    /* 0x0B */ { "VehicleZapFlash",                 0x020u, false, true  }, /* Audit C4-05: 0x00757AE0 "ttvssss" = 0x20B */
    /* 0x0C */ { "VehicleSetBurntOut",              0x009u, false, true  },
    /* 0x0D */ { "VehicleSetDirtValue",             0x00Cu, false, true  }, /* float32 dirt_value */
    /* 0x0E */ { "VehicleSetFlashColour",           0x01Cu, false, true  },
    /* 0x0F */ { "VehicleSetRenderVisibilityFlags", 0x00Cu, false, true  },
    /* 0x10 */ { "VehicleSoftnessOverride",         0x010u, false, true  },
    /* 0x11 */ { "VehicleCollisionEvent",           0x33Du, false, true  },
    /* 0x12 */ { "VehicleDeformationAndDetachables",0x0A8u, false, true  },
    /* 0x13 */ { "VehicleModelSwap",                0x00Cu, false, true  },
    /* 0x14 */ { "VehicleSetSiren",                 0x009u, false, true  },
    /* 0x15 */ { "VehicleSetAnimatedPanelFlag",     0x009u, false, true  }, /* Band 4C: 0x008D2740 */
    /* 0x16 */ { "VehicleSetOccupantModel",         0x00Fu, false, true  },
    /* 0x17 */ { "VehicleRestoreSavedOccupant",     0x00Cu, false, true  },
    /* 0x18 */ { "VehicleUpgradeOccupants",         0x008u, false, true  },
    /* 0x19 */ { "VehicleDowngradeOccupants",       0x009u, false, true  }, /* Band 4C fix: 0x008D54D0 */
    /* 0x1A */ { "VehicleSpoolOccupants",           0x008u, false, true  },
    /* 0x1B */ { "VehicleUnspoolOccupants",         0x008u, false, true  },
    /* 0x1C */ { "VehicleSetGunTarget",             0x01Cu, false, true  }  /* Band 2C fix: 0x008D41E0 */
};

bool dsf_replay_vehicle_opcode_is_valid(uint32_t opcode) {
    return opcode < 0x1Du && kVehicleOpcodes[opcode].valid;
}

const char *dsf_replay_vehicle_opcode_name(uint32_t opcode) {
    if (!dsf_replay_vehicle_opcode_is_valid(opcode)) {
        return NULL;
    }
    return kVehicleOpcodes[opcode].name;
}

uint32_t dsf_replay_vehicle_opcode_min_payload(uint32_t opcode) {
    if (!dsf_replay_vehicle_opcode_is_valid(opcode)) {
        return 0u;
    }
    return kVehicleOpcodes[opcode].min_payload;
}

bool dsf_replay_vehicle_opcode_is_gated(uint32_t opcode) {
    if (!dsf_replay_vehicle_opcode_is_valid(opcode)) {
        return false;
    }
    return kVehicleOpcodes[opcode].gated;
}

const char *dsf_replay_client_name(uint16_t client_id) {
    static const char *const kClients[12] = {
        "GameStateClient",
        "VehicleEventClient",
        "PlayerClient",
        "SpoolCentreClient",
        "PropEventClient",
        "TrafficSpoolerClient",
        "MoodEventClient",
        "FreeCameraClient",
        "PedestrianClient",
        "SFXClient",
        "MultiplayerClient",
        "SyncMarker"
    };
    return (client_id < 12u) ? kClients[client_id] : NULL;
}

float dsf_replay_speed_preset_multiplier(uint8_t preset) {
    static const float kSpeeds[6] = { 1.0f, 4.0f, 2.0f, 0.5f, 0.25f, 0.1f };
    return (preset < 6u) ? kSpeeds[preset] : 1.0f;
}

bool dsf_replay_vehicle_sample_is_teleport_cut(const dsf_ReplayVehicleSample *sample) {
    if (!sample) {
        return false;
    }
    return (sample->gear_and_flags & 0x20u) != 0u;
}
