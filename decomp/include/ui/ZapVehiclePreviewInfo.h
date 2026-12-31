#ifndef DSF_UI_ZAP_VEHICLE_PREVIEW_INFO_H
#define DSF_UI_ZAP_VEHICLE_PREVIEW_INFO_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class GameVehicle;

// Shared global-namespace HUD Zap vehicle preview slot (size 0x14).
struct ZapVehiclePreviewInfo {
    GameVehicle *m_vehicle;        // +0x00
    bool8_t      m_gamertagCached; // +0x04
    uint8_t      m_pad_05[3];      // +0x05..+0x07
    int32_t      m_gamertagId;     // +0x08
    bool8_t      m_gamertagFlag;   // +0x0C
    uint8_t      m_pad_0D[3];      // +0x0D..+0x0F
    float        m_previewScale;   // +0x10

    void Reset();
    __forceinline ZapVehiclePreviewInfo() { Reset(); }
    void SetVehicle(GameVehicle *vehicle);
    uint32_t GetModelId() const;
    bool IsVehicleValid() const;
    void SetScale(float scale);
    bool IsSameVehicle(const GameVehicle *vehicle) const;
};

DSF_LAYOUT_ASSERT(sizeof(ZapVehiclePreviewInfo) == 0x14, ZapVehiclePreviewInfo_size);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_vehicle) == 0x00, ZapVehiclePreviewInfo_vehicle);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_gamertagCached) == 0x04, ZapVehiclePreviewInfo_gamertagCached);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_gamertagId) == 0x08, ZapVehiclePreviewInfo_gamertagId);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_gamertagFlag) == 0x0C, ZapVehiclePreviewInfo_gamertagFlag);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_previewScale) == 0x10, ZapVehiclePreviewInfo_previewScale);

#endif // DSF_UI_ZAP_VEHICLE_PREVIEW_INFO_H
