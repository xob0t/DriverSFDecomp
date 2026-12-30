#ifndef DSF_LUACBRACEINFRALEAVES_H
#define DSF_LUACBRACEINFRALEAVES_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "common/dsf_base.h"
#include "common/RaceHandle.h"
#include "common/RoadSegment.h"
#include "lua/LuaVec4f.h"
#include "lua/LuaScriptBindingManager.h"
#include "network/CallbackTrackerList.h"
#include "world/SpoolCentrePos.h"
#include <stddef.h>
#include <new>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class ILuaReflectionModule;
class GameVehicle;
struct ShiftTerrainManager;

// =========================================================================
// 1. LuaScriptBindingManager (Engine+0x3D4, slot 0xF5)
// =========================================================================
// =========================================================================
// 2. CallbackHandle (paired with network/CallbackTrackerList.h)
// =========================================================================
#pragma pack(push, 4)
struct CallbackHandle {
    void                *m_target;     // +0x00
    uint32_t             m_context[2]; // +0x04..+0x0B
    void                *m_thunk;      // +0x0C
    CallbackTrackerList *m_tracker;    // +0x10

    __forceinline void Clear() {
        if (m_tracker != 0) {
            m_tracker->UnregisterHandle(this);
            m_tracker = 0;
        }
        m_thunk = 0;
    }
};
#pragma pack(pop)

DSF_LAYOUT_ASSERT(sizeof(CallbackHandle) == 0x14, cb_handle_size);
DSF_LAYOUT_ASSERT(offsetof(CallbackHandle, m_thunk) == 0x0C, cb_handle_thunk);
DSF_LAYOUT_ASSERT(offsetof(CallbackHandle, m_tracker) == 0x10, cb_handle_tracker);

// =========================================================================
// 3. RaceInstance & RaceManager (Engine+0x6A8, slot 0x1AA)
// =========================================================================
#include "common/RaceInstance.h"

class RaceManager {
public:
    FixedPoolList<RaceInstance *, 20> m_races;         // +0x000..+0x103
    bool8_t                           m_isInitialized; // +0x104
    uint8_t                           m_pad_105[3];    // +0x105..+0x107

    RaceHandle FindRaceById(const int32_t &raceId) const;
};

DSF_LAYOUT_ASSERT(offsetof(RaceManager, m_races) == 0x000, rm_races);
DSF_LAYOUT_ASSERT(sizeof(FixedPoolList<RaceInstance *, 20>) == 0x104, rm_races_size);
DSF_LAYOUT_ASSERT(offsetof(RaceManager, m_isInitialized) == 0x104, rm_init);
DSF_LAYOUT_ASSERT(sizeof(RaceManager) == 0x108, rm_size);

// =========================================================================
// 4. BlockedLanePool144 (matches minimap/TrafficRoadSelector.h)
// =========================================================================
struct BlockedLaneEntry {
    RoadSegment *m_roadSegment; // +0x00
    uint32_t     m_direction;   // +0x04
    uint8_t      m_laneIndex;   // +0x08
    uint8_t      m_pad_09[3];   // +0x09
};

DSF_LAYOUT_ASSERT(sizeof(BlockedLaneEntry) == 0x0C, ble_size);

struct BlockedLanePool144 {
    IntrusiveNode<BlockedLaneEntry>         *m_poolFreeHead; // +0x000
    uint32_t                                 m_freeCount;    // +0x004
    uint32_t                                 m_activeCount;  // +0x008
    IntrusiveNode<BlockedLaneEntry>          m_nodes[144];   // +0x00C..+0xB4B
    IntrusiveListSentinel<BlockedLaneEntry>  m_sentinel;     // +0xB4C..+0xB53

    IntrusiveNode<BlockedLaneEntry> *AllocNode(const BlockedLaneEntry &entry);
};

DSF_LAYOUT_ASSERT(sizeof(IntrusiveNode<BlockedLaneEntry>) == 0x14, ble_node_size);
DSF_LAYOUT_ASSERT(sizeof(BlockedLanePool144) == 0xB54, blp_size);

// =========================================================================
// 5. UidTable (g_UidTable at 0x00FEE178; pure-thiscall hash table, 85000 cap)
// =========================================================================
class UidTable {
public:
    enum {
        kCapacity = 85000,         // 0x14C08
        kInvalidIndex = 0xFFFFFFFFu
    };

    uint64_t m_entries[kCapacity]; // +0x000000..+0x0A603F
    uint32_t m_next[kCapacity];    // +0x0A6040..+0x0F905F
    uint32_t m_buckets[kCapacity]; // +0x0F9060..+0x14C07F
    uint32_t m_values[kCapacity];  // +0x14C080..+0x19F09F
    uint32_t m_freeHead;           // +0x19F0A0
    uint32_t m_count;              // +0x19F0A4

