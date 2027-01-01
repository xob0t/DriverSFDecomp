#ifndef DSF_VEHICLEDEFORMLEAVES_H
#define DSF_VEHICLEDEFORMLEAVES_H

#include "dsf_decomp.h"
#include "ai/AIMat44.h"
#include "common/Vec4fInit.h"
#include "render/ShaderParamBlock.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// ---------------------------------------------------------------------------
// VehicleMaterialParamBuffer (0x00899420)
// ---------------------------------------------------------------------------
struct VehicleMaterialParamEntry {
    uint32_t m_paramId; // +0x00
    int32_t  m_type;    // +0x04 (1 = scalar, 3 = vec4)
    Vec4f    m_value;   // +0x08..+0x17
};

struct VehicleMaterialParamBuffer {
    VehicleMaterialParamEntry m_entries[13]; // +0x000..+0x137
    uint32_t                  m_count;       // +0x138
};

void __cdecl VehicleShaderParams_ApplyBufferToMaterial(
    VehicleMaterialParamBuffer paramBuf,
    ShaderParamBlock *materialParamBlock);

// ---------------------------------------------------------------------------
// DrivingSteeringFilter (0x00899580)
// ---------------------------------------------------------------------------
class DrivingSteeringFilter {
public:
    uint8_t m_pad_00[0x08]; // +0x00..+0x07
    float   m_inputA;       // +0x08
    uint8_t m_pad_0C[0x18]; // +0x0C..+0x23
    float   m_inputB;       // +0x24

    float CombineDualInputs() const;
};

// ---------------------------------------------------------------------------
// VehicleAnimatedPanel (0x00899CA0)
// ---------------------------------------------------------------------------
class VehicleAnimatedPanel {
public:
    AIMat44 m_currentMatrix;             // +0x00..+0x3F
    AIMat44 m_previousMatrix;            // +0x40..+0x7F
    float   m_animTime;                  // +0x80
    bool8_t m_isRest;                    // +0x84
    bool8_t m_overrideActive;            // +0x85
    bool8_t m_flag86;                    // +0x86
    int8_t  m_playDirection;             // +0x87
    uint8_t m_activeAndQueuedAnimIdx[2]; // +0x88..+0x89
    uint8_t m_pad_8A[2];                 // +0x8A..+0x8B

    void Reset();
    VehicleAnimatedPanel *ResetTable();
    void SetOverrideMatrix(const AIMat44 *mat, bool8_t isRest, bool8_t overrideActive);
};

// ---------------------------------------------------------------------------
// VehicleDeformablePart helpers & structs (0x0089A8E0..0x0089BC60)
// ---------------------------------------------------------------------------
void __cdecl VehicleDeformablePart_GetHingePhysicsParams(
    uint32_t partSubtype,
    float *outSpring,
    float *outDamping,
    float *outLinDamp,
    float *outAngDamp);

void __cdecl VehicleDeformablePart_GetHingeAngleLimits(
    uint32_t partSubtype,
    bool8_t isHingedTier3,
    float *outMinRad,
    float *outMaxRad,
    float *outRestRad,
    float *outBiasRad);

int32_t __cdecl VehicleDeformablePart_IsLateralHingePart(int32_t nodeType, int32_t nodeSubtype);
bool __cdecl VehicleDeformablePart_UsesLowerDetachThreshold(uint32_t nodeType, uint32_t nodeSubtype);
int32_t __cdecl VehicleDeformablePart_GetConstraintType(int32_t partSubtype);

// Layout-identical to CutsceneDirectorAudio.h & ReplayGameState.h:
// +0x00..+0x1F deformA[32], +0x20..+0x3F deformB[32], +0x40..+0x5F scratchPacked[32],
// +0x60..+0x63 wheelDeformA[4], +0x64..+0x67 wheelDeformB[4], +0x68 isValid, +0x69..+0x6B pad.
#include "vehicle/VehicleDeformSnapshot.h"

struct PhysicsVehicleWheelDeformSlot {
    float   m_deformA;       // +0x000
    float   m_deformB;       // +0x004
    uint8_t m_pad_08[0x104]; // +0x008..+0x10B
};

