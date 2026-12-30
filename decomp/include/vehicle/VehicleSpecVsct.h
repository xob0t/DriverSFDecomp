#ifndef DSF_SPIKE_VEHICLE_SPEC_VSCT_H
#define DSF_SPIKE_VEHICLE_SPEC_VSCT_H

#include "dsf_decomp.h"
#include "ai/AIVec4.h"
#include "vehicle/VehicleProvider.h"

struct VsctRecord {
    uint16_t spoolId;      // +0x00
    uint8_t  vehicleType;  // +0x02
    uint8_t  occupantRig;  // +0x03
    uint16_t reserved;     // +0x04
    char     name[16];     // +0x06
    uint8_t  nameNul;      // +0x16
    uint8_t  const17;      // +0x17
    uint8_t  shiftUp;      // +0x18
    uint8_t  shiftDown;    // +0x19
    uint8_t  isAutomatic;  // +0x1A
    uint8_t  category;     // +0x1B
};

struct VsctTable {
    uint32_t   fourcc;     // +0x00 ("VSCT")
    uint16_t   version;    // +0x04
    uint16_t   count;      // +0x06
    VsctRecord records[1]; // +0x08
};

class VsctChunk {
public:
    uint32_t GetFourCC() const;
};

class VehicleSpoolVsct {
public:
    void      *m_vftable;  // +0x00
    VsctTable *m_vsctData; // +0x04

    void UnloadVsct();
};

struct EngineInstance {
    uint8_t          m_pad_000[0x780];
    VehicleProvider *m_vehicleProvider; // +0x780
};

struct ChunkReader {
    void        **m_vftable;          // +0x0000
    int32_t       m_sourceMode;       // +0x0004
    uint8_t       m_entries[17600];   // +0x0008
    uint32_t      m_entryCount;       // +0x44C8
    void         *m_payloadPtrs[1100];// +0x44CC
    uint32_t      m_ptrCount;         // +0x55FC
    int32_t       m_fileHandle;       // +0x5600
    ChunkReader  *m_parentReader;     // +0x5604
    int32_t       m_parentEntryIndex; // +0x5608
    int32_t       m_childRefcount;    // +0x560C
    uint32_t      m_asyncState;       // +0x5610
    uint8_t       m_headerReadFlag;   // +0x5614
    bool8_t       m_openSucceeded;    // +0x5615
    uint8_t       m_pad_5616[2];      // +0x5616 (total 0x5618)

    ChunkReader();
    ~ChunkReader();
    bool OpenFromMemory(void *data, bool flag);
    uint32_t GetEntryCount() const;
    uint32_t GetTag(uint32_t index) const;
    void *GetPayloadPtr(uint32_t index) const;
};

struct GwldEntry {
    uint8_t m_data[0x20];
};

struct GwldTableHeader {
    uint32_t  magic;      // +0x00
    uint32_t  entryCount; // +0x04
    GwldEntry entries[1]; // +0x08
};

class GwldChunk {
public:
    void            *m_vftable;      // +0x00
    GwldTableHeader *m_header;       // +0x04
    GwldEntry       *m_entriesBegin; // +0x08
    GwldEntry       *m_entriesEnd;   // +0x0C

    void LoadTable(ChunkReader *parentReader, uint32_t entryIndex);
};

struct SpecByteParam {
    uint8_t value;
    SpecByteParam &operator=(const SpecByteParam &rhs) {
        value = rhs.value;
        return *this;
    }
};

struct SpecU32Param {
    uint32_t value;
    SpecU32Param &operator=(const SpecU32Param &rhs) {
        value = rhs.value;
        return *this;
    }
};

struct SpecFloatValue {
    float value;
};

struct SpecFloatParam {
    SpecFloatValue inner;
    SpecFloatParam &operator=(const SpecFloatParam &rhs) {
        inner = rhs.inner;
        return *this;
    }
};

struct VehicleShaderVariant {
    uint8_t m_data[0xDC];
};

struct VehicleShaderVariantGroup {
    VehicleShaderVariant m_variants[16]; // +0x000..+0xDBF
    uint32_t             m_count;        // +0xDC0 (total 0xDC4)
};

struct VehicleShaderVariantGroupList {
    VehicleShaderVariantGroup m_groups[3]; // +0x0000..+0x294B
    uint32_t                  m_count;     // +0x294C (total 0x2950)

    VehicleShaderVariantGroupList &operator=(const VehicleShaderVariantGroupList &rhs);
};

