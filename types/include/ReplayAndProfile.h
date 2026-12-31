#ifndef DSF_RE_REPLAY_AND_PROFILE_H
#define DSF_RE_REPLAY_AND_PROFILE_H

/*
 * Complete typed layouts for Replay::System (Engine+0x22C, version 0x25 / 37,
 * 0x8000-byte header page, ZLib level-7 block framing, 16-byte event envelope,
 * 28 active vehicle opcodes across 0x00..0x1C) and ProfileManager (Engine+0x36C, exact 0x4CF8-byte blob
 * with 10 sentinel magic DWORDs 0x278A106F and 9 bracketed sections).
 *
 * Verified statically via Phase 3 P4 + Wave 2c P4 decompilations.
 */

#include "dsf_types.h"

#define DSF_REPLAY_STREAM_VERSION    0x25u      /* 37 */
#define DSF_REPLAY_HEADER_PAGE_SIZE  0x8000u    /* 32 KiB uncompressed header page */
#define DSF_REPLAY_MAX_SEEK_POINTS   64u
#define DSF_REPLAY_SAVE_BUFFER_SIZE  0x280000u  /* 2.5 MiB */

#define DSF_PROFILE_BLOB_SIZE        0x4CF8u    /* 19,704 bytes */
#define DSF_PROFILE_SENTINEL_MAGIC   0x278A106Fu /* Checked at 10 exact offsets by 0x00503B50 */
#define DSF_PROFILE_VERSION          1u

typedef enum dsf_ReplayMode {
    DSF_REPLAY_IDLE      = 0,
    DSF_REPLAY_RECORDING = 1,
    DSF_REPLAY_PLAYBACK  = 2,
    DSF_REPLAY_SAVING    = 3
} dsf_ReplayMode;

/* Audit C4-06: 0 vs 1 both use 0x280000B RAM and differ in ZLib compression */
typedef enum dsf_ReplayStorage {
    DSF_REPLAY_STORAGE_RAM_UNCOMPRESSED = 0,
    DSF_REPLAY_STORAGE_RAM_COMPRESSED   = 1,
    DSF_REPLAY_STORAGE_LIVE_DNG         = 2,
    DSF_REPLAY_STORAGE_CUSTOM_RAM       = 3,
    DSF_REPLAY_STORAGE_SAVED_FILE       = 4
} dsf_ReplayStorage;

/* All 11 embedded Replay event client IDs + sync marker 0x0B (Band 4C + Audit C4-10) */
typedef enum dsf_ReplayClientId {
    DSF_RCLIENT_GAME_STATE      = 0,  /* 5.0s / 4825B world keyframe */
    DSF_RCLIENT_VEHICLE         = 1,  /* 10 Hz 44B kinematics + 28 opcodes */
    DSF_RCLIENT_PLAYER          = 2,  /* 20 Hz 0x30B camera + Zap */
    DSF_RCLIENT_SPOOL_CENTRE    = 3,  /* 4 Hz */
    DSF_RCLIENT_PROP            = 4,  /* 12 prop opcodes (0x00..0x0B) */
    DSF_RCLIENT_TRAFFIC_SPOOLER = 5,
    DSF_RCLIENT_MOOD            = 6,  /* ops 0..4 */
    DSF_RCLIENT_FREE_CAMERA     = 7,  /* 20 Hz CameraType 8 */
    DSF_RCLIENT_PEDESTRIAN      = 8,  /* ops 0..4 */
    DSF_RCLIENT_SFX             = 9,  /* ops 0..9 (BlastCloud, fadeto, Sound.Replace) */
    DSF_RCLIENT_MULTIPLAYER     = 10, /* ops 0..3 */
    DSF_RCLIENT_SYNC_MARKER     = 11  /* 0x0B sync marker (0x00738EB0/0x007399E0/0x0073A760) */
} dsf_ReplayClientId;

