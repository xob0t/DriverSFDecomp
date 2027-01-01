#include "core/StdioFile.h"

// FUNCTION: DRIVER 0x0085BC30
StdioFile::StdioFile() : m_stream(0) {}

// FUNCTION: DRIVER 0x0085BC40
void StdioFile::Close() {
    if (m_stream) {
        fclose(m_stream);
        m_stream = 0;
    }
}

// FUNCTION: DRIVER 0x0085BC90
StdioFile::~StdioFile() {
    Close();
}
