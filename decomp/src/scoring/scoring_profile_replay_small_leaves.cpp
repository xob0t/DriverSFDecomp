#include "scoring/ScoringProfileReplaySmallLeaves.h"

// FUNCTION: DRIVER 0x0079DB50
WorldPauseGuard::WorldPauseGuard() {
    for (int i = 0; i < 2; ++i) {
        m_flags[i] = 0;
        m_flags[i + 2] = 0;
    }
    m_flags[4] = 0;
}

// FUNCTION: DRIVER 0x0049E460
TextFileReader::TextFileReader()
    : m_buffer(0)
    , m_length(0)
    , m_fileHandle(-1) {
}
