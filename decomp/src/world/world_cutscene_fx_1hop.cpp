#include "world/PedestrianEvalScratch.h"
#include "common/GameWorldCoordinator.h"
#include "common/dsf_base.h"
#include "common/ScalarFloatInVec.h"
#include "world/WorldCutsceneFx1Hop.h"

static __forceinline void SetScalarSSE(float &dst, ScalarFloatInVec val) {
    dst = val;
}

static __forceinline Vec4Ex MakeVec4Ex(float x, float y, float z, float w) {
    Vec4Ex v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

// FUNCTION: DRIVER 0x00592680
bool BallisticPropFragment::Init(const void *params) {
    const BallisticPropInitParams *p = static_cast<const BallisticPropInitParams *>(params);
    m_worldMat = p->m_worldMat;
    SetScalarSSE(m_vel[0], ScalarFloatInVec(p->m_vel.x));
    SetScalarSSE(m_vel[1], ScalarFloatInVec(p->m_vel.y));
    SetScalarSSE(m_vel[2], ScalarFloatInVec(p->m_vel.z));
    SetScalarSSE(m_angVel[0], ScalarFloatInVec(p->m_angVel.x));
    SetScalarSSE(m_angVel[1], ScalarFloatInVec(p->m_angVel.y));
    SetScalarSSE(m_angVel[2], ScalarFloatInVec(p->m_angVel.z));
    m_modelUid = p->m_modelUid;
    m_modelUidIndex.Set(p->m_modelUid);
    m_remainingTicks = 0;
    m_ownerTag = p->m_ownerTag;
    m_lifetime = p->m_lifetime;
    m_flag90 = p->m_flag80;
    m_pivot = p->m_pivot;
    Vec4Ex *pivot = &m_pivot;
    m_negPivot = MakeVec4Ex(-pivot->x, -pivot->y, -pivot->z, 1.0f);
    m_worldMat.row3 = m_worldMat.TransformVec4(*pivot);
    return true;
}

// FUNCTION: DRIVER 0x005AE5E0
CameraSceneOutput::CameraSceneOutput() {
    m_fovRadians = 1.308f;
    Mat44fOps id;
    id.SetIdentity();
    m_worldMatrix = id;
    id.SetIdentity();
    m_prevWorldMatrix = id;
    m_upVector = Vec4fInit(0.0f, 1.0f, 0.0f, 0.0f);
    m_behaviourType = 0;
    *static_cast<volatile uint32_t *>(&m_extraParam438) = 0;
}

// FUNCTION: DRIVER 0x00499EC0
void GameWorldCoordinator::TickPausedClock() {
    m_simTime += 1.0f / 120.0f;
}

struct KeyframeTrack {
    uint8_t m_pad00[0x0C];
    float m_duration;
    uint8_t m_pad10[0x0C];

    void Reset();
};

DSF_LAYOUT_ASSERT(sizeof(KeyframeTrack) == 0x1C, keyframe_track_size);
DSF_LAYOUT_ASSERT(offsetof(KeyframeTrack, m_duration) == 0x0C, keyframe_duration);

// FUNCTION: DRIVER 0x00596AC0
void KeyframeTrack::Reset() {
    m_duration = 0.0f;
}

// FUNCTION: DRIVER 0x0057D720
PedestrianEvalScratch *PedestrianEvalScratch::Reset() {
    Vec4f zero = {0.0f, 0.0f, 0.0f, 0.0f};
    steer = zero;
    dir = zero;
    pos = zero;
    right = zero;
    PedestrianEventId empty = {0};
    eventHash = empty;
    stateHash = empty;
    collidedLayer = -1;
    turnAngle = 6.2831855f;
    return this;
}
