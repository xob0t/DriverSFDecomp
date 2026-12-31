#ifndef DSF_VEHICLE_LOD_SLOT_H
#define DSF_VEHICLE_LOD_SLOT_H

#include "common/dsf_base.h"

struct VehicleLodSlot {
    int32_t m_state;            // +0x00
    int32_t m_loadedModelId;    // +0x04
    int32_t m_requestedModelId; // +0x08
    uint16_t m_activeInterior;
    uint16_t m_activeExterior;
    uint16_t m_desiredInterior;
    uint16_t m_desiredExterior;
    uint16_t m_unloadingInterior;
    uint16_t m_unloadingExterior;
    int32_t m_ageFrames;
    bool8_t m_interiorReady;
    bool8_t m_exteriorReady;
    bool8_t m_isLocked;
    uint8_t m_pad_1F;

    VehicleLodSlot();
    void Shutdown();
    void RequestModel(int32_t model);
    void Reset();
    void CancelModel(int32_t modelId);
};

DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_state) == 0x00, vls_slot_state);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_loadedModelId) == 0x04, vls_slot_loaded);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_requestedModelId) == 0x08, vls_slot_requested);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_activeInterior) == 0x0C, vls_activeInterior);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_activeExterior) == 0x0E, vls_activeExterior);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_desiredInterior) == 0x10, vls_desiredInterior);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_desiredExterior) == 0x12, vls_desiredExterior);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_unloadingInterior) == 0x14, vls_unloadingInterior);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_unloadingExterior) == 0x16, vls_unloadingExterior);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_interiorReady) == 0x1C, vls_interiorReady);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_exteriorReady) == 0x1D, vls_exteriorReady);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_ageFrames) == 0x18, vls_slot_age);
DSF_LAYOUT_ASSERT(offsetof(VehicleLodSlot, m_isLocked) == 0x1E, vls_slot_locked);
DSF_LAYOUT_ASSERT(sizeof(VehicleLodSlot) == 0x20, vls_slot_size);

#endif
