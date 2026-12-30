#ifndef DSF_SPIKE_PIP_CIVILIAN_TRAFFIC_H
#define DSF_SPIKE_PIP_CIVILIAN_TRAFFIC_H

#define _HAS_EXCEPTIONS 0
#include "common/HashCrc32.h"
#include "common/SafeString.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "common/dsf_base.h"
#include "minimap/KeyedMap16Entry.h"
#include "minimap/MoviePlayer.h"
#include "minimap/PIPManager.h"
#include "vehicle/TrafficSpooler.h"
#include "render/GraphicsManagerService.h"

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

extern "C" {
    void __cdecl GameAllocator_Free(void *ptr);
    int __cdecl _strnicmp(const char *s1, const char *s2, size_t n);
}

template <typename T>
static __forceinline T ReadVolatile(const T &v) {
    return *reinterpret_cast<const volatile T *>(&v);
}

// =========================================================================
// Forward declarations & Math helpers
// =========================================================================

struct Mat44Ex : public Mat44f {
    void SetIdentity();
};

struct Vec4fWords {
    uint32_t u[4];
};

struct Mat44fWords;
extern void __cdecl Mat4_SetZero(Mat44fWords *mat);

struct Mat44fWords {
    Vec4fWords row0;
    Vec4fWords row1;
    Vec4fWords row2;
    Vec4fWords row3;

    Mat44fWords() {
        Mat4_SetZero(this);
    }

    Vec4fWords GetRow3() const {
        return row3;
    }
};

class ShiftRenderOwner;
class NetworkClock;
class GameVehicleManager;
class RoadSegment;
class RoadLane;
class TrafficLaneConnector;
class TrafficRoad;
class TrafficLaneTrack;
struct TrafficSlot;
struct TrafficVehicle;
struct HardcodeRoadList;
class CivilianTrafficManager;

// =========================================================================
// Engine & External Services
// =========================================================================

#include "common/ServiceSlotRef.h"

struct RenderTarget {
public:
    virtual ~RenderTarget() {}
    virtual void VFunc1() {}
    virtual void VFunc2() {}
    virtual uint64_t GetTexture(int32_t a, int32_t b) = 0;
};

class ShiftRenderOwner {
public:
    void DestroyViewportAndRenderTarget(void **viewPtr);
};

class NetworkClock {
public:
    uint8_t m_pad_00[0x0C];
    float   m_simTimeSec; // +0x0C

    float GetSimTime() const {
        return m_simTimeSec;
    }
};

struct RoleOwnerArg {
    void *m_ptr;
    RoleOwnerArg(void *p) : m_ptr(p) {}
    RoleOwnerArg(const RoleOwnerArg &o) : m_ptr(o.m_ptr) {}
};

class GameVehicleManager {
public:
    void *m_vtables[3]; // +0x00
    void RegisterRoleOwner(int32_t roleId, RoleOwnerArg owner);
    void UnregisterRoleOwner(int32_t roleId);
};

class Engine {
public:
    uint8_t                             m_pad_000[0x00C];
    GraphicsManager                    *m_graphicsManager;    // +0x00C
    uint32_t                            m_pad_010;            // +0x010
    ShiftRenderOwner                   *m_shiftRenderOwner;   // +0x014
    uint8_t                             m_pad_018[0x1FC];
    TrafficSpooler                     *m_trafficSpooler;     // +0x214
    uint8_t                             m_pad_218[0x36C];
    NetworkClock                       *m_networkClock;       // +0x584
    uint8_t                             m_pad_588[0x1C0];
    MoviePlayer                        *m_moviePlayer;        // +0x748
    uint8_t                             m_pad_74C[0x048];
    ServiceSlotRef<GameVehicleManager>  m_gameVehicleManager; // +0x794

    static Engine *s_instance;
    static Engine * __cdecl GetSingleton();

    static Engine *Get() {
        if (s_instance == 0) {
            s_instance = GetSingleton();
        }
        return s_instance;
    }

