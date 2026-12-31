#ifndef DSF_ZAP_CAMERA_TARGET_CONTROLLER_H
#define DSF_ZAP_CAMERA_TARGET_CONTROLLER_H

#include "dsf_decomp.h"
#include "zap/ZapVehicleDeletionListener.h"
#include "vehicle/GameVehicleHandle.h"
#include "zap/AsymmetricFloatFilter.h"
#include "zap/ZapComponentBase.h"
#include "zap/ZapVec4Helpers.h"
#include <stddef.h>

class GameVehicle;
class PlayerZapController;

class ZapCameraTargetController : public ZapComponentBase, public IVehicleDeletionListener {
public:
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

    ZapCameraTargetController();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapCameraTargetController();
    virtual void Update();
    virtual void OnVehicleDeleted(GameVehicle *veh);

    ZapCameraTargetController *ScalarDeletingDtor(uint32_t flags);
    void SyncGroundHeight();
    Vec4f GetTargetPos() const;
    void SetTargetPos(const Vec4f &pos);
    void StartPointTracking(const Vec4f &pt, float duration);
    void SetZapActionTrackVehicle(GameVehicleHandle vehicle, bool8_t stopOnInput);
    bool8_t IsTargetOverClearRoad() const;
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_ZCTC_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(ZapCameraTargetController) == 0x88, zctc_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(ZapCameraTargetController, m_targetPos) == 0x40, zctc_pos);
DSF_LAYOUT_ASSERT(offsetof(ZapCameraTargetController, m_groundHeightOffset) == 0x50, zctc_gnd);
#endif
#ifdef DSF_LOCAL_ZCTC_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_ZCTC_ASSERT
#endif

#endif // DSF_ZAP_CAMERA_TARGET_CONTROLLER_H
