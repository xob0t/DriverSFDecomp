#include "cockpit/CharacterUpdateSlices.h"
#include <new>

template <typename T, int Capacity>
static __forceinline void InitSlicePoolImpl(CharacterUpdateSlicePool<T, Capacity> *pool) {
    pool->m_activeCount = 0;
    pool->m_freeHead = 0;
    pool->m_activeHead = 0xFFFF;
    typename CharacterUpdateSlicePool<T, Capacity>::Entry *entry = pool->m_entries;
    for (uint16_t i = 0; i < Capacity; ++entry, ++i) {
        new (&entry->m_data) T(0);
        entry->m_prevIndex = static_cast<uint16_t>(i - 1);
        entry->m_nextIndex = static_cast<uint16_t>(i + 1);
    }
    pool->m_entries[0].m_prevIndex = 0xFFFF;
    pool->m_entries[Capacity - 1].m_nextIndex = 0xFFFF;
}

// FUNCTION: DRIVER 0x00570900
template <>
void PedestrianUpdateSlicePool::Init() {
    InitSlicePoolImpl(this);
}

// FUNCTION: DRIVER 0x00570970
template <>
void VehicleOccupantUpdateSlicePool::Init() {
    InitSlicePoolImpl(this);
}

// FUNCTION: DRIVER 0x005709E0
template <>
void OutdoorCharUpdateSlicePool::Init() {
    InitSlicePoolImpl(this);
}

// FUNCTION: DRIVER 0x00570A40
template <>
void CirclingRavenUpdateSlicePool::Init() {
    InitSlicePoolImpl(this);
}

// FUNCTION: DRIVER 0x00570AA0
template <>
void CutsceneCharUpdateSlicePool::Init() {
    InitSlicePoolImpl(this);
}

// FUNCTION: DRIVER 0x00570CB0
void InCarArmsUpdateChannel::PrepareActiveSlice(uint32_t tickIndex) {
    m_activeSlice = tickIndex % 1;
    InCarArmsUpdateSlicePool &pool = m_slices[m_activeSlice];
    for (InCarArmsUpdateSlicePool::Entry *entry = pool.GetFirst(); entry != 0; entry = pool.GetNext(entry)) {
        entry->m_data.Prepare();
    }
}

// FUNCTION: DRIVER 0x005711D0
void OutdoorCharUpdateChannel::PrepareActiveSlice(uint32_t tickIndex) {
    m_activeSlice = tickIndex % 6;
    OutdoorCharUpdateSlicePool &pool = m_slices[m_activeSlice];
    for (OutdoorCharUpdateSlicePool::Entry *entry = pool.GetFirst(); entry != 0; entry = pool.GetNext(entry)) {
        entry->m_data.Prepare();
    }
}

// FUNCTION: DRIVER 0x00571370
void CirclingRavenUpdateChannel::PrepareActiveSlice(uint32_t tickIndex) {
    m_activeSlice = tickIndex % 6;
    CirclingRavenUpdateSlicePool &pool = m_slices[m_activeSlice];
    for (CirclingRavenUpdateSlicePool::Entry *entry = pool.GetFirst(); entry != 0; entry = pool.GetNext(entry)) {
        entry->m_data.CaptureInput();
    }
}

// FUNCTION: DRIVER 0x00571510
void CutsceneCharUpdateChannel::PrepareActiveSlice(uint32_t tickIndex) {
    m_activeSlice = tickIndex % 6;
    CutsceneCharUpdateSlicePool &pool = m_slices[m_activeSlice];
    for (CutsceneCharUpdateSlicePool::Entry *entry = pool.GetFirst(); entry != 0; entry = pool.GetNext(entry)) {
        entry->m_data.Prepare();
    }
}

// FUNCTION: DRIVER 0x00571770
uint8_t VehicleOccupantUpdateChannel::PickLeastLoadedSlice() const {
    uint32_t best = ~0u;
    uint32_t result = 0;
    if (m_slices[0].m_activeCount <= best) {
        best = m_slices[0].m_activeCount;
        result = 0;
    }
    if (m_slices[1].m_activeCount <= best) {
        best = m_slices[1].m_activeCount;
        result = 1;
    }
    if (m_slices[2].m_activeCount <= best) {
        best = m_slices[2].m_activeCount;
        result = 2;
    }
    if (m_slices[3].m_activeCount <= best) {
        best = m_slices[3].m_activeCount;
        result = 3;
    }
    if (m_slices[4].m_activeCount <= best) {
        best = m_slices[4].m_activeCount;
        result = 4;
    }
    if (m_slices[5].m_activeCount <= best) {
        best = m_slices[5].m_activeCount;
        result = 5;
    }
    return static_cast<uint8_t>(result);
}
