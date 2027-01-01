#include "ui/StringManager.h"
#include "world/ChunkReader.h"

// FUNCTION: DRIVER 0x00835200
bool StringManager::OnChunkLoaded(ChunkReader *source, uint32_t index) {
    return m_secondary.Load(source, index);
}

// FUNCTION: DRIVER 0x00835210
void StringManager::OnChunkUnloaded() {
    m_secondary.Reset();
}

// FUNCTION: DRIVER 0x00835700
bool SlrrTable::Load(ChunkReader *source, uint32_t index) {
    ChunkReader reader;
    reader.OpenFromMemory(source->Ptr(index), 1);
    uint32_t count = reader.GetEntryCount();
    for (uint32_t i = 0; i < count; ++i) {
        switch (reader.GetTag(i)) {
        case 0x43524C53: m_entriesPtr = static_cast<SlrrEntry *>(reader.Ptr(i)); break;
        case 0x48524C53: m_headerPtr = static_cast<int32_t *>(reader.Ptr(i)); break;
        case 0x53524C53: m_stringDataPtr = static_cast<uint8_t *>(reader.Ptr(i)); break;
        }
    }
    return m_headerPtr && m_entriesPtr && m_stringDataPtr;
}

// FUNCTION: DRIVER 0x008352B0
const uint16_t *StringManager::LookupById(uint32_t stringId) {
    const uint8_t *result = NULL;
    SlrrTable *table = &m_primary;
    if (table->m_headerPtr && table->m_entriesPtr && table->m_stringDataPtr)
        result = table->FindById(stringId);
    if (result)
        return reinterpret_cast<const uint16_t *>(result);
    table = &m_secondary;
    if (table->m_headerPtr && table->m_entriesPtr && table->m_stringDataPtr)
        result = table->FindById(stringId);
    return reinterpret_cast<const uint16_t *>(result);
}
