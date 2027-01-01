#ifndef DSF_DECOMP_REPLAY_VEHICLE_EFFECTS_H
#define DSF_DECOMP_REPLAY_VEHICLE_EFFECTS_H

#include "replay/ReplayPackedTypes.h"

struct ReplayVehicleEffect {
    uint32_t   m_replayVehicleId; // +0x00 (node+0x08)
    PackedVec4 m_vec4;            // +0x04 (node+0x0C)
    uint32_t   m_effectId;        // +0x14 (node+0x1C)
    uint32_t   m_unk18;           // +0x18 (node+0x20)
    float      m_param;           // +0x1C (node+0x24)
    bool8_t    m_flag20;          // +0x20 (node+0x28)
    uint8_t    m_pad_21[3];       // +0x21
};

struct ReplayVehicleEffectNode;

// The iterator helpers and PushBack exchange intrusive links by pointer.
// Only a pool slot has a payload. The sentinel is just the two links.
template <>
struct IntrusiveNode<ReplayVehicleEffect> {
    union {
        IntrusiveNode *prev;
        ReplayVehicleEffectNode *nextFree;
    };
    IntrusiveNode *next;
};

typedef IntrusiveNode<ReplayVehicleEffect> ReplayVehicleEffectLink;

struct ReplayVehicleEffectNode : ReplayVehicleEffectLink {
    ReplayVehicleEffect value;
};

struct ReplayVehicleEffectIterator {
    ReplayVehicleEffectLink *m_node;

    bool operator==(const ReplayVehicleEffectIterator &rhs) const {
        return m_node == rhs.m_node;
    }
    bool operator!=(const ReplayVehicleEffectIterator &rhs) const {
        return m_node != rhs.m_node;
    }
    ReplayVehicleEffectIterator &operator++() {
        m_node = m_node->next;
        return *this;
    }
    ReplayVehicleEffectIterator operator++(int) {
        ReplayVehicleEffectIterator tmp = *this;
        m_node = m_node->next;
        return tmp;
    }
    ReplayVehicleEffect &operator*() const {
        return static_cast<ReplayVehicleEffectNode *>(m_node)->value;
    }
};

struct MatchReplayVehicleId {
    uint32_t m_vehicleId;

    bool operator()(const ReplayVehicleEffect &entry) const {
        return m_vehicleId == entry.m_replayVehicleId;
    }
};

#include "common/UncheckedIteratorTag.h"

extern ReplayVehicleEffectIterator __cdecl ReplayVehicleEffects_CompactCopy(
    ReplayVehicleEffectIterator first,
    ReplayVehicleEffectIterator last,
    ReplayVehicleEffectIterator dst,
    MatchReplayVehicleId pred,
    UncheckedIteratorTag tag);

ReplayVehicleEffectIterator __cdecl ReplayVehicleEffectsList_RemoveByVehicle(
    ReplayVehicleEffectIterator first,
    ReplayVehicleEffectIterator last,
    MatchReplayVehicleId pred);

#include <stddef.h>
#define DSF_REPLAY_VEH_EFFECTS_STATIC_ASSERT(cond, name) typedef char dsf_replay_veh_effects_sa_##name[(cond) ? 1 : -1]
DSF_REPLAY_VEH_EFFECTS_STATIC_ASSERT(sizeof(ReplayVehicleEffect) == 0x24, ReplayVehicleEffect_size);
DSF_REPLAY_VEH_EFFECTS_STATIC_ASSERT(offsetof(ReplayVehicleEffect, m_replayVehicleId) == 0, ReplayVehicleEffect_m_replayVehicleId);
DSF_REPLAY_VEH_EFFECTS_STATIC_ASSERT(offsetof(ReplayVehicleEffect, m_vec4) == 0x04, ReplayVehicleEffect_m_vec4);
DSF_REPLAY_VEH_EFFECTS_STATIC_ASSERT(offsetof(ReplayVehicleEffect, m_effectId) == 0x14, ReplayVehicleEffect_m_effectId);
DSF_REPLAY_VEH_EFFECTS_STATIC_ASSERT(offsetof(ReplayVehicleEffect, m_param) == 0x1C, ReplayVehicleEffect_m_param);
DSF_REPLAY_VEH_EFFECTS_STATIC_ASSERT(offsetof(ReplayVehicleEffect, m_flag20) == 0x20, ReplayVehicleEffect_m_flag20);
#undef DSF_REPLAY_VEH_EFFECTS_STATIC_ASSERT

#endif
