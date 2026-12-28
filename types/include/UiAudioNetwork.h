#ifndef DSF_RE_UI_AUDIO_NETWORK_H
#define DSF_RE_UI_AUDIO_NETWORK_H

/*
 * Typed layouts for Wave 3 P7 (Frontend UI / MenuMaker MmDk & HUD),
 * P8 (Audio / Wwise, Bink Video & Cutscene Director), and
 * P9 (GameNetwork / Ubisoft Kiev Hermes / Quazal OSDK 1.3.6 / Net-Z / SNO / SNV)
 * in Driver: San Francisco (PC 1.04).
 *
 * Verified statically via work/wave3/p{7,8,9}_*.c.
 */

#include "dsf_types.h"

/* =========================================================================
 * P7: Frontend UI / MenuMaker (MmDk), Minimap & HUD
 * ========================================================================= */

#define DSF_VA_MMDK_MENU_FIND_VAR          0x00ACBE20u
#define DSF_VA_MMDK_SET_OBJECT_ARGB        0x0071F5D0u
#define DSF_VA_MMDK_UPDATE_SCROLL_POS      0x0071E900u
#define DSF_VA_HUD_MENU_VARS_BIND          0x006CE3E0u
#define DSF_VA_PAUSE_MAP_UPDATE            0x006D7F20u
#define DSF_VA_PAUSE_FLOW_ENTER            0x00794BC0u
#define DSF_VA_EVIDENCE_BOARD_INPUT        0x00842C30u

typedef struct dsf_MinimapHighlightEntry {
    uint32_t model_uid;
    bool8_t  flag;       /* +0x04 Audit A4-004: only byte 0 initialized by 0x0075AF40 */
    uint8_t  _pad_05[3]; /* +0x05..+0x07 uninitialized stack padding */
} dsf_MinimapHighlightEntry;

/* Exact 0x1A120-byte per-player minimap viewport embedded at Engine+0x760 + 0x08 (0x0075A510..0x0075AF40) */
typedef struct dsf_MinimapViewport {
    uint8_t                   _pad_00000[0x1091C];
    dsf_MinimapHighlightEntry highlighted_vehicle_models[64]; /* +0x1091C..+0x10B1B */
    uint32_t                  highlighted_vehicle_count;      /* +0x10B1C */
    uint8_t                   _pad_10B20[0x9430];
    dsf_mat44f                camera_transform_matrix;        /* +0x19F50 */
    uint8_t                   _pad_19F90[0x10];
    uint32_t                  marker_handle_a;                /* +0x19FA0 Audit A4-008: mgr+0x19FA8 for vp[0] */
    uint32_t                  marker_handle_b;                /* +0x19FA4 Audit A4-008: mgr+0x19FAC for vp[0] */
    uint8_t                   _pad_19FA8[0x10];
    float                     camera_param_height;            /* +0x19FB8 */
    uint8_t                   _pad_19FBC[0x08];
    float                     camera_param_distance_behind;   /* +0x19FC4 */
    uint8_t                   _pad_19FC8[0x08];
    float                     camera_param_pitch;             /* +0x19FD0 */
    uint8_t                   _pad_19FD4[0x14];
    dsf_vec4f                 viewport_rect_params;           /* +0x19FE8 */
    uint8_t                   _pad_19FF8[0x108];
    uint32_t                  road_colour;                    /* +0x1A100 */
    uint32_t                  road_outline_colour;            /* +0x1A104 */
    uint8_t                   _pad_1A108[0x18];
} dsf_MinimapViewport;

typedef struct dsf_MinimapManager {
    uint8_t             _pad_00000[0x08];
    dsf_MinimapViewport viewports[2];          /* +0x00008..+0x34247 (2 * 0x1A120) */
    uint32_t            shared_render_handles[2]; /* +0x34248 */
    uint8_t             _pad_34250[0x04];
    int32_t             local_player_count;    /* +0x34254 Audit A4-006: signed int32_t */
    uint8_t             _pad_34258[0x08];
    uint64_t            icon_uid_0xAE;         /* +0x34260 */
    uint8_t             _pad_34268[0x09];
    bool8_t             init_started;          /* +0x34271 */
    bool8_t             init_complete;         /* +0x34272 */
    uint8_t             _pad_34273[0x05];
} dsf_MinimapManager;

