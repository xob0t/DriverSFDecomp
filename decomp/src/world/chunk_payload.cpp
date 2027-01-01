#include "world/ChunkReader.h"
#include <string.h>

ChunkReader *g_ChunkReaderActiveHeaderOwner; // PC 1.04 BSS at 0x01455FC0

// FUNCTION: DRIVER 0x008FC4E0
bool ChunkReader::OpenSyncHeader() {
    while (g_ChunkReaderActiveHeaderOwner) g_ChunkReaderActiveHeaderOwner->Poll();
    m_asyncState = 1;
    m_openSucceeded = 0;
    m_headerReadFlag = 0;
    while (Poll()) {}
    return m_openSucceeded;
}

// FUNCTION: DRIVER 0x008FBB30
bool ChunkReader::SerializeEntryPayload(uint32_t index, uint8_t *out) {
    char name[256];
    GetName(index, name);
    uint32_t size = m_entries[index].m_size;
    uint8_t nameLen = m_entries[index].m_nameLen;
    memcpy(out, m_payloadPtrs[index], size);
    uint32_t len = strlen(name);
    if (len) {
        out += size;
        FillPaddingPattern(out, (static_cast<uint8_t>(nameLen + 3) & 0xFC) - len);
        memcpy(out, name, len);
    }
    return true;
}

// FUNCTION: DRIVER 0x008FB9D0
void ChunkReader::CloseThunk() { Close(); }
