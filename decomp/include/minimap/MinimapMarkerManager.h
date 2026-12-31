#ifndef DSF_MINIMAP_MINIMAP_MARKER_MANAGER_H
#define DSF_MINIMAP_MINIMAP_MARKER_MANAGER_H

#include "common/dsf_base.h"
#include "ai/AIMat44.h"
#include "lua/LuaVec4f.h"
#include <stddef.h>
#include <string.h>

class GameVehicle;

// ---------------------------------------------------------------------------
// Marker animation state & marker hash-pool nodes (PC 1.04)
// Shared exact layout with 000F07C0 & 000F07C1 for unified merge.
// ---------------------------------------------------------------------------

struct MarkerAnimState {
    float   m_startTime;     // +0x00 (node +0x11C)
    int32_t m_animationType; // +0x04 (node +0x120)
    int32_t m_introType;     // +0x08 (node +0x124)
    int32_t m_outroType;     // +0x0C (node +0x128)
    int32_t m_introState;    // +0x10 (node +0x12C)
    int32_t m_outroState;    // +0x14 (node +0x130)
    int32_t m_finishAction;  // +0x18 (node +0x134)

    __forceinline MarkerAnimState() {}
    __forceinline MarkerAnimState(int32_t animType, int32_t introType, int32_t outroType)
        : m_startTime(-1.0f),
          m_animationType(animType),
          m_introType(introType),
          m_outroType(outroType),
          m_introState((introType != 0) ? 2 : 0),
          m_outroState(0),
          m_finishAction(0) {}
};

DSF_LAYOUT_ASSERT(sizeof(MarkerAnimState) == 0x1C, marker_anim_state_size);
DSF_LAYOUT_ASSERT(offsetof(MarkerAnimState, m_animationType) == 0x04, marker_anim_state_type);

struct MarkerModelUid {
    uint32_t m_low;  // +0x00
    uint32_t m_high; // +0x04
};

DSF_LAYOUT_ASSERT(sizeof(MarkerModelUid) == 0x08, marker_model_uid_size);
DSF_LAYOUT_ASSERT(offsetof(MarkerModelUid, m_low) == 0x00, marker_model_uid_low);
DSF_LAYOUT_ASSERT(offsetof(MarkerModelUid, m_high) == 0x04, marker_model_uid_high);

// ---------------------------------------------------------------------------
// MinimapMarker payload (embedded at MinimapMarkerNode +0x10, size 0x1A0)
// ---------------------------------------------------------------------------

struct Vec2f {
    float x;
    float y;

    Vec2f() {}
    void Zero();
};

DSF_LAYOUT_ASSERT(sizeof(Vec2f) == 0x08, vec2f_size);
DSF_LAYOUT_ASSERT(offsetof(Vec2f, x) == 0x00, vec2f_x);
DSF_LAYOUT_ASSERT(offsetof(Vec2f, y) == 0x04, vec2f_y);

struct MinimapMarkerViewportSlot {
    uint32_t m_words[32]; // +0x00 .. +0x80
};

DSF_LAYOUT_ASSERT(sizeof(MinimapMarkerViewportSlot) == 0x80, minimap_marker_vp_slot_size);

struct MinimapMarkerFlagPair {
    bool8_t m_first;  // +0x00
    bool8_t m_second; // +0x01
};

DSF_LAYOUT_ASSERT(sizeof(MinimapMarkerFlagPair) == 0x02, minimap_marker_flag_pair_size);

struct MinimapMarker {
    MinimapMarkerViewportSlot m_viewportSlot0;      // +0x000 .. +0x080
    MinimapMarkerViewportSlot m_viewportSlot1;      // +0x080 .. +0x100
    Vec4f                     m_position;           // +0x100
    Vec4f                     m_unk_110;            // +0x110
    Vec2f                     m_sizeXy;             // +0x120
    uint64_t                  m_modelUid;           // +0x128
    GameVehicle              *m_attachedVehicle;    // +0x130
    uint32_t                  m_colourRgba8;        // +0x134
    uint32_t                  m_unk_138;            // +0x138
    uint32_t                  m_unk_13C;            // +0x13C
    float                     m_heading;            // +0x140
    uint32_t                  m_unk_144;            // +0x144
    uint32_t                  m_unk_148;            // +0x148
    // 4-byte alignment padding at +0x14C
    uint64_t                  m_unk_150;            // +0x150
    uint32_t                  m_unk_158;            // +0x158
    uint32_t                  m_unk_15C;            // +0x15C
    uint32_t                  m_unk_160;            // +0x160
    uint32_t                  m_unk_164;            // +0x164
    int32_t                   m_localViewportId;    // +0x168
    uint32_t                  m_unk_16C;            // +0x16C
    uint32_t                  m_unk_170;            // +0x170
    float                     m_unk_174;            // +0x174
    uint32_t                  m_animationType;      // +0x178
    uint32_t                  m_unk_17C;            // +0x17C
    uint32_t                  m_unk_180;            // +0x180
    uint32_t                  m_unk_184;            // +0x184
    uint32_t                  m_unk_188;            // +0x188
    uint32_t                  m_unk_18C;            // +0x18C
    bool8_t                   m_visible;            // +0x190
    bool8_t                   m_unk_191;            // +0x191
    bool8_t                   m_unk_192;            // +0x192
    bool8_t                   m_isVehicleAttached;  // +0x193
    bool8_t                   m_unk_194;            // +0x194
    bool8_t                   m_unk_195;            // +0x195
    bool8_t                   m_unk_196;            // +0x196
    MinimapMarkerFlagPair     m_unk_197;            // +0x197 .. +0x199
    bool8_t                   m_unk_199;            // +0x199
    bool8_t                   m_unk_19A;            // +0x19A
    // 5-byte trailing alignment padding (+0x19B .. +0x1A0)