/* Complete 28 active vehicle opcodes (0x00..0x1C minus absent 0x06) — 100% closed in Band 4C! */
typedef enum dsf_ReplayVehicleOpcode {
    DSF_RVO_VEHICLE_SPAWN          = 0x00,
    DSF_RVO_VEHICLE_DESTROY        = 0x01,
    DSF_RVO_SET_TRAIL              = 0x02, /* gated by this+0x35: GameVehicle_SetTrail (0x008D5A90) */
    DSF_RVO_CLEAR_TRAIL            = 0x03, /* gated by this+0x35: GameVehicle_ClearTrail */
    DSF_RVO_CLEAR_ALL_TRAILS       = 0x04, /* gated by this+0x35: GameVehicle_ClearAllTrails */
    DSF_RVO_SET_TRAIL_COLOUR       = 0x05, /* gated by this+0x35: GameVehicle_SetTrailColour (0x008CF000) */
    /* 0x06 explicitly absent -> default error log */
    DSF_RVO_APPLY_DAMAGE_AT_POINT  = 0x07,
    DSF_RVO_RESET_DAMAGE           = 0x08,
    DSF_RVO_SET_PANEL_DETACH_STATE = 0x09, /* Band 4C: 5-arg 0x008D5580 per-panel open/detach */
    DSF_RVO_SET_IS_GHOST           = 0x0A, /* GameVehicle_SetVehicleIsGhost */
    DSF_RVO_ZAP_FLASH              = 0x0B, /* Band 4C: GameVehicle_ZapFlash (0x008D75C0) */
    DSF_RVO_SET_BURNT_OUT          = 0x0C, /* GameVehicle_SetBurntOut */
    DSF_RVO_SET_DIRT_VALUE         = 0x0D, /* float32 dirt_value (0x008D2830) */
    DSF_RVO_SET_FLASH_COLOUR       = 0x0E, /* SetFlashColour / ResetFlashColour */
    DSF_RVO_SET_RENDER_VIS_FLAGS   = 0x0F, /* SetRenderVisibilityFlags */
    DSF_RVO_SOFTNESS_OVERRIDE      = 0x10,
    DSF_RVO_COLLISION_EVENT        = 0x11,
    DSF_RVO_DEFORM_AND_PANELS      = 0x12,
    DSF_RVO_MODEL_SWAP             = 0x13, /* Note: omitted in PC 1.04 BE->LE swap 0x00755E50! */
    DSF_RVO_SET_SIREN              = 0x14, /* GameVehicle_SetSiren */
    DSF_RVO_SET_ANIMATED_PANEL     = 0x15, /* Band 4C: bool GameVehicle+0x5E9 (0x008D2740) */
    DSF_RVO_SET_OCCUPANT_MODEL     = 0x16, /* GameVehicle_SetOccupantModel */
    DSF_RVO_RESTORE_SAVED_OCCUPANT = 0x17, /* GameVehicle_RestoreSavedOccupantModel */
    DSF_RVO_UPGRADE_OCCUPANTS      = 0x18, /* GameVehicle_UpgradeOccupants */
    DSF_RVO_DOWNGRADE_OCCUPANTS    = 0x19, /* Band 4C fix: GameVehicle_DowngradeOccupants (0x008D54D0) */
    DSF_RVO_SPOOL_OCCUPANTS        = 0x1A, /* GameVehicle_SpoolOccupants */
    DSF_RVO_UNSPOOL_OCCUPANTS      = 0x1B, /* GameVehicle_UnspoolOccupants */
    DSF_RVO_SET_GUN_TARGET         = 0x1C  /* GameVehicle_SetGunTarget (0x008D41E0) */
} dsf_ReplayVehicleOpcode;

typedef struct dsf_ReplaySeekPoint {
    float    time_key;      /* +0x00 */
    uint32_t stream_offset; /* +0x04 */
} dsf_ReplaySeekPoint;