/* Exact 0x5C-byte remote player nameplate slot (Engine+0x770, 0x006D5100) */
typedef struct dsf_OnlineNameplateSlot {
    dsf_vec4f world_pos;   /* +0x00 */
    dsf_vec4f color_rgba;  /* +0x10 */
    uint8_t   _pad_20[0x30];
    uint32_t  player_id;   /* +0x50 (0xFF sentinel = empty) */
    uint8_t   _pad_54[0x02];
    bool8_t   is_hidden;   /* +0x56 */
    uint8_t   _pad_57;
    bool8_t   is_active;   /* +0x58 */
    uint8_t   _pad_59[0x03];
} dsf_OnlineNameplateSlot;

/* All 25 MmDk HUD variable pointers bound by HudMenuVars_Bind (0x006CE3E0) */
typedef struct dsf_HudMenuVars {
    ptr32_t iCarSpeed;               /* +0x00 */
    ptr32_t iCarSpeed_p2;            /* +0x04 */
    ptr32_t iCar_Damage;             /* +0x08 */
    ptr32_t iSpeedometer_Km;         /* +0x0C */
    ptr32_t L_iMinimap_Display;      /* +0x10 */
    ptr32_t L_iMinimap_SS_Display;   /* +0x14 */
    ptr32_t iDare_Accept;            /* +0x18 */
    ptr32_t iShowPIP;                /* +0x1C */
    ptr32_t iShowPreviewPIP;         /* +0x20 */
    ptr32_t iWillpower_Reward;       /* +0x24 */
    ptr32_t L_Dare_Complete_Playing; /* +0x28 */
    ptr32_t iCredits_Bank;           /* +0x2C */
    ptr32_t iCredits_Bank_Flash;     /* +0x30 */
    ptr32_t iZapThumbnail;           /* +0x34 */
    ptr32_t L_iZapThumbnail;         /* +0x38 */
    ptr32_t iSS_p1_zap_stats_show;   /* +0x3C */
    ptr32_t iSS_p2_zap_stats_show;   /* +0x40 */
    ptr32_t iZap_Reticule;           /* +0x44 */
    ptr32_t iZap_Blocked;            /* +0x48 */
    ptr32_t iSS_p1_zap_blocked;      /* +0x4C */
    ptr32_t iSS_p2_zap_blocked;      /* +0x50 */
    ptr32_t iGoogleMap_Display;      /* +0x54 */
    ptr32_t iSS_p1_zap_cursor;       /* +0x58 */
    ptr32_t iSS_p2_zap_cursor;       /* +0x5C */
    ptr32_t PC_OfflineMode;          /* +0x60 */
} dsf_HudMenuVars;

/* =========================================================================
 * P8: Audio (Wwise), Bink Video Player & Cutscene Director
 * ========================================================================= */

#define DSF_VA_G_AUDIO_MANAGER             0x0143D0FCu
#define DSF_VA_AUDIO_INIT_WWISE            0x0084A3B0u
#define DSF_VA_AUDIO_POST_DEFAULT_EVENT    0x00848390u
#define DSF_VA_AUDIO_SET_MIX_DUCK          0x00849F10u
#define DSF_VA_BINK_PLAYER_CTOR            0x0084EFF0u
#define DSF_VA_SPEECH_LOAD_BANK            0x0048F310u
#define DSF_VA_CUTSCENE_DIRECTOR_STOP      0x00824210u

#define DSF_WWISE_DEFAULT_GAME_OBJ_ID      0xFFFFFFFEu
#define DSF_FOURCC_CMMS                    0x534D4D43u /* Speech_%05d */
#define DSF_FOURCC_CMFD                    0x44464D43u /* Speech_%02d */