    static ServiceSlotRef<ShiftRenderOwner> GetShiftRenderOwner() {
        ServiceSlotRef<ShiftRenderOwner> ref;
        ref.ptr = Get()->m_shiftRenderOwner;
        return ref;
    }

    static ServiceSlotRef<GraphicsManager> GetGraphicsManager() {
        ServiceSlotRef<GraphicsManager> ref;
        ref.ptr = Get()->m_graphicsManager;
        return ref;
    }

    static ServiceSlotRef<NetworkClock> GetNetworkClock() {
        ServiceSlotRef<NetworkClock> ref;
        ref.ptr = Get()->m_networkClock;
        return ref;
    }

    static ServiceSlotRef<GameVehicleManager> GetGameVehicleManager() {
        return Get()->m_gameVehicleManager;
    }
};

struct EngineGameVehicleManagerProxy {
    ServiceSlotRef<GameVehicleManager> operator->() const {
        return Engine::Get()->m_gameVehicleManager;
    }
};

DSF_STATIC_ASSERT(offsetof(Engine, m_graphicsManager) == 0x00C, eng_gfx);
DSF_STATIC_ASSERT(offsetof(Engine, m_shiftRenderOwner) == 0x014, eng_sro);
DSF_STATIC_ASSERT(offsetof(Engine, m_trafficSpooler) == 0x214, eng_ts);
DSF_STATIC_ASSERT(offsetof(Engine, m_networkClock) == 0x584, eng_nc);
DSF_STATIC_ASSERT(offsetof(Engine, m_moviePlayer) == 0x748, eng_mp);
DSF_STATIC_ASSERT(offsetof(Engine, m_gameVehicleManager) == 0x794, eng_gvm);

// =========================================================================
// PIP animation support, PIPMirror
// =========================================================================

struct AnimEventKey {
    uint32_t m_hash;

    void InitFromString(const char *name);
    AnimEventKey(const char *name) {
        InitFromString(name);
    }
    ~AnimEventKey() {}
};

#include "common/AnimControlInstance.h"

class OccupantActor {
public:
    uint8_t             m_pad_00[0xD0];
    AnimControlInstance m_animControl; // +0xD0
};

struct OccupantActorRef {
    OccupantActor *m_ptr;
    OccupantActorRef() : m_ptr(0) {}
    OccupantActorRef(const OccupantActorRef &other) : m_ptr(other.m_ptr) {}
};

class GameVehicle {
public:
    void *m_vftable; // +0x00
    OccupantActorRef GetOccupantActor(uint32_t seatIndex);
};

struct PipAnimEventRequest {
    uint8_t m_pad_00[0x0C];
    char    m_name[1];
};

DSF_STATIC_ASSERT(offsetof(PIPManager, m_renderTarget) == 0x04, pip_rt);
DSF_STATIC_ASSERT(offsetof(PIPManager, m_renderView) == 0x08, pip_rv);
DSF_STATIC_ASSERT(offsetof(PIPManager, m_isActive) == 0x0C, pip_act);
DSF_STATIC_ASSERT(offsetof(PIPManager, m_isVideoPlaying) == 0x0D, pip_vid);
DSF_STATIC_ASSERT(offsetof(PIPManager, m_pipMode) == 0x2C, pip_mode);
DSF_STATIC_ASSERT(offsetof(PIPManager, m_activePayloadStr) == 0xA4, pip_str);
DSF_STATIC_ASSERT(offsetof(PIPManager, m_quadBatcher) == 0x570, pip_qb);

class PIPMirror : public IActiveLifeBehaviour {
public:
    RenderTarget *m_renderTarget; // +0x04
    void         *m_renderView;   // +0x08
    uint8_t       m_pad_0C[0x24]; // +0x0C .. +0x30
    QuadBatcher   m_quadBatcher;  // +0x30

    virtual ~PIPMirror();
    void *ScalarDeletingDtor(uint8_t flags);
};

DSF_STATIC_ASSERT(offsetof(PIPMirror, m_quadBatcher) == 0x30, pipm_qb);
DSF_STATIC_ASSERT(sizeof(PIPMirror) == 0xB8, pipm_size);
DSF_STATIC_ASSERT(__alignof(PIPMirror) == 8, pipm_alignment);

