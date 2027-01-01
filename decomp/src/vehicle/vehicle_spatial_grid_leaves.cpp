#include "vehicle/VehicleSpatialGridLeaves.h"

// FUNCTION: DRIVER 0x008CBC10
int32_t VehicleSpatialGrid::PositionToCellId(Vec4f pos) const {
    uint32_t negRow = static_cast<uint32_t>((pos.z - m_originZ) * -0.01f);
    uint32_t col = static_cast<uint32_t>((pos.x - m_originX) * 0.01f);
    return static_cast<int32_t>(col - negRow * 120u);
}

// FUNCTION: DRIVER 0x008CBD60
void VehicleSpatialGrid::Point2DToCellCoords(const float *xzPoint, int32_t *outCol, int32_t *outRow) const {
    *outCol = static_cast<int32_t>(static_cast<uint32_t>((xzPoint[0] - m_originX) * 0.01f));
    *outRow = static_cast<int32_t>(static_cast<uint32_t>((xzPoint[1] - m_originZ) * 0.01f));
}

// FUNCTION: DRIVER 0x008CBE30
void __stdcall VehicleCellList_PushFront(VehicleCellList *cellList, GameVehicle * const *vehiclePtr) {
    if (cellList->m_head != 0) {
        cellList->m_head->m_spatialPrevVehicle = *vehiclePtr;
    }
    (*vehiclePtr)->m_spatialNextVehicle = cellList->m_head;
    (*vehiclePtr)->m_spatialPrevVehicle = 0;
    (*vehiclePtr)->m_spatialCellId = cellList->m_cellId;
    cellList->m_head = *vehiclePtr;
    ++cellList->m_count;
}