/* Exact 0x8000-byte on-disk header page (embedded at ReplayStream+0x0008) */
typedef struct dsf_ReplayHeaderPage {
    uint32_t            endian_flag;             /* +0x0000 0=LE PC, non-zero=BE swap */
    uint32_t            valid_stream_end_offset; /* +0x0004 logical byte end incl. header */
    uint32_t            format_version;          /* +0x0008 must equal 0x25 (37) */
    uint32_t            seek_point_count;        /* +0x000C must be >0 for playback */
    float               meta_floats[4];          /* +0x0010..0x001F default -1.0f */
    dsf_ReplaySeekPoint seek_points[DSF_REPLAY_MAX_SEEK_POINTS]; /* +0x0020..0x021F */
    uint8_t             metadata_payload[0x7DE0];/* +0x0220..0x7FFF */
} dsf_ReplayHeaderPage;

/* 8-byte ZLib compressed block header starting at file+0x8000 (0x0073F4C0 / 0x0073F600) */
typedef struct dsf_ReplayBlockHeader {
    uint32_t block_size;        /* +0x00 total bytes incl. this 8-byte header */
    uint32_t uncompressed_size; /* +0x04 inflated byte size */
} dsf_ReplayBlockHeader;

/* Exact 16-byte Replay event record envelope (0x007467D0 / 0x00746400; Audit C4-07) */
typedef struct dsf_ReplayEventEnvelope {
    uint16_t client_id;    /* +0x00 dsf_ReplayClientId (0..11) */
    uint16_t flags;        /* +0x02 0=continuous client sample, 1=discrete event/keyframe/sync */
    float    timestamp;    /* +0x04 seconds */
    uint32_t payload_size; /* +0x08 bytes immediately following this 16-byte header */
    ptr32_t  next;         /* +0x0C 0 on disk; repurposed in-RAM as next-envelope link during playback */
} dsf_ReplayEventEnvelope;

/* Exact 44-byte Replay vehicle kinematic sample ("tttttttttssbbbb", Band 4B 0x00749A70/0x00749DD0) */
typedef struct dsf_ReplayVehicleSample {
    float    quat[4];           /* +0x00 orientation quaternion */
    float    pos[3];            /* +0x10 world position */
    uint32_t replay_vehicle_id; /* +0x1C */
    float    timestamp;         /* +0x20 */
    int16_t  engine_rpm;        /* +0x24 */
    int16_t  steering_q15;      /* +0x26 */
    uint8_t  throttle;          /* +0x28 */
    uint8_t  brake;             /* +0x29 */
    uint8_t  light_mask;        /* +0x2A 5-bit light mask (0x00E2A61C) */
    uint8_t  gear_and_flags;    /* +0x2B bit 5 (0x20) = teleport-cut flag */
} dsf_ReplayVehicleSample;

/* Exact 40-byte Director custom camera shot in ReplayHeaderPage.metadata_payload
 * Audit D0 C4-01 fix (0x0073D520 / 0x0073EE10 / 0x0073D880 "tttvt ssbbbb"): */
typedef struct dsf_ReplaySerializedShot {
    float    pos[3];           /* +0x00..+0x0B world position */
    float    rot_quat[4];      /* +0x0C..+0x1B orientation (all-zero => look_at_player=1) */
    float    fov;              /* +0x1C */
    uint16_t start_time_50hz;  /* +0x20 ticks * 0.02f + base_time */
    uint16_t duration_50hz;    /* +0x22 ticks * 0.02f */
    uint8_t  camera_mode;      /* +0x24 */
    uint8_t  speed_preset;     /* +0x25 */
    uint8_t  option_flag_35;   /* +0x26 */
    uint8_t  pad;              /* +0x27 */
} dsf_ReplaySerializedShot;

/* Exact 0x3408-byte Director Track metadata layout starting at file+0x0220 (Band 4A) */
typedef struct dsf_ReplayDirectorMetadata {
    uint32_t                 recorded_entry_count; /* +0x0000 (<= 2048) */
    uint32_t                 custom_shot_count;    /* +0x0004 (<= 128) */
    dsf_ReplaySerializedShot custom_shots[128];    /* +0x0008..+0x1407 (128 * 40 = 0x1400) */
    uint16_t                 timestamps_50hz[2048];/* +0x1408..+0x2407 (20 ms ticks) */
    uint8_t                  camera_modes[2048];   /* +0x2408..+0x2C07 (0..11) */
    uint8_t                  speed_presets[2048];  /* +0x2C08..+0x3407 (0=1x,1=4x,2=2x,3=0.5x,4=0.25x,5=0.1x) */
} dsf_ReplayDirectorMetadata;

