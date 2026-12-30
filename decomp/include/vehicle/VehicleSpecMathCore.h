#ifndef DSF_VEHICLE_SPEC_MATH_CORE_H
#define DSF_VEHICLE_SPEC_MATH_CORE_H

#include "dsf_decomp.h"
#include "ai/AIVec4.h"
#include "common/CoreMathLeaves.h"
#include "common/Mat34f.h"
#include "render/ShaderParamBlock.h"
#include "vehicle/VehicleSpecVsct.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct VehicleVariantSelection {
    uint8_t  m_indices[4]; // +0x00..+0x03
    uint32_t m_count;      // +0x04

    void ResizeFill(uint32_t newCount, const uint8_t *fillVal);
};

// Layout-compatible extension of VehicleSpecConfig (decomp/include/vehicle/VehicleSpecVsct.h, sizeof == 0x32DC).
struct VehicleSpecConfigExt : public VehicleSpecConfig {
    void InitHandlingHeaderDefaults();
    void SelectShaderVariantsBySeed(VehicleVariantSelection *outSel, uint32_t seed) const;
};

struct VehicleShaderVariantParam {
    uint32_t m_nameHash;  // +0x00
    uint32_t m_paramType; // +0x04 (1 = scalar, 3 = vec4)
    Vec4f    m_value;     // +0x08..+0x17
};

// Layout-compatible with VehicleShaderVariant (sizeof == 0xDC).
struct VehicleShaderVariantData {
    VehicleShaderVariantParam m_params[9];  // +0x00..+0xD7
    uint32_t                  m_paramCount; // +0xD8
};

// Layout-compatible with VehicleShaderVariantGroup (sizeof == 0xDC4).
struct VehicleShaderVariantGroupData {
    VehicleShaderVariantData m_variants[16]; // +0x000..+0xDBF
    uint32_t                 m_count;        // +0xDC0
};

struct Mat3x4BasisOps : public Mat34f {
    void TransposeBasis(const Mat34f *src);
};

struct VehicleModelDataHeader {
    uint8_t  m_pad_00[0x10];  // +0x00..+0x0F
    int32_t  m_nodeCount;     // +0x10
    uint32_t m_modelId;       // +0x14
    int32_t  m_sectionSize18; // +0x18
    int32_t  m_sectionSize1C; // +0x1C
    int32_t  m_sectionSize20; // +0x20
    uint16_t m_count24;       // +0x24
    uint16_t m_count26;       // +0x26
    uint8_t  m_count28;       // +0x28
    uint8_t  m_count29;       // +0x29
    uint8_t  m_count2A;       // +0x2A
    uint8_t  m_count2B;       // +0x2B
    uint8_t  m_count2C;       // +0x2C
    uint8_t  m_count2D;       // +0x2D
    uint16_t m_count2E;       // +0x2E
    uint16_t m_count30;       // +0x30
    uint16_t m_count32;       // +0x32
    uint16_t m_pad_34;        // +0x34
    uint16_t m_count36;       // +0x36
    uint8_t  m_pad_38[0x18];  // +0x38..+0x4F
    uint16_t m_count50;       // +0x50
    uint16_t m_count52;       // +0x52
    uint8_t  m_pad_54[0x0C];  // +0x54..+0x5F
};

bool8_t __cdecl VehicleSpec_IsNodeExteriorBodyPart(int32_t nodeType, uint32_t nodeSubtype);
void __cdecl Vec4_AddScaledProjection(AIVec4 *dst, const AIVec4 *src, const AIVec4 *axis, float scale);
void __cdecl Vec4_AddAsymmetricProjection(AIVec4 *dst, const AIVec4 *src, const AIVec4 *axis, float posScale, float negScale);
int32_t __cdecl VehicleModelData_ComputeTotalSize(const VehicleModelDataHeader *header);
void __cdecl VehicleShaderVariants_ApplyToMaterial(
    const VehicleVariantSelection *sel,
    const VehicleShaderVariantGroupData *variantGroups,
    ShaderParamBlock *materialParamBlock);

DSF_LAYOUT_ASSERT(sizeof(VehicleVariantSelection) == 0x08, VehicleVariantSelection_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleVariantSelection, m_count) == 0x04, VehicleVariantSelection_count);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpecConfigExt) == 0x32DC, VehicleSpecConfigExt_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleShaderVariantParam) == 0x18, VehicleShaderVariantParam_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleShaderVariantParam, m_paramType) == 0x04, VehicleShaderVariantParam_type);
DSF_LAYOUT_ASSERT(offsetof(VehicleShaderVariantParam, m_value) == 0x08, VehicleShaderVariantParam_value);
DSF_LAYOUT_ASSERT(sizeof(VehicleShaderVariantData) == 0xDC, VehicleShaderVariantData_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleShaderVariantData, m_paramCount) == 0xD8, VehicleShaderVariantData_paramCount);
DSF_LAYOUT_ASSERT(sizeof(VehicleShaderVariantGroupData) == 0xDC4, VehicleShaderVariantGroupData_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleShaderVariantGroupData, m_count) == 0xDC0, VehicleShaderVariantGroupData_count);
DSF_LAYOUT_ASSERT(sizeof(Mat3x4BasisOps) == 0x30, Mat3x4BasisOps_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleModelDataHeader) == 0x60, VehicleModelDataHeader_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelDataHeader, m_nodeCount) == 0x10, VMDH_nodeCount);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelDataHeader, m_sectionSize18) == 0x18, VMDH_sectionSize18);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelDataHeader, m_count24) == 0x24, VMDH_count24);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelDataHeader, m_count2B) == 0x2B, VMDH_count2B);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelDataHeader, m_count36) == 0x36, VMDH_count36);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelDataHeader, m_count50) == 0x50, VMDH_count50);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelDataHeader, m_count52) == 0x52, VMDH_count52);

#endif // DSF_VEHICLE_SPEC_MATH_CORE_H
