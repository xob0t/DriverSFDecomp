#ifndef DSF_DECOMP_ZAP_CAMERA_CTRLS_H
#define DSF_DECOMP_ZAP_CAMERA_CTRLS_H

#include "dsf_decomp.h"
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

struct Vec4Point {
    Vec4f value;
    Vec4Point() : value(Vec4MakeOrigin()) {}
};

struct Vec4Vector {
    Vec4f value;
    Vec4Vector() : value(Vec4MakeZero()) {}
};

struct AsymmetricFloatFilter {
    float m_current;  // +0x00
    float m_target;   // +0x04
    float m_lerpUp;   // +0x08
    float m_lerpDown; // +0x0C

    AsymmetricFloatFilter() {}
    AsymmetricFloatFilter(float lerpUp, float lerpDown)
        : m_current(0.0f), m_target(0.0f), m_lerpUp(lerpUp), m_lerpDown(lerpDown) {}

    void SetTarget(const float &val) {
        m_target = val;
    }

    void SnapToTarget() {
        m_current = m_target;
    }
};

class IVehicleListener {
public:
    virtual ~IVehicleListener() {}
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

class ZapCameraRoadBoundaryController : public ZapComponentBase {
public:
    ZapCameraRoadBoundaryController();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapCameraRoadBoundaryController();
    virtual void Update();

    ZapCameraRoadBoundaryController *ScalarDeletingDtor(uint32_t flags);

    int32_t m_collisionState;  // +0x14
    float   m_cooldownElapsed; // +0x18
    bool8_t m_flag1C;          // +0x1C
    uint8_t m_pad_1D[3];
};

class ZapCameraTargetController : public ZapComponentBase, public IVehicleListener {
public:
    ZapCameraTargetController();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapCameraTargetController();
    virtual void Update();
    virtual void OnVehicleDeleted(GameVehicle *veh);

    ZapCameraTargetController *ScalarDeletingDtor(uint32_t flags);
    void SyncGroundHeight();

    Vec4f                 m_lerpTargetPos;           // +0x18..+0x27
    Vec4f                 m_lerpStartPos;            // +0x28..+0x37
    float                 m_lerpDuration;            // +0x38
    float                 m_lerpElapsed;             // +0x3C
    Vec4Point             m_targetPos;               // +0x40..+0x4F
    float                 m_groundHeightOffset;      // +0x50
    Vec4Vector            m_velocity;                // +0x54..+0x63
    AsymmetricFloatFilter m_groundHeightSmoother;    // +0x64..+0x73
    int32_t               m_mode;                    // +0x74
    int32_t               m_field78;                 // +0x78
    GameVehicle          *m_trackedVehicle;          // +0x7C
    GameVehicle          *m_secondaryTrackedVehicle; // +0x80
    bool8_t               m_flag84;                  // +0x84
    bool8_t               m_selectionEnabled;        // +0x85
    bool8_t               m_allowWallSlide;          // +0x86
    bool8_t               m_breakTrackOnInput;       // +0x87
};

class ZapCamera {
public:
    void ComputeClampedOrbitPosition(
        float orbitRadius,
        float yawRad,
        float height,
        bool lowLevelFlagA,
        bool lowLevelFlagB,
        bool preserveSlantDist,
        Vec4f *outPos,
        float *outParam9,
        float *outParam10);

    void EvaluateOrbitPositionAtYaw(float yawRad, Vec4f *outPos);

    uint8_t m_pad_00[0x4BC];
    float   m_orbitRadius;       // +0x4BC
    float   m_orbitYawRad;       // +0x4C0
    float   m_height;            // +0x4C4
    uint8_t m_pad_4C8[0x1D];     // +0x4C8..+0x4E4
    bool    m_lowLevelFlagA;     // +0x4E5
    bool    m_lowLevelFlagB;     // +0x4E6
    bool    m_preserveSlantDist; // +0x4E7
};

inline void * __cdecl operator new(unsigned int, void *p) {
    return p;
}

#endif // DSF_DECOMP_ZAP_CAMERA_CTRLS_H
