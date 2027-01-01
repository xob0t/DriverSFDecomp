#ifndef DSF_VEHICLETRAILLEAVES_H
#define DSF_VEHICLETRAILLEAVES_H

#include "dsf_decomp.h"
#include "common/Vec4fInit.h"
#include <stddef.h>
#include <string.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class GameVehicle;

class VehicleTrail {
public:
    void    *m_vftable;             // +0x000
    Mat44f   m_ringMatrices[32];    // +0x004..+0x803
    Vec4f    m_localEmitterOffset;  // +0x804..+0x813
    Vec4f    m_rgbaColor;           // +0x814..+0x823
    Vec4f    m_anchorVec824;        // +0x824..+0x833
    uint32_t m_ringIndices[3];      // +0x834..+0x83F
    float    m_trailLength;         // +0x840
    bool8_t  m_initialized;         // +0x844
    uint8_t  m_pad_845[3];          // +0x845..+0x847
    float    m_lastEmitTime;        // +0x848
    float    m_smoothedSpeedMps;    // +0x84C
    float    m_zapWidthScale[2];    // +0x850..+0x857
    uint32_t m_ownerHandle;         // +0x858
    int32_t  m_samplingMode;        // +0x85C

    void Deactivate();
    void SetAppearance(float trailLength, const Vec4f *rgbaColor, int32_t mode);
    void ResetRingToMatrix(Mat44f mat);
    void Reset();
    void Activate(uint32_t ownerHandle, const Mat44f *initMat, const Vec4f *localOffset);
};

class InterceptingVehicleTrail : public VehicleTrail {
public:
    GameVehicle *m_interceptingVehicle;  // +0x860
    bool8_t  m_isIntercepted;          // +0x864
    uint8_t  m_pad_865[3];             // +0x865..+0x867
    uint32_t m_interceptSegmentPos[2]; // +0x868..+0x86F
    uint32_t m_raycastFrameDivider;    // +0x870

    void AdvanceInterceptSegment();
    bool IsInterceptedBy(GameVehicle *veh) const;
};

class VehicleTrailManager {
public:
    float GetSlotTrailLength(int8_t slotIdx) const;
    void SetSlotTrailLength(int8_t slotIdx, float length);

    uint8_t                  m_pad_00[0x10];           // +0x00000..+0x0000F
    VehicleTrail             m_standardTrails[16];     // +0x00010..+0x0860F
    InterceptingVehicleTrail m_interceptingTrails[16]; // +0x08610..+0x10D4F
    VehicleTrail            *m_slotPtrs[32];           // +0x10D50..+0x10DCF
    bool8_t                  m_slotActiveFlags[32];    // +0x10DD0..+0x10DEF
    uint32_t                 m_trailMeshUidHandle;     // +0x10DF0

    int32_t GetInterceptingTrailCount(GameVehicle *veh) const;
    void SetInterceptedTrailsColor(GameVehicle *veh, const Vec4f *rgba);
    bool8_t IsSlotActive(int8_t slotIdx) const;
    void SnapSlotTransform(int8_t slotIdx, const Mat44f *worldMatrix);
    bool IsInterceptingSlot(int8_t slotIdx) const;
    uint32_t GetSlotOwner(int8_t slotIdx) const;
    Vec4f *GetSlotColorPtr(int8_t slotIdx);
    void SetSlotInitialized(int8_t slotIdx, bool8_t initialized);
    void SetSlotColor(int8_t slotIdx, const Vec4f *rgba);
};

DSF_LAYOUT_ASSERT(sizeof(VehicleTrail) == 0x860, VehicleTrail_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_ringMatrices) == 0x004, VehicleTrail_ring_matrices);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_localEmitterOffset) == 0x804, VehicleTrail_local_emitter_offset);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_rgbaColor) == 0x814, VehicleTrail_rgba_color);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_anchorVec824) == 0x824, VehicleTrail_anchor_vec824);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_ringIndices) == 0x834, VehicleTrail_ring_indices);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_trailLength) == 0x840, VehicleTrail_trail_length);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_initialized) == 0x844, VehicleTrail_initialized);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_lastEmitTime) == 0x848, VehicleTrail_last_emit_time);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_smoothedSpeedMps) == 0x84C, VehicleTrail_smoothed_speed_mps);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_zapWidthScale) == 0x850, VehicleTrail_zap_width_scale);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_ownerHandle) == 0x858, VehicleTrail_owner_handle);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrail, m_samplingMode) == 0x85C, VehicleTrail_sampling_mode);

DSF_LAYOUT_ASSERT(sizeof(InterceptingVehicleTrail) == 0x874, InterceptingVehicleTrail_size);
DSF_LAYOUT_ASSERT(offsetof(InterceptingVehicleTrail, m_interceptingVehicle) == 0x860, InterceptingVehicleTrail_vehicle);
DSF_LAYOUT_ASSERT(offsetof(InterceptingVehicleTrail, m_isIntercepted) == 0x864, InterceptingVehicleTrail_flag);
DSF_LAYOUT_ASSERT(offsetof(InterceptingVehicleTrail, m_interceptSegmentPos) == 0x868, InterceptingVehicleTrail_seg_pos);
DSF_LAYOUT_ASSERT(offsetof(InterceptingVehicleTrail, m_raycastFrameDivider) == 0x870, InterceptingVehicleTrail_divider);

DSF_LAYOUT_ASSERT(offsetof(VehicleTrailManager, m_standardTrails) == 0x00010, VehicleTrailManager_std_trails);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrailManager, m_interceptingTrails) == 0x08610, VehicleTrailManager_int_trails);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrailManager, m_slotPtrs) == 0x10D50, VehicleTrailManager_slot_ptrs);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrailManager, m_slotActiveFlags) == 0x10DD0, VehicleTrailManager_slot_active_flags);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrailManager, m_trailMeshUidHandle) == 0x10DF0, VehicleTrailManager_mesh_uid);
DSF_LAYOUT_ASSERT(sizeof(VehicleTrailManager) == 0x10DF4, VehicleTrailManager_size);

#endif // DSF_VEHICLETRAILLEAVES_H
