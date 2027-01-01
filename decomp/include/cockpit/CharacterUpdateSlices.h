#ifndef DSF_CHARACTER_UPDATE_SLICES_H
#define DSF_CHARACTER_UPDATE_SLICES_H

#include "common/dsf_base.h"
#include "cockpit/CockpitOccupant.h"

DSF_LAYOUT_ASSERT(sizeof(PedestrianUpdateSlot) == 0xA4, PedSlot_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleOccupantUpdateSlot) == 0x98, VehOccSlot_size);
DSF_LAYOUT_ASSERT(sizeof(OutdoorCharUpdateSlot) == 0x58, OutdoorSlot_size);
DSF_LAYOUT_ASSERT(sizeof(CirclingBirdTask) == 0x64, CirclingBirdSlot_size);
DSF_LAYOUT_ASSERT(sizeof(CutsceneCharUpdateSlot) == 0x58, CutsceneSlot_size);
DSF_LAYOUT_ASSERT(sizeof(InCarArmsUpdateSlot) == 0xD4, InCarArmsSlot_size);

template <typename T, int Capacity>
struct CharacterUpdateSlicePool {
    typedef SchedulerSlotEntry<T> Entry;

    uint16_t m_activeCount;      // +0x00
    uint16_t m_freeHead;         // +0x02
    uint16_t m_activeHead;       // +0x04
    uint16_t m_pad06;            // +0x06
    Entry    m_entries[Capacity];// +0x08
    uint8_t  m_tailPad[8];       // aligns 8 + Capacity*sizeof(Entry) to 16-byte stride

    void Init();

    Entry *GetFirst() {
        if (m_activeHead == 0xFFFF) {
            return 0;
        }
        return &m_entries[m_activeHead];
    }

    Entry *GetNext(Entry *entry) {
        if (entry->m_nextIndex != 0xFFFF) {
            return &m_entries[entry->m_nextIndex];
        }
        return 0;
    }
};

typedef CharacterUpdateSlicePool<PedestrianUpdateSlot, 100>     PedestrianUpdateSlicePool;
typedef CharacterUpdateSlicePool<VehicleOccupantUpdateSlot, 24> VehicleOccupantUpdateSlicePool;
typedef CharacterUpdateSlicePool<OutdoorCharUpdateSlot, 32>     OutdoorCharUpdateSlicePool;
typedef CharacterUpdateSlicePool<CirclingBirdTask, 32>          CirclingRavenUpdateSlicePool;
typedef CharacterUpdateSlicePool<CutsceneCharUpdateSlot, 8>     CutsceneCharUpdateSlicePool;
typedef CharacterUpdateSlicePool<InCarArmsUpdateSlot, 2>        InCarArmsUpdateSlicePool;

DSF_LAYOUT_ASSERT(sizeof(PedestrianUpdateSlicePool) == 0x41B0, PedSlicePool_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleOccupantUpdateSlicePool) == 0xEB0, VehOccSlicePool_size);
DSF_LAYOUT_ASSERT(sizeof(OutdoorCharUpdateSlicePool) == 0xB90, OutdoorSlicePool_size);
DSF_LAYOUT_ASSERT(sizeof(CirclingRavenUpdateSlicePool) == 0xD10, CirclingSlicePool_size);
DSF_LAYOUT_ASSERT(sizeof(CutsceneCharUpdateSlicePool) == 0x2F0, CutsceneSlicePool_size);
DSF_LAYOUT_ASSERT(sizeof(InCarArmsUpdateSlicePool) == 0x1C0, InCarArmsSlicePool_size);

struct InCarArmsUpdateChannel {
    uint8_t                  m_header[0x10];
    InCarArmsUpdateSlicePool m_slices[1];      // +0x010 (ends 0x1D0)
    uint8_t                  m_outputs[0x240]; // +0x1D0 (2 * 0x120 -> ends 0x410)
    uint8_t                  m_queues[0x28];   // +0x410 (ends 0x438)
    uint32_t                 m_activeSlice;    // +0x438
    uint32_t                 m_pad43C;         // +0x43C

    void PrepareActiveSlice(uint32_t tickIndex); // 0x00570CB0
};

struct VehicleOccupantUpdateChannel {
    uint8_t                        m_header[0x10];
    VehicleOccupantUpdateSlicePool m_slices[6];               // +0x0010 (6 * 0xEB0 = 0x5820 -> 0x5830)
    uint8_t                        m_pad5830[0x10338 - 0x5830];
    uint32_t                       m_activeSlice;             // +0x10338
    uint32_t                       m_pad1033C;                // +0x1033C

    uint8_t PickLeastLoadedSlice() const; // 0x00571770
};

struct OutdoorCharUpdateChannel {
    uint8_t                    m_header[0x10];
    OutdoorCharUpdateSlicePool m_slices[6];                   // +0x0010 (6 * 0xB90 = 0x4560 -> 0x4570)
    uint8_t                    m_pad4570[0x12978 - 0x4570];
    uint32_t                   m_activeSlice;                 // +0x12978
    uint32_t                   m_pad1297C;                    // +0x1297C

    void PrepareActiveSlice(uint32_t tickIndex); // 0x005711D0
};

struct CirclingRavenUpdateChannel {
    uint8_t                      m_header[0x10];
    CirclingRavenUpdateSlicePool m_slices[6];                 // +0x0010 (6 * 0xD10 = 0x4E60 -> 0x4E70)
    uint8_t                      m_pad4E70[0x13278 - 0x4E70];
    uint32_t                     m_activeSlice;               // +0x13278
    uint32_t                     m_pad1327C;                  // +0x1327C

    void PrepareActiveSlice(uint32_t tickIndex); // 0x00571370
};

struct CutsceneCharUpdateChannel {
    uint8_t                     m_header[0x10];
    CutsceneCharUpdateSlicePool m_slices[6];                  // +0x0010 (6 * 0x2F0 = 0x11A0 -> 0x11B0)
    uint8_t                     m_pad11B0[0x4AB8 - 0x11B0];
    uint32_t                    m_activeSlice;                // +0x4AB8
    uint32_t                    m_pad4ABC;                    // +0x4ABC

    void PrepareActiveSlice(uint32_t tickIndex); // 0x00571510
};

DSF_LAYOUT_ASSERT(offsetof(InCarArmsUpdateChannel, m_activeSlice) == 0x438, InCarArmsCh_activeSlice);
DSF_LAYOUT_ASSERT(sizeof(InCarArmsUpdateChannel) == 0x440, InCarArmsCh_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleOccupantUpdateChannel, m_slices) == 0x10, VehOccCh_slices);
DSF_LAYOUT_ASSERT(sizeof(VehicleOccupantUpdateChannel) == 0x10340, VehOccCh_size);
DSF_LAYOUT_ASSERT(offsetof(OutdoorCharUpdateChannel, m_activeSlice) == 0x12978, OutdoorCh_activeSlice);
DSF_LAYOUT_ASSERT(sizeof(OutdoorCharUpdateChannel) == 0x12980, OutdoorCh_size);
DSF_LAYOUT_ASSERT(offsetof(CirclingRavenUpdateChannel, m_activeSlice) == 0x13278, CirclingCh_activeSlice);
DSF_LAYOUT_ASSERT(sizeof(CirclingRavenUpdateChannel) == 0x13280, CirclingCh_size);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharUpdateChannel, m_activeSlice) == 0x4AB8, CutsceneCh_activeSlice);
DSF_LAYOUT_ASSERT(sizeof(CutsceneCharUpdateChannel) == 0x4AC0, CutsceneCh_size);

#endif
