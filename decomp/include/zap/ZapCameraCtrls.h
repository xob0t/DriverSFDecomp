#ifndef DSF_DECOMP_ZAP_CAMERA_CTRLS_H
#define DSF_DECOMP_ZAP_CAMERA_CTRLS_H

#include "dsf_decomp.h"
#include "zap/ZapCamera.h"
#include "zap/ZapComponentBase.h"

class GameVehicle;
class PlayerZapController;

static inline Vec4f Vec4MakeZero() {
    Vec4f v = { 0.0f, 0.0f, 0.0f, 0.0f };
    return v;
}

static inline Vec4f Vec4MakeOrigin() {
    Vec4f v = { 0.0f, 0.0f, 0.0f, 1.0f };
    return v;
}

#include "zap/ZapVec4Helpers.h"
#include "zap/AsymmetricFloatFilter.h"

#include "common/IActiveLifeBehaviour.h"

class IVehicleListener : public IActiveLifeBehaviour {
public:
    virtual void OnVehicleDeleted(GameVehicle *veh) = 0;
};

class ZapRoadTracker : public ZapComponentBase {
public:
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapRoadTracker();
    virtual void Update();

    ZapRoadTracker *ScalarDeletingDtor(uint32_t flags);

    Vec4f GetRoadSamplePos() const {
        return m_roadSamplePos;
    }

    uint8_t  m_lastProbeResult[0x44];    // +0x14..+0x57
    uint32_t m_roadProjection0;          // +0x58
    uint32_t m_roadProjection1;          // +0x5C
    Vec4f    m_roadSamplePos;            // +0x60..+0x6F (PlayerZapController+0x64..+0x73)
    uint8_t  m_roadProjectionTail[0x18]; // +0x70..+0x87
    float    m_distanceAlongRoad;        // +0x88
    float    m_lateralRoadOffset;        // +0x8C
    Vec4f    m_projectedRoadPos;         // +0x90..+0x9F
    uint8_t  m_pad_A0[0x10];             // +0xA0..+0xAF
    void    *m_cachedRoadSegment;        // +0xB0
    uint16_t m_cachedRoadId;             // +0xB4
    uint8_t  m_pad_B6[0x0A];             // +0xB6..+0xBF
};

class PlayerZapController {
public:
    uint8_t        m_pad_00[0x04];
    ZapRoadTracker m_roadTracker; // +0x04..+0xC3
    uint8_t        m_pad_C4[0xE20]; // +0xC4..+0xEE3 (PC 1.04 sizeof == 0xEE4)
};

class ZapCameraHeightController : public ZapComponentBase {
public:
    ZapCameraHeightController();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapCameraHeightController();
    virtual void Update();

    ZapCameraHeightController *ScalarDeletingDtor(uint32_t flags);

    AsymmetricFloatFilter m_heightSmoother;              // +0x14..+0x23
    float                 m_baseHeight;                  // +0x24
    float                 m_maxHeight;                   // +0x28
    bool8_t               m_obstructionAvoidanceEnabled; // +0x2C
    bool8_t               m_isOverheadClear;             // +0x2D
    uint8_t               m_pad_2E[2];
    float                 m_probeClearanceHeights[3];    // +0x30..+0x3B
};

class ZapCameraYawController : public ZapComponentBase {
public:
    ZapCameraYawController();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapCameraYawController();
    virtual void Update();

    ZapCameraYawController *ScalarDeletingDtor(uint32_t flags);

    int32_t m_mode;               // +0x14
    float   m_transitionState[6]; // +0x18..+0x2F
};

class ZapCameraRollController : public ZapComponentBase {
public:
    ZapCameraRollController();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapCameraRollController();
    virtual void Update();

    ZapCameraRollController *ScalarDeletingDtor(uint32_t flags);

    AsymmetricFloatFilter m_rollSmoother; // +0x14..+0x23
};

#include "zap/ZapCameraRoadBoundaryController.h"

#include "zap/ZapCameraTargetController.h"

inline void * __cdecl operator new(unsigned int, void *p) {
    return p;
}

#define DSF_ZAP_CAMERA_CTRLS_STATIC_ASSERT(cond, name) typedef char dsf_zap_camera_ctrls_sa_##name[(cond) ? 1 : -1]
DSF_ZAP_CAMERA_CTRLS_STATIC_ASSERT(sizeof(ZapRoadTracker) == 0xC0, ZapRoadTracker_size);
DSF_ZAP_CAMERA_CTRLS_STATIC_ASSERT(sizeof(ZapCameraHeightController) == 0x3C, ZapCameraHeightController_size);
DSF_ZAP_CAMERA_CTRLS_STATIC_ASSERT(sizeof(ZapCameraYawController) == 0x30, ZapCameraYawController_size);
DSF_ZAP_CAMERA_CTRLS_STATIC_ASSERT(sizeof(ZapCameraRollController) == 0x24, ZapCameraRollController_size);
DSF_ZAP_CAMERA_CTRLS_STATIC_ASSERT(sizeof(ZapCameraRoadBoundaryController) == 0x20, ZapCameraRoadBoundaryController_size);
DSF_ZAP_CAMERA_CTRLS_STATIC_ASSERT(sizeof(ZapCameraTargetController) == 0x88, ZapCameraTargetController_size);
DSF_ZAP_CAMERA_CTRLS_STATIC_ASSERT(sizeof(PlayerZapController) == 0xEE4, PlayerZapController_size);
#undef DSF_ZAP_CAMERA_CTRLS_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_CAMERA_CTRLS_H
