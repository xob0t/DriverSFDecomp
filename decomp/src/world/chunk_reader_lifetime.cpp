#include "world/ChunkReader.h"
#include "common/FileLayer.h"

// FUNCTION: DRIVER 0x008FBE30
ChunkReader::ChunkReader() {
    m_entryCount = 0;
    m_ptrCount = 0;
    m_sourceMode = 0;
    m_fileHandle = -1;
    m_parentReader = 0;
    m_parentEntryIndex = 0;
    m_childRefcount = 0;
    m_asyncState = 0;
    m_headerReadFlag = 0;
    m_openSucceeded = false;
}

// FUNCTION: DRIVER 0x008FBE80
ChunkReader::~ChunkReader() {
    Close();
}

// FUNCTION: DRIVER 0x008FB230
uint32_t ChunkReader::ChainSize() {
    switch (m_sourceMode) {
    case 1: return FileLayer_GetSize(m_fileHandle);
    case 3: return m_parentReader->ChainSize();
    default: return 0;
    }
}