    MinimapMarker(const MinimapMarker &src);
};

DSF_LAYOUT_ASSERT(sizeof(MinimapMarker) == 0x1A0, minimap_marker_size);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarker, m_position) == 0x100, minimap_marker_pos);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarker, m_modelUid) == 0x128, minimap_marker_uid);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarker, m_heading) == 0x140, minimap_marker_heading);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarker, m_unk_150) == 0x150, minimap_marker_unk150);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarker, m_localViewportId) == 0x168, minimap_marker_vp);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarker, m_unk_174) == 0x174, minimap_marker_unk174);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarker, m_animationType) == 0x178, minimap_marker_anim);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarker, m_visible) == 0x190, minimap_marker_vis);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarker, m_unk_197) == 0x197, minimap_marker_unk197);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarker, m_unk_19A) == 0x19A, minimap_marker_unk19a);

struct MinimapMarkerNode {
    MinimapMarkerNode *m_bucketNext;        // +0x000
    MinimapMarkerNode *m_iterNext;          // +0x004
    uint32_t           m_key;               // +0x008
    uint8_t            m_pad_00C[0x104];    // +0x00C .. +0x110
    Vec4f              m_position;          // +0x110
    uint8_t            m_pad_120[0x10];     // +0x120 .. +0x130
    Vec2f              m_sizeXy;            // +0x130
    uint64_t           m_modelUid;          // +0x138 (aligns node to 8 bytes)
    GameVehicle       *m_attachedVehicle;   // +0x140
    uint32_t           m_colourRgba8;       // +0x144
    uint8_t            m_pad_148[0x08];     // +0x148 .. +0x150
    float              m_heading;           // +0x150
    uint8_t            m_pad_154[0x24];     // +0x154 .. +0x178
    int32_t            m_localViewportId;   // +0x178
    uint8_t            m_pad_17C[0x0C];     // +0x17C .. +0x188
    uint32_t           m_animationType;     // +0x188
    uint8_t            m_pad_18C[0x14];     // +0x18C .. +0x1A0
    bool8_t            m_visible;           // +0x1A0
    uint8_t            m_pad_1A1[0x02];     // +0x1A1 .. +0x1A3
    bool8_t            m_isVehicleAttached; // +0x1A3
    uint8_t            m_pad_1A4[0x0C];     // +0x1A4 .. +0x1B0
};

DSF_LAYOUT_ASSERT(sizeof(MinimapMarkerNode) == 0x1B0, minimap_marker_node_size);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerNode, m_position) == 0x110, minimap_marker_node_pos);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerNode, m_sizeXy) == 0x130, minimap_marker_node_size_xy);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerNode, m_attachedVehicle) == 0x140, minimap_marker_node_veh);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerNode, m_colourRgba8) == 0x144, minimap_marker_node_col);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerNode, m_heading) == 0x150, minimap_marker_node_heading);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerNode, m_visible) == 0x1A0, minimap_marker_node_vis);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerNode, m_isVehicleAttached) == 0x1A3, minimap_marker_node_att);

struct WorldMarkerNode {
    WorldMarkerNode *m_bucketNext;        // +0x000
    WorldMarkerNode *m_iterNext;          // +0x004
    uint32_t         m_key;               // +0x008
    uint8_t          m_pad_00C[0x84];     // +0x00C .. +0x090
    Vec4f            m_position;          // +0x090
    Vec4f            m_offset;            // +0x0A0
    Vec4f            m_scale;             // +0x0B0
    uint64_t         m_modelUid;          // +0x0C0
    GameVehicle     *m_attachedVehicle;   // +0x0C8
    Vec4f            m_colourRgba;        // +0x0CC
    float            m_heading;           // +0x0DC
    uint8_t          m_pad_0E0[0x10];     // +0x0E0 .. +0x0F0
    int32_t          m_willpower;         // +0x0F0
    bool8_t          m_visible;           // +0x0F4
    bool8_t          m_isVehicleAttached; // +0x0F5
    uint8_t          m_pad_0F6[0x05];     // +0x0F6 .. +0x0FB
    bool             m_flashEnabled;      // +0x0FB
    uint8_t          m_pad_0FC[0x02];     // +0x0FC .. +0x0FE
    bool8_t          m_noRollInheritance; // +0x0FE
    uint8_t          m_pad_0FF;           // +0x0FF
    float            m_uValue;            // +0x100
    float            m_vValue;            // +0x104
    uint8_t          m_pad_108[0x08];     // +0x108 .. +0x110
    bool             m_fadeState;         // +0x110
    uint8_t          m_pad_111[0x0B];     // +0x111 .. +0x11C
    MarkerAnimState  m_animState;         // +0x11C .. +0x138
};

DSF_LAYOUT_ASSERT(sizeof(WorldMarkerNode) == 0x138, world_marker_node_size);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_position) == 0x90, world_marker_node_pos);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_modelUid) == 0xC0, world_marker_node_uid);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_attachedVehicle) == 0xC8, world_marker_node_veh);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_colourRgba) == 0xCC, world_marker_node_col);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_heading) == 0xDC, world_marker_node_heading);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_visible) == 0xF4, world_marker_node_vis);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_flashEnabled) == 0xFB, world_marker_node_flash);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_noRollInheritance) == 0xFE, world_marker_node_noroll);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_uValue) == 0x100, world_marker_node_u);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_vValue) == 0x104, world_marker_node_v);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_fadeState) == 0x110, world_marker_node_fade);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerNode, m_animState) == 0x11C, world_marker_node_anim);