typedef struct dsf_ReplayTrafficSpoolerTracker {
    uint8_t opaque[0x270]; /* +0x00..+0x26F (embedded ReplayTrafficSpoolerProxy) */
} dsf_ReplayTrafficSpoolerTracker;

/* Exact 0x8598-byte base ReplayStream layout (Band 4B: +0x855C ring_buf_size, +0x8560 ring_buf_base) */
typedef struct dsf_ReplayStream {
    ptr32_t              vftable;               /* +0x0000 (0x00E2A3B0 base) */
    int32_t              mode;                  /* +0x0004 0=READ, 1=WRITE */
    dsf_ReplayHeaderPage header_page;           /* +0x0008..+0x8007 (0x8000 B) */
    uint8_t              seek_tracker[0x414];   /* +0x8008..+0x841B */
    uint8_t              client_map[0x134];     /* +0x841C..+0x854F 13-bucket client queue map */
    uint8_t              _pad_8550[0x04];
    ptr32_t              event_key_head;        /* +0x8554 */
    ptr32_t              event_key_tail;        /* +0x8558 */
    uint32_t             ring_buf_size;         /* +0x855C Band 4B correction */
    ptr32_t              ring_buf_base;         /* +0x8560 Band 4B correction */
    ptr32_t              ring_flush_ptr;        /* +0x8564 */
    ptr32_t              ring_write_ptr;        /* +0x8568 */
    ptr32_t              ring_parse_ptr;        /* +0x856C */
    ptr32_t              on_seek_evicted_cb;    /* +0x8570 */
    ptr32_t              on_seek_evicted_ctx;   /* +0x8574 */
    ptr32_t              on_key_parsed_cb;      /* +0x8578 */
    ptr32_t              on_key_parsed_ctx;     /* +0x857C */
    uint32_t             stream_byte_pos;       /* +0x8580 init 0x8000 */
    uint32_t             pending_io_bytes;      /* +0x8584 */
    uint32_t             seek_skip_bytes;       /* +0x8588 */
    bool8_t              reached_end_of_stream; /* +0x858C */
    uint8_t              _pad_858D[0x03];
    ptr32_t              chunked_event_size_ptr;/* +0x8590 */
    bool8_t              is_big_endian;         /* +0x8594 */
    bool8_t              is_open;               /* +0x8595 */
    uint8_t              _pad_8596[0x02];
} dsf_ReplayStream;

