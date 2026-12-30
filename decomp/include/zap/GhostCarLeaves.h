#ifndef DSF_SPIKE_000F07DF_GHOST_CAR_LEAVES_H
#define DSF_SPIKE_000F07DF_GHOST_CAR_LEAVES_H

#include "common/dsf_base.h"
#include "common/DeletionListenerPtr.h"
#include "network/NetReplicatedBase.h"
#include <stddef.h>

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}

inline void __cdecl operator delete(void *, void *) {
}

class GameVehicle {
public:
    void *m_vftable; // +0x00

    // Matched: game_vehicle_kinematics.cpp (0x008D67F0), game_vehicle_ext.cpp (0x008D3880)
    // Existing unresolved: ?ClearTrailerSyncFlags@GameVehicle@@QAEXE@Z (0x008CDF70)
    void SetHideFlagBit2(bool hide);
    void ClearTrailerSyncFlags(uint8_t mask);
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

class IVehicleDeletionListener {
public:
    void *m_vftable; // +0x00
};

// 16-byte Vec4 wrapper with Vec4f-backed operator= (matches VC9 GhostCarSettings & DynamicLightDesc ctor codegen)
struct GhostCarVec4 {
    Vec4f v;

    GhostCarVec4() {}
    GhostCarVec4(float a, float b, float c, float d) {
        v.x = a;
        v.y = b;
        v.z = c;
        v.w = d;
    }

    GhostCarVec4 &operator=(const GhostCarVec4 &rhs) {
        v = rhs.v;
        return *this;
    }
};

struct GhostCarSettings {
    GhostCarVec4 m_field00;               // +0x00
    GhostCarVec4 m_flashColor;            // +0x10 (GhostCarManager + 0x18)
    float    m_bboxPadding;           // +0x20 (GhostCarManager + 0x28)
    float    m_releaseDistanceMargin; // +0x24 (GhostCarManager + 0x2C)
    int32_t  m_flashParamA;           // +0x28
    int32_t  m_flashParamB;           // +0x2C
    int32_t  m_flashParamC;           // +0x30
    int32_t  m_luaOnAddCallbackRef;   // +0x34 (GhostCarManager + 0x3C)
    uint32_t m_excludedModelId;       // +0x38 (GhostCarManager + 0x40)

    GhostCarSettings();
};

struct ActiveGhostEntry {
    GameVehicle *m_vehicle; // +0x00
    uint32_t     m_state;   // +0x04
};

template <typename T>
struct GhostPoolIter {
    PoolNode<T> *node;

    GhostPoolIter() : node(0) {}
    GhostPoolIter(PoolNode<T> *n) : node(n) {}
};

template <typename T, int Capacity>
struct GhostFixedPoolList : public PoolStorageBase<T, Capacity>, public PoolListBase<T> {
    typedef PoolNode<T> Node;
    typedef GhostPoolIter<T> Iter;

    __forceinline GhostFixedPoolList() : PoolStorageBase<T, Capacity>() {
        this->next = End();
        this->prev = End();
    }

    GhostFixedPoolList(const GhostFixedPoolList &src);

    __forceinline Node *Begin() { return this->next; }
    __forceinline const Node *Begin() const { return this->next; }
    __forceinline Node *End() { return reinterpret_cast<Node *>(&this->prev); }
    __forceinline const Node *End() const { return reinterpret_cast<const Node *>(&this->prev); }

    __forceinline void ClearStorage() {
        this->pool_free_head = reinterpret_cast<Node *>(this->storage);
        this->free_count = 0;
        this->active_count = 0;
        Node *end = End();
        this->next = end;
        this->prev = end;
    }

    __forceinline Node *EraseNode(Node *node) {
        Node *prev = node->prev;
        Node *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = this->pool_free_head;
        ++this->free_count;
        --this->active_count;
        this->pool_free_head = node;
        return next;
    }

    __forceinline void PushBackWithTail(Node *&tail, Node *end, const T &val) {
        Node *node = this->pool_free_head;
        if (this->free_count != 0) {
            Node *nextFree = node->prev;
            new (&node->value) T(val);
            --this->free_count;
            this->pool_free_head = nextFree;
        } else {
            new (&node->value) T(val);
            ++this->pool_free_head;
        }
        ++this->active_count;
        node->prev = tail;
        node->next = end;
        tail->next = node;
        this->prev = node;
        tail = node;
    }

    void CopyVehicleNodeList(Iter firstNode, Iter sentinelNode);
};

typedef GhostFixedPoolList<ActiveGhostEntry, 10> ActiveGhostVehicleList;
typedef GhostFixedPoolList<GameVehicle *, 5>     CandidateOverrideVehicleList;
typedef GhostFixedPoolList<GameVehicle *, 64>    CandidateQueryVehicleList;

class GhostCarManager : public IVehicleDeletionListener {
public:
    void                        *m_collisionFilterVftable;    // +0x04
    GhostCarSettings             m_settings;                  // +0x08..+0x43
    ActiveGhostVehicleList       m_activeGhostList;           // +0x44..+0xF7 (sentinel @ +0xF0)
    GameVehicle                 *m_focusVehicle;              // +0xF8
    uint8_t                      m_proximityList[0x33C];      // +0xFC..+0x437
    CandidateOverrideVehicleList m_overriddenCandidateList;   // +0x438..+0x487 (sentinel @ +0x480)
    uint8_t                      m_field488;                  // +0x488
    bool8_t                      m_useOverriddenCandidateList;// +0x489
    uint8_t                      m_pad_48A[2];                // +0x48A..+0x48B

    void ClearAllGhostVehicles();
    void ClearCandidateVehicleToOverriddenLogicList();
};

DSF_LAYOUT_ASSERT(sizeof(GhostCarSettings) == 0x3C, gc_settings_size);
DSF_LAYOUT_ASSERT(offsetof(GhostCarSettings, m_flashColor) == 0x10, gc_settings_flash);
DSF_LAYOUT_ASSERT(offsetof(GhostCarSettings, m_bboxPadding) == 0x20, gc_settings_pad);
DSF_LAYOUT_ASSERT(offsetof(GhostCarSettings, m_excludedModelId) == 0x38, gc_settings_excl);

DSF_LAYOUT_ASSERT(sizeof(ActiveGhostEntry) == 8, gc_active_entry_size);
DSF_LAYOUT_ASSERT(sizeof(ActiveGhostVehicleList) == 0xB4, gc_active_list_size);
DSF_LAYOUT_ASSERT(sizeof(CandidateOverrideVehicleList) == 0x50, gc_cand_override_list_size);
DSF_LAYOUT_ASSERT(sizeof(CandidateQueryVehicleList) == 0x314, gc_cand_query_list_size);

DSF_LAYOUT_ASSERT(offsetof(GhostCarManager, m_settings) == 0x08, gc_mgr_settings);
DSF_LAYOUT_ASSERT(offsetof(GhostCarManager, m_activeGhostList) == 0x44, gc_mgr_active_list);
DSF_LAYOUT_ASSERT(offsetof(GhostCarManager, m_focusVehicle) == 0xF8, gc_mgr_focus_veh);
DSF_LAYOUT_ASSERT(offsetof(GhostCarManager, m_overriddenCandidateList) == 0x438, gc_mgr_cand_list);
DSF_LAYOUT_ASSERT(offsetof(GhostCarManager, m_useOverriddenCandidateList) == 0x489, gc_mgr_use_overridden);

#endif // DSF_SPIKE_000F07DF_GHOST_CAR_LEAVES_H