struct TargetMarkerData {
    const char     *m_text;                  // +0x000 (node +0x010)
    uint8_t         m_pad_004[0x80];         // +0x004 .. +0x084
    Vec4f           m_position;              // +0x084 (node +0x094)
    uint32_t        m_pad_094;               // +0x094 (node +0x0A4)
    MarkerModelUid  m_modelUid;              // +0x098 (node +0x0A8)
    GameVehicle    *m_attachedVehicle;       // +0x0A0 (node +0x0B0)
    Vec4f           m_colourRgba;            // +0x0A4 (node +0x0B4)
    float           m_radius;                // +0x0B4 (node +0x0C4)
    uint8_t         m_pad_0B8[0x14];         // +0x0B8 .. +0x0CC
    float           m_animParam;             // +0x0CC (node +0x0DC)
    volatile float  m_nameplateScale;        // +0x0D0 (node +0x0E0)
    float           m_nameplateAlpha;        // +0x0D4 (node +0x0E4)
    int32_t         m_playerSlot;            // +0x0D8 (node +0x0E8)
    uint8_t         m_pad_0DC[0x08];         // +0x0DC .. +0x0E4
    uint32_t        m_targetType;            // +0x0E4 (node +0x0F4)
    int32_t         m_animationType;         // +0x0E8 (node +0x0F8)
    uint8_t         m_pad_0EC[0x08];         // +0x0EC .. +0x0F4
    int32_t         m_priorityRank;          // +0x0F4 (node +0x104)
    bool8_t         m_visible;               // +0x0F8 (node +0x108)
    bool8_t         m_isVehicleAttached;     // +0x0F9 (node +0x109)
    bool            m_showDistance;          // +0x0FA (node +0x10A)
    uint8_t         m_pad_0FB[0x03];         // +0x0FB .. +0x0FE
    bool            m_zapBackPrompt;         // +0x0FE (node +0x10E)
    bool            m_zapBackPromptAboveCar; // +0x0FF (node +0x10F)
    uint8_t         m_pad_100[0x02];         // +0x100 .. +0x102
    bool            m_hasText;               // +0x102 (node +0x112)
    uint8_t         m_pad_103;               // +0x103 (node +0x113)
    Vec4f           m_screenRect;            // +0x104 (node +0x114)
    uint32_t        m_pad_114;               // +0x114 (node +0x124)
    Vec2f           m_screenPos;             // +0x118 (node +0x128)
};

DSF_LAYOUT_ASSERT(sizeof(TargetMarkerData) == 0x120, target_marker_data_size);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_position) == 0x84, target_marker_data_pos);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_modelUid) == 0x98, target_marker_data_uid);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_attachedVehicle) == 0xA0, target_marker_data_veh);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_colourRgba) == 0xA4, target_marker_data_col);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_radius) == 0xB4, target_marker_data_rad);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_nameplateScale) == 0xD0, target_marker_data_scale);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_nameplateAlpha) == 0xD4, target_marker_data_alpha);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_playerSlot) == 0xD8, target_marker_data_slot);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_targetType) == 0xE4, target_marker_data_type);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_visible) == 0xF8, target_marker_data_vis);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_isVehicleAttached) == 0xF9, target_marker_data_att);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_showDistance) == 0xFA, target_marker_data_show_dist);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_hasText) == 0x102, target_marker_data_has_text);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_screenRect) == 0x104, target_marker_data_rect);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerData, m_screenPos) == 0x118, target_marker_data_screen_pos);

struct TargetMarkerNode;

struct __declspec(align(8)) TargetMarkerNodeHeader {
    TargetMarkerNode *m_bucketNext; // +0x000
    TargetMarkerNode *m_iterNext;   // +0x004
    uint32_t          m_key;        // +0x008
    uint32_t          m_pad_00C;    // +0x00C
};

DSF_LAYOUT_ASSERT(sizeof(TargetMarkerNodeHeader) == 0x10, target_marker_node_hdr_size);

struct TargetMarkerNode : public TargetMarkerNodeHeader, public TargetMarkerData {
};

DSF_LAYOUT_ASSERT(sizeof(TargetMarkerNode) == 0x130, target_marker_node_size);

struct ShiftMarkerNode {
    ShiftMarkerNode *m_bucketNext;        // +0x000
    ShiftMarkerNode *m_iterNext;          // +0x004
    uint32_t         m_key;               // +0x008
    uint8_t          m_pad_00C[0x44];     // +0x00C .. +0x050
    Vec4f            m_position;          // +0x050
    uint64_t         m_modelUid;          // +0x060
    GameVehicle     *m_attachedVehicle;   // +0x068
    Vec4f            m_colourRgba;        // +0x06C
    float            m_radius;            // +0x07C
    uint8_t          m_pad_080[0x08];     // +0x080 .. +0x088
    float            m_animParam;         // +0x088
    uint8_t          m_pad_08C[0x0C];     // +0x08C .. +0x098
    int32_t          m_animationType;     // +0x098
    uint8_t          m_pad_09C[0x08];     // +0x09C .. +0x0A4
    bool8_t          m_visible;           // +0x0A4
    bool8_t          m_isVehicleAttached; // +0x0A5
    uint8_t          m_pad_0A6[0x02];     // +0x0A6 .. +0x0A8
};

DSF_LAYOUT_ASSERT(sizeof(ShiftMarkerNode) == 0xA8, shift_marker_node_size);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerNode, m_position) == 0x50, shift_marker_node_pos);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerNode, m_modelUid) == 0x60, shift_marker_node_uid);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerNode, m_attachedVehicle) == 0x68, shift_marker_node_veh);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerNode, m_colourRgba) == 0x6C, shift_marker_node_col);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerNode, m_radius) == 0x7C, shift_marker_node_rad);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerNode, m_animParam) == 0x88, shift_marker_node_anim_param);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerNode, m_animationType) == 0x98, shift_marker_node_anim_type);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerNode, m_visible) == 0xA4, shift_marker_node_vis);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerNode, m_isVehicleAttached) == 0xA5, shift_marker_node_att);