struct VehicleSpecConfig {
    VehicleShaderVariantGroupList m_variantGroups; // +0x0000..+0x294F
    uint8_t                       m_byte_2950;     // +0x2950
    SpecByteParam                 m_bytes_2951[3]; // +0x2951..+0x2953
    SpecU32Param                  m_u32s_2954[3];  // +0x2954..+0x295F
    SpecFloatParam                m_params[0x25F]; // +0x2960..+0x32DB

    __forceinline SpecFloatValue GetParamByOffset(uint32_t byteOffset) const {
        return m_params[(byteOffset - 0x2960) >> 2].inner;
    }

    VehicleSpecConfig &operator=(const VehicleSpecConfig &rhs);
};

struct UidPair {
    uint32_t hi; // +0x00
    uint32_t lo; // +0x04

    __forceinline uint64_t ToU64() const {
        return ((uint64_t)hi << 32) | (uint64_t)lo;
    }
};

struct VehicleAltUidEntry {
    uint32_t lod1Hi; // +0x00
    uint32_t lod1Lo; // +0x04
    uint32_t lod2Hi; // +0x08
    uint32_t lod2Lo; // +0x0C
};

struct VehicleModelNode {
    UidPair  meshUid;         // +0x00
    uint16_t type;            // +0x08
    uint16_t subType;         // +0x0A
    uint32_t childTypeMask;   // +0x0C
    uint32_t pad_10;          // +0x10
    uint16_t subtreeCount;    // +0x14
    uint8_t  pad_16[4];       // +0x16
    int16_t  attachmentIndex; // +0x1A
    uint16_t pad_1C;          // +0x1C
    int16_t  partIndex;       // +0x1E
    int32_t  shapeIndex;      // +0x20
    uint8_t  pad_24[0x06];    // +0x24
    int16_t  panelPartIndex;  // +0x2A
    uint8_t  pad_2C[0x02];    // +0x2C
    int16_t  locatorIndex;    // +0x2E
    uint8_t  pad_30[0x0E];    // +0x30
    int16_t  altUidIndex;     // +0x3E
    uint16_t pad_40;          // +0x40
    int16_t  meshSlotIndex;   // +0x42
    uint8_t  pad_44[0x0C];    // +0x44 (total 0x50)
};

struct VehicleModelHeader {
    uint8_t  m_pad_00[0x0C];
    uint32_t version;   // +0x0C
    uint32_t nodeCount; // +0x10
    uint32_t modelId;   // +0x14
};

struct VehicleModelSubHeader {
    uint8_t          m_pad_00[0x28];
    uint8_t          attachmentCount; // +0x28
    uint8_t          m_pad_29;        // +0x29
    uint8_t          hingeCount;      // +0x2A
    uint8_t          deformableCount; // +0x2B
    uint8_t          m_pad_2C[4];     // +0x2C
    uint16_t         locatorCount;    // +0x30
    uint8_t          m_pad_32[0x2E];  // +0x32
    VehicleModelNode rootNodes[1];    // +0x60
};

struct VehicleAttachmentData {
    Vec4f position;  // +0x00
    Vec4f direction; // +0x10 (total 0x20)
};

struct VehicleCameraLocatorData {
    Vec4f   position;     // +0x00
    Vec4f   direction;    // +0x10
    float   fov;          // +0x20
    uint8_t pad_24[0x0C]; // +0x24 (total 0x30)
};

struct VehicleAttachmentOut {
    Vec4f   position;  // +0x00
    Vec4f   direction; // +0x10
    int32_t partIndex; // +0x20
    int32_t nodeIndex; // +0x24
    bool8_t valid;     // +0x28
    uint8_t pad_29[3]; // +0x29 (total 0x2C)
};

struct VehicleCameraLocatorOut {
    Vec4f   position;  // +0x00
    Vec4f   direction; // +0x10
    float   fov;       // +0x20
    int32_t nodeIndex; // +0x24
    bool8_t valid;     // +0x28
    uint8_t pad_29[3]; // +0x29 (total 0x2C)
};

struct VehicleDeformablePartTransform {
    Mat44f  transform;    // +0x00..+0x3F
    uint8_t pad_40[0x70]; // +0x40..+0xAF (total 0xB0)
};

struct VehicleSubMeshRegion {
    uint8_t  pad_00[0x24];
    uint32_t regionMask; // +0x24 (at +0x2C in CVehicleSpecification)
    uint8_t  pad_28[0x08]; // total 0x30
};

struct VehicleLodRenderEntry {
    uint32_t nodeIndex;    // +0x00
    uint32_t submeshCount; // +0x04
};

struct VehicleLodRenderList {
    VehicleLodRenderEntry entries[64];  // +0x000..+0x1FF
    uint8_t               pad_200[0x100]; // +0x200..+0x2FF (total 0x300)
};