// =========================================================================
// TrafficRoadOverlay & Road / Lane / Settings types
// =========================================================================

#include "minimap/TrafficTypes.h"

extern TrafficRoadOverlay * __cdecl TrafficRoadOverlay_GetEntry(const RoadSegment *seg);
// 0x0076EEA0 is CivilianTrafficManager::GetRoadOverlayStateForDirection (__thiscall)

struct RoadSplineSpanCache {
    void    *m_ptr0;
    uint32_t m_val1;
    void    *m_ptr2;
    uint32_t m_val3;
};

class RoadOffsetCurve {
public:
    uint8_t m_pad_00[0x0C];
    float GetRoadLength() const;
};

// EvaluateSlotTransform (0x0076FFE0) passes the result of GetConnector
// directly to EvaluateMatrix (0x0090E6B0). The caller supplies the return
// buffer for Mat44fWords, as it does for RoadLane::EvaluateMatrixAtDistance.
#include "minimap/TrafficLaneConnector.h"

class RoadLane {
public:
    RoadOffsetCurve m_offsetCurve;              // +0x00
    uint16_t        m_outgoingLinkStartIndex;   // +0x0C
    uint16_t        m_connectorStartIndex;      // +0x0E
    uint8_t         m_outgoingLinkCountAndFlags;// +0x10
    uint8_t         m_connectorCount;           // +0x11
    uint8_t         m_pad_12[0x12];             // +0x12

    TrafficLaneConnector *GetConnector(uint8_t index) const;
    Mat44fWords EvaluateMatrixAtDistance(float dist, uint32_t dir, RoadSplineSpanCache *cache) const;
};

struct RoadAtlasTrafficSetEntry {
    uint32_t m_hash;       // +0x00
    uint16_t m_starts[5];  // +0x04
    uint16_t m_counts[5];  // +0x0E
};

struct TrafficSettingsTable {
    uint32_t               m_pad_00;          // +0x00
    RoadSegment           *m_roadSegments;    // +0x04
    uint8_t                m_pad_08[0x84];    // +0x08
    const RoadOffsetCurve *m_lanes;           // +0x8C
    uint8_t                m_pad_90[0x94];    // +0x90
    uint16_t              *m_trafficModelIds; // +0x124

    RoadAtlasTrafficSetEntry *FindTrafficSet(uint32_t setHash);
};

extern TrafficSettingsTable *g_TrafficSettingsTable;
extern void __cdecl TrafficLaneTrack_RefreshAllSpeedLimits();

// =========================================================================
// Civilian Traffic Slots, Vehicles, LaneTracks, Roads, Pools & Maps
// =========================================================================

inline bool TrafficSlotHandle::IsValid() const {
    return Engine::GetNetworkClock()->m_simTimeSec == m_timestamp;
}

struct TrafficVehicle {
    TrafficSlot *m_slot;         // +0x00
    int32_t      m_laneTrackId;  // +0x04
    int32_t      m_vehicleIndex; // +0x08
    GameVehicle *m_gameVehicle;  // +0x0C
    uint8_t      m_pad_10[0x2E8];// total 0x2F8 (node = 0x300)
};

// TrafficSpawnCandidateList & RoadDirPair provided by minimap/TrafficTypes.h

extern int32_t __cdecl TrafficRoadKey_Encode(const RoadDirPair *key);

class TrafficSlotPool;
class TrafficVehiclePool;
class KeyedMap16;
class TrafficReservationMap;

#include "minimap/TrafficRoadLaneTrack.h"

struct TrafficRoadPopulateDesc;
struct TrafficSlotSearchFilter;

class TrafficRoad {
public:
    TrafficLaneTrack m_lanes[5];                 // +0x0000 .. +0x27EC
    RoadSegment     *m_roadSegment;              // +0x27EC
    uint32_t         m_direction;                // +0x27F0
    bool8_t          m_isOneWayOrDivided;        // +0x27F4
    uint8_t          m_laneCount;                // +0x27F5
    uint8_t          m_pad_27F6[2];              // +0x27F6
    float            m_roadLength;               // +0x27F8
    float            m_maxLaneSpeed;             // +0x27FC
    float            m_oppositeDirectionMaxSpeed;// +0x2800 (total 0x2804)