typedef struct dsf_ReplaySystem {
    uint8_t  _pad_00000[0x12B68];
    uint8_t  multiplayer_state_slots[0x200]; /* +0x12B68..+0x12D67 */
    uint8_t  _pad_12D68[0x30B7C];
    dsf_ReplayTrafficSpoolerTracker traffic_spooler_tracker; /* +0x438E4..+0x43B53 */
    uint8_t  _pad_43B54[0xAA2C];
    ptr32_t  client_list_head;         /* +0x4E580 */
    uint8_t  _pad_4E584[0x04];
    int32_t  mode;                     /* +0x4E588 dsf_ReplayMode */
    ptr32_t  active_stream;            /* +0x4E58C ReplayStream* */
    int32_t  source_storage;           /* +0x4E590 dsf_ReplayStorage */
    char     custom_path[0x404];       /* +0x4E594 */
    uint32_t custom_path_len;          /* +0x4E998 */
    float    playback_speed;           /* +0x4E99C */
    float    playback_time;            /* +0x4E9A0 */
    ptr32_t  save_stream;              /* +0x4E9A4 */
    float    clip_start_time;          /* +0x4E9A8 Audit A2-013: float seek time_key (comiss 0x00738200) */
    uint32_t clip_start_offset;        /* +0x4E9AC */
    float    clip_end_time;            /* +0x4E9B0 Audit A2-013: float seek time_key */
    uint32_t clip_end_offset;          /* +0x4E9B4 */
    ptr32_t  save_buffer_ref;          /* +0x4E9B8 */
    int32_t  save_target_slot;         /* +0x4E9BC */
    uint32_t saved_stream_sizes[5];    /* +0x4E9C0..+0x4E9D3 */
    float    trim_delta_sec;           /* +0x4E9D4 */
    uint32_t state_4e9d8;              /* +0x4E9D8 */
    bool8_t  flag_4e9dc;               /* +0x4E9DC */
    bool8_t  is_file_destination;      /* +0x4E9DD */
    bool8_t  save_complete_flag;       /* +0x4E9DE */
    uint8_t  _pad_4E9DF;
    uint32_t pause_refcount;           /* +0x4E9E0 */
    float    pause_start_time;         /* +0x4E9E4 */
    float    record_time_origin;       /* +0x4E9E8 */
    bool8_t  skip_auto_film_director_ui; /* +0x4E9EC */
    uint8_t  _pad_4E9ED[0x03];
    uint32_t seek_settle_countdown;    /* +0x4E9F0 */
    int32_t  seek_state;               /* +0x4E9F4 */
    uint8_t  _pad_4E9F8[0x10];
    uint32_t trim_start_seek_idx;      /* +0x4EA08 */
    uint32_t trim_end_seek_idx;        /* +0x4EA0C */
    int32_t  film_director_cur_state;  /* +0x4EA10 Audit C4-02: FilmDirectorUI cur_state (0..17) */
    int32_t  film_director_next_state; /* +0x4EA14 Audit C4-02: FilmDirectorUI next_state (0..17) */
} dsf_ReplaySystem;

/* Band 6A + Audit D0 C6-01: 12-state async Save I/O FSM at ProfileManager+0x9BE0 (0x00505420 / 0x00505AF0) */
typedef enum dsf_ProfileIOState {
    DSF_PROF_IO_UNINITIALIZED = 0, /* 0x00505420 ctor default; 0x00505AF0 skips switch */
    DSF_PROF_IO_IDLE          = 3, /* 0x00503FF0..0x00504BA0 require state == 3 */
    DSF_PROF_IO_MAX           = 11
} dsf_ProfileIOState;

/* Band 6A: 10-byte DateTime in Section 7 (0x005073A0; defaults to Unix epoch 1970-01-01 Thu) */
typedef struct dsf_ProfileDateTime {
    uint16_t year;        /* +0x00 default 1970 (0x07B2) */
    uint8_t  month;       /* +0x02 default 1 */
    uint8_t  day;         /* +0x03 default 1 */
    uint8_t  day_of_week; /* +0x04 default 4 (Thursday) */
    uint8_t  hour;        /* +0x05 default 0 */
    uint8_t  minute;      /* +0x06 default 0 */
    uint8_t  second;      /* +0x07 default 0 */
    uint16_t millisecond; /* +0x08 default 0 */
} dsf_ProfileDateTime;

/* Progression ID/flag pair (8 bytes, -1 = empty slot) */
typedef struct dsf_ProfileIdFlagEntry {
    int32_t  id;
    uint32_t flags;
} dsf_ProfileIdFlagEntry;

/* Statistics challenge split-time entry (8 bytes, -1 = empty slot) */
typedef struct dsf_ProfileStatTimeEntry {
    int32_t stat_id;
    float   seconds;
} dsf_ProfileStatTimeEntry;

/* Section 3 per-player controller & rumble config (0x40 bytes, 0x00506C90) */
typedef struct dsf_ProfileControllerConfig {
    int32_t input_device_type; /* +0x00 0=KB/Mouse, 1=XInput, 2=DirectInput */
    bool8_t vibration_enabled; /* +0x04 */
    uint8_t _pad_05[0x3B];     /* +0x05..+0x3F (slot+0x3C = _pad_05[0x37] initialized to 1) */
} dsf_ProfileControllerConfig;