class PhysicsVehicleDeformView {
public:
    uint8_t                       m_pad_000[0xAE0];      // +0x000..+0xADF
    int32_t                       m_detachablePartCount; // +0xAE0
    uint8_t                       m_pad_AE4[0x318];      // +0xAE4..+0xDFB
    PhysicsVehicleWheelDeformSlot m_wheelDeform[4];      // +0xDFC..+0x122B
};

class VehicleDeformablePart {
public:
    float    m_prevDeform[2];      // +0x00..+0x07
    float    m_currDeform[2];      // +0x08..+0x0F
    float    m_scratchWear[2];     // +0x10..+0x17
    uint8_t  m_damageStage;        // +0x18
    uint8_t  m_pad_19[3];          // +0x19..+0x1B
    float    m_targetDeform[2];    // +0x1C..+0x23
    float    m_avgDeform;          // +0x24
    bool8_t  m_needsDeformLerp;    // +0x28
    bool8_t  m_flag29;             // +0x29
    bool8_t  m_flag2A;             // +0x2A
    uint8_t  m_pad_2B;             // +0x2B
    int16_t  m_detachState;        // +0x2C
    uint16_t m_pad_2E;             // +0x2E
    uint16_t m_partFlags;          // +0x30
    uint16_t m_pad_32;             // +0x32
    void    *m_havokRigidBody;     // +0x34
    float    m_appliedPivotDeform; // +0x38

    void Reset();
    void AccumulateScratchDamage(float amount, float blendU);
    void SetTargetDeform(float targetA, float targetB);
    void SetUniformCrush(float left, float right);
    void RaiseDamageStage(int32_t stage);
    void UpdateDamageStageFromAverage();
};

class VehicleDeformablePartArray {
public:
    VehicleDeformablePart m_parts[32]; // +0x000..+0x77F

    VehicleDeformablePartArray();
    void CommitAllTargets(const PhysicsVehicleDeformView *physVeh);
    int32_t FindByRigidBody(const PhysicsVehicleDeformView *physVeh, const void *rigidBody) const;
    void PackSnapshot(const PhysicsVehicleDeformView *physVeh, VehicleDeformSnapshot *outSnap) const;
    int32_t IndexOf(const VehicleDeformablePart *elem) const;
};

// ---------------------------------------------------------------------------
// VehicleSubMeshRegionDesc (0x0089E4B0)
// ---------------------------------------------------------------------------
struct SubMeshRegionHandle {
    uint32_t m_handle; // +0x00

    SubMeshRegionHandle() : m_handle(0xFFFFFFFFu) {}
};

class VehicleSubMeshRegionDesc {
public:
    uint64_t            m_uids[3];    // +0x00..+0x17
    SubMeshRegionHandle m_handles[3]; // +0x18..+0x23
    uint32_t            m_field24;    // +0x24
    uint8_t             m_flag28;     // +0x28
    uint8_t             m_pad_29[7];  // +0x29..+0x2F

    VehicleSubMeshRegionDesc();
};

// ---------------------------------------------------------------------------
// VehiclePartDesc LOD UID (0x008A2490)
// ---------------------------------------------------------------------------
struct VehiclePartLodUidPair {
    uint32_t m_lod1Hi; // +0x00
    uint32_t m_lod1Lo; // +0x04
    uint32_t m_lod2Hi; // +0x08
    uint32_t m_lod2Lo; // +0x0C
};

struct VehiclePartDesc {
    uint32_t m_lod0Hi;      // +0x00
    uint32_t m_lod0Lo;      // +0x04
    uint8_t  m_pad_08[0x36];// +0x08..+0x3D
    int16_t  m_lodEntryIdx; // +0x3E
    int16_t  m_pad_40;      // +0x40
    int16_t  m_modelIndex;  // +0x42
};

uint64_t __cdecl VehiclePartDesc_GetLodModelUid(
    const VehiclePartLodUidPair *lodUidTable,
    const VehiclePartDesc *partDesc,
    int32_t lodTier);