/* AudioManager singleton at Engine+0x050 / g_AudioManager (0x0143D0FC) */
typedef struct dsf_AudioManager {
    uint8_t   _pad_0000[0x28];
    uint8_t   pause_menu_listener_subobj[8];  /* +0x0028 Audit A4-003: embedded listener subobject (addr passed) */
    bool8_t   is_wwise_initialized;           /* +0x0030 */
    uint8_t   _pad_0031[0x03];
    uint32_t  active_listener_mask;           /* +0x0034 Wave D2 tu25_part1: 1=SP, 0xF=2P split-screen */
    uint8_t   _pad_0038[0x18];
    float     user_volumes[4];                /* +0x0050..+0x005F default 0.7f */
    float     mix_duck_volumes[3];            /* +0x0060..+0x006B */
    uint32_t  pending_duck_rtpc_hashes[3];    /* +0x006C..+0x0077 */
    uint8_t   _pad_0078[0x24];
    bool8_t   rtpc_731ca47e_enable_flags[2];  /* +0x009C..+0x009D */
    uint8_t   _pad_009E[0x02];
    dsf_vec4f default_transform_vecs[2];      /* +0x00A0..+0x00BF */
    uint8_t   _pad_00C0[0x40];
    float     master_scale;                   /* +0x0100 */
    uint8_t   locale_package_io_subobj[0x82C];/* +0x0104..+0x092F */
    int32_t   file_packages_pool_id_io;       /* +0x0930 */
    uint8_t   _pad_0934[0x10];
    uint8_t   default_pck_handle[0xA0];       /* +0x0944..+0x09E3 WWiseDefault.pck */
    uint8_t   listener_positions[72];         /* +0x09E4..+0x0A2B AkListenerPosition[2] */
    int32_t   file_packages_pool_id;          /* +0x0A2C (544 KB) */
    int32_t   prepare_event_pool_id;          /* +0x0A30 (300 KB) */
    int32_t   static_banks_pool_id;           /* +0x0A34 (~4.17 MB) */
    int32_t   reserved_pool_ids[2];           /* +0x0A38..+0x0A3F */
    uint32_t  default_game_obj_id;            /* +0x0A40 == 0xFFFFFFFE */
    uint8_t   _pad_0A44[0x8B04];
    bool8_t   sound_engine_initialized;       /* +0x9548 */
    bool8_t   music_engine_initialized;       /* +0x9549 */
    uint8_t   _pad_954A[0x02];
} dsf_AudioManager;

/* BinkPlayer managed by BinkManager at Engine+0x060 (ClassFactory 10, vtable 0x00E36E50, 0x0084EFF0; Audit E0 D2-02/D2-03) */
typedef struct dsf_BinkPlayer {
    ptr32_t  vftable;                       /* +0x0000 */
    uint8_t  _pad_0004[0xAC];
    uint64_t fallback_white_texture_handle; /* +0x00B0 */
    uint8_t  _pad_00B8[0x408];
    uint32_t localized_speech_track_id;     /* +0x04C0 Audit E0 D2-03 (tu25_part1/2) */
    uint8_t  _pad_04C4[0x18];
    uint32_t decode_width;                  /* +0x04DC default 1280 */
    uint32_t decode_height;                 /* +0x04E0 default 720 */
    uint8_t  _pad_04E4[0x04];
    uint64_t open_frame_counter64;          /* +0x04E8 Audit E0 D2-03 (DAT_016F49A0/4) */
    int32_t  current_frame_1based;          /* +0x04F0 Audit E0 D2-03 */
    uint8_t  _pad_04F4[0x10];
    float    audio_volume_a;                /* +0x0504 [hypothesis: default 0.553f, Audit A4-005] */
    float    audio_volume_b;                /* +0x0508 [hypothesis: default 0.7f, Audit A4-005] */
    bool8_t  playback_state_flags[10];      /* +0x050C..+0x0515 */
    uint8_t  _pad_0516[0x02];
    uint8_t  frame_slots[2][0x78];          /* +0x0518..+0x0607 double-buffered YUVA slots */
} dsf_BinkPlayer;

/* CutsceneDirector at Engine+0x754 (0x00824210) */
typedef struct dsf_CutsceneDirector {
    ptr32_t  active_scene;              /* +0x000 */
    uint32_t state;                     /* +0x004 */
    uint8_t  _pad_008[0x160];
    int32_t  saved_vehicle_ids[2];      /* +0x168 */
    uint32_t saved_vehicle_count;       /* +0x170 */
    uint32_t saved_vehicle_lod_states[2]; /* +0x174 */
    uint8_t  _pad_17C[0x04];
    bool8_t  saved_vehicle_locked[2];   /* +0x180 */
    uint8_t  _pad_182[0x06];
    uint8_t  saved_spool_centres[2][0x20]; /* +0x188 */
    uint8_t  _pad_1C8[0x04];
    int32_t  saved_sim_clock_120hz_ticks; /* +0x1CC */
    uint8_t  _pad_1D0[0x04];
    float    saved_mix_duck_volumes[3]; /* +0x1D4 */
} dsf_CutsceneDirector;

/* SoundAudioStateService at Engine+0x29C (0x0053D1E0) */
typedef struct dsf_SoundAudioStateService {
    uint8_t  _pad_000;
    bool8_t  suppress_exit_callbacks; /* +0x001 */
    uint8_t  _pad_002[0x02];
    uint8_t  state_slots[12][0x18];   /* +0x004..+0x123 */
    uint32_t active_state_mask;       /* +0x124 */
} dsf_SoundAudioStateService;