/* Exact 0x4CF8-byte (19,704 B) Profile save blob verified in 0x00503B50/0x00507500/0x00508760/0x0050A790 */
typedef struct dsf_ProfileBlob {
    uint32_t sentinel_0;             /* +0x0000 == 0x278A106F */
    uint32_t display_setting_0;      /* +0x0004 */
    uint32_t display_setting_1;      /* +0x0008 */
    uint32_t profile_option_flags;   /* +0x000C */
    uint32_t sentinel_1;             /* +0x0010 == 0x278A106F */
    int8_t   s1_audio_volumes[0x04]; /* +0x0014..0x0017 Audit A2-014: signed int8 volume % (default 0x46 = 70) */
    uint32_t sentinel_2;             /* +0x0018 == 0x278A106F */
    int8_t   brightness_level;       /* +0x001C default 0x46 (70%) */
    uint8_t  _pad_001D[0x03];        /* +0x001D..0x001F */
    uint32_t sentinel_3;             /* +0x0020 == 0x278A106F */
    dsf_ProfileControllerConfig controller_configs[2]; /* +0x0024..0x00A3 2 x 0x40B controller/rumble configs */
    uint32_t sentinel_4;             /* +0x00A4 == 0x278A106F */
    uint8_t  s4_prog_header[0x38];   /* +0x00A8..0x00DF */
    dsf_ProfileIdFlagEntry vehicles[304];     /* +0x00E0..0x0A5F */
    dsf_ProfileIdFlagEntry garages[10];       /* +0x0A60..0x0AAF */
    dsf_ProfileIdFlagEntry abilities[30];     /* +0x0AB0..0x0B9F (key = id*3 + level) */
    dsf_ProfileIdFlagEntry missions[180];     /* +0x0BA0..0x113F */
    dsf_ProfileIdFlagEntry dares[80];         /* +0x1140..0x13BF */
    dsf_ProfileIdFlagEntry challenges[100];   /* +0x13C0..0x16DF */
    dsf_ProfileIdFlagEntry collectables[130]; /* +0x16E0..0x1AEF */
    uint8_t  s4_prog_tail[0x10];     /* +0x1AF0..0x1AFF */
    uint32_t sentinel_5;             /* +0x1B00 == 0x278A106F */
    uint8_t  s5_stats_head[0xA80];   /* +0x1B04..0x2583 */
    uint32_t felony_stat_2584;       /* +0x2584 (mgr+0x2628) */
    uint32_t felony_pad_2588;        /* +0x2588 */
    uint32_t chases_escaped;         /* +0x258C (mgr+0x2630) */
    uint32_t chase_wrecks;           /* +0x2590 (mgr+0x2634) */
    uint8_t  s5_stats_mid0[0x08];    /* +0x2594..0x259B */
    uint32_t getaway_wrecks;         /* +0x259C (mgr+0x2640) */
    uint8_t  s5_stats_mid1[0x98C];   /* +0x25A0..0x2F2B */
    int32_t  completed_mission_ids[84]; /* +0x2F2C..0x307B (-1 terminated, 0x00509D60) */
    uint8_t  s5_stats_mid2[0x40];    /* +0x307C..0x30BB */
    dsf_ProfileStatTimeEntry challenge_times[500]; /* +0x30BC..0x405B (0x005096C0) */
    uint8_t  s5_stats_tail[0x708];   /* +0x405C..0x4763 */
    uint32_t sentinel_6;             /* +0x4764 == 0x278A106F */
    uint8_t  s6_data[0x404];         /* +0x4768..0x4B6B */
    uint32_t sentinel_7;             /* +0x4B6C == 0x278A106F */
    uint8_t  s7_data[0x130];         /* +0x4B70..0x4C9F */
    uint32_t sentinel_8;             /* +0x4CA0 == 0x278A106F */
    int32_t  sp_serious_collision_count; /* +0x4CA4 */
    int32_t  sp_boost_use_count;         /* +0x4CA8 */
    int32_t  sp_ram_use_count;           /* +0x4CAC */
    uint8_t  _pad_4CB0[0x14];            /* +0x4CB0..0x4CC3 */
    int32_t  sp_handbrake_use_count;     /* +0x4CC4 */
    uint8_t  _pad_4CC8[0x03];            /* +0x4CC8..0x4CCA */
    uint8_t  owned_vehicle_counter;      /* +0x4CCB (mgr+0x4D6F) */
    uint8_t  s8_tail[0x20];              /* +0x4CCC..0x4CEB */
    uint32_t sentinel_9;                 /* +0x4CEC == 0x278A106F */
    int32_t  profile_version;            /* +0x4CF0 == 1 (mgr+0x9A8C inside staging_blob; printed with %d) */
    float    trailer_float;          /* +0x4CF4 == 0.5f */
} dsf_ProfileBlob;