    int32_t Insert(uint64_t uid);
    void Remove(uint64_t uid);
};

DSF_LAYOUT_ASSERT(offsetof(UidTable, m_entries) == 0x000000, uidt_entries);
DSF_LAYOUT_ASSERT(offsetof(UidTable, m_next) == 0x0A6040, uidt_next);
DSF_LAYOUT_ASSERT(offsetof(UidTable, m_buckets) == 0x0F9060, uidt_buckets);
DSF_LAYOUT_ASSERT(offsetof(UidTable, m_values) == 0x14C080, uidt_values);
DSF_LAYOUT_ASSERT(offsetof(UidTable, m_freeHead) == 0x19F0A0, uidt_free_head);
DSF_LAYOUT_ASSERT(offsetof(UidTable, m_count) == 0x19F0A4, uidt_count);
DSF_LAYOUT_ASSERT(sizeof(UidTable) == 0x19F0A8, uidt_size);

// =========================================================================
// 6. SpoolCentre & SpoolCentreManager (Engine+0x210, slot 0x084)
// =========================================================================
struct SpoolCentre {
    SpoolCentrePos       m_curXz;          // +0x00
    SpoolCentrePos       m_targetXz;       // +0x08
    ShiftTerrainManager *m_terrainManager; // +0x10
    int32_t              m_gridWidth;      // +0x14
    int32_t              m_gridHeight;     // +0x18
    float                m_cellSize;       // +0x1C
    float                m_cellHalfDiag;   // +0x20
    float                m_radiusScale;    // +0x24
    uint8_t              m_active;         // +0x28
    uint8_t              m_cellsReset;     // +0x29
    bool                 m_isNonSim;       // +0x2A
    uint8_t              m_pad_2B[5];      // +0x2B..+0x2F (8B align from SpoolCentrePos)
};

DSF_LAYOUT_ASSERT(offsetof(SpoolCentre, m_curXz) == 0x00, sc_cur_xz);
DSF_LAYOUT_ASSERT(offsetof(SpoolCentre, m_targetXz) == 0x08, sc_target_xz);
DSF_LAYOUT_ASSERT(offsetof(SpoolCentre, m_isNonSim) == 0x2A, sc_is_non_sim);

struct SpoolCentreSlot {
    LuaVec4f     m_position;       // +0x00
    SpoolCentre *m_centre;         // +0x10
    GameVehicle *m_attachment;     // +0x14
    uint8_t      m_cameraTracking; // +0x18
    uint8_t      m_pad_19[3];      // +0x19..+0x1B
};

DSF_LAYOUT_ASSERT(offsetof(SpoolCentre, m_radiusScale) == 0x24, sc_radius_scale);
DSF_LAYOUT_ASSERT(offsetof(SpoolCentreSlot, m_attachment) == 0x14, scs_attachment);
DSF_LAYOUT_ASSERT(offsetof(SpoolCentreSlot, m_cameraTracking) == 0x18, scs_tracking);
DSF_LAYOUT_ASSERT(sizeof(SpoolCentreSlot) == 0x1C, scs_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolCentreSlot, m_position) == 0x00, scs_pos);
DSF_LAYOUT_ASSERT(offsetof(SpoolCentreSlot, m_centre) == 0x10, scs_centre);

class SpoolCentreManager {
public:
    SpoolCentreSlot m_slots[2];   // +0x00..+0x37
    uint32_t        m_slotCount;  // +0x38

    void SetNonSimSpoolCentre(int32_t slot, bool nonSim);
    LuaVec4f GetPosition(int32_t slot);
    void UpdateSpoolCentre(float x, float y, float z, int32_t slot);
    bool IsSlotActive(int32_t slot) const;
    void SetRadiusScale(float scale, int32_t slot);
    float GetRadiusScale(int32_t slot) const;
    void SetSpoolCentreAttachment(GameVehicle *vehicle, int32_t slot);
    void SetCameraTracking(uint8_t enabled, int32_t slot);
    uint8_t IsCameraTrackingEnabled(int32_t slot) const;
};

DSF_LAYOUT_ASSERT(offsetof(SpoolCentreManager, m_slots) == 0x00, scm_slots);
DSF_LAYOUT_ASSERT(offsetof(SpoolCentreManager, m_slotCount) == 0x38, scm_count);
DSF_LAYOUT_ASSERT(sizeof(SpoolCentreManager) == 0x3C, scm_size);

#endif // DSF_LUACBRACEINFRALEAVES_H
