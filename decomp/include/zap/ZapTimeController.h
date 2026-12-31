#ifndef DSF_ZAP_TIME_CONTROLLER_H
#define DSF_ZAP_TIME_CONTROLLER_H

#include "zap/ZapComponentBase.h"
#include "zap/ZapLevel.h"
#include <stddef.h>

class PlayerZapController;

class ZapTimeController : public ZapComponentBase {
public:
    float    m_slowMotionMultiplier; // +0x14
    float    m_desiredSimSpeed;      // +0x18
    float    m_appliedSimSpeed;      // +0x1C
    float    m_param20;              // +0x20
    ZapLevel m_savedLevel24;         // +0x24
    bool8_t  m_timeControlDisabled;  // +0x28
    bool8_t  m_forceApplySpeed;      // +0x29
    bool8_t  m_forceSlowMoAtLevel0;  // +0x2A
    uint8_t  m_pad_2B;               // +0x2B

    ZapTimeController();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapTimeController();
    virtual void Update();

    void ApplySpeed(float speed);
    void SetForceSlowMoAtLevel0(bool8_t flag) { m_forceSlowMoAtLevel0 = flag; }
    void SetTimeControlDisabled(bool8_t disabled);
    ZapTimeController *ScalarDeletingDtor(uint8_t flags);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_ZTC_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(ZapTimeController) == 0x2C, ztc_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(ZapTimeController, m_slowMotionMultiplier) == 0x14, ztc_slowmo);
DSF_LAYOUT_ASSERT(offsetof(ZapTimeController, m_timeControlDisabled) == 0x28, ztc_disabled);
#endif
#ifdef DSF_LOCAL_ZTC_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_ZTC_ASSERT
#endif

#endif // DSF_ZAP_TIME_CONTROLLER_H