struct CheckpointMarkerNode {
    CheckpointMarkerNode *m_bucketNext;    // +0x000
    CheckpointMarkerNode *m_iterNext;      // +0x004
    uint32_t              m_key;           // +0x008
    uint8_t               m_pad_00C[0x40]; // +0x00C .. +0x04C
    Vec4f                 m_position;      // +0x04C
    uint8_t               m_pad_05C[0x20]; // +0x05C .. +0x07C
    Vec4f                 m_colourRgba;    // +0x07C
    uint8_t               m_pad_08C[0x24]; // +0x08C .. +0x0B0
    bool8_t               m_visible;       // +0x0B0
    uint8_t               m_pad_0B1[0x07]; // +0x0B1 .. +0x0B8
};

DSF_LAYOUT_ASSERT(sizeof(CheckpointMarkerNode) == 0xB8, checkpoint_marker_node_size);
DSF_LAYOUT_ASSERT(offsetof(CheckpointMarkerNode, m_position) == 0x4C, checkpoint_marker_node_pos);
DSF_LAYOUT_ASSERT(offsetof(CheckpointMarkerNode, m_colourRgba) == 0x7C, checkpoint_marker_node_col);
DSF_LAYOUT_ASSERT(offsetof(CheckpointMarkerNode, m_visible) == 0xB0, checkpoint_marker_node_vis);

// ---------------------------------------------------------------------------
// MarkerHashPool<NodeT, Capacity, NumBuckets>
// ---------------------------------------------------------------------------

struct WorldMarkerPoolIter {
    WorldMarkerNode *m_node;

    WorldMarkerPoolIter(WorldMarkerNode *node) : m_node(node) {}
};

DSF_LAYOUT_ASSERT(sizeof(WorldMarkerPoolIter) == 0x04, world_marker_pool_iter_size);

struct MinimapMarkerPoolIter {
    MinimapMarkerNode *m_node;

    MinimapMarkerPoolIter(MinimapMarkerNode *node) : m_node(node) {}
};

DSF_LAYOUT_ASSERT(sizeof(MinimapMarkerPoolIter) == 0x04, minimap_marker_pool_iter_size);

struct TargetMarkerPoolIter {
    TargetMarkerNode *m_node;

    TargetMarkerPoolIter(TargetMarkerNode *node) : m_node(node) {}
};

DSF_LAYOUT_ASSERT(sizeof(TargetMarkerPoolIter) == 0x04, target_marker_pool_iter_size);

template <typename NodeT, int Capacity, int NumBuckets>
struct MarkerHashPool {
    NodeT    *m_poolFreeHead;
    uint32_t  m_poolFreeCount;
    uint32_t  m_activeCount;
    NodeT     m_nodes[Capacity];
    NodeT    *m_buckets[NumBuckets];
    NodeT    *m_listHead;
    uint32_t  m_reserved;

    __forceinline NodeT *Find(uint32_t key) {
        NodeT *node = m_buckets[key % static_cast<uint32_t>(NumBuckets)];
        while (node != 0) {
            if (node->m_key == key) {
                return node;
            }
            node = node->m_bucketNext;
        }
        return node;
    }

    __forceinline bool Contains(uint32_t key) {
        NodeT *node = m_buckets[key % static_cast<uint32_t>(NumBuckets)];
        while (node != 0) {
            if (node->m_key == key) {
                return true;
            }
            node = node->m_bucketNext;
        }
        return false;
    }

    WorldMarkerPoolIter EraseNode(WorldMarkerPoolIter it);
    template <typename EntryT>
    NodeT *AllocNode(const EntryT &entry);
};

typedef MarkerHashPool<WorldMarkerNode, 200, 211> WorldMarkerPool;

struct TargetMarkerKeyAndEntry {
    uint32_t m_key;
    uint32_t m_pad_004;
    uint8_t  m_payload[0x120];
};
DSF_LAYOUT_ASSERT(sizeof(TargetMarkerKeyAndEntry) == 0x128, target_marker_key_entry_size);

struct ShiftMarkerKeyAndEntry {
    uint32_t m_key;
    uint8_t  m_payload[0x9C];
};
DSF_LAYOUT_ASSERT(sizeof(ShiftMarkerKeyAndEntry) == 0xA0, shift_marker_key_entry_size);

struct CheckpointMarkerKeyAndEntry {
    uint32_t m_key;
    uint8_t  m_payload[0xAC];
};
DSF_LAYOUT_ASSERT(sizeof(CheckpointMarkerKeyAndEntry) == 0xB0, checkpoint_marker_key_entry_size);

struct CheckpointMarkerPool {
    CheckpointMarkerNode *m_poolFreeHead;
    uint32_t              m_poolFreeCount;
    uint32_t              m_activeCount;
    CheckpointMarkerNode  m_nodes[64];
    CheckpointMarkerNode *m_buckets[67];
    CheckpointMarkerNode *m_listHead;

    __forceinline CheckpointMarkerNode *Find(uint32_t key) {
        CheckpointMarkerNode *node = m_buckets[key % 67u];
        while (node != 0) {
            if (node->m_key == key) {
                return node;
            }
            node = node->m_bucketNext;
        }
        return node;
    }

    CheckpointMarkerNode *AllocNode(const CheckpointMarkerKeyAndEntry &entry);

    __forceinline bool Contains(uint32_t key) {
        CheckpointMarkerNode *node = m_buckets[key % 67u];
        while (node != 0) {
            if (node->m_key == key) {
                return true;
            }
            node = node->m_bucketNext;
        }
        return false;
    }
};

DSF_LAYOUT_ASSERT(sizeof(CheckpointMarkerPool) == 0x2F1C, checkpoint_marker_pool_size);
DSF_LAYOUT_ASSERT(offsetof(CheckpointMarkerPool, m_buckets) == 0x2E0C, checkpoint_marker_pool_buckets);
DSF_LAYOUT_ASSERT(offsetof(CheckpointMarkerPool, m_listHead) == 0x2F18, checkpoint_marker_pool_head);

