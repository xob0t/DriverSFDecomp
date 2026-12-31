#ifndef DSF_ZAP_HELPER_TYPES_H
#define DSF_ZAP_HELPER_TYPES_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class GameVehicle;

// Shared global-namespace Zap selector, camera mode, towing link, and ray hit helpers.
struct GameVehicleHandleCopy {
    GameVehicle *ptr;
    GameVehicleHandleCopy() : ptr(0) {}
    GameVehicleHandleCopy(GameVehicle *p) : ptr(p) {}
    GameVehicleHandleCopy(const GameVehicleHandleCopy &o) : ptr(o.ptr) {}
};

struct TowingLink {
    GameVehicle *m_tractor;
};

struct TowingLinkHandle {
    TowingLink *ptr;
};

struct ZapCameraMode {
    int32_t value;

    ZapCameraMode() : value(10) {}
    ZapCameraMode(int32_t v) : value(v) {}
};

struct ZapRayHitResult {
    float   m_param0;
    float   m_score;
    bool8_t m_hit;
    uint8_t m_pad_09[3];
};

struct ZapSelectorRangeTable {
    float m_values[7];
};

DSF_LAYOUT_ASSERT(sizeof(GameVehicleHandleCopy) == 0x04, GameVehicleHandleCopy_size);
DSF_LAYOUT_ASSERT(sizeof(TowingLink) == 0x04, TowingLink_size);
DSF_LAYOUT_ASSERT(offsetof(TowingLink, m_tractor) == 0x00, TowingLink_m_tractor);
DSF_LAYOUT_ASSERT(sizeof(TowingLinkHandle) == 0x04, TowingLinkHandle_size);
DSF_LAYOUT_ASSERT(offsetof(TowingLinkHandle, ptr) == 0x00, TowingLinkHandle_ptr);
DSF_LAYOUT_ASSERT(sizeof(ZapCameraMode) == 0x04, ZapCameraMode_size);
DSF_LAYOUT_ASSERT(offsetof(ZapCameraMode, value) == 0x00, ZapCameraMode_value);
DSF_LAYOUT_ASSERT(sizeof(ZapRayHitResult) == 0x0C, ZapRayHitResult_size);
DSF_LAYOUT_ASSERT(offsetof(ZapRayHitResult, m_param0) == 0x00, ZapRayHitResult_m_param0);
DSF_LAYOUT_ASSERT(offsetof(ZapRayHitResult, m_score) == 0x04, ZapRayHitResult_m_score);
DSF_LAYOUT_ASSERT(offsetof(ZapRayHitResult, m_hit) == 0x08, ZapRayHitResult_m_hit);
DSF_LAYOUT_ASSERT(sizeof(ZapSelectorRangeTable) == 0x1C, ZapSelectorRangeTable_size);
DSF_LAYOUT_ASSERT(offsetof(ZapSelectorRangeTable, m_values) == 0x00, ZapSelectorRangeTable_m_values);

#endif // DSF_ZAP_HELPER_TYPES_H