static __forceinline Vec4f MakeVec4(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

// FUNCTION: DRIVER 0x008CBF40
void VehicleSpatialGrid::BuildCellAABB(uint32_t cellId, OBB *outBox) const {
    uint32_t col = cellId % 120u;
    uint32_t row = cellId / 120u;
    float minX = static_cast<float>(col) * 100.0f + m_originX;
    float minZ = static_cast<float>(row) * 100.0f + m_originZ;
    Vec4f origin = MakeVec4(minX, -500.0f, minZ, 1.0f);
    Vec4f axisX = MakeVec4(100.0f, 0.0f, 0.0f, 0.0f);
    Vec4f axisY = MakeVec4(0.0f, 1000.0f, 0.0f, 0.0f);
    Vec4f axisZ = MakeVec4(0.0f, 0.0f, 100.0f, 0.0f);
    outBox->SetOriginAndAxes(origin, axisX, axisY, axisZ);
}

// FUNCTION: DRIVER 0x008CC150
VehicleCellList *VehicleSpatialGrid::FindCell(uint32_t cellId) const {
    VehicleCellList *result = 0;
    CellNodeIter it = FindNodeInline(cellId);
    if (it.m_node != 0) {
        result = &it.m_node->m_vehicles;
    }
    return result;
}

// FUNCTION: DRIVER 0x008CC1A0
VehicleCellList::VehicleCellList() {
    m_head = 0;
    m_count = 0;
    m_cellId = -1;
}

// FUNCTION: DRIVER 0x008CC1D0
VehicleCellIterator::VehicleCellIterator(const VehicleCellList &cell)
    : m_current(0)
{
    m_current = cell.m_head;
}

// FUNCTION: DRIVER 0x008CC1F0
VehicleCellIterator::VehicleCellIterator(const VehicleCellList *cell)
    : m_current(0)
{
    if (cell != 0) {
        m_current = cell->m_head;
    }
}

// FUNCTION: DRIVER 0x008CCB10
VehicleSpatialGrid::CellNodeIter VehicleSpatialGrid::FindCellNode(const uint32_t &cellId) const {
    uint32_t k = cellId;
    CellNode *cur = m_cellHashBuckets[k % 701u];
    while (cur != 0 && cur->m_key != k) {
        cur = cur->m_bucketNext;
    }
    return CellNodeIter(cur);
}

// FUNCTION: DRIVER 0x008CCB60
VehicleSpatialGrid::CellNodeIter VehicleSpatialGrid::EraseCellNode(VehicleSpatialGrid::CellNodeIter it) {
    uint32_t k = it.m_node->m_key;
    uint32_t bucketIdx = k % 701u;
    CellNode *cur = m_cellHashBuckets[bucketIdx];
    if (it.m_node == cur) {
        CellNode *iter = m_activeCellsHead;
        if (it.m_node != iter) {
            CellNode *prev = iter;
            for (cur = prev->m_iterNext; cur != it.m_node; cur = cur->m_iterNext) {
                prev = cur;
            }
            prev->m_iterNext = cur->m_iterNext;
        } else {
            m_activeCellsHead = cur->m_iterNext;
        }
        m_cellHashBuckets[bucketIdx] = cur->m_bucketNext;
    } else {
        CellNode *prev = cur;
        for (cur = prev->m_bucketNext; cur != it.m_node; cur = cur->m_bucketNext) {
            prev = cur;
        }
        prev->m_bucketNext = cur->m_bucketNext;
        prev->m_iterNext = cur->m_iterNext;
    }
    it.m_node = it.m_node->m_iterNext;
    cur->m_vehicles.~VehicleCellList();
    cur->m_bucketNext = m_cellPoolHdr.m_nextFreeOrBump;
    ++m_cellPoolHdr.m_freeCount;
    --m_cellPoolHdr.m_activeCount;
    m_cellPoolHdr.m_nextFreeOrBump = cur;
    return it;
}

// FUNCTION: DRIVER 0x008CCD90
void TrackedNearbyVehicleSet::RegisterDeletionListeners() {
    TrackedVehicleLink *end = &m_vehicles.m_sentinel;
    for (TrackedVehicleLink *it = m_vehicles.m_sentinel.next; it != end; it = it->next) {
        static_cast<TrackedVehicleNode *>(it)->value->RegisterDeletionListener(PointerArgHandle(this), 0);
    }
}

// --- Consolidated from build/spike/000F07EE/resume30/vehicle_deform_leaves.cpp (10 safe VAs) ---
#include "vehicle/VehicleDeformLeaves.h"

// FUNCTION: DRIVER 0x00899420 SIZE 0xCA
void __cdecl VehicleShaderParams_ApplyBufferToMaterial(
    VehicleMaterialParamBuffer paramBuf,
    ShaderParamBlock *materialParamBlock) {
    const VehicleMaterialParamEntry *it = paramBuf.m_entries;
    const VehicleMaterialParamEntry *end = paramBuf.m_entries + paramBuf.m_count;
    while (it != end) {
        switch (it->m_type) {
            case 1:
                materialParamBlock->AddScalar(&it->m_paramId, it->m_value.x);
                break;
            case 3: {
                uint32_t idx = materialParamBlock->count;
                Vec4f v = Vec4fInit(it->m_value.x, it->m_value.y, it->m_value.z, it->m_value.w);
                ShaderParamKey *key = &materialParamBlock->keys_array[idx];
                ShaderParamValue *val = &materialParamBlock->values_array[idx];
                memcpy(val, &v, sizeof(Vec4f));
                key->type = 3;
                key->id = it->m_paramId;
                ++materialParamBlock->count;
                break;
            }
            default:
                break;
        }
        ++it;
    }
}

// FUNCTION: DRIVER 0x0089A8E0 SIZE 0x1F2
void __cdecl VehicleDeformablePart_GetHingePhysicsParams(
    uint32_t partSubtype,
    float *outSpring,
    float *outDamping,
    float *outLinDamp,
    float *outAngDamp) {
    switch (partSubtype) {
        case 4:
            *outSpring = 24.0f;
            *outDamping = 1.0f;
            *outLinDamp = 2.0f;
            *outAngDamp = 0.2f;
            break;
        case 5:
            *outSpring = 15.0f;
            *outDamping = 8.0f;
            *outLinDamp = 0.1f;
            *outAngDamp = 0.2f;
            break;
        case 31:
        case 32:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
            *outSpring = 0.0f;
            *outDamping = 9.0f;
            *outLinDamp = 1.5f;
            *outAngDamp = 0.2f;
            break;
        case 33:
        case 34:
            *outSpring = 3000.0f;
            *outDamping = 90.0f;
            *outLinDamp = 0.5f;
            *outAngDamp = 0.2f;
            break;
        case 0:
            *outSpring = 20.0f;
            *outDamping = 9.0f;
            *outLinDamp = 0.5f;
            *outAngDamp = 0.2f;
            break;
        case 35:
        case 36:
            *outSpring = 4000.0f;
            *outDamping = 90.0f;
            *outLinDamp = 0.1f;
            *outAngDamp = 0.4f;
            break;
        default:
            *outSpring = 0.0f;
            *outDamping = 9.0f;
            *outLinDamp = 1.5f;
            *outAngDamp = 0.2f;
            break;
    }
}

// FUNCTION: DRIVER 0x0089AAE0 SIZE 0x20D
void __cdecl VehicleDeformablePart_GetHingeAngleLimits(
    uint32_t partSubtype,
    bool8_t isHingedTier3,
    float *outMinRad,
    float *outMaxRad,
    float *outRestRad,
    float *outBiasRad) {
    switch (partSubtype) {
        case 39:
            *outMinRad = -6.283185482f;
            *outMaxRad = 6.283185482f;
            *outRestRad = 0.0f;
            *outBiasRad = 0.0f;
            break;
        case 116:
            *outMinRad = 0.0f;
            *outMaxRad = 1.570796371f;
            *outRestRad = 0.0f;
            *outBiasRad = 0.0f;
            break;
        case 35:
        case 36:
            *outMinRad = -0.03141592816f;
            *outMaxRad = 0.1256637126f;
            *outRestRad = -0.7539822459f;
            *outBiasRad = -0.7539822459f;
            break;
        case 33:
        case 34:
            *outMinRad = -0.07853981853f;
            *outMaxRad = 0.07853981853f;
            *outRestRad = -0.7068583369f;
            *outBiasRad = -0.7068583369f;
            break;
        case 0:
            *outMinRad = -0.7696902156f;
            *outMaxRad = -0.6283185482f;
            *outRestRad = -0.7696902156f;
            *outBiasRad = 0.0f;
            break;
        default:
            if (isHingedTier3) {
                *outMinRad = -0.7696902156f;
                *outMaxRad = 0.5654867291f;
                *outRestRad = -0.7696902156f;
                *outBiasRad = 0.0f;
            } else {
                *outMinRad = 0.0f;
                *outMaxRad = 0.0f;
                *outRestRad = 0.0f;
                *outBiasRad = 0.0f;
            }
            break;
    }
}

// FUNCTION: DRIVER 0x0089AD20 SIZE 0xBC
bool __cdecl VehicleDeformablePart_UsesLowerDetachThreshold(
    uint32_t nodeType, uint32_t nodeSubtype) {
    if (nodeType == 1 || nodeType == 6) {
        switch (nodeSubtype) {
            case 5:
            case 6:
            case 15:
            case 35:
            case 36:
            case 40:
            case 41:
            case 123:
            case 124:
            case 125:
            case 126:
            case 127:
            case 129:
            case 130:
            case 131:
            case 136:
                return true;
            default:
                break;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x0089ADE0
int32_t __cdecl VehicleDeformablePart_GetConstraintType(int32_t partSubtype) {
    if (partSubtype == 0x75 || partSubtype == 0x78) {
        return 2;
    }
    return 1;
}

// FUNCTION: DRIVER 0x0089AE00
void VehicleDeformablePart::Reset() {
    m_detachState = 0;
    m_partFlags = 0;
    m_prevDeform[0] = 0.0f;
    m_prevDeform[1] = 0.0f;
    m_currDeform[0] = 0.0f;
    m_currDeform[1] = 0.0f;
    m_targetDeform[0] = 0.0f;
    m_targetDeform[1] = 0.0f;
    m_havokRigidBody = 0;
    m_needsDeformLerp = 0;
    m_flag2A = 1;
    m_flag29 = 0;
    m_scratchWear[0] = 0.0f;
    m_scratchWear[1] = 0.0f;
    m_avgDeform = 0.0f;
    m_damageStage = 0;
    m_appliedPivotDeform = 0.0f;
}

// FUNCTION: DRIVER 0x0089B070
void VehicleDeformablePart::UpdateDamageStageFromAverage() {
    float s = m_avgDeform * 2.0f;
    uint8_t stage;
    if (s > 0.6f) {
        stage = 3;
    } else if (s > 0.3f) {
        stage = 2;
    } else if (s > 0.15f) {
        stage = 1;
    } else {
        return;
    }
    if (m_damageStage <= stage) {
        m_damageStage = stage;
    }
}

// FUNCTION: DRIVER 0x0089B950
int32_t VehicleDeformablePartArray::FindByRigidBody(
    const PhysicsVehicleDeformView *physVeh, const void *rigidBody) const {
    for (int32_t i = 0; i < physVeh->m_detachablePartCount; ++i) {
        if (m_parts[i].m_havokRigidBody == rigidBody) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: DRIVER 0x0089BC60
int32_t VehicleDeformablePartArray::IndexOf(const VehicleDeformablePart *elem) const {
    return static_cast<int32_t>(elem - m_parts);
}

// FUNCTION: DRIVER 0x008A2490
uint64_t __cdecl VehiclePartDesc_GetLodModelUid(
    const VehiclePartLodUidPair *lodUidTable,
    const VehiclePartDesc *partDesc,
    int32_t lodTier) {
    uint64_t result = 0xFFFFFFFFFFFFFFFFULL;
    if (partDesc->m_modelIndex >= 0) {
        switch (lodTier) {
            case 0:
                result = (static_cast<uint64_t>(partDesc->m_lod0Hi) << 32) |
                         static_cast<uint64_t>(partDesc->m_lod0Lo);
                break;
            case 1:
                if (partDesc->m_lodEntryIdx >= 0) {
                    const VehiclePartLodUidPair &e = lodUidTable[partDesc->m_lodEntryIdx];
                    result = (static_cast<uint64_t>(e.m_lod1Hi) << 32) |
                             static_cast<uint64_t>(e.m_lod1Lo);
                }
                break;
            case 2:
                if (partDesc->m_lodEntryIdx >= 0) {
                    const VehiclePartLodUidPair &e = lodUidTable[partDesc->m_lodEntryIdx];
                    result = (static_cast<uint64_t>(e.m_lod2Hi) << 32) |
                             static_cast<uint64_t>(e.m_lod2Lo);
                }
                break;
            default:
                break;
        }
    }
    return result;
}

// --- Consolidated from build/spike/000F07EE/vehicle_deform_leaves.cpp (9 safe VAs) ---

static __forceinline const float &MaxFloatRef(const float &a, const float &b) {
    return (a < b) ? b : a;
}

static __forceinline const float &MinFloatRef(const float &a, const float &b) {
    return (b < a) ? b : a;
}

static __forceinline float MinValGt(float a, float b) {
    return (a > b) ? b : a;
}

// FUNCTION: DRIVER 0x00899580
float DrivingSteeringFilter::CombineDualInputs() const {
    float a = m_inputA;
    float b = m_inputB;
    int32_t aPos = (a > 0.0f) ? 1 : 0;
    int32_t bPos = (b > 0.0f) ? 1 : 0;
    float res;
    if (aPos == bPos) {
        if (a > 0.0f) {
            res = MaxFloatRef(a, b);
        } else {
            res = MinFloatRef(a, b);
        }
    } else {
        res = b + a;
    }
    return res;
}

// FUNCTION: DRIVER 0x00899CA0
void VehicleAnimatedPanel::SetOverrideMatrix(
    const AIMat44 *mat, bool8_t isRest, bool8_t overrideActive) {
    m_currentMatrix = *mat;
    m_isRest = isRest;
    m_overrideActive = overrideActive;
}

// FUNCTION: DRIVER 0x0089ACF0
int32_t __cdecl VehicleDeformablePart_IsLateralHingePart(int32_t nodeType, int32_t nodeSubtype) {
    if (nodeType == 1 || nodeType == 6) {
        int32_t ok = (nodeSubtype == 0x23 || nodeSubtype == 0x24);
        if (ok) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0089AED0
void VehicleDeformablePart::AccumulateScratchDamage(float amount, float blendU) {
    float inv = 1.0f - blendU;
    m_scratchWear[0] += amount * inv * inv;
    m_scratchWear[1] += amount * blendU * blendU;
    m_scratchWear[0] = MinValGt(m_scratchWear[0], 1.0f);
    m_scratchWear[1] = MinValGt(m_scratchWear[1], 1.0f);
}

// FUNCTION: DRIVER 0x0089AF70
void VehicleDeformSnapshot::Clear() {
    m_data[0x68] = 0;
    for (int i = 0; i < 32; ++i) {
        m_data[i] = 0;
        m_data[0x20 + i] = 0;
        m_data[0x40 + i] = 0;
    }
    for (int i = 0; i < 4; ++i) {
        m_data[0x60 + i] = 0;
        m_data[0x64 + i] = 0;
    }
}

// FUNCTION: DRIVER 0x0089AFC0
void VehicleDeformablePart::SetTargetDeform(float targetA, float targetB) {
    m_targetDeform[0] = targetA;
    m_targetDeform[1] = targetB;
    m_currDeform[0] = (m_currDeform[0] > targetA) ? targetA : m_currDeform[0];
    m_currDeform[1] = (m_currDeform[1] > targetB) ? targetB : m_currDeform[1];
    m_prevDeform[0] = (m_prevDeform[0] > m_currDeform[0]) ? m_currDeform[0] : m_prevDeform[0];
    m_prevDeform[1] = (m_prevDeform[1] > m_currDeform[1]) ? m_currDeform[1] : m_prevDeform[1];
    m_needsDeformLerp = 0;
    if (fabsf(m_prevDeform[0] - targetA) > 0.001f) {
        m_needsDeformLerp = 1;
    } else if (fabsf(m_prevDeform[1] - targetB) > 0.001f) {
        m_needsDeformLerp = 1;
    }
}

// FUNCTION: DRIVER 0x0089B900
void VehicleDeformablePartArray::CommitAllTargets(const PhysicsVehicleDeformView *physVeh) {
    for (int32_t i = 0; i < physVeh->m_detachablePartCount; ++i) {
        m_parts[i].m_currDeform[0] = m_parts[i].m_targetDeform[0];
        m_parts[i].m_currDeform[1] = m_parts[i].m_targetDeform[1];
        m_parts[i].m_prevDeform[0] = m_parts[i].m_currDeform[0];
        m_parts[i].m_prevDeform[1] = m_parts[i].m_currDeform[1];
        m_parts[i].m_needsDeformLerp = 0;
    }
}

// FUNCTION: DRIVER 0x0089B980 SIZE 0xCE
void VehicleDeformablePartArray::PackSnapshot(
    const PhysicsVehicleDeformView *physVeh, VehicleDeformSnapshot *outSnap) const {
    outSnap->m_data[0x68] = 1;
    for (int32_t i = 0; i < physVeh->m_detachablePartCount; ++i) {
        const VehicleDeformablePart *part = &m_parts[i];
        outSnap->m_data[i] = static_cast<uint8_t>(static_cast<int32_t>(part->m_currDeform[0] * 255.0f));
        outSnap->m_data[0x20 + i] = static_cast<uint8_t>(static_cast<int32_t>(part->m_currDeform[1] * 255.0f));
        uint8_t s0 = static_cast<uint8_t>(static_cast<int32_t>(part->m_scratchWear[0] * 15.0f));
        uint8_t s1 = static_cast<uint8_t>(static_cast<int32_t>(part->m_scratchWear[1] * 15.0f));
        outSnap->m_data[0x40 + i] = static_cast<uint8_t>((s0 << 4) | s1);
    }
    for (int i = 0; i < 4; ++i) {
        outSnap->m_data[0x60 + i] = static_cast<uint8_t>(static_cast<int32_t>(physVeh->m_wheelDeform[i].m_deformA * 255.0f));
        outSnap->m_data[0x64 + i] = static_cast<uint8_t>(static_cast<int32_t>(physVeh->m_wheelDeform[i].m_deformB * 255.0f));
    }
}

// FUNCTION: DRIVER 0x0089E4B0
VehicleSubMeshRegionDesc::VehicleSubMeshRegionDesc() {
    m_field24 = 0;
    m_flag28 = 0;
    m_uids[0] = 0;
    m_uids[1] = 0;
    m_uids[2] = 0;
    m_handles[0].m_handle = 0;
    m_handles[1].m_handle = 0;
    m_handles[2].m_handle = 0;
}

// FUNCTION: DRIVER 0x0089AFB0
bool8_t VehicleDeformSnapshot::IsValid() const {
    return m_data[0x68];
}

// FUNCTION: DRIVER 0x0089B0B0
VehicleDeformSnapshot::VehicleDeformSnapshot() {
    m_data[0x68] = 0;
    for (int i = 0; i < 32; ++i) {
        m_data[i] = 0;
        m_data[0x20 + i] = 0;
        m_data[0x40 + i] = 0;
    }
    for (int i = 0; i < 4; ++i) {
        m_data[0x60 + i] = 0;
        m_data[0x64 + i] = 0;
    }
}

// FUNCTION: DRIVER 0x008CC0E0
void VehicleCellIterator::Reset() {
    m_current = 0;
}

// FUNCTION: DRIVER 0x00899CD0
void VehicleAnimatedPanel::Reset() {
    m_currentMatrix.SetIdentity();
    m_previousMatrix.SetIdentity();
    m_flag86 = 0;
    m_overrideActive = 0;
    m_playDirection = 0;
    m_isRest = 1;
    m_activeAndQueuedAnimIdx[0] = 0xFF;
    m_activeAndQueuedAnimIdx[1] = 0xFF;
}

// FUNCTION: DRIVER 0x008CCD80 SIZE 0x8
TrackedVehiclePool64 *TrackedNearbyVehicleSet::MarkDirtyAndGetList() {
    m_needsRefresh = 1;
    return &m_vehicles;
}

// FUNCTION: DRIVER 0x0089AE60
void VehicleDeformablePart::RaiseDamageStage(int32_t stage) {
    if (stage >= m_damageStage) m_damageStage = static_cast<uint8_t>(stage);
}