// ---------------------------------------------------------------------------
// MinimapMarkerManager (PC 1.04)
// ---------------------------------------------------------------------------

class MinimapMarkerManager {
public:
    void SetMinimapMarkerRadius(uint32_t id, float radius);
    int32_t GetMinimapMarkerAnimationType(uint32_t id);
    int32_t GetWorldMarkerAnimationType(uint32_t id);
    void SetTargetMarkerRadius(uint32_t id, float radius);
    int32_t GetTargetMarkerAnimationType(uint32_t id);
    void SetTargetMarkerShowDistance(uint32_t id, bool show);
    void SetTargetMarkerZapBackPrompt(uint32_t id, bool show);
    void SetTargetMarkerZapBackPromptAboveCar(uint32_t id, bool above);
    void SetShiftMarkerRadius(uint32_t id, float radius);
    int32_t GetShiftMarkerAnimationType(uint32_t id);

    void                                       *m_vftable;               // +0x00000
    uint32_t                                    m_pad_00004;             // +0x00004
    float                                       m_targetDefaultRadius;   // +0x00008
    float                                       m_targetPriorityRadius;  // +0x0000C
    uint32_t                                    m_nextMinimapId;         // +0x00010
    uint32_t                                    m_nextWorldId;           // +0x00014
    uint32_t                                    m_nextTargetId;          // +0x00018
    uint32_t                                    m_nextShiftId;           // +0x0001C
    uint32_t                                    m_nextCheckpointId;      // +0x00020
    uint32_t                                    m_pad_00024;             // +0x00024
    MarkerHashPool<MinimapMarkerNode, 400, 401> m_minimapMarkerPool;     // +0x00028 .. +0x2A988
    MarkerHashPool<WorldMarkerNode, 200, 211>   m_worldMarkerPool;       // +0x2A988 .. +0x3A0B0
    MarkerHashPool<TargetMarkerNode, 32, 37>    m_targetMarkerPool;      // +0x3A0B0 .. +0x3C760
    MarkerHashPool<ShiftMarkerNode, 200, 211>   m_shiftMarkerPool;       // +0x3C760 .. +0x44E08
    CheckpointMarkerPool                        m_checkpointMarkerPool;  // +0x44E08 .. +0x47D24
    uint32_t                                    m_pad_47D24;             // +0x47D24
    int32_t                                     m_unk_47D28;             // +0x47D28
    uint32_t                                    m_pad_47D2C;             // +0x47D2C

    // Part 1 targets (000F07C0, 18 pure-leaf methods)
    void AttachMinimapMarkerVehicle(int32_t id, GameVehicle *veh);
    float GetMinimapMarkerHeading(int32_t id);
    float GetMinimapMarkerRadius(int32_t id);
    void SetPlayerMarkerColour(uint32_t markerHandle, const uint32_t *colour);
    void SetMinimapMarkerAnimationType(int32_t id, int32_t animType);
    bool IsMinimapMarkerFlashing(int32_t id);
    void SetMinimapMarkerFlashing(int32_t id, bool flashing);
    void SetMinimapMarkerViewportId(uint32_t markerHandle, int32_t viewportId);

    void SetWorldMarkerPosition(uint32_t handle, const Vec4f *pos);
    void AttachWorldMarkerVehicle(int32_t id, GameVehicle *veh);
    float GetWorldMarkerHeading(int32_t id);
    void SetWorldMarkerOffset(int32_t id, const LuaVec4f &offset);
    LuaVec4f GetWorldMarkerScale(int32_t id);
    void SetWorldMarkerScale(uint32_t handle, const Vec4f *scale);
    void SetWorldMarkerColour(uint32_t handle, const Vec4f *colour);
    int32_t GetWorldMarkerWillpower(int32_t id);
    void SetWorldMarkerVisible(uint32_t handle, bool visible);
    bool IsWorldMarkerFlashing(int32_t id);

    // Part 2 targets (000F07C1, 17 pure-leaf methods)
    void AttachTargetMarkerVehicle(int32_t id, GameVehicle *vehicle);
    void SetShiftMarkerVehicle(int32_t id, GameVehicle *vehicle);
    void SetWorldMarkerFlashing(int32_t id, bool flashing);
    void SetWorldMarkerAnimationType(int32_t id, int32_t animType);
    float GetWorldMarkerUValue(int32_t id);
    float GetWorldMarkerVValue(int32_t id);
    float GetTargetMarkerRadius(int32_t id);
    void SetTargetMarkerAnimationType(int32_t id, int32_t animType, float param);
    bool GetTargetMarkerShowDistance(int32_t id);
    bool GetTargetMarkerZapBackPrompt(int32_t id);
    bool GetTargetMarkerZapBackPromptAboveCar(int32_t id);
    const char *GetTargetMarkerText(int32_t id);
    void SetTargetMarkerText(uint32_t id, const char *text);
    void SetTargetMarkerIcons(uint32_t id, uint32_t iconA, uint32_t iconB);
    void SetTargetMarkerStyle(uint32_t id, uint32_t style);
    float GetShiftMarkerRadius(int32_t id);
    void SetShiftMarkerAnimationType(int32_t id, int32_t animType, float param);

    // Part 3 targets (000F07D6, 42 MinimapMarkerManager methods + 2 helpers)
    Vec4f GetMinimapMarkerPosition(uint32_t markerId);
    void SetMinimapMarkerPosition(uint32_t markerId, const Vec4f *pos);
    void SetMinimapMarkerHeading(uint32_t markerId, float heading);
    uint32_t *GetMinimapMarkerColourPtr(uint32_t markerId);
    bool8_t IsMinimapMarkerVisible(uint32_t markerId);
    void SetMinimapMarkerVisible(uint32_t markerId, bool8_t visible);
    void SetMinimapMarkerSize(uint32_t markerId, const Vec2f *sizeXy);
    uint32_t AllocMinimapMarkerId();

