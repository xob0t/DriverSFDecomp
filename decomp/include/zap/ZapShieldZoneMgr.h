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

#endif
