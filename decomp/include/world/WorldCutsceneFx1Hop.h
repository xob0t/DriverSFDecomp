#ifndef DSF_SPIKE_000F07D2_WORLD_CUTSCENE_FX_1HOP_H
#define DSF_SPIKE_000F07D2_WORLD_CUTSCENE_FX_1HOP_H

#include "dsf_decomp.h"
#include "ai/AIMat44.h"
#include "common/Vec4fInit.h"
#include "render/Vec4Ex.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// ============================================================================
// Callee declarations (canonical matched & Wave 7/8 COFF signatures)
// ============================================================================

// 0x00408F70 (000F07C4): ?TransformVec4@Mat44Ex@@QBE?AUVec4Ex@@ABU2@@Z
struct Mat44Ex {
    Vec4Ex row0;
    Vec4Ex row1;
    Vec4Ex row2;
    Vec4Ex row3;

    Vec4Ex TransformVec4(const Vec4Ex &v) const;
};

// 0x00494390 (000F07C3): ?Insert@UidTable@@QAEH_K@Z
// Confirmed global g_UidTable @ 0x00FEE178 (symbols/globals.jsonl, TrafficLaneMovie.h, SkyDomeAnimatedProp.h)
struct UidTable {
    uint64_t m_entries[1];
    int32_t Insert(uint64_t uid);
};
extern UidTable g_UidTable;

// ============================================================================
// BallisticPropFragment (0x00592680)
// ============================================================================

struct BallisticPropInitParams {
    Mat44Ex  m_worldMat;  // +0x00..+0x3F
    Vec4f    m_vel;       // +0x40..+0x4F
    Vec4f    m_angVel;    // +0x50..+0x5F
    Vec4Ex   m_pivot;     // +0x60..+0x6F
    uint64_t m_modelUid;  // +0x70..+0x77
    uint32_t m_ownerTag;  // +0x78
    float    m_lifetime;  // +0x7C
    bool8_t  m_flag80;    // +0x80
    uint8_t  m_pad81[7];
};

struct UidTableHandle {
    int32_t m_index;

    __forceinline void Set(uint64_t uid) {
        m_index = g_UidTable.Insert(uid);
    }
};

struct BallisticPropFragment {
    Mat44Ex        m_worldMat;       // +0x00..+0x3F
    Vec4Ex         m_pivot;          // +0x40..+0x4F
    Vec4Ex         m_negPivot;       // +0x50..+0x5F
    float          m_vel[3];         // +0x60..+0x6B
    float          m_angVel[3];      // +0x6C..+0x77
    uint64_t       m_modelUid;       // +0x78..+0x7F
    UidTableHandle m_modelUidIndex;  // +0x80
    int32_t        m_remainingTicks; // +0x84
    uint32_t       m_ownerTag;       // +0x88
    float          m_lifetime;       // +0x8C
    bool8_t        m_flag90;         // +0x90
    uint8_t        m_pad91[7];       // +0x91..+0x97 (total 0x98, align 8)

    bool Init(const void *params);
};

// ============================================================================
// CameraSceneOutput (0x005AE5E0)
// ============================================================================

struct CameraSceneOutput {
    float   m_fovRadians;      // +0x00
    AIMat44 m_worldMatrix;     // +0x04..+0x43
    AIMat44 m_prevWorldMatrix; // +0x44..+0x83
    Vec4f   m_upVector;        // +0x84..+0x93
    int32_t m_behaviourType;   // +0x94
    uint32_t m_extraParam438;  // +0x98

    CameraSceneOutput();
};

DSF_LAYOUT_ASSERT(sizeof(Mat44Ex) == 0x40, wcf_mat44ex_size);
DSF_LAYOUT_ASSERT(offsetof(Mat44Ex, row3) == 0x30, wcf_mat44ex_row3);
DSF_LAYOUT_ASSERT(sizeof(BallisticPropInitParams) == 0x88, bpip_size);
DSF_LAYOUT_ASSERT(offsetof(BallisticPropInitParams, m_flag80) == 0x80, bpip_flag80);
DSF_LAYOUT_ASSERT(sizeof(BallisticPropFragment) == 0x98, bpf_size);
DSF_LAYOUT_ASSERT(offsetof(BallisticPropFragment, m_pivot) == 0x40, bpf_pivot);
DSF_LAYOUT_ASSERT(offsetof(BallisticPropFragment, m_negPivot) == 0x50, bpf_negpivot);
DSF_LAYOUT_ASSERT(offsetof(BallisticPropFragment, m_vel) == 0x60, bpf_vel);
DSF_LAYOUT_ASSERT(offsetof(BallisticPropFragment, m_angVel) == 0x6C, bpf_angvel);
DSF_LAYOUT_ASSERT(offsetof(BallisticPropFragment, m_modelUid) == 0x78, bpf_uid);
DSF_LAYOUT_ASSERT(offsetof(BallisticPropFragment, m_modelUidIndex) == 0x80, bpf_uididx);
DSF_LAYOUT_ASSERT(offsetof(BallisticPropFragment, m_lifetime) == 0x8C, bpf_life);
DSF_LAYOUT_ASSERT(offsetof(BallisticPropFragment, m_flag90) == 0x90, bpf_flag90);
DSF_LAYOUT_ASSERT(offsetof(CameraSceneOutput, m_worldMatrix) == 0x04, cso_wmat);
DSF_LAYOUT_ASSERT(offsetof(CameraSceneOutput, m_prevWorldMatrix) == 0x44, cso_pmat);
DSF_LAYOUT_ASSERT(offsetof(CameraSceneOutput, m_upVector) == 0x84, cso_up);
DSF_LAYOUT_ASSERT(sizeof(CameraSceneOutput) == 0x9C, cso_size);

#endif // DSF_SPIKE_000F07D2_WORLD_CUTSCENE_FX_1HOP_H