#include "common/IActiveLifeBehaviour.h"

class CVehicleSpecification : public IActiveLifeBehaviour {
public:
    uint8_t                          m_pad_0004[0x04];                // +0x0004
    VehicleSubMeshRegion             m_regions[16];                   // +0x0008..+0x0307
    uint8_t                          m_pad_0308[0x08];                // +0x0308..+0x030F
    VehicleSpecConfig                m_config;                        // +0x0310..+0x35EB
    uint8_t                          m_pad_35EC[0x04];                // +0x35EC..+0x35EF
    Vec4f                            m_comOffset;                     // +0x35F0..+0x35FF
    uint8_t                          m_pad_3600[0x284];               // +0x3600..+0x3883
    float                            m_wheelRestY_3884;               // +0x3884
    uint8_t                          m_pad_3888[0x78];                // +0x3888..+0x38FF
    AIVec4                           m_wheelGroundOffsets[8];         // +0x3900..+0x397F
    uint8_t                          m_pad_3980[0x260];               // +0x3980..+0x3BDF
    VehicleLodRenderList             m_lodRenderLists[3];             // +0x3BE0..+0x44DF
    uint8_t                          m_pad_44E0[0x70];                // +0x44E0..+0x454F
    VehicleLodRenderList            *m_activeLodRenderList;           // +0x4550
    int32_t                          m_attachmentNodeIndices[64];     // +0x4554..+0x4653
    int32_t                          m_locatorNodeIndices[32];        // +0x4654..+0x46D3
    int32_t                          m_deformablePartNodeIndices[32]; // +0x46D4..+0x4753
    int32_t                          m_hingePartNodeIndices[32];      // +0x4754..+0x47D3
    uint8_t                          m_pad_47D4[0x7C];                // +0x47D4..+0x484F
    VehicleModelHeader              *m_modelHeader;                   // +0x4850
    uint8_t                          m_pad_4854[0x04];                // +0x4854
    const VsctRecord                *m_modelInfo;                     // +0x4858
    VehicleModelSubHeader           *m_modelSubHeader;                // +0x485C
    VehicleModelNode                *m_modelNodes;                    // +0x4860
    VehicleDeformablePartTransform  *m_deformablePartTransforms;      // +0x4864
    void                            *m_hingePivotTable;               // +0x4868
    VehicleAttachmentData           *m_attachmentData;                // +0x486C
    void                            *m_variantPropTable;              // +0x4870
    VehicleCameraLocatorData        *m_cameraLocatorData;             // +0x4874
    uint8_t                          m_pad_4878[0x18];                // +0x4878..+0x488F
    VehicleAltUidEntry              *m_altUidTable;                   // +0x4890
    uint8_t                          m_pad_4894[0x08];                // +0x4894..+0x489B
    void                            *m_havokShapeContainer;           // +0x489C
    void                            *m_chassisCollisionShape;         // +0x48A0
    uint8_t                          m_pad_48A4[0x08];                // +0x48A4..+0x48AB
    uint32_t                         m_vehicleClass;                  // +0x48AC
    uint8_t                          m_pad_48B0[0x3C];                // +0x48B0..+0x48EB
    float                            m_staticSuspensionDrop;          // +0x48EC
    float                            m_spawnHeightOffset;             // +0x48F0
    uint32_t                         m_wheelCount;                    // +0x48F4
    uint8_t                          m_pad_48F8[0x3F];                // +0x48F8..+0x4936
    bool8_t                          m_wheelPresent[8];               // +0x4937..+0x493E
    uint8_t                          m_pad_493F[0x81];                // +0x493F..+0x49BF (PC 1.04 0x008914C0: new(0x49C0))

    CVehicleSpecification();
    __declspec(noinline) virtual ~CVehicleSpecification();
    CVehicleSpecification *ScalarDeletingDtor(uint8_t flags);

