#ifndef DSF_DECOMP_REPLAY_SPOOLER_SNAP_H
#define DSF_DECOMP_REPLAY_SPOOLER_SNAP_H

#include "dsf_decomp.h"
#include "world/PropVector.h"
#include "replay/ReplayVehicleEffects.h"

struct Vec3f {
    float x;
    float y;
    float z;
};

struct FloatInVec {
    float x;
    float y;
    float z;
    float w;

    static inline FloatInVec Splat(float v) {
        FloatInVec r;
        r.x = v;
        r.y = v;
        r.z = v;
        r.w = v;
        return r;
    }

    inline float ToFloat() const {
        return x;
    }
};

struct Quatf {
    float x;
    float y;
    float z;
    float w;

    inline FloatInVec LengthSqr() const {
        return FloatInVec::Splat(x * x + y * y + z * z + w * w);
    }

    bool IsFinite() const;
};

struct SpoolCentre2D {
    float x;
    float z;

    void PackFromVec3(const Vec3f *src);
};

// ============================================================================
// Engine & TrafficSpooler / ReplayTrafficSpoolerProxy (0x0074B6E0..0x0074BBF0)
// ============================================================================

class ReplayTrafficSpoolerProxy;

class TrafficSpooler {
public:
    uint32_t                   m_queuedTrafficModels[50]; // +0x000
    int32_t                    m_pendingQueueA;           // +0x0C8
    uint8_t                    m_pad_0CC[0x8DC];          // +0x0CC..+0x9A7
    int32_t                    m_pendingOpCount;          // +0x9A8
    uint8_t                    m_pad_9AC[0x400];          // +0x9AC..+0xDAB
    int32_t                    m_playerSwapState;         // +0xDAC
    uint8_t                    m_pad_DB0[0xB8];           // +0xDB0..+0xE67
    ReplayTrafficSpoolerProxy *m_replaySpoolerProxy;      // +0xE68

    bool AllTrafficVehiclesLoaded();
    bool IsRequestedOrLoaded(int32_t modelId);
    bool IsMissionVehicleLoaded(int32_t modelId);
    void RequestTrafficVehicles(const uint32_t *modelIds, int32_t count);
    void RequestMissionVehicle(int32_t modelId);
    void ReleaseMissionVehicle(int32_t modelId);
    void SetAsPlayerVehicle(int32_t modelId);
};

struct ReplayEngineDirectory {
    uint8_t         m_pad_000[0x214];
    TrafficSpooler *m_trafficSpooler; // +0x214
};

extern ReplayEngineDirectory *g_Engine;
extern ReplayEngineDirectory * __cdecl Engine_GetSingleton();

static inline ReplayEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

struct TrafficSpoolerSnapshot {
    int32_t m_trafficVehicleCount;     // +0x000
    int32_t m_trafficVehicleIds[50];   // +0x004
    int32_t m_missionVehicleCount;     // +0x0CC
    int32_t m_missionVehicleRefs[100]; // +0x0D0
    int32_t m_playerVehicleModelId;    // +0x260
}; // sizeof == 0x264 (0x99 dwords)

class IReplaySpoolerObserver {
public:
    virtual ~IReplaySpoolerObserver() {}
};

class ReplayTrafficSpoolerProxy : public IReplaySpoolerObserver {
public:
    uint32_t               m_field_04;        // +0x004
    int32_t                m_restoreState;    // +0x008 (0=idle, 1=wait_idle, 2=restoring)
    TrafficSpoolerSnapshot m_pendingSnapshot; // +0x00C (0x264 bytes)

    ReplayTrafficSpoolerProxy();
    virtual ~ReplayTrafficSpoolerProxy();

    int32_t IsBusy() const;
    bool IsRequestedOrLoaded(int32_t modelId);
    bool IsMissionVehicleLoaded(int32_t modelId);
    void RequestTrafficVehicles(const uint32_t *modelIds, int32_t count);
    void RequestMissionVehicle(int32_t modelId);
    void ReleaseMissionVehicle(int32_t modelId);
    void SetAsPlayerVehicle(int32_t modelId);

    static bool __cdecl IsSpoolerIdle();
    void ExecuteRestore();
    void Update();
    void BeginRestore(const TrafficSpoolerSnapshot *snapshot);
    ReplayTrafficSpoolerProxy *ScalarDeletingDtor(uint32_t flags);
};

// ============================================================================
// City Prop Snapshot / GameVehicle / PropSystem / ReplayGameStateFooter
// ============================================================================

struct ReplayCityPropStateData {
    uint32_t m_words[0x81]; // 0x204 bytes
};

class ReplayCityPropSnapshot {
public:
    uint8_t                 m_pad_00[0x24];
    ReplayCityPropStateData m_stateData; // +0x24

    ReplayCityPropStateData *GetStateData();
    void SetStateData(const ReplayCityPropStateData *src);
};

class ReplayGameVehicle {
public:
    uint8_t m_pad_000[0x5D8];
    uint8_t m_hideReasonMask;  // +0x5D8
    uint8_t m_variant5D9;      // +0x5D9
    uint8_t m_pad_5DA[0x0F];
    bool8_t m_forceOpenPanels; // +0x5E9

    uint32_t GetHideReasonMask() const;
    uint8_t GetVariant5D9() const;
    bool8_t GetForceOpenPanels() const;
};

class RuntimeProp {
public:
    Vec4fArr GetLinearVelocity();
};

struct PropHandle {
    RuntimeProp *m_prop;       // +0x00
    int32_t      m_generation; // +0x04
};

class PropSystem {
public:
    uint8_t  m_pad_000[0x120];
    uint64_t m_disabledPropTypes[5];   // +0x120
    uint8_t  m_disabledPropTypeCount;  // +0x148

    uint32_t GetDisabledPropTypeCount() const;
    uint64_t GetDisabledPropTypeEntry(int32_t index) const;
    Vec4fArr GetPropLinearVelocity(PropHandle handle) const;
};

struct ReplayGameStateFooter {
    uint32_t m_vehicleCount;          // +0x00
    uint32_t m_gunTargetCount;        // +0x04
    uint32_t m_vehicleExtraCount;     // +0x08
    uint32_t m_runtimePropCount;      // +0x0C
    uint32_t m_cityPropCount;         // +0x10
    int32_t  m_trafficSpoolIdOrFlags; // +0x14
    uint32_t m_trafficSpoolU32Count;  // +0x18
    uint32_t m_trafficSpoolU64Count;  // +0x1C
    uint32_t m_moodLayerCount;        // +0x20
    uint32_t m_spoolCentreCount;      // +0x24
    uint32_t m_blastcloudCount;       // +0x28
    uint32_t m_soundReplaceCount;     // +0x2C
    uint32_t m_disabledPropTypeCount; // +0x30
    uint32_t m_skyDomeId;             // +0x34
    int32_t  m_playerReplayVehicleId; // +0x38
    float    m_pedDensityMultiplier;  // +0x3C
    uint8_t  m_pedFlags[4];           // +0x40..+0x43

    ReplayGameStateFooter();
};

extern "C" int __cdecl _finite(double x);

#endif // DSF_DECOMP_REPLAY_SPOOLER_SNAP_H