    Vec4f GetWorldMarkerPosition(uint32_t markerId);
    void SetWorldMarkerNoRollInheritance(uint32_t markerId, bool8_t noRollInheritance);
    void SetWorldMarkerHeading(uint32_t markerId, float heading);
    Vec4f *GetWorldMarkerColourPtr(uint32_t markerId);
    bool8_t IsWorldMarkerVisible(uint32_t markerId);
    uint64_t GetWorldMarkerModelUid(uint32_t markerId);
    void SetWorldMarkerUValue(uint32_t markerId, float uValue);
    void SetWorldMarkerVValue(uint32_t markerId, float vValue);
    uint32_t AllocWorldMarkerId();
    void SetWorldMarkerFadeState(uint32_t markerId, bool state);
    void DeleteWorldMarker(uint32_t markerId, bool immediate);

    Vec4f GetTargetMarkerPosition(uint32_t markerId);
    void SetTargetMarkerPosition(uint32_t markerId, const Vec4f *pos);
    TargetMarkerData *FindTargetMarkerData(uint32_t markerId);
    Vec4f *GetTargetMarkerColourPtr(uint32_t markerId);
    void SetTargetMarkerColour(uint32_t markerId, const Vec4f *colourRgba);
    bool8_t IsTargetMarkerVisible(uint32_t markerId);
    void SetTargetMarkerVisible(uint32_t markerId, bool8_t visible);
    uint32_t AllocTargetMarkerId();
    Vec2f GetTargetMarkerScreenPos(uint32_t markerId);
    void UpdateTargetMarkerNameplate(uint32_t markerId, int32_t playerSlot, const Vec4f *colour,
                                     Vec4f pos, bool onScreen, float alpha, float scale,
                                     bool showText, const Vec4f *screenRect, bool active);

    Vec4f GetShiftMarkerPosition(uint32_t markerId);
    void SetShiftMarkerPosition(uint32_t markerId, const Vec4f *pos);
    Vec4f *GetShiftMarkerColour(uint32_t markerId);
    void SetShiftMarkerColour(uint32_t markerId, const Vec4f *colour);
    bool8_t GetShiftMarkerVisible(uint32_t markerId);
    void SetShiftMarkerVisible(uint32_t markerId, bool8_t visible);
    uint32_t AllocShiftMarkerId();

    uint32_t AllocCheckpointMarkerId();
    void SetCheckpointMarkerPosition(uint32_t markerId, const Vec4f *pos);
    void SetCheckpointMarkerColour(uint32_t markerId, const Vec4f *colour);
    void SetCheckpointMarkerVisible(uint32_t markerId, bool8_t visible);
    Vec4f GetCheckpointMarkerPosition(uint32_t markerId);
    Vec4f *GetCheckpointMarkerColour(uint32_t markerId);
    bool8_t GetCheckpointMarkerVisible(uint32_t markerId);
};

DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_targetDefaultRadius) == 0x00008, mmm_target_def_rad);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_targetPriorityRadius) == 0x0000C, mmm_target_prio_rad);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_nextMinimapId) == 0x00010, mmm_next_minimap);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_nextWorldId) == 0x00014, mmm_next_world);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_nextTargetId) == 0x00018, mmm_next_target);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_nextShiftId) == 0x0001C, mmm_next_shift);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_nextCheckpointId) == 0x00020, mmm_next_checkpoint);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_minimapMarkerPool) == 0x00028, mmm_minimap_pool);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_minimapMarkerPool.m_buckets) == 0x2A338, mmm_minimap_buckets);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_minimapMarkerPool.m_listHead) == 0x2A97C, mmm_minimap_head);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_worldMarkerPool) == 0x2A988, mmm_world_pool);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_worldMarkerPool.m_buckets) == 0x39D58, mmm_world_buckets);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_worldMarkerPool.m_listHead) == 0x3A0A4, mmm_world_head);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_targetMarkerPool) == 0x3A0B0, mmm_target_pool);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_targetMarkerPool.m_buckets) == 0x3C6C0, mmm_target_buckets);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_targetMarkerPool.m_listHead) == 0x3C754, mmm_target_head);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_shiftMarkerPool) == 0x3C760, mmm_shift_pool);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_shiftMarkerPool.m_buckets) == 0x44AB0, mmm_shift_buckets);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_shiftMarkerPool.m_listHead) == 0x44DFC, mmm_shift_head);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_checkpointMarkerPool) == 0x44E08, mmm_checkpoint_pool);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_checkpointMarkerPool.m_listHead) == 0x47D20, mmm_checkpoint_head);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerManager, m_unk_47D28) == 0x47D28, mmm_unk_47d28);

// ---------------------------------------------------------------------------
// Consolidated from 000F07F1 (TU23_p2: World Markers Core, 6 additional funcs)
// ---------------------------------------------------------------------------

struct IdentityMat44 : public AIMat44 {
    __forceinline IdentityMat44() {
        SetIdentity();
    }
    __forceinline IdentityMat44(const AIMat44 &other) : AIMat44(other) {}
};

DSF_LAYOUT_ASSERT(sizeof(IdentityMat44) == 0x40, tu23_id_mat44_size);

struct __declspec(align(8)) Align8Vec2f {
    float x;
    float y;

    Align8Vec2f() {}
    Align8Vec2f(float px, float py) : x(px), y(py) {}
};

DSF_LAYOUT_ASSERT(sizeof(Align8Vec2f) == 0x08, tu23_a8vec2_size);

struct AttachedVehicleRef {
    GameVehicle *m_ptr;

    __forceinline AttachedVehicleRef() : m_ptr(0) {}
};