typedef struct dsf_ProfileManager {
    ptr32_t         vftable;                 /* +0x0000 */
    uint8_t         _pad_0004[0x48];         /* +0x0004..+0x004B FixedString68 profile name */
    int32_t         active_profile_index;    /* +0x004C */
    uint8_t         _pad_0050[0x50];         /* +0x0050..+0x009F STL dirs & list */
    bool8_t         is_ready;                /* +0x00A0 */
    bool8_t         profile_list_enumerated; /* +0x00A1 */
    uint8_t         _pad_00A2[0x02];
    dsf_ProfileBlob active_blob;             /* +0x00A4..0x4D9B */
    dsf_ProfileBlob staging_blob;            /* +0x4D9C..0x9A93 (version at +0x9A8C!) */
    uint8_t         _pad_9A94[0x04];
    int64_t         saving_icon_start_qpc;    /* +0x9A98 */
    wchar_t         save_title_wide[32];      /* +0x9AA0..+0x9ADF */
    wchar_t         save_subtitle_wide[32];   /* +0x9AE0..+0x9B1F */
    wchar_t         save_description_wide[96];/* +0x9B20..+0x9BDF */
    int32_t         io_state;                 /* +0x9BE0 dsf_ProfileIOState */
    int32_t         io_status;               /* +0x9BE4 */
    uint32_t        last_secondary_op_result;/* +0x9BE8 */
    bool8_t         has_save_device;         /* +0x9BEC */
    bool8_t         saving_icon_visible;     /* +0x9BED */
    bool8_t         is_loaded_from_disk;     /* +0x9BEE */
    bool8_t         io_disabled_or_readonly; /* +0x9BEF */
    bool8_t         pending_flag;            /* +0x9BF0 */
    uint8_t         _pad_9BF1[0x07];
} dsf_ProfileManager;

#define DSF_PROFILE_MGR_OFF_VERSION         0x9A8Cu
#define DSF_PROFILE_MGR_OFF_LOADED_DISK     0x9BEEu
#define DSF_PROFILE_MGR_OFF_PENDING_FLAG    0x9BF0u

