#include "vehicle/VehicleLodSlot.h"
#include <string.h>
#include "vehicle/VehicleSpecMathCore.h"
#include "common/SafeString.h"
#include "vehicle/VehicleSpecVsct.h"

inline void *operator new(size_t, void *p) { return p; }

class Engine {
public:
    uint8_t          m_pad_000[0x780];
    VehicleProvider *m_vehicleProvider; // +0x780
};
typedef char dsf_assert_Engine_m_vehicleProvider[(offsetof(Engine, m_vehicleProvider) == 0x780) ? 1 : -1];

extern Engine *g_Engine;
extern Engine * __cdecl Engine_GetSingleton();
extern uint32_t g_AiEvadeTypeTable[25];
// The 607 VEdit defaults at 0x0144FF0C are the parameter array at +0x2960.
VehicleSpecConfig g_DefaultVehicleSpecConfig; // 0x0144D5AC
char g_VehicleConfigPathBuffer[260] = "Vehicles\\Configs\\vehic000.VO3"; // 0x00F3EE58

extern void __cdecl VehicleSpec_GetModelNameOrUnknown(uint32_t modelId, char *dst, uint32_t dstSize);

extern void __cdecl GameAllocator_Free(void *ptr);
extern int __cdecl Game_Snprintf(char *dst, uint32_t size, const char *fmt, ...);

extern "C" {
    void *HavokShapeContainer_GetShape(void *container, int32_t shapeIndex);
    void VehicleShaderVariant_CopyRange(const VehicleShaderVariant *first, const VehicleShaderVariant *last, VehicleShaderVariant *dest);
}

struct UidTable {
    uint64_t m_entries[1];

    void Remove(uint64_t uid);
};
extern UidTable g_UidTable;

static __forceinline Engine *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