    TrafficRoad();
    void PopulateLaneSlots(const TrafficRoadPopulateDesc *desc, void *slotPool);
    void InitFlowWave(float simTime, bool8_t stopped, float stopTime);
    void SpawnInitialVehicles(void *p1, void *p2, void *p3);
    void UpdateLanes(
        float p1, bool8_t p2, float p3, int32_t p4, void *p5, int32_t p6,
        void *p7, void *p8, float p9, void *p10,
        void *p12, void *p13, void *p14);
    void TeardownLanes(TrafficSlotPool *slotPool, TrafficVehiclePool *vehPool, KeyedMap16 *cbMap, TrafficReservationMap *resMap);
    TrafficSlotHandle FindNearestSlot(float sPos, const TrafficSlotSearchFilter *filter, float *outDist);
    TrafficSlotHandle FindSlotByLaneAndVehicleId(int32_t laneTrackId, int32_t vehicleIdx);
    TrafficSlotHandle FindSlotByTrafficVehicle(TrafficVehicle *veh);
    void CollectSpawnCandidates(TrafficSpawnCandidateList *outList, float param3);
    bool8_t IsOneWayOrDivided(const RoadSegment *seg);
};

DSF_STATIC_ASSERT(sizeof(TrafficRoad) == 0x2804, tr_size);
DSF_STATIC_ASSERT(offsetof(TrafficRoad, m_roadSegment) == 0x27EC, tr_seg);
DSF_STATIC_ASSERT(offsetof(TrafficRoad, m_laneCount) == 0x27F5, tr_lc);

struct ZapLevel;

struct ZapLevelArg {
    int32_t m_level;
    ZapLevelArg(int32_t v) : m_level(v) {}
    ZapLevelArg(const ZapLevelArg &o) : m_level(o.m_level) {}
};

class TrafficRoadSelector {
public:
    RoadDirPair m_wantedRoads[512]; // +0x0000 .. +0x1000
    uint32_t    m_wantedRoadCount;  // +0x1000
    uint8_t     m_pad_1004[0xE08];  // +0x1004 .. +0x1E0C

    void Init();
    void HardcodeSimulationArea(const HardcodeRoadList *roads);
    void DeharcodeSimulationArea();
    void NotifyOfZapLevelChange(ZapLevel level);
    bool PinRoad(const RoadDirPair *pair);

    RoadDirPair *WantedEnd() {
        return m_wantedRoads + m_wantedRoadCount;
    }
};

DSF_STATIC_ASSERT(sizeof(TrafficRoadSelector) == 0x1E0C, trs_size);

#include "minimap/TrafficSlotPool.h"

#include "minimap/TrafficVehiclePool.h"

// 16-entry sorted intrusive list map (0x118 bytes)
class KeyedMap16 {
public:
    void           *m_poolFreeHead;  // +0x000
    uint32_t        m_freeCount;     // +0x004
    uint32_t        m_activeCount;   // +0x008
    KeyedMap16Node  m_nodes[16];     // +0x00C .. +0x10C
    KeyedMap16Node *m_sentinelPrev;  // +0x10C
    KeyedMap16Node *m_sentinelNext;  // +0x110
    uint32_t        m_pad_114;       // +0x114

    KeyedMap16Node *End() {
        return reinterpret_cast<KeyedMap16Node *>(&m_sentinelPrev);
    }

    __forceinline KeyedMap16Node *FindNode(const int32_t &key) {
        KeyedMap16Range range;
        EqualRange(&range, key);
        if (range.first == range.second) {
            return End();
        }
        return range.first;
    }

    __forceinline void EraseNode(KeyedMap16Node *node) {
        KeyedMap16Node *prev = node->prev;
        KeyedMap16Node *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = reinterpret_cast<KeyedMap16Node *>(m_poolFreeHead);
        m_freeCount++;
        m_activeCount--;
        m_poolFreeHead = node;
    }