DSF_LAYOUT_ASSERT(sizeof(AttachedVehicleRef) == 0x04, tu23_att_veh_ref_size);

struct MinimapMarkerInitView {
    AIMat44     m_matA[2];          // +0x000 .. +0x080
    AIMat44     m_matB[2];          // +0x080 .. +0x100
    Vec4f       m_position;         // +0x100
    Vec4f       m_unk_110;          // +0x110
    Align8Vec2f m_sizeXy;           // +0x120
    uint64_t    m_modelUid;         // +0x128
    GameVehicle *m_attachedVehicle; // +0x130
    uint32_t    m_colourRgba8;      // +0x134
    uint32_t    m_vpColour[2];      // +0x138 .. +0x140
    float       m_heading;          // +0x140
    float       m_vpFloat144[2];    // +0x144 .. +0x14C
    uint32_t    m_pad_14C;          // +0x14C
    Align8Vec2f m_vpScale[2];       // +0x150 .. +0x160
    uint8_t     m_pad_160[0x37];    // +0x160 .. +0x197
    bool8_t     m_vpFlag197[2];     // +0x197 .. +0x199
    uint8_t     m_pad_199[0x07];    // +0x199 .. +0x1A0

    void InitViewportSlots();
};

DSF_LAYOUT_ASSERT(sizeof(MinimapMarkerInitView) == 0x1A0, tu23_mm_init_size);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerInitView, m_matB) == 0x080, tu23_mm_init_matb);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerInitView, m_colourRgba8) == 0x134, tu23_mm_init_col);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerInitView, m_vpColour) == 0x138, tu23_mm_init_vpcol);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerInitView, m_vpFloat144) == 0x144, tu23_mm_init_vpf);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerInitView, m_vpScale) == 0x150, tu23_mm_init_vps);
DSF_LAYOUT_ASSERT(offsetof(MinimapMarkerInitView, m_vpFlag197) == 0x197, tu23_mm_init_vpflag);

struct WorldMarkerPayload {
    IdentityMat44      m_worldMat;          // +0x000
    AIMat44            m_baseMat;           // +0x040
    Vec4f              m_position;          // +0x080
    Vec4f              m_offset;            // +0x090
    Vec4f              m_scale;             // +0x0A0
    MarkerModelUid     m_modelUid;          // +0x0B0
    AttachedVehicleRef m_attachedVehicle;   // +0x0B8
    Vec4f              m_colourRgba;        // +0x0BC
    float              m_heading;           // +0x0CC
    float              m_unk_0D0;           // +0x0D0
    float              m_unk_0D4;           // +0x0D4
    float              m_unk_0D8;           // +0x0D8
    float              m_unk_0DC;           // +0x0DC
    int32_t            m_willpower;         // +0x0E0
    bool8_t            m_visible;           // +0x0E4
    bool8_t            m_isVehicleAttached; // +0x0E5
    bool8_t            m_flag_0E6;          // +0x0E6
    bool8_t            m_flag_0E7;          // +0x0E7
    bool8_t            m_flag_0E8;          // +0x0E8
    bool8_t            m_flag_0E9;          // +0x0E9
    bool8_t            m_flag_0EA;          // +0x0EA
    bool8_t            m_flashEnabled;      // +0x0EB
    bool8_t            m_flag_0EC;          // +0x0EC
    bool8_t            m_flag_0ED;          // +0x0ED
    bool8_t            m_noRollInheritance; // +0x0EE
    uint8_t            m_pad_0EF;           // +0x0EF
    float              m_uValue;            // +0x0F0
    float              m_vValue;            // +0x0F4
    uint32_t           m_unk_0F8;           // +0x0F8
    uint32_t           m_unk_0FC;           // +0x0FC
    bool8_t            m_fadeState;         // +0x100
    uint8_t            m_pad_101[3];        // +0x101 .. +0x104
    float              m_unk_104;           // +0x104
    float              m_unk_108;           // +0x108
    MarkerAnimState    m_animState;         // +0x10C .. +0x128

    WorldMarkerPayload(
        const AIMat44 *baseMat, const Vec4f *pos, const Vec4f *offset, const Vec4f *scale,
        float heading, const Vec4f *colour, MarkerModelUid modelUid,
        bool8_t visible, bool8_t flagE6, bool8_t flagE7, bool8_t flagE8,
        float fD4, float fD8, float fDC, bool8_t flagE9, bool8_t flagEA,
        int32_t animType, int32_t introType, int32_t outroType, bool8_t startOutro,
        bool8_t flagEC, bool8_t flagED, float uValue, float vValue, uint32_t unkF8, uint32_t unkFC);
};

DSF_LAYOUT_ASSERT(sizeof(WorldMarkerPayload) == 0x128, tu23_wm_size);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerPayload, m_position) == 0x080, tu23_wm_pos);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerPayload, m_modelUid) == 0x0B0, tu23_wm_uid);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerPayload, m_colourRgba) == 0x0BC, tu23_wm_col);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerPayload, m_visible) == 0x0E4, tu23_wm_vis);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerPayload, m_fadeState) == 0x100, tu23_wm_fade);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerPayload, m_animState) == 0x10C, tu23_wm_anim);

struct TargetVec4 {
    float x;
    float y;
    float z;
    float w;

    TargetVec4() {}
    TargetVec4(float px, float py, float pz, float pw)
        : x(px), y(py), z(pz), w(pw) {}
};

DSF_LAYOUT_ASSERT(sizeof(TargetVec4) == 0x10, tu23_tvec4_size);

