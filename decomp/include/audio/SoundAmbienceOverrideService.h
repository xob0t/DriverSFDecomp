#ifndef DSF_SOUND_AMBIENCE_OVERRIDE_SERVICE_H
#define DSF_SOUND_AMBIENCE_OVERRIDE_SERVICE_H

#include "dsf_decomp.h"
#include <new>

struct AudioEmitter;
struct AmbienceZoneRecord;
struct AmbienceZoneQueryHit;

// =========================================================================
// Fixed-Capacity Array (raw storage so uninitialized slots have no ctor/dtor)
// =========================================================================

template <typename T, uint32_t Capacity>
class AmbienceFixedArray {
public:
    uint8_t  m_storage[Capacity * sizeof(T)];
    uint32_t m_size;

    __forceinline T *Data() {
        return reinterpret_cast<T *>(m_storage);
    }

    __forceinline const T *Data() const {
        return reinterpret_cast<const T *>(m_storage);
    }

    __forceinline const T *Begin() const {
        return Data();
    }

    __forceinline const T *End() const {
        return Data() + m_size;
    }

    __forceinline void PushBack(const T &val) {
        T *slot = &Data()[m_size];
        if (slot != NULL) {
            new (slot) T(val);
        }
        ++m_size;
    }
};

// =========================================================================
// SoundAmbienceOverrideService (Engine+0x26C)
// =========================================================================

class SoundAmbienceOverrideService {
public:
    bool8_t                             m_isInitialized;           // +0x000
    bool8_t                             m_pendingBankUnload;       // +0x001
    uint8_t                             m_pad_002[2];              // +0x002
    uint32_t                            m_fsmState;                // +0x004
    float                               m_cameraHeightAboveGround; // +0x008
    float                               m_playerTunnelFactor[2];   // +0x00C
    AudioEmitter                       *m_ambientEmitter;          // +0x014
    AmbienceZoneRecord                 *m_currentZone;             // +0x018
    uint32_t                            m_activePlayingId;         // +0x01C
    uint16_t                            m_activeBankId;            // +0x020
    uint8_t                             m_pad_022[2];              // +0x022
    AmbienceZoneRecord                 *m_pendingZone;             // +0x024
    uint8_t                             m_pad_028[8];              // +0x028
    AmbienceFixedArray<AmbienceZoneRecord *, 128> m_spatialZones;          // +0x030..+0x233 (count at +0x230)
    uint16_t                            m_spooledBankId;           // +0x234
    uint8_t                             m_pad_236[2];              // +0x236
    uint32_t                            m_currentOverrideHash;     // +0x238
    AmbienceZoneRecord                 *m_activeOverrideEntry;     // +0x23C
    uint8_t                             m_pad_240[8];              // +0x240..+0x247 (PC 1.04 0x0053BFF0: new(0x248))

    ~SoundAmbienceOverrideService();
    __declspec(noinline) uint32_t QueryZonesAtXZ(const Vec4f *pos, AmbienceZoneQueryHit *outHits) const;
    void BeginZoneTransition(const AmbienceZoneQueryHit *hit);
    void SelectBestZone(const Vec4f *pos, AmbienceZoneQueryHit *outBest);
    void Shutdown();
    __declspec(noinline) void LoadZoneTable();
    void UpdateCameraHeightRTPC(const Vec4f *camPos);
    __declspec(noinline) void UnloadCurrentBank();
    bool RequestPendingBank();
    bool IsPendingBankReady();
    void OverrideOrRestore(uint32_t overrideHash);
    void UpdateCameraAmbienceRTPC();
    void Init();
};

#include <stddef.h>
#define DSF_SOUND_AMBIENCE_OVR_STATIC_ASSERT(cond, name) typedef char dsf_sound_ambience_ovr_sa_##name[(cond) ? 1 : -1]
DSF_SOUND_AMBIENCE_OVR_STATIC_ASSERT(offsetof(SoundAmbienceOverrideService, m_isInitialized) == 0, SoundAmbienceOverrideService_m_isInitialized);
DSF_SOUND_AMBIENCE_OVR_STATIC_ASSERT(offsetof(SoundAmbienceOverrideService, m_fsmState) == 0x04, SoundAmbienceOverrideService_m_fsmState);
DSF_SOUND_AMBIENCE_OVR_STATIC_ASSERT(offsetof(SoundAmbienceOverrideService, m_spatialZones) == 0x30, SoundAmbienceOverrideService_m_spatialZones);
DSF_SOUND_AMBIENCE_OVR_STATIC_ASSERT(offsetof(SoundAmbienceOverrideService, m_spooledBankId) == 0x234, SoundAmbienceOverrideService_m_spooledBankId);
DSF_SOUND_AMBIENCE_OVR_STATIC_ASSERT(offsetof(SoundAmbienceOverrideService, m_currentOverrideHash) == 0x238, SoundAmbienceOverrideService_m_currentOverrideHash);
DSF_SOUND_AMBIENCE_OVR_STATIC_ASSERT(offsetof(SoundAmbienceOverrideService, m_activeOverrideEntry) == 0x23C, SoundAmbienceOverrideService_m_activeOverrideEntry);
DSF_SOUND_AMBIENCE_OVR_STATIC_ASSERT(sizeof(SoundAmbienceOverrideService) == 0x248, SoundAmbienceOverrideService_size);
#undef DSF_SOUND_AMBIENCE_OVR_STATIC_ASSERT

#endif
