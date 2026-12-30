#include "vehicle/VehiclePoolRouteLeaves.h"

// Linker aliases for caller headers using divergent C++ types on the identical PC 1.04 ABI:
// - 0x00436160 Mat4_SetZero: Mat44* (lane_track_trajectory.cpp) & Mat44fWords* (pip_civilian_traffic.cpp)
// - 0x0064E200 FixedPoolList<GameVehicle*,32>::PushBack & FixedPoolListEx<GameVehicle*,32>::PushFront
// - 0x007D7F60 Pool28_AllocAndCopy20: TrafficReservationMap, FixedPoolListEx<UnderTrailerArrowEntry,32>, DemoVehiclePathFollowerMgr
#pragma comment(linker, "/alternatename:?Mat4_SetZero@@YAXPAUMat44fWords@@@Z=?Mat4_SetZero@@YAXPAUMat44@@@Z")
#pragma comment(linker, "/alternatename:?PushFront@?$FixedPoolListEx@PAVGameVehicle@@$0CA@@@QAEXABQAVGameVehicle@@@Z=?PushBack@?$FixedPoolList@PAVGameVehicle@@$0CA@@@QAEXABQAVGameVehicle@@@Z")
#pragma comment(linker, "/alternatename:?AllocAndCopy@?$FixedPoolListEx@UUnderTrailerArrowEntry@@$0CA@@@QAEPAU?$IntrusiveNode@UUnderTrailerArrowEntry@@@@ABUUnderTrailerArrowEntry@@@Z=?AllocAndCopy20@TrafficReservationMap@@QAEPAUTrafficReservationNode@@PBUTrafficReservationPair@@@Z")
#pragma comment(linker, "/alternatename:?Pool28_AllocAndCopy20@DemoVehiclePathFollowerMgr@@QAEPAUDemoPathMapNode@@ABUDemoPathMapPair@@@Z=?AllocAndCopy20@TrafficReservationMap@@QAEPAUTrafficReservationNode@@PBUTrafficReservationPair@@@Z")

static const uint32_t g_VehicleLodNodeMaskTable[3] = {
    0x00000021u,
    0x00000042u,
    0x40000000u
};

// FUNCTION: DRIVER 0x00436160
void __cdecl Mat4_SetZero(Mat44 *mat) {
    for (int32_t i = 0; i < 3; ++i) {
        mat->rows[i] = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    }
    mat->rows[3] = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: DRIVER 0x0064E200
void FixedPoolList<GameVehicle *, 32>::PushBack(GameVehicle * const &val) {
    IntrusiveNode<GameVehicle *> *node = pool_free_head;
    if (free_count != 0) {
        IntrusiveNode<GameVehicle *> *nextFree = node->prev;
        new (&node->value) GameVehicle *(val);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) GameVehicle *(val);
        ++pool_free_head;
    }
    ++active_count;
    IntrusiveNode<GameVehicle *> *end = reinterpret_cast<IntrusiveNode<GameVehicle *> *>(&sentinel);
    node->prev = sentinel.prev;
    node->next = end;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x007D7F60
TrafficReservationNode *TrafficReservationMap::AllocAndCopy20(const TrafficReservationPair *pair) {
    TrafficReservationNode *node = m_poolFreeHead;
    if (m_poolFreeCount != 0) {
        TrafficReservationNode *nextFree = node->m_bucketNext;
        new (&node->m_pair) TrafficReservationPair(*pair);
        --m_poolFreeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->m_pair) TrafficReservationPair(*pair);
        ++m_poolFreeHead;
        ++m_activeCount;
    }
    return node;
}

// FUNCTION: DRIVER 0x0088D810
void CVehicleSpecification::BuildLodRenderList(uint32_t lodIndex) {
    uint32_t count = 0;
    VehicleLodRenderEntry *list = m_lodRenderLists[lodIndex].entries;
    uint32_t lodMask = g_VehicleLodNodeMaskTable[lodIndex];
    VehicleModelNode *root = m_modelNodes;
    VehicleModelNodeIter it;
    it.Init(root);

    while (it.m_cur < it.m_end) {
        VehicleModelNode *node = it.m_cur;
        int16_t meshIdx = node->meshIndex;
        uint32_t skipMesh = (-1 != meshIdx) ? 1u : 0u;
        uint32_t nodeBit = 1u << (node->type - 1u);
        if ((lodMask & nodeBit) != 0 ||
            (-1 != meshIdx && (node->childTypeMask & lodMask) != 0) ||
            (lodIndex == 2u && -1 != meshIdx)) {
            list[count].nodeIndex = static_cast<uint32_t>(node - root);
            ++count;
            skipMesh = 0u;
        }
        if ((node->childTypeMask & lodMask) == 0) {
            if (count > 0) {
                list[count - 1].submeshCount += static_cast<uint32_t>(node->subtreeMeshCount) - skipMesh;
            }
            it.m_cur += node->subtreeCount;
        } else {
            if (count > 0) {
                list[count - 1].submeshCount += node->directMeshCount;
            }
            ++it.m_cur;
        }
    }
    list[count].nodeIndex = 0xFFFFFFFFu;
}

// FUNCTION: DRIVER 0x005328E0
VehicleShadowInstance::~VehicleShadowInstance() {
    m_heightGridTarget = 0;
    m_vehicle = 0;
}

// FUNCTION: DRIVER 0x007E0490
RaceRoute::~RaceRoute() {
    m_totalLength = 0.0f;
    m_segmentCount = 0;
    m_isLoop = 0;
}

// FUNCTION: DRIVER 0x0077BC90
TrafficSlotPool::~TrafficSlotPool() {
    m_poolFreeHead = &m_nodes[0];
    m_freeCount = 0;
    m_activeCount = 0;
    IntrusiveNode<TrafficSlot> *end = reinterpret_cast<IntrusiveNode<TrafficSlot> *>(&m_sentinel);
    m_sentinel.next = end;
    m_sentinel.prev = end;
}

// FUNCTION: DRIVER 0x008ED6A0
RoadLocationTracker::~RoadLocationTracker() {
}

// FUNCTION: DRIVER 0x007D7C70
GameplayPositionTracker::~GameplayPositionTracker() {
}

// FUNCTION: DRIVER 0x0086FBD0 SIZE 0x64
bool8_t VehicleModelNodeIter::FindByTypeAndPartId(uint32_t nodeType, uint32_t partId) {
    const VehicleModelNode *end = m_end;
    if (m_cur >= end) return 0;
    do {
        const VehicleModelNode *cur = m_cur;
        if (cur->type == nodeType && cur->subType == partId) return 1;
        uint32_t step;
        if ((m_flags & cur->childTypeMask) != 0) step = 1;
        else step = cur->subtreeCount;
        m_cur += step;
    } while (m_cur < end);
    return 0;
}

// FUNCTION: DRIVER 0x0086FB70
VehicleModelNodeIter::VehicleModelNodeIter(VehicleModelNodeBlock *block, uint32_t flags) {
    VehicleModelNode *root = &block->root;
    m_flags = flags;
    m_begin = root;
    m_cur = root;
    m_end = root + root->subtreeCount;
}