/* =========================================================================
 * P9: GameNetwork, Hermes, Quazal OSDK 1.3.6 / Net-Z, SNO / SNV
 * ========================================================================= */

#define DSF_VA_NET_EVENT_BROADCAST         0x004A3690u
#define DSF_VA_MATCHMAKING_LOAD_BANDS      0x004B8910u
#define DSF_VA_QUAZAL_CONNINFO_FORMAT      0x009231D0u
#define DSF_VA_HERMES_RDV_INIT_CLIENTS     0x009BD2C0u
#define DSF_VA_QUAZAL_MM_CLIENT_CTOR       0x009C9FE0u
#define DSF_VA_HERMES_SESSION_ADD_MEMBER   0x009D3520u
#define DSF_VA_SNOMGR_FIND_BY_ID           0x007A3320u
#define DSF_VA_SNO_SEND_MESSAGE            0x007A3BA0u
#define DSF_VA_SNVMGR_FIND_BY_ID           0x007A54D0u

typedef struct dsf_NetworkEventListenerNode {
    ptr32_t next;        /* +0x00 */
    ptr32_t prev;        /* +0x04 */
    ptr32_t callback_fn; /* +0x08 void (__cdecl *)(uint32_t) */
} dsf_NetworkEventListenerNode;

/* Quazal::_DS_ConnectionInfo DataSet (0x009231D0) */
typedef struct dsf_QuazalConnectionInfo {
    ptr32_t  vftable;             /* +0x00 */
    bool8_t  m_bURLInitialized;   /* +0x04 */
    uint8_t  _pad_05[0x03];
    ptr32_t  m_strStationURL[5];  /* +0x08..+0x1B */
    uint32_t m_uiInputBandwidth;  /* +0x1C */
    uint32_t m_uiInputLatency;    /* +0x20 */
    uint32_t m_uiOutputBandwidth; /* +0x24 */
    uint32_t m_uiOutputLatency;   /* +0x28 */
} dsf_QuazalConnectionInfo;

/* Quazal::MatchMakingClient (exact 0x88 bytes, 0x009C9FE0) */
typedef struct dsf_QuazalMatchMakingClient {
    uint8_t base_service_client[0x10]; /* +0x00 */
    uint8_t protocol_client[0x3C];     /* +0x10 protocol 0x15 */
    uint8_t protocol_ext_client[0x3C]; /* +0x4C protocol 0x32 */
} dsf_QuazalMatchMakingClient;

/* Scripted Network Object (0x64 bytes inline in SNOMgr node+0x08, Engine+0x65C) */
typedef struct dsf_SNO {
    ptr32_t vftable;         /* +0x00 vt+0x14 = SetMigrationType */
    bool8_t is_local;        /* +0x04 */
    uint8_t _pad_05;
    int8_t  owner_player_id; /* +0x06 -1 = host/lowest-station */
    uint8_t _pad_07[0x09];
    int32_t sno_id;          /* +0x10 */
    uint8_t _pad_14[0x50];
} dsf_SNO;

/* Scripted Network Vehicle (0x138 bytes inline in SNVMgr node+0x08, Engine+0x658) */
typedef struct dsf_SNV {
    ptr32_t   vftable;                   /* +0x00 */
    bool8_t   is_local;                  /* +0x04 */
    uint8_t   _pad_05[0x0B];
    int32_t   snv_id;                    /* +0x10 */
    uint8_t   _pad_14[0xA0];
    uint32_t  creation_pulse_time_ms;    /* +0xB4 */
    bool8_t   is_scripted_or_local_init; /* +0xB8 */
    uint8_t   _pad_B9[0x13];
    dsf_vec4f flash_colour;              /* +0xCC..+0xDB */
    uint8_t   _pad_DC[0x5C];
} dsf_SNV;

/* Exact 0x78-byte per-player online slot inside dsf_PlayerGamePlay (Engine+0x73C) */
typedef struct dsf_OnlinePlayerSlot {
    int32_t  zap_state;                 /* +0x00 */
    int32_t  zap_level;                 /* +0x04 */
    uint8_t  _pad_08[0x0C];
    int32_t  current_snv_id;            /* +0x14 */
    uint32_t vehicle_attach_param;      /* +0x18 */
    uint8_t  _pad_1C[0x58];
    bool8_t  is_ghost_or_remote_detached;/* +0x74 */
    uint8_t  _pad_75[0x03];
} dsf_OnlinePlayerSlot;

