#ifndef DSF_ZAP_CAMERA_ROAD_BOUNDARY_CONTROLLER_H
#define DSF_ZAP_CAMERA_ROAD_BOUNDARY_CONTROLLER_H

#include "dsf_decomp.h"
#include "zap/ZapComponentBase.h"
#include <stddef.h>

class PlayerZapController;

struct CameraSweepResult {
    uint8_t m_data[0x64];
    bool8_t m_hit; // +0x64
    uint8_t m_pad_65[3];
};

class ZapCameraRoadBoundaryController : public ZapComponentBase {
public:
    ZapCameraRoadBoundaryController();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapCameraRoadBoundaryController();
    virtual void Update();

    ZapCameraRoadBoundaryController *ScalarDeletingDtor(uint32_t flags);
    CameraSweepResult SweepCameraSegment(Vec4f startPos, Vec4f endPos);
    bool CanCameraMoveToPosition(const Vec4f &startPos, const Vec4f &endPos);
    void ResolveCollision();

    int32_t m_collisionState;  // +0x14
    float   m_cooldownElapsed; // +0x18
    bool8_t m_flag1C;          // +0x1C
    uint8_t m_pad_1D[3];
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_ZCRBC_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(CameraSweepResult) == 0x68, zcrbc_sweep_size);
DSF_LAYOUT_ASSERT(sizeof(ZapCameraRoadBoundaryController) == 0x20, zcrbc_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(ZapCameraRoadBoundaryController, m_collisionState) == 0x14, zcrbc_state);
DSF_LAYOUT_ASSERT(offsetof(ZapCameraRoadBoundaryController, m_flag1C) == 0x1C, zcrbc_flag1c);
#endif
#ifdef DSF_LOCAL_ZCRBC_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_ZCRBC_ASSERT
#endif

#endif // DSF_ZAP_CAMERA_ROAD_BOUNDARY_CONTROLLER_H