struct TargetMarkerPayload {
    const char        *m_text;                  // +0x000
    IdentityMat44      m_mat0;                  // +0x004 .. +0x044
    IdentityMat44      m_mat1;                  // +0x044 .. +0x084
    Vec4f              m_position;              // +0x084
    uint32_t           m_pad_094;               // +0x094
    MarkerModelUid     m_modelUid;              // +0x098
    AttachedVehicleRef m_attachedVehicle;       // +0x0A0
    Vec4f              m_colourRgba;            // +0x0A4
    float              m_radius;                // +0x0B4
    float              m_unk_0B8;               // +0x0B8
    float              m_unk_0BC;               // +0x0BC
    float              m_unk_0C0;               // +0x0C0
    float              m_unk_0C4;               // +0x0C4
    float              m_unk_0C8;               // +0x0C8
    float              m_animParam;             // +0x0CC
    float              m_nameplateScale;        // +0x0D0
    float              m_nameplateAlpha;        // +0x0D4
    int32_t            m_playerSlot;            // +0x0D8
    int32_t            m_unk_0DC;               // +0x0DC
    int32_t            m_unk_0E0;               // +0x0E0
    uint32_t           m_targetType;            // +0x0E4
    int32_t            m_animationType;         // +0x0E8
    int32_t            m_unk_0EC;               // +0x0EC
    int32_t            m_unk_0F0;               // +0x0F0
    int32_t            m_priorityRank;          // +0x0F4
    bool8_t            m_visible;               // +0x0F8
    bool8_t            m_isVehicleAttached;     // +0x0F9
    bool8_t            m_showDistance;          // +0x0FA
    bool8_t            m_flyFromPrompt;         // +0x0FB
    bool8_t            m_flag_0FC;              // +0x0FC
    bool8_t            m_flag_0FD;              // +0x0FD
    bool8_t            m_zapBackPrompt;         // +0x0FE
    bool8_t            m_zapBackPromptAboveCar; // +0x0FF
    bool8_t            m_flag_100;              // +0x100
    bool8_t            m_flag_101;              // +0x101
    bool8_t            m_hasText;               // +0x102
    bool8_t            m_flag_103;              // +0x103
    TargetVec4         m_screenRect;            // +0x104
    uint32_t           m_pad_114;               // +0x114
    Align8Vec2f        m_screenPos;             // +0x118

    TargetMarkerPayload(
        const char *text, const Vec4f *pos, float radius, float fB8, const Vec4f *colour,
        MarkerModelUid modelUid, bool8_t visible, bool8_t showDistance, bool8_t flyFromPrompt,
        bool8_t flagFD, bool8_t zapBackPrompt, bool8_t zapBackPromptAboveCar, bool8_t hasText,
        uint32_t targetType, int32_t animType, int32_t unkEC, int32_t unkF0,
        float animParam, int32_t unkDC, bool8_t flag103);
};

DSF_LAYOUT_ASSERT(sizeof(TargetMarkerPayload) == 0x120, tu23_tm_size);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerPayload, m_position) == 0x084, tu23_tm_pos);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerPayload, m_modelUid) == 0x098, tu23_tm_uid);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerPayload, m_colourRgba) == 0x0A4, tu23_tm_col);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerPayload, m_visible) == 0x0F8, tu23_tm_vis);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerPayload, m_screenRect) == 0x104, tu23_tm_rect);
DSF_LAYOUT_ASSERT(offsetof(TargetMarkerPayload, m_screenPos) == 0x118, tu23_tm_spos);

struct ShiftMarkerPayload {
    IdentityMat44      m_worldMat;          // +0x00
    Vec4f              m_position;          // +0x40
    MarkerModelUid     m_modelUid;          // +0x50
    AttachedVehicleRef m_attachedVehicle;   // +0x58
    Vec4f              m_colourRgba;        // +0x5C
    float              m_radius;            // +0x6C
    float              m_unk_70;            // +0x70
    float              m_unk_74;            // +0x74
    float              m_animParam;         // +0x78
    int32_t            m_unk_7C;            // +0x7C
    int32_t            m_unk_80;            // +0x80
    int32_t            m_unk_84;            // +0x84
    int32_t            m_animationType;     // +0x88
    int32_t            m_unk_8C;            // +0x8C
    int32_t            m_unk_90;            // +0x90
    bool8_t            m_visible;           // +0x94
    bool8_t            m_isVehicleAttached; // +0x95
    bool8_t            m_flag_96;           // +0x96
    bool8_t            m_flag_97;           // +0x97

    ShiftMarkerPayload(
        const Vec4f *pos, float radius, const Vec4f *colour, MarkerModelUid modelUid,
        bool8_t visible, int32_t animType, int32_t unk8C, int32_t unk90,
        float animParam, int32_t unk80);
};

DSF_LAYOUT_ASSERT(sizeof(ShiftMarkerPayload) == 0x98, tu23_sm_size);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerPayload, m_position) == 0x40, tu23_sm_pos);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerPayload, m_modelUid) == 0x50, tu23_sm_uid);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerPayload, m_colourRgba) == 0x5C, tu23_sm_col);
DSF_LAYOUT_ASSERT(offsetof(ShiftMarkerPayload, m_visible) == 0x94, tu23_sm_vis);

struct MinimapMarkerPoolOps : public MarkerHashPool<MinimapMarkerNode, 400, 401> {
    MinimapMarkerPoolIter EraseMinimapNode(MinimapMarkerPoolIter it);
};

DSF_LAYOUT_ASSERT(sizeof(MinimapMarkerPoolOps) == sizeof(MarkerHashPool<MinimapMarkerNode, 400, 401>), tu23_mm_pool_ops_size);

struct TargetMarkerPoolOps : public MarkerHashPool<TargetMarkerNode, 32, 37> {
    TargetMarkerPoolIter EraseTargetNode(TargetMarkerPoolIter it);
};

DSF_LAYOUT_ASSERT(sizeof(TargetMarkerPoolOps) == sizeof(MarkerHashPool<TargetMarkerNode, 32, 37>), tu23_tm_pool_ops_size);

#endif // DSF_MINIMAP_MINIMAP_MARKER_MANAGER_H