/* PlayerGamePlay singleton at Engine+0x73C (0x007823D0 / 0x00783130) */
typedef struct dsf_PlayerGamePlay {
    uint8_t              _pad_000[0x04];
    uint8_t              local_player_ids[2];         /* +0x004 Audit A4-007: per-splitscreen local player ID (0xFF sentinel) */
    uint8_t              _pad_006[0x12];
    dsf_OnlinePlayerSlot players[8];                  /* +0x018..+0x3D7 (8 * 0x78) */
    int32_t              prev_local_snv_id;           /* +0x3D8 */
    uint32_t             prev_local_attach_param;     /* +0x3DC */
    int32_t              pending_zap_out_lock_action; /* +0x3E0 */
    uint8_t              _pad_3E4[0x54];
    float                player_metric_a[8];          /* +0x438 */
    uint8_t              _pad_458[0x80];
    float                player_metric_b[8];          /* +0x4D8 */
} dsf_PlayerGamePlay;

DSF_STATIC_ASSERT(sizeof(dsf_MinimapViewport) == 0x1A120, "dsf_MinimapViewport stride must be 0x1A120");
DSF_STATIC_ASSERT(offsetof(dsf_MinimapViewport, highlighted_vehicle_models) == 0x1091C, "highlighted_vehicle_models");
DSF_STATIC_ASSERT(offsetof(dsf_MinimapViewport, road_colour) == 0x1A100, "road_colour");
DSF_STATIC_ASSERT(offsetof(dsf_MinimapManager, local_player_count) == 0x34254, "MinimapManager::local_player_count");
DSF_STATIC_ASSERT(offsetof(dsf_MinimapManager, init_complete) == 0x34272, "MinimapManager::init_complete");
DSF_STATIC_ASSERT(sizeof(dsf_OnlineNameplateSlot) == 0x5C, "dsf_OnlineNameplateSlot stride must be 0x5C");
DSF_STATIC_ASSERT(sizeof(dsf_HudMenuVars) == 0x64, "dsf_HudMenuVars size (25 ptrs)");
DSF_STATIC_ASSERT(offsetof(dsf_AudioManager, mix_duck_volumes) == 0x0060, "AudioManager::mix_duck_volumes");
DSF_STATIC_ASSERT(offsetof(dsf_AudioManager, default_game_obj_id) == 0x0A40, "AudioManager::default_game_obj_id");
DSF_STATIC_ASSERT(offsetof(dsf_AudioManager, sound_engine_initialized) == 0x9548, "AudioManager::sound_engine_initialized");
DSF_STATIC_ASSERT(offsetof(dsf_BinkPlayer, decode_width) == 0x4DC, "BinkPlayer::decode_width");
DSF_STATIC_ASSERT(offsetof(dsf_BinkPlayer, frame_slots) == 0x518, "BinkPlayer::frame_slots");
DSF_STATIC_ASSERT(offsetof(dsf_CutsceneDirector, saved_sim_clock_120hz_ticks) == 0x1CC, "CutsceneDirector::saved_sim_clock");
DSF_STATIC_ASSERT(offsetof(dsf_CutsceneDirector, saved_mix_duck_volumes) == 0x1D4, "CutsceneDirector::saved_mix_duck");
DSF_STATIC_ASSERT(offsetof(dsf_SoundAudioStateService, active_state_mask) == 0x124, "SoundAudioStateService::active_state_mask");
DSF_STATIC_ASSERT(sizeof(dsf_NetworkEventListenerNode) == 0x0C, "NetworkEventListenerNode size");
DSF_STATIC_ASSERT(offsetof(dsf_QuazalConnectionInfo, m_uiOutputLatency) == 0x28, "QuazalConnectionInfo::m_uiOutputLatency");
DSF_STATIC_ASSERT(sizeof(dsf_QuazalMatchMakingClient) == 0x88, "QuazalMatchMakingClient size");
DSF_STATIC_ASSERT(sizeof(dsf_SNO) == 0x64, "dsf_SNO size");
DSF_STATIC_ASSERT(sizeof(dsf_SNV) == 0x138, "dsf_SNV size");
DSF_STATIC_ASSERT(offsetof(dsf_SNV, flash_colour) == 0xCC, "dsf_SNV::flash_colour");
DSF_STATIC_ASSERT(sizeof(dsf_OnlinePlayerSlot) == 0x78, "dsf_OnlinePlayerSlot stride must be 0x78");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerGamePlay, prev_local_snv_id) == 0x3D8, "PlayerGamePlay::prev_local_snv_id");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerGamePlay, player_metric_b) == 0x4D8, "PlayerGamePlay::player_metric_b");

#endif /* DSF_RE_UI_AUDIO_NETWORK_H */