    uint32_t GetModelId() const;
    uint32_t GetVehicleClass() const;
    __declspec(noinline) void ExtractAttachmentTransform(const VehicleModelNode *node, VehicleAttachmentOut *out) const;
    __declspec(noinline) void ExtractCameraLocator(const VehicleModelNode *node, VehicleCameraLocatorOut *out) const;
    void *GetChassisCollisionShape() const;
    void *GetCollisionShapeTable() const;
    int32_t FindHingeSlotByPartType(uint32_t type, uint32_t subType) const;
    int32_t FindDeformableSlotByPartType(uint32_t type, uint32_t subType) const;
    uint32_t GetSirenType() const;
    uint32_t GetAiEvadeType() const;
    uint32_t GetRawRoleOrSirenByte() const;
    uint32_t TestRegionBit(uint8_t regionIndex, uint32_t bitIndex) const;
    uint64_t GetAltUidPair(uint16_t altIndex, int32_t lodLevel) const;
    uint64_t GetNodeMeshUid(const VehicleModelNode *node, int32_t lodLevel) const;
    bool8_t IsZappableClass() const;
    void FindAttachmentByType(uint32_t type, uint32_t subType, VehicleAttachmentOut *out, int32_t occurrence) const;
    uint32_t CollectAttachmentsByType(uint32_t type, uint32_t subType, VehicleAttachmentOut *outArray, uint32_t maxCount) const;
    void FindCameraLocator(uint32_t subType, VehicleCameraLocatorOut *out, int32_t occurrence) const;
    void GetAttachmentPosition(Vec4f *outPos, uint32_t type, uint32_t subType) const;
    bool FindPartTransformAndShape(uint32_t type, uint32_t subType, int32_t occurrence, uint32_t unusedParam, Mat44f *outTransform, void **outShape) const;
    float ComputeSuspensionTargetOffset(float inputVal, const VehicleSpecConfig *cfg, bool unclamped) const;
    float GetStaticSuspensionDrop(bool recompute) const;
    void BuildLodRenderList(uint32_t lodIndex);
    void InitLodRenderLists();
    void GetCameraLookOffset(Vec4f *outOffset, int32_t cameraType) const;
    Vec4f GetWheelGroundRestPosition(uint32_t wheelIndex, bool flag) const;
    float GetSpawnHeightOffset(bool recompute) const;
};

class DrivingActionProfile {
public:
    uint32_t GetClassId() const;
};

struct Vec4LaneRef {
    Vec4f   *vec;  // +0x00
    uint32_t lane; // +0x04

    Vec4LaneRef SubtractLaneMasked(const Vec4LaneRef &rhs);
};

class PhysicsVehicle;

class DashGaugesSlot {
public:
    float   m_needleValues[7];         // +0x00..+0x1B
    float   m_digitalUvOffsets[7][4];  // +0x1C..+0x8B
    int32_t m_attachedPhysicsVehicle;  // +0x8C
    float   m_smoothedRpm;             // +0x90
    bool8_t m_lightsOrDimFlag;         // +0x94

    DashGaugesSlot();
    float GetNeedleValue(int32_t index) const;
};

