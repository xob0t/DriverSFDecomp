#ifndef DSF_ZAP_SHIELD_ZONE_MGR_H
#define DSF_ZAP_SHIELD_ZONE_MGR_H

#include "dsf_decomp.h"

class ZapShieldZoneMgr {
public:
    Vec4f    m_center;            // +0x00
    Vec4f    m_colour;            // +0x10
    float    m_radius;            // +0x20
    bool8_t  m_blockZapEnabled;   // +0x24
    bool8_t  m_isCreated;         // +0x25
    uint8_t  m_pad_26[2];
    uint32_t m_worldMarkerHandle; // +0x28

    // VC9 codegen barrier: prevents hoisting marker handle load ahead of manager pointer load
    uint32_t ReadWorldMarkerHandle() const {
        return *const_cast<const volatile uint32_t *>(&m_worldMarkerHandle);
    }

    ZapShieldZoneMgr();

    bool IsPointZappable(Vec4f pt) const;
    ~ZapShieldZoneMgr();
    void Delete();
    void UpdateRadius(float radius);
    void SyncCityLockOverlayUV();
    void Create(Vec4f center, float radius, bool8_t blockZap, Vec4f colour);

    static ZapShieldZoneMgr * __cdecl CreateInstance();
};

#include <stddef.h>
#define DSF_ZAP_SHIELD_ZONE_MGR_STATIC_ASSERT(cond, name) typedef char dsf_zap_shield_zone_mgr_sa_##name[(cond) ? 1 : -1]
DSF_ZAP_SHIELD_ZONE_MGR_STATIC_ASSERT(sizeof(ZapShieldZoneMgr) == 0x2C, ZapShieldZoneMgr_size);
DSF_ZAP_SHIELD_ZONE_MGR_STATIC_ASSERT(offsetof(ZapShieldZoneMgr, m_center) == 0, ZapShieldZoneMgr_m_center);
DSF_ZAP_SHIELD_ZONE_MGR_STATIC_ASSERT(offsetof(ZapShieldZoneMgr, m_colour) == 0x10, ZapShieldZoneMgr_m_colour);
DSF_ZAP_SHIELD_ZONE_MGR_STATIC_ASSERT(offsetof(ZapShieldZoneMgr, m_radius) == 0x20, ZapShieldZoneMgr_m_radius);
DSF_ZAP_SHIELD_ZONE_MGR_STATIC_ASSERT(offsetof(ZapShieldZoneMgr, m_blockZapEnabled) == 0x24, ZapShieldZoneMgr_m_blockZapEnabled);
DSF_ZAP_SHIELD_ZONE_MGR_STATIC_ASSERT(offsetof(ZapShieldZoneMgr, m_isCreated) == 0x25, ZapShieldZoneMgr_m_isCreated);
DSF_ZAP_SHIELD_ZONE_MGR_STATIC_ASSERT(offsetof(ZapShieldZoneMgr, m_worldMarkerHandle) == 0x28, ZapShieldZoneMgr_m_worldMarkerHandle);
#undef DSF_ZAP_SHIELD_ZONE_MGR_STATIC_ASSERT

#endif