static __forceinline Vec4f MakeVec4f(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

// FUNCTION: DRIVER 0x0086C500 SIZE 0x6
uint32_t VsctChunk::GetFourCC() const {
    return 0x54435356;
}

// FUNCTION: DRIVER 0x0086C540 SIZE 0xD
uint32_t VehicleProvider::GetVsctCount() const {
    if (m_vsct == 0) {
        return 0;
    }
    return m_vsct->count;
}

// FUNCTION: DRIVER 0x0086C550
bool VehicleProvider::FindModelInfoIndex(uint32_t modelId, uint16_t *outIndex) const {
    VsctTable *vsct = m_vsct;
    if (vsct == 0) {
        return false;
    }
    uint16_t count = vsct->count;
    for (uint16_t i = 0; i != count; ++i) {
        if (vsct->records[i].spoolId == modelId) {
            *outIndex = i;
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x0086C5B0
const VsctRecord *VehicleProvider::HasModelInfo(uint32_t modelId) const {
    VsctTable *vsct = m_vsct;
    if (vsct == 0) {
        return 0;
    }
    uint16_t index = 0;
    if (!FindModelInfoIndex(modelId & 0xFFF, &index)) {
        return 0;
    }
    return &vsct->records[index];
}

// FUNCTION: DRIVER 0x0086C600 SIZE 0x21
const VsctRecord *VehicleProvider::GetVsctRecordByIndex(uint16_t index) const {
    VsctTable *vsct = m_vsct;
    if (vsct == 0) {
        return 0;
    }
    return &vsct->records[index];
}

// FUNCTION: DRIVER 0x0086C670 SIZE 0x2D
void VehicleSpoolVsct::UnloadVsct() {
    VehicleProvider *provider = GetEngine()->m_vehicleProvider;
    if (m_vsctData == provider->m_vsct) {
        provider->m_vsct = 0;
    }
}

// FUNCTION: DRIVER 0x0086CC00
void GwldChunk::LoadTable(ChunkReader *parentReader, uint32_t entryIndex) {
    void *data = parentReader->GetPtr(entryIndex);
    if (data != 0) {
        ChunkReader subReader;
        if (!subReader.OpenFromMemory(data, true)) {
            return;
        }
        for (uint32_t i = 0; i < subReader.GetEntryCount(); ++i) {
            if (subReader.GetTag(i) == 0x444C5747) {
                GwldTableHeader *hdr = (GwldTableHeader *)subReader.GetPtr(i);
                if (hdr != 0) {
                    GwldEntry *entries = hdr->entries;
                    m_header = hdr;
                    m_entriesBegin = entries;
                    m_entriesEnd = entries + hdr->entryCount;
                }
            }
        }
    }
}

// FUNCTION: DRIVER 0x0088C8F0
uint32_t CVehicleSpecification::GetModelId() const {
    return m_modelHeader->modelId;
}

// FUNCTION: DRIVER 0x0088C900
uint32_t CVehicleSpecification::GetVehicleClass() const {
    return m_vehicleClass;
}

// FUNCTION: DRIVER 0x0088C920
void CVehicleSpecification::ExtractAttachmentTransform(const VehicleModelNode *node, VehicleAttachmentOut *out) const {
    out->valid = 1;
    out->nodeIndex = (int32_t)(node - m_modelNodes);
    out->position = m_attachmentData[node->attachmentIndex].position;
    out->direction = m_attachmentData[node->attachmentIndex].direction;
    const VehicleModelNode *root = m_modelNodes;
    const VehicleModelNode *partNode = node;
    while (-1 == partNode->partIndex) {
        int32_t steps = 0;
        const VehicleModelNode *cur = partNode;
        while (cur > root) {
            --cur;
            ++steps;
            if ((int32_t)cur->subtreeCount > steps) {
                break;
            }
        }
        if (cur == partNode) {
            break;
        }
        partNode = cur;
    }
    if (-1 != partNode->partIndex) {
        out->partIndex = partNode->partIndex;
    }
}

// FUNCTION: DRIVER 0x0088C9F0
void CVehicleSpecification::ExtractCameraLocator(const VehicleModelNode *node, VehicleCameraLocatorOut *out) const {
    out->valid = 1;
    out->nodeIndex = (int32_t)(node - m_modelNodes);
    out->position = m_cameraLocatorData[node->locatorIndex].position;
    out->direction = m_cameraLocatorData[node->locatorIndex].direction;
    out->fov = m_cameraLocatorData[node->locatorIndex].fov;
}

// FUNCTION: DRIVER 0x0088CA90
void *CVehicleSpecification::GetChassisCollisionShape() const {
    return m_chassisCollisionShape;
}

// FUNCTION: DRIVER 0x0088CAC0
void *CVehicleSpecification::GetCollisionShapeTable() const {
    return m_havokShapeContainer;
}

// FUNCTION: DRIVER 0x0088CAE0
int32_t CVehicleSpecification::FindHingeSlotByPartType(uint32_t type, uint32_t subType) const {
    if (m_modelHeader->version < 0x1A) {
        return -1;
    }
    uint32_t count = m_modelSubHeader->hingeCount;
    for (uint32_t i = 0; i < count; ++i) {
        const VehicleModelNode &node = m_modelNodes[m_hingePartNodeIndices[i]];
        if (node.type == type && node.subType == subType) {
            return (int32_t)i;
        }
    }
    return -1;
}

// FUNCTION: DRIVER 0x0088CB50
int32_t CVehicleSpecification::FindDeformableSlotByPartType(uint32_t type, uint32_t subType) const {
    if (m_modelHeader->version < 0x1A) {
        return -1;
    }
    uint32_t count = m_modelSubHeader->deformableCount;
    for (uint32_t i = 0; i < count; ++i) {
        const VehicleModelNode &node = m_modelNodes[m_deformablePartNodeIndices[i]];
        if (node.type == type && node.subType == subType) {
            return (int32_t)i;
        }
    }
    return -1;
}

// FUNCTION: DRIVER 0x0088CF70
uint32_t DrivingActionProfile::GetClassId() const {
    return 0xF0;
}

// FUNCTION: DRIVER 0x0088CF90
uint32_t CVehicleSpecification::GetSirenType() const {
    uint8_t cat = m_modelInfo->category;
    if (cat == 8) {
        return 4;
    }
    if (cat > 3) {
        return 0;
    }
    return cat;
}

// FUNCTION: DRIVER 0x0088CFB0 SIZE 0x12
uint32_t CVehicleSpecification::GetAiEvadeType() const {
    return g_AiEvadeTypeTable[m_modelInfo->category];
}

// FUNCTION: DRIVER 0x0088CFD0
uint32_t CVehicleSpecification::GetRawRoleOrSirenByte() const {
    return m_modelInfo->category;
}

// FUNCTION: DRIVER 0x0088CFE0
float VehicleSpec_GetConfigParam_29C4(uint32_t unused1, uint32_t unused2, const VehicleSpecConfig *cfg) {
    return cfg->GetParamByOffset(0x29C4).value;
}

// FUNCTION: DRIVER 0x0088D010
VehicleSpecConfig *VehicleSpec_GetDefaultConfigTemplate() {
    return &g_DefaultVehicleSpecConfig;
}

// FUNCTION: DRIVER 0x0088D020
char *VehicleSpec_FormatConfigFilePath(uint32_t modelId, bool flag) {
    static size_t s_prefixLen0 = strlen("Vehicles\\Configs\\");
    static size_t s_prefixLen1 = strlen("Vehicles\\Configs\\");
    size_t len = flag ? s_prefixLen1 : s_prefixLen0;
    Game_Snprintf(g_VehicleConfigPathBuffer, 0x104, "Vehicles\\Configs\\");
    VehicleSpec_GetModelNameOrUnknown(modelId, g_VehicleConfigPathBuffer + len, 0x104 - len);
    g_VehicleConfigPathBuffer[0x100] = '\0';
    Str_CatSafe(g_VehicleConfigPathBuffer, 0x104, ".VO3");
    return g_VehicleConfigPathBuffer;
}

// FUNCTION: DRIVER 0x0088D100
uint32_t CVehicleSpecification::TestRegionBit(uint8_t regionIndex, uint32_t bitIndex) const {
    if (((uint64_t)m_regions[regionIndex].regionMask & (1ULL << bitIndex)) != 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0088D140
uint64_t CVehicleSpecification::GetAltUidPair(uint16_t altIndex, int32_t lodLevel) const {
    switch (lodLevel) {
    case 1: {
        const VehicleAltUidEntry &e = m_altUidTable[altIndex];
        return ((uint64_t)e.lod1Hi << 32) | (uint64_t)e.lod1Lo;
    }
    case 2: {
        const VehicleAltUidEntry &e = m_altUidTable[altIndex];
        return ((uint64_t)e.lod2Hi << 32) | (uint64_t)e.lod2Lo;
    }
    default:
        return 0xFFFFFFFFFFFFFFFFULL;
    }
}

// FUNCTION: DRIVER 0x0088D1A0
uint64_t CVehicleSpecification::GetNodeMeshUid(const VehicleModelNode *node, int32_t lodLevel) const {
    uint64_t result = 0xFFFFFFFFFFFFFFFFULL;
    if (node->meshSlotIndex >= 0) {
        switch (lodLevel) {
        case 0:
            result = node->meshUid.ToU64();
            break;
        case 1:
            if (node->altUidIndex >= 0) {
                const VehicleAltUidEntry &e = m_altUidTable[node->altUidIndex];
                result = ((uint64_t)e.lod1Hi << 32) | (uint64_t)e.lod1Lo;
            }
            break;
        case 2:
            if (node->altUidIndex >= 0) {
                const VehicleAltUidEntry &e = m_altUidTable[node->altUidIndex];
                result = ((uint64_t)e.lod2Hi << 32) | (uint64_t)e.lod2Lo;
            }
            break;
        default:
            break;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x0088D220
bool8_t CVehicleSpecification::IsZappableClass() const {
    return m_vehicleClass != 6;
}

// FUNCTION: DRIVER 0x0088D230
void CVehicleSpecification::FindAttachmentByType(uint32_t type, uint32_t subType, VehicleAttachmentOut *out, int32_t occurrence) const {
    uint32_t count = m_modelSubHeader->attachmentCount;
    for (uint32_t i = 0; i < count; ++i) {
        const VehicleModelNode *node = &m_modelNodes[m_attachmentNodeIndices[i]];
        if (node->type == type && subType == node->subType && occurrence-- <= 0) {
            ExtractAttachmentTransform(node, out);
            return;
        }
    }
}

// FUNCTION: DRIVER 0x0088D2B0
uint32_t CVehicleSpecification::CollectAttachmentsByType(uint32_t type, uint32_t subType, VehicleAttachmentOut *outArray, uint32_t maxCount) const {
    uint32_t found = 0;
    for (uint32_t i = 0; i < m_modelSubHeader->attachmentCount && found < maxCount; ++i) {
        const VehicleModelNode *node = &m_modelNodes[m_attachmentNodeIndices[i]];
        if (node->type == type && node->subType == subType) {
            ExtractAttachmentTransform(node, &outArray[found]);
            ++found;
        }
    }
    return found;
}

// FUNCTION: DRIVER 0x0088D330
void CVehicleSpecification::FindCameraLocator(uint32_t subType, VehicleCameraLocatorOut *out, int32_t occurrence) const {
    uint32_t count = m_modelSubHeader->locatorCount;
    for (uint32_t i = 0; i < count; ++i) {
        const VehicleModelNode *node = &m_modelNodes[m_locatorNodeIndices[i]];
        if (node->type == 0x10 && subType == node->subType && occurrence-- <= 0) {
            ExtractCameraLocator(node, out);
            return;
        }
    }
}

// FUNCTION: DRIVER 0x0088D3B0 SIZE 0x83
void CVehicleSpecification::GetAttachmentPosition(Vec4f *outPos, uint32_t type, uint32_t subType) const {
    uint32_t i = 0;
    uint32_t count = m_modelHeader->nodeCount;
    for (; i < count; ++i) {
        if (m_modelNodes[i].type == type && subType == m_modelNodes[i].subType && -1 != m_modelNodes[i].attachmentIndex) {
            *outPos = m_attachmentData[m_modelNodes[i].attachmentIndex].position;
            outPos->SetWFromSelectMask();
            return;
        }
    }
}

// FUNCTION: DRIVER 0x0088D540
bool CVehicleSpecification::FindPartTransformAndShape(uint32_t type, uint32_t subType, int32_t occurrence, uint32_t unusedParam, Mat44f *outTransform, void **outShape) const {
    const VehicleModelNode *node = m_modelNodes;
    uint32_t bit = 1u << (type - 1);
    const VehicleModelNode *end = node + node->subtreeCount;
    while (node < end) {
        if (node->type == type && node->subType == subType && -1 != node->partIndex && occurrence-- <= 0) {
            *outTransform = m_deformablePartTransforms[node->partIndex].transform;
            if (node->shapeIndex != -1) {
                *outShape = HavokShapeContainer_GetShape(m_havokShapeContainer, node->shapeIndex);
            } else {
                *outShape = 0;
            }
            return true;
        }
        uint32_t step = 1;
        if ((node->childTypeMask & bit) == 0) {
            step = node->subtreeCount;
        }
        node += step;
    }
    return false;
}

static __forceinline float ClampMinFloat(float val, float lo) {
    return (val < lo) ? lo : val;
}

// FUNCTION: DRIVER 0x0088D750
float CVehicleSpecification::GetStaticSuspensionDrop(bool recompute) const {
    if (!recompute) {
        return m_staticSuspensionDrop;
    }
    const SpecFloatValue mass = m_config.GetParamByOffset(0x2960);
    float negGravity = -m_config.GetParamByOffset(0x2B90).value;
    float denom = 25.0f * (float)m_wheelCount;
    float drop = ((negGravity * mass.value) / denom) / m_config.GetParamByOffset(0x2964).value;
    drop = ClampMinFloat(drop, m_config.GetParamByOffset(0x2970).value);
    return drop;
}

// FUNCTION: DRIVER 0x0088D930 SIZE 0x62
void CVehicleSpecification::InitLodRenderLists() {
    for (uint32_t lod = 0; lod < 3; ++lod) {
        VehicleLodRenderList &list = m_lodRenderLists[lod];
        for (uint32_t i = 0; i < 64; ++i) {
            list.entries[i].nodeIndex = 0xFFFFFFFF;
            list.entries[i].submeshCount = 0;
        }
    }
    BuildLodRenderList(0);
    BuildLodRenderList(1);
    BuildLodRenderList(2);
    m_activeLodRenderList = &m_lodRenderLists[0];
}

// FUNCTION: DRIVER 0x0088E230
void CVehicleSpecification::GetCameraLookOffset(Vec4f *outOffset, int32_t cameraType) const {
    *outOffset = MakeVec4f(0.0f, 0.0f, 0.0f, 0.0f);
    switch (cameraType) {
    case 0x11:
        *outOffset = MakeVec4f(
            m_config.GetParamByOffset(0x2E1C).value,
            m_config.GetParamByOffset(0x2E20).value,
            m_config.GetParamByOffset(0x2E24).value,
            1.0f);
        break;
    case 0x19:
        *outOffset = MakeVec4f(
            m_config.GetParamByOffset(0x3200).value,
            m_config.GetParamByOffset(0x3204).value,
            m_config.GetParamByOffset(0x3208).value,
            1.0f);
        break;
    case 0x1C:
        *outOffset = MakeVec4f(
            m_config.GetParamByOffset(0x2EB0).value,
            m_config.GetParamByOffset(0x2EB4).value,
            m_config.GetParamByOffset(0x2EB8).value,
            1.0f);
        break;
    default:
        break;
    }
}

// FUNCTION: DRIVER 0x00890820
void CVehicleSpecification_PlacementConstruct(void *mem) {
    if (mem != 0) {
        new (mem) CVehicleSpecification();
    }
}

// FUNCTION: DRIVER 0x00890830
CVehicleSpecification::~CVehicleSpecification() {
    const VehicleModelNode *node = m_modelSubHeader->rootNodes;
    const VehicleModelNode *end = node + node->subtreeCount;
    while (node < end) {
        g_UidTable.Remove(node->meshUid.ToU64());
        uint32_t step = 1;
        if (node->childTypeMask == 0) {
            step = node->subtreeCount;
        }
        node += step;
    }
}

// FUNCTION: DRIVER 0x00890F10
__declspec(noinline) void VehicleShaderVariantGroup_CopyRange(const VehicleShaderVariantGroup *first, const VehicleShaderVariantGroup *last, VehicleShaderVariantGroup *dest) {
    for (; first != last; ++first, ++dest) {
        if (dest != 0) {
            uint32_t count = first->m_count;
            dest->m_count = count;
            VehicleShaderVariant_CopyRange(first->m_variants, first->m_variants + count, dest->m_variants);
        }
    }
}

// FUNCTION: DRIVER 0x008914A0
CVehicleSpecification *CVehicleSpecification::ScalarDeletingDtor(uint8_t flags) {
    this->CVehicleSpecification::~CVehicleSpecification();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

__forceinline VehicleShaderVariantGroupList &VehicleShaderVariantGroupList::operator=(const VehicleShaderVariantGroupList &rhs) {
    if (this != &rhs) {
        m_count = 0;
        VehicleShaderVariantGroup_CopyRange(rhs.m_groups, rhs.m_groups + rhs.m_count, m_groups);
        m_count = rhs.m_count;
    }
    return *this;
}

// FUNCTION: DRIVER 0x008914F0
VehicleSpecConfig &VehicleSpecConfig::operator=(const VehicleSpecConfig &rhs) {
    m_variantGroups = rhs.m_variantGroups;
    m_byte_2950 = rhs.m_byte_2950;
    uint32_t i = 0;
    do {
        m_bytes_2951[i] = rhs.m_bytes_2951[i];
        ++i;
    } while (i < 3);
    i = 0;
    do {
        m_u32s_2954[i] = rhs.m_u32s_2954[i];
        ++i;
    } while (i < 3);
    i = 0;
    do {
        m_params[i] = rhs.m_params[i];
        ++i;
    } while (i < 0x25F);
    return *this;
}

// FUNCTION: DRIVER 0x00891590
float Math_PowIntFloat(float x, int32_t y) {
    uint32_t n;
    if (y >= 0) {
        n = (uint32_t)y;
    } else {
        n = (uint32_t)(-y);
    }
    for (float z = 1.0f; ; x *= x) {
        if ((n & 1) != 0) {
            z *= x;
        }
        if ((n >>= 1) == 0) {
            return (y < 0) ? (1.0f / z) : z;
        }
    }
}

// FUNCTION: DRIVER 0x008915F0
float DashGaugesSlot::GetNeedleValue(int32_t index) const {
    return m_needleValues[index - 1];
}

#pragma intrinsic(memset)

namespace {

static __forceinline Vec4f GetRowCopy(const Vec4f &r) {
    return r;
}

static __forceinline float Dot4_XYZW(const AIVec4 &s, const AIVec4 &a) {
    return s.x * a.x + s.y * a.y + s.z * a.z + s.w * a.w;
}

} // namespace

// FUNCTION: DRIVER 0x0088BD10
void VehicleSpecConfigExt::InitHandlingHeaderDefaults() {
    m_byte_2950 = 0;
    memset(m_bytes_2951, 0xFF, sizeof(m_bytes_2951));
    memset(m_u32s_2954, 0, sizeof(m_u32s_2954));
}

// FUNCTION: DRIVER 0x0088C150 SIZE 0x4B
void VehicleSpecConfigExt::SelectShaderVariantsBySeed(VehicleVariantSelection *outSel, uint32_t seed) const {
    outSel->m_count = 0;
    for (uint32_t i = 0; i < m_variantGroups.m_count; ++i) {
        uint8_t *slot = outSel->m_indices + outSel->m_count;
        if (slot != 0) {
            *slot = static_cast<uint8_t>(seed % m_variantGroups.m_groups[i].m_count);
        }
        ++outSel->m_count;
    }
}

// FUNCTION: DRIVER 0x0088C650
void VehicleVariantSelection::ResizeFill(uint32_t newCount, const uint8_t *fillVal) {
    if (newCount < m_count) {
        // POD elements require no destruction
    } else if (newCount > m_count) {
        uint8_t *dst = m_indices + m_count;
        uint8_t *end = m_indices + newCount;
        for (; dst != end; ++dst) {
            if (dst != 0) {
                *dst = *fillVal;
            }
        }
    }
    m_count = newCount;
}

// FUNCTION: DRIVER 0x0088C770 SIZE 0xAC
bool8_t __cdecl VehicleSpec_IsNodeExteriorBodyPart(int32_t nodeType, uint32_t nodeSubtype) {
    switch (nodeType) {
    case 1:
        switch (nodeSubtype) {
        case 0x05:
        case 0x0A:
        case 0x0B:
        case 0x0F:
        case 0x24:
        case 0x26:
        case 0x27:
        case 0x2E:
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x48:
        case 0x49:
        case 0x50:
        case 0x51:
        case 0x73:
        case 0x7C:
            return 1;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00891EA0
void __cdecl Vec4_AddScaledProjection(AIVec4 *dst, const AIVec4 *src, const AIVec4 *axis, float scale) {
    float dot = Dot4_XYZW(*src, *axis);
    float k = dot * scale;
    *dst = *dst + (*axis * k);
}

// FUNCTION: DRIVER 0x00891F60
void __cdecl Vec4_AddAsymmetricProjection(AIVec4 *dst, const AIVec4 *src, const AIVec4 *axis, float posScale, float negScale) {
    float dot = Dot4_XYZW(*src, *axis);
    if (dot > 0.0f) {
        negScale = posScale;
    }
    dot *= negScale;
    *dst = *dst + (*axis * dot);
}

// FUNCTION: DRIVER 0x00896360
void Mat3x4BasisOps::TransposeBasis(const Mat34f *src) {
    Vec4f c2a = GetRowCopy(src->row2);
    Vec4f c0a = GetRowCopy(src->row0);
    Vec4f c2b = GetRowCopy(src->row2);
    Vec4f c0b = GetRowCopy(src->row0);

    Vec4f r0;
    {
        Vec4f c1 = GetRowCopy(src->row1);
        r0.x = c0a.x;
        r0.y = c1.x;
        r0.z = c2a.x;
        r0.w = 0.0f;
    }

    Vec4f r1;
    {
        Vec4f c1 = GetRowCopy(src->row1);
        r1.x = c0a.y;
        r1.y = c1.y;
        r1.z = c2a.y;
        r1.w = c1.w;
    }

    Vec4f r2;
    {
        Vec4f c1 = GetRowCopy(src->row1);
        r2.x = c0b.z;
        r2.y = c1.z;
        r2.z = c2b.z;
        r2.w = c1.w;
    }

    row0 = r0;
    row1 = r1;
    row2 = r2;
}

// FUNCTION: DRIVER 0x00898F40
int32_t __cdecl VehicleModelData_ComputeTotalSize(const VehicleModelDataHeader *header) {
    uint32_t size = 0x60;
    size += static_cast<uint32_t>(header->m_nodeCount) * 0x50u;
    size += header->m_count2B * 0xB0;
    size += header->m_count24 * 0x40;
    size += header->m_count32 * 0x40;
    size += header->m_count52 * 0x20;
    size += header->m_count50 * 0x20;
    size += header->m_count28 * 0x20;
    size += header->m_count30 * 0x30;
    size += header->m_count2C * 0x30;
    size += header->m_count2A * 0x30;
    size += header->m_count29 * 0x30;
    size += header->m_count36 * 0x10;
    size += header->m_count2E * 0x10;
    size += header->m_count2D * 0x10;
    size += header->m_count26 * 0x10;
    size += header->m_sectionSize20;
    size += header->m_sectionSize1C;
    size += header->m_sectionSize18;
    return static_cast<int32_t>(size);
}

// FUNCTION: DRIVER 0x00899030
void __cdecl VehicleShaderVariants_ApplyToMaterial(
    const VehicleVariantSelection *sel,
    const VehicleShaderVariantGroupData *variantGroups,
    ShaderParamBlock *materialParamBlock) {
    const uint8_t *it = sel->m_indices;
    const uint8_t *end = sel->m_indices + sel->m_count;
    const VehicleShaderVariantGroupData *group = variantGroups;
    for (; it != end; ++it) {
        const VehicleShaderVariantData &variant = group->m_variants[*it];
        const VehicleShaderVariantParam *pEnd = variant.m_params + variant.m_paramCount;
        for (const VehicleShaderVariantParam *p = variant.m_params; p != pEnd; ++p) {
            switch (p->m_paramType) {
            case 3: {
                Vec4f v = MakeVec4f(p->m_value.x, p->m_value.y, p->m_value.z, p->m_value.w);
                uint32_t idx = materialParamBlock->count;
                ShaderParamKey *key = &materialParamBlock->keys_array[idx];
                ShaderParamValue *val = &materialParamBlock->values_array[idx];
                memcpy(val, &v, sizeof(v));
                key->type = 3;
                key->id = p->m_nameHash;
                ++materialParamBlock->count;
                break;
            }
            case 1:
                materialParamBlock->AddScalar(&p->m_nameHash, p->m_value.x);
                break;
            default:
                break;
            }
        }
        ++group;
    }
}

// FUNCTION: DRIVER 0x005A7F20
VehicleLodSlot::VehicleLodSlot() {
    m_state = 0;
    m_loadedModelId = -1;
    m_requestedModelId = -1;
    m_activeInterior = 0xFFFF;
    m_activeExterior = 0xFFFF;
    m_desiredInterior = 0xFFFF;
    m_desiredExterior = 0xFFFF;
    m_unloadingInterior = 0xFFFF;
    m_unloadingExterior = 0xFFFF;
    m_ageFrames = 0;
    m_interiorReady = 0;
    m_exteriorReady = 0;
    m_isLocked = 0;
}

// FUNCTION: DRIVER 0x005A7FB0
void VehicleLodSlot::Shutdown() {
    m_state = 5;
}

// FUNCTION: DRIVER 0x005A7FC0
void VehicleLodSlot::RequestModel(int32_t model) {
    if (!m_isLocked) {
        m_requestedModelId = model;
        m_desiredInterior = static_cast<uint16_t>(static_cast<uint32_t>(model) + 1000);
        m_desiredExterior = static_cast<uint16_t>(static_cast<uint32_t>(model) + 2000);
        m_ageFrames = 0;
    }
}

uint32_t g_AiEvadeTypeTable[25] = { // 0x00F3EDD0
    0, 2, 2, 2, 0, 1, 1, 1, 1, 0,
    1, 1, 1, 2, 0, 0, 0, 0, 2, 2,
    2, 2, 1, 1, 2
};