#include <stddef.h>
#define DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(cond, name) typedef char dsf_vehicle_spec_vsct_sa_##name[(cond) ? 1 : -1]
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VsctRecord) == 0x1C, VsctRecord_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VsctRecord, spoolId) == 0, VsctRecord_spoolId);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VsctRecord, category) == 0x1B, VsctRecord_category);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VehicleShaderVariantGroup) == 0xDC4, VehicleShaderVariantGroup_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleShaderVariantGroup, m_variants) == 0, VehicleShaderVariantGroup_m_variants);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleShaderVariantGroup, m_count) == 0xDC0, VehicleShaderVariantGroup_m_count);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VehicleShaderVariantGroupList) == 0x2950, VehicleShaderVariantGroupList_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleShaderVariantGroupList, m_groups) == 0, VehicleShaderVariantGroupList_m_groups);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleShaderVariantGroupList, m_count) == 0x294C, VehicleShaderVariantGroupList_m_count);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VehicleSpecConfig) == 0x32DC, VehicleSpecConfig_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleSpecConfig, m_variantGroups) == 0, VehicleSpecConfig_m_variantGroups);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleSpecConfig, m_byte_2950) == 0x2950, VehicleSpecConfig_m_byte_2950);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleSpecConfig, m_params) == 0x2960, VehicleSpecConfig_m_params);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VehicleModelNode) == 0x50, VehicleModelNode_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelNode, meshUid) == 0, VehicleModelNode_meshUid);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelNode, type) == 8, VehicleModelNode_type);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelNode, meshSlotIndex) == 0x42, VehicleModelNode_meshSlotIndex);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VehicleAttachmentData) == 0x20, VehicleAttachmentData_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleAttachmentData, position) == 0, VehicleAttachmentData_position);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleAttachmentData, direction) == 0x10, VehicleAttachmentData_direction);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VehicleCameraLocatorData) == 0x30, VehicleCameraLocatorData_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleCameraLocatorData, position) == 0, VehicleCameraLocatorData_position);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleCameraLocatorData, direction) == 0x10, VehicleCameraLocatorData_direction);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleCameraLocatorData, fov) == 0x20, VehicleCameraLocatorData_fov);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VehicleAttachmentOut) == 0x2C, VehicleAttachmentOut_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleAttachmentOut, position) == 0, VehicleAttachmentOut_position);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleAttachmentOut, partIndex) == 0x20, VehicleAttachmentOut_partIndex);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleAttachmentOut, nodeIndex) == 0x24, VehicleAttachmentOut_nodeIndex);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleAttachmentOut, valid) == 0x28, VehicleAttachmentOut_valid);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VehicleDeformablePartTransform) == 0xB0, VehicleDeformablePartTransform_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleDeformablePartTransform, transform) == 0, VehicleDeformablePartTransform_transform);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VehicleSubMeshRegion) == 0x30, VehicleSubMeshRegion_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleSubMeshRegion, regionMask) == 0x24, VehicleSubMeshRegion_regionMask);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(VehicleLodRenderList) == 0x300, VehicleLodRenderList_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleLodRenderList, entries) == 0, VehicleLodRenderList_entries);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(EngineInstance, m_vehicleProvider) == 0x780, EngineInstance_m_vehicleProvider);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(ChunkReader) == 0x5618, ChunkReader_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_vftable) == 0, ChunkReader_m_vftable);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_sourceMode) == 0x4, ChunkReader_m_sourceMode);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_entries) == 0x8, ChunkReader_m_entries);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_entryCount) == 0x44C8, ChunkReader_m_entryCount);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_payloadPtrs) == 0x44CC, ChunkReader_m_payloadPtrs);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_ptrCount) == 0x55FC, ChunkReader_m_ptrCount);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_fileHandle) == 0x5600, ChunkReader_m_fileHandle);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_parentReader) == 0x5604, ChunkReader_m_parentReader);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_parentEntryIndex) == 0x5608, ChunkReader_m_parentEntryIndex);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_childRefcount) == 0x560C, ChunkReader_m_childRefcount);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_asyncState) == 0x5610, ChunkReader_m_asyncState);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_headerReadFlag) == 0x5614, ChunkReader_m_headerReadFlag);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(ChunkReader, m_openSucceeded) == 0x5615, ChunkReader_m_openSucceeded);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelHeader, version) == 0xC, VehicleModelHeader_version);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelHeader, nodeCount) == 0x10, VehicleModelHeader_nodeCount);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelHeader, modelId) == 0x14, VehicleModelHeader_modelId);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelSubHeader, attachmentCount) == 0x28, VehicleModelSubHeader_attachmentCount);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelSubHeader, hingeCount) == 0x2A, VehicleModelSubHeader_hingeCount);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelSubHeader, deformableCount) == 0x2B, VehicleModelSubHeader_deformableCount);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelSubHeader, locatorCount) == 0x30, VehicleModelSubHeader_locatorCount);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleModelSubHeader, rootNodes) == 0x60, VehicleModelSubHeader_rootNodes);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleCameraLocatorOut, position) == 0, VehicleCameraLocatorOut_position);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleCameraLocatorOut, direction) == 0x10, VehicleCameraLocatorOut_direction);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleCameraLocatorOut, fov) == 0x20, VehicleCameraLocatorOut_fov);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleCameraLocatorOut, nodeIndex) == 0x24, VehicleCameraLocatorOut_nodeIndex);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(VehicleCameraLocatorOut, valid) == 0x28, VehicleCameraLocatorOut_valid);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(DashGaugesSlot) == 0x98, DashGaugesSlot_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(DashGaugesSlot, m_needleValues) == 0, DashGaugesSlot_m_needleValues);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(DashGaugesSlot, m_digitalUvOffsets) == 0x1C, DashGaugesSlot_m_digitalUvOffsets);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(DashGaugesSlot, m_attachedPhysicsVehicle) == 0x8C, DashGaugesSlot_m_attachedPhysicsVehicle);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(DashGaugesSlot, m_smoothedRpm) == 0x90, DashGaugesSlot_m_smoothedRpm);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(DashGaugesSlot, m_lightsOrDimFlag) == 0x94, DashGaugesSlot_m_lightsOrDimFlag);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(sizeof(CVehicleSpecification) == 0x49C0, CVehicleSpecification_size);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(CVehicleSpecification, m_comOffset) == 0x35F0, CVehicleSpecification_comOffset);
DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT(offsetof(CVehicleSpecification, m_wheelCount) == 0x48F4, CVehicleSpecification_wheelCount);
#undef DSF_VEHICLE_SPEC_VSCT_STATIC_ASSERT

#endif // DSF_SPIKE_VEHICLE_SPEC_VSCT_H