// ---------------------------------------------------------------------------
// Layout Assertions
// ---------------------------------------------------------------------------
DSF_LAYOUT_ASSERT(sizeof(VehicleMaterialParamEntry) == 0x18, VehicleMaterialParamEntry_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleMaterialParamBuffer) == 0x13C, VehicleMaterialParamBuffer_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleMaterialParamBuffer, m_count) == 0x138, VehicleMaterialParamBuffer_count);
DSF_LAYOUT_ASSERT(offsetof(DrivingSteeringFilter, m_inputA) == 0x08, DrivingSteeringFilter_a);
DSF_LAYOUT_ASSERT(offsetof(DrivingSteeringFilter, m_inputB) == 0x24, DrivingSteeringFilter_b);
DSF_LAYOUT_ASSERT(sizeof(VehicleAnimatedPanel) == 0x8C, VehicleAnimatedPanel_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleAnimatedPanel, m_previousMatrix) == 0x40, VehicleAnimatedPanel_prev);
DSF_LAYOUT_ASSERT(offsetof(VehicleAnimatedPanel, m_isRest) == 0x84, VehicleAnimatedPanel_rest);
DSF_LAYOUT_ASSERT(offsetof(VehicleAnimatedPanel, m_playDirection) == 0x87, VehicleAnimatedPanel_dir);
DSF_LAYOUT_ASSERT(offsetof(VehicleAnimatedPanel, m_activeAndQueuedAnimIdx) == 0x88, VehicleAnimatedPanel_idx);
DSF_LAYOUT_ASSERT(sizeof(PhysicsVehicleWheelDeformSlot) == 0x10C, PhysicsVehicleWheelDeformSlot_size);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicleDeformView, m_detachablePartCount) == 0xAE0, PhysicsVehicleDeformView_count);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicleDeformView, m_wheelDeform) == 0xDFC, PhysicsVehicleDeformView_wheels);
DSF_LAYOUT_ASSERT(sizeof(VehicleDeformablePart) == 0x3C, VehicleDeformablePart_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformablePart, m_currDeform) == 0x08, VehicleDeformablePart_curr);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformablePart, m_scratchWear) == 0x10, VehicleDeformablePart_scratch);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformablePart, m_damageStage) == 0x18, VehicleDeformablePart_stage);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformablePart, m_targetDeform) == 0x1C, VehicleDeformablePart_target);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformablePart, m_avgDeform) == 0x24, VehicleDeformablePart_avg);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformablePart, m_needsDeformLerp) == 0x28, VehicleDeformablePart_lerp);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformablePart, m_detachState) == 0x2C, VehicleDeformablePart_detach);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformablePart, m_partFlags) == 0x30, VehicleDeformablePart_flags);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformablePart, m_havokRigidBody) == 0x34, VehicleDeformablePart_rb);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformablePart, m_appliedPivotDeform) == 0x38, VehicleDeformablePart_pivot);
DSF_LAYOUT_ASSERT(sizeof(VehicleDeformablePartArray) == 0x780, VehicleDeformablePartArray_size);
DSF_LAYOUT_ASSERT(sizeof(SubMeshRegionHandle) == 0x04, SubMeshRegionHandle_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleSubMeshRegionDesc) == 0x30, VehicleSubMeshRegionDesc_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleSubMeshRegionDesc, m_handles) == 0x18, VehicleSubMeshRegionDesc_handles);
DSF_LAYOUT_ASSERT(offsetof(VehicleSubMeshRegionDesc, m_field24) == 0x24, VehicleSubMeshRegionDesc_f24);
DSF_LAYOUT_ASSERT(offsetof(VehicleSubMeshRegionDesc, m_flag28) == 0x28, VehicleSubMeshRegionDesc_f28);
DSF_LAYOUT_ASSERT(sizeof(VehiclePartLodUidPair) == 0x10, VehiclePartLodUidPair_size);
DSF_LAYOUT_ASSERT(offsetof(VehiclePartDesc, m_lodEntryIdx) == 0x3E, VehiclePartDesc_lod_idx);
DSF_LAYOUT_ASSERT(offsetof(VehiclePartDesc, m_modelIndex) == 0x42, VehiclePartDesc_model_idx);

#endif // DSF_VEHICLEDEFORMLEAVES_H
