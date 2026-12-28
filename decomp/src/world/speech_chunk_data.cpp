#include "world/ChunkProvidersAudio.h"

// FUNCTION: DRIVER 0x0048EFC0
__declspec(noinline) SpeechMissionEntry *SpeechChunkWrapper::GetMissionData() const {
    if (m_chunkKind == 1) {
        return static_cast<SpeechMissionEntry *>(m_parsedData);
    }
    return NULL;
}

// FUNCTION: DRIVER 0x0048EFD0
__declspec(noinline) SpeechFreeDriveEntry *SpeechChunkWrapper::GetFreeDriveData() const {
    if (m_chunkKind == 0) {
        return static_cast<SpeechFreeDriveEntry *>(m_parsedData);
    }
    return NULL;
}
