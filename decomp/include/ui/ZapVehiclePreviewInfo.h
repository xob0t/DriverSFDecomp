#ifndef DSF_UI_ZAP_VEHICLE_PREVIEW_INFO_H
#define DSF_UI_ZAP_VEHICLE_PREVIEW_INFO_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace HUD Zap vehicle preview slot (size 0x14).
struct ZapVehiclePreviewInfo {
    uint8_t _pad_00[0x14];

    ZapVehiclePreviewInfo();
    void Reset();
};

DSF_LAYOUT_ASSERT(sizeof(ZapVehiclePreviewInfo) == 0x14, ZapVehiclePreviewInfo_size);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, _pad_00) == 0x00, ZapVehiclePreviewInfo_pad);

#endif // DSF_UI_ZAP_VEHICLE_PREVIEW_INFO_H