    __declspec(noinline) KeyedMap16Range *EqualRange(KeyedMap16Range *out, const int32_t &key);
    KeyedMap16Val &OperatorIndex(const int32_t &key);
};

DSF_STATIC_ASSERT(sizeof(KeyedMap16) == 0x118, km16_size);
DSF_STATIC_ASSERT(offsetof(KeyedMap16, m_sentinelPrev) == 0x10C, km16_sp);

// 32-entry 37-bucket hash map (0x428 bytes)
struct TrafficReservationPair {
    uint32_t          m_key;
    TrafficSlotHandle m_value;

    TrafficReservationPair(uint32_t k, const TrafficSlotHandle &v) : m_key(k), m_value(v) {}
};

struct TrafficReservationNode {
    TrafficReservationNode *m_bucketNext; // +0x00
    TrafficReservationNode *m_listNext;   // +0x04
    uint32_t                m_key;        // +0x08
    TrafficSlotHandle       m_value;      // +0x0C (total 0x1C = 28B)
};

DSF_STATIC_ASSERT(sizeof(TrafficReservationNode) == 0x1C, trn_size);

struct TrafficReservationIter {
    TrafficReservationNode *m_node;
    TrafficReservationIter() : m_node(0) {}
    TrafficReservationIter(TrafficReservationNode *n) : m_node(n) {}

    TrafficReservationIter &operator++() {
        m_node = m_node->m_listNext;
        return *this;
    }
};

class TrafficReservationMap {
public:
    void                   *m_poolFreeHead; // +0x000
    uint32_t                m_freeCount;    // +0x004
    uint32_t                m_activeCount;  // +0x008
    TrafficReservationNode  m_nodes[32];    // +0x00C .. +0x38C
    TrafficReservationNode *m_buckets[37];  // +0x38C .. +0x420
    TrafficReservationNode *m_listHead;     // +0x420
    uint32_t                m_pad_424;      // +0x424

    bool IsFull() const {
        return m_poolFreeHead == &m_nodes[32];
    }

    __forceinline TrafficReservationNode *FindInline(uint32_t key) {
        uint32_t bucket = key - (key / 37u) * 37u;
        TrafficReservationNode *node = m_buckets[bucket];
        while (node != 0) {
            if (node->m_key == key) {
                break;
            }
            node = node->m_bucketNext;
        }
        return node;
    }

    TrafficReservationNode *AllocAndCopy20(const TrafficReservationPair *pair);
    __declspec(noinline) TrafficReservationIter Erase(TrafficReservationIter it);
    __declspec(noinline) TrafficReservationIter Find(const uint32_t &key);
    __declspec(noinline) TrafficSlotHandle *FindOrInsert(const uint32_t *key);
};

DSF_STATIC_ASSERT(sizeof(TrafficReservationMap) == 0x428, trm_size);
DSF_STATIC_ASSERT(offsetof(TrafficReservationMap, m_buckets) == 0x38C, trm_b);
DSF_STATIC_ASSERT(offsetof(TrafficReservationMap, m_listHead) == 0x420, trm_lh);

extern uint32_t g_TrafficReservationNextId;

inline TrafficRoad *TrafficRoadIter::operator->() const { return &m_node->value; }
inline TrafficRoadIter &TrafficRoadIter::operator++() { m_node = m_node->next; return *this; }