DSF_STATIC_ASSERT(sizeof(dsf_ReplaySeekPoint) == 8, "dsf_ReplaySeekPoint size");
DSF_STATIC_ASSERT(sizeof(dsf_ReplayHeaderPage) == 0x8000, "dsf_ReplayHeaderPage size must be 0x8000");
DSF_STATIC_ASSERT(sizeof(dsf_ReplayBlockHeader) == 8, "dsf_ReplayBlockHeader size");
DSF_STATIC_ASSERT(sizeof(dsf_ReplayEventEnvelope) == 16, "dsf_ReplayEventEnvelope size must be 16");
DSF_STATIC_ASSERT(sizeof(dsf_ReplayVehicleSample) == 44, "dsf_ReplayVehicleSample size must be 44");
DSF_STATIC_ASSERT(sizeof(dsf_ReplaySerializedShot) == 40, "dsf_ReplaySerializedShot size must be 40");
DSF_STATIC_ASSERT(offsetof(dsf_ReplaySerializedShot, fov) == 0x1C, "ReplaySerializedShot::fov @ +0x1C (C4-01)");
DSF_STATIC_ASSERT(offsetof(dsf_ReplaySerializedShot, start_time_50hz) == 0x20, "ReplaySerializedShot::start_time_50hz");
DSF_STATIC_ASSERT(offsetof(dsf_ReplaySerializedShot, camera_mode) == 0x24, "ReplaySerializedShot::camera_mode");
DSF_STATIC_ASSERT(sizeof(dsf_ReplayDirectorMetadata) == 0x3408, "dsf_ReplayDirectorMetadata size must be 0x3408");
DSF_STATIC_ASSERT(sizeof(dsf_ReplayTrafficSpoolerTracker) == 0x270, "dsf_ReplayTrafficSpoolerTracker size");
DSF_STATIC_ASSERT(sizeof(dsf_ReplayStream) == 0x8598, "dsf_ReplayStream size must be 0x8598");
DSF_STATIC_ASSERT(offsetof(dsf_ReplayStream, ring_buf_size) == 0x855C, "ReplayStream::ring_buf_size");
DSF_STATIC_ASSERT(offsetof(dsf_ReplayStream, ring_buf_base) == 0x8560, "ReplayStream::ring_buf_base");
DSF_STATIC_ASSERT(offsetof(dsf_ReplayStream, is_big_endian) == 0x8594, "ReplayStream::is_big_endian");
DSF_STATIC_ASSERT(offsetof(dsf_ReplaySystem, mode) == 0x4E588, "ReplaySystem::mode");
DSF_STATIC_ASSERT(offsetof(dsf_ReplaySystem, pause_refcount) == 0x4E9E0, "ReplaySystem::pause_refcount");
DSF_STATIC_ASSERT(sizeof(dsf_ProfileDateTime) == 10, "dsf_ProfileDateTime size must be 10");
DSF_STATIC_ASSERT(sizeof(dsf_ProfileIdFlagEntry) == 8, "dsf_ProfileIdFlagEntry size");
DSF_STATIC_ASSERT(sizeof(dsf_ProfileStatTimeEntry) == 8, "dsf_ProfileStatTimeEntry size");
DSF_STATIC_ASSERT(sizeof(dsf_ProfileControllerConfig) == 0x40, "dsf_ProfileControllerConfig size");
DSF_STATIC_ASSERT(sizeof(dsf_ProfileBlob) == 0x4CF8, "dsf_ProfileBlob size must be 0x4CF8");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, sentinel_0) == 0x0000, "sentinel_0");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, sentinel_1) == 0x0010, "sentinel_1");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, sentinel_2) == 0x0018, "sentinel_2");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, sentinel_3) == 0x0020, "sentinel_3");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, sentinel_4) == 0x00A4, "sentinel_4");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, vehicles) == 0x00E0, "vehicles");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, garages) == 0x0A60, "garages");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, abilities) == 0x0AB0, "abilities");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, missions) == 0x0BA0, "missions");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, dares) == 0x1140, "dares");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, challenges) == 0x13C0, "challenges");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, collectables) == 0x16E0, "collectables");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, sentinel_5) == 0x1B00, "sentinel_5");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, completed_mission_ids) == 0x2F2C, "completed_mission_ids");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, challenge_times) == 0x30BC, "challenge_times");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, sentinel_6) == 0x4764, "sentinel_6");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, sentinel_7) == 0x4B6C, "sentinel_7");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, sentinel_8) == 0x4CA0, "sentinel_8");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, owned_vehicle_counter) == 0x4CCB, "owned_vehicle_counter");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, sentinel_9) == 0x4CEC, "sentinel_9");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileBlob, profile_version) == 0x4CF0, "profile_version");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileManager, staging_blob) + offsetof(dsf_ProfileBlob, profile_version) == 0x9A8C, "ProfileManager+0x9A8C version check!");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileManager, saving_icon_start_qpc) == 0x9A98, "ProfileManager::saving_icon_start_qpc");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileManager, io_state) == 0x9BE0, "ProfileManager::io_state");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileManager, is_loaded_from_disk) == 0x9BEE, "ProfileManager::is_loaded_from_disk");
DSF_STATIC_ASSERT(offsetof(dsf_ProfileManager, pending_flag) == 0x9BF0, "ProfileManager::pending_flag");
DSF_STATIC_ASSERT(sizeof(dsf_ProfileManager) == 0x9BF8, "dsf_ProfileManager size");

#endif /* DSF_RE_REPLAY_AND_PROFILE_H */