class CivilianTrafficManager {
public:
    void                              *m_vftable;                 // +0x000000
    FixedPoolList<TrafficRoad, 512>    m_activeRoadPool;          // +0x000004 .. +0x501818
    int32_t                            m_totalActiveLanes;        // +0x501818
    int32_t                            m_updatePhase30;           // +0x50181C
    int32_t                            m_updatePhase4;            // +0x501820
    int16_t                            m_vehiclesUpdatedThisFrame;// +0x501824
    int16_t                            m_avgVehiclesUpdated;      // +0x501826
    int16_t                            m_vehiclesUpdatedAccum;    // +0x501828
    int16_t                            m_frameCounter120;         // +0x50182A
    TrafficRoadSelector                m_roadSelector;            // +0x50182C .. +0x503638
    RoadDirPair                       *m_wantedRoadCursor;        // +0x503638
    IntrusiveNode<TrafficRoad>        *m_activeRoadCursor;        // +0x50363C
    float                              m_roadUpdateSettleTime;    // +0x503640
    bool8_t                            m_roadUpdateInProgress;    // +0x503644
    bool8_t                            m_roadRemovalPassActive;   // +0x503645
    bool8_t                            m_forceFullRebuild;        // +0x503646
    uint8_t                            m_pad_503647;              // +0x503647
    TrafficSlotPool                    m_slotPool;                // +0x503648 .. +0x56CDDC
    TrafficVehiclePool                 m_vehiclePool;             // +0x56CDDC .. +0x5CA300
    KeyedMap16                         m_carrierCallbackMap;      // +0x5CA300 .. +0x5CA418
    TrafficReservationMap              m_reservationMap;          // +0x5CA418 .. +0x5CA840
    uint32_t                           m_trafficSetHash;          // +0x5CA840
    uint32_t                           m_trafficSetVariant;       // +0x5CA844
    float                              m_lastUpdateTime;          // +0x5CA848
    bool8_t                            m_trafficEnabled;          // +0x5CA84C
    bool8_t                            m_trafficStopped;          // +0x5CA84D
    uint8_t                            m_pad_5CA84E[2];           // +0x5CA84E
    float                              m_trafficStopTime;         // +0x5CA850
    bool8_t                            m_trafficAbandoned;        // +0x5CA854

    __forceinline TrafficSlotHandle ResolveSlotHandle(TrafficVehicle *veh) {
        if (veh->m_vehicleIndex != -1) {
            return GetCivilianTrafficVehicleForGivenLaneTrackAndVehicleIndices(veh->m_laneTrackId, veh->m_vehicleIndex);
        }
        return FindSlotByTrafficVehicle(veh);
    }

    bool RoadUpdateInProgress() const;
    __declspec(noinline) void UnlinkAdjacentRoadLanes(TrafficRoad *road);
    void HardcodeSimulationArea(const void *roadList);
    void DeharcodeSimulationArea();
    void NotifyOfZapLevelChange(ZapLevelArg level);
    __declspec(noinline) TrafficSlotHandle GetCivilianTrafficVehicleForGivenLaneTrackAndVehicleIndices(int32_t laneTrackId, int32_t vehicleIdx);
    void CollectSpawnCandidates(TrafficSpawnCandidateList *outList, float param3);
    bool HasRoadSetChanged() const;
    __declspec(noinline) TrafficSlotHandle FindSlotByTrafficVehicle(TrafficVehicle *veh);
    void PinRoadForSimulation(RoadSegment *roadSeg, uint32_t dir);
    __declspec(noinline) bool ReleaseSlotReservation(uint32_t resId);
    __declspec(noinline) void RemoveActiveRoad(IntrusiveNode<TrafficRoad> **it);
    TrafficVehicle *GetLaneTrackAndVehicleIDs(GameVehicle *gameVeh);
    bool DespawnTrafficVehicle(TrafficVehicle *veh);
    void SetTrafficOnOff(bool8_t enabled);
    TrafficSlotHandle FindSlotHandleByGameVehicle(GameVehicle *gameVeh);
    void ResetTrafficSystem();
    void Shutdown();
    __declspec(noinline) void SetTrafficStoppedOnOff(bool8_t stopped, float stopTime);
    void SetTrafficAbandonedOnOff(bool8_t abandoned);
    __declspec(noinline) bool SetTrafficSet(uint32_t setHash, uint32_t variant);
    __declspec(noinline) Mat44fWords EvaluateSlotTransform(const TrafficSlotHandle *handle);
    uint32_t ReserveSlot(const TrafficSlotHandle *handle);
    __declspec(noinline) TrafficSlotHandle LookupReservedSlot(uint32_t resId);
    bool RemoveVehicleFromSlot(const TrafficSlotHandle *handle);
    void RegisterCarrierCallback(int32_t roleId, void *callback);
    void UnregisterCarrierCallback(int32_t roleId);
    void Init();
    Vec4fWords GetSlotPosition(const TrafficSlotHandle *handle);
    uint32_t GetRoadOverlayStateForDirection(const RoadSegment *seg, int32_t dir);
};

DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_activeRoadPool.sentinel) == 0x501810, ctm_ars);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_totalActiveLanes) == 0x501818, ctm_tal);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_roadSelector) == 0x50182C, ctm_rs);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_slotPool) == 0x503648, ctm_sp);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_vehiclePool) == 0x56CDDC, ctm_vp);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_vehiclePool.m_activeSentinel) == 0x5CA218, ctm_vps);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_carrierCallbackMap) == 0x5CA300, ctm_ccm);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_reservationMap) == 0x5CA418, ctm_rm);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_trafficSetHash) == 0x5CA840, ctm_tsh);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_trafficEnabled) == 0x5CA84C, ctm_te);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_trafficAbandoned) == 0x5CA854, ctm_ta);

#define DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(cond, name) typedef char dsf_pip_civ_traffic_sa_##name[(cond) ? 1 : -1]
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(sizeof(Mat44fWords) == 0x40, Mat44fWords_size);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(Mat44fWords, row0) == 0, Mat44fWords_row0);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(Mat44fWords, row3) == 0x30, Mat44fWords_row3);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(sizeof(TrafficRoadOverlay) == 0x1C, TrafficRoadOverlay_size);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficRoadOverlay, m_isInitialized) == 0, TrafficRoadOverlay_m_isInitialized);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficRoadOverlay, m_directionNodes) == 4, TrafficRoadOverlay_m_directionNodes);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficRoadOverlay, m_directionParams) == 0x14, TrafficRoadOverlay_m_directionParams);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(sizeof(RoadOffsetCurve) == 0xC, RoadOffsetCurve_size);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(sizeof(RoadLane) == 0x24, RoadLane_size);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(RoadLane, m_offsetCurve) == 0, RoadLane_m_offsetCurve);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(RoadLane, m_outgoingLinkStartIndex) == 0xC, RoadLane_m_outgoingLinkStartIndex);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(RoadLane, m_connectorCount) == 0x11, RoadLane_m_connectorCount);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(sizeof(TrafficSlot) == 0x1C, TrafficSlot_size);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficSlot, m_slotType) == 0, TrafficSlot_m_slotType);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficSlot, m_trafficVehicle) == 0x14, TrafficSlot_m_trafficVehicle);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficSlot, m_reservationId) == 0x18, TrafficSlot_m_reservationId);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(sizeof(TrafficVehicle) == 0x2F8, TrafficVehicle_size);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficVehicle, m_slot) == 0, TrafficVehicle_m_slot);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficVehicle, m_gameVehicle) == 0xC, TrafficVehicle_m_gameVehicle);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(sizeof(TrafficSlotPool) == 0x69794, TrafficSlotPool_size);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(NetworkClock, m_simTimeSec) == 0xC, NetworkClock_m_simTimeSec);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(sizeof(AnimControlInstance) == 0x24C, AnimControlInstance_size);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(sizeof(AnimControlInstance) == 0x24C, AnimControlInstance_size);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(OccupantActor, m_animControl) == 0xD0, OccupantActor_m_animControl);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(PipAnimEventRequest, m_name) == 0xC, PipAnimEventRequest_m_name);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficSettingsTable, m_trafficModelIds) == 0x124, TrafficSettingsTable_m_trafficModelIds);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficSpawnCandidateList, m_cur) == 0, TrafficSpawnCandidateList_m_cur);
DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT(offsetof(TrafficSpawnCandidateList, m_endSentinel) == 0x30C, TrafficSpawnCandidateList_m_endSentinel);
#undef DSF_PIP_CIV_TRAFFIC_STATIC_ASSERT

#endif // DSF_SPIKE_PIP_CIVILIAN_TRAFFIC_H
