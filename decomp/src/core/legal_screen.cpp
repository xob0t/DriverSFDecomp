#include "common/dsf_base.h"
#include "common/FileLayer.h"

class LegalScreenFlowState {
public:
    enum { Aborting = 6 };
    uint8_t  m_pad000[0xA4];
    int32_t  m_state;
    uint32_t m_bikFileHandle;

    bool8_t RequestAbort();
};

DSF_LAYOUT_ASSERT(offsetof(LegalScreenFlowState, m_state) == 0xA4, legal_state);
DSF_LAYOUT_ASSERT(offsetof(LegalScreenFlowState, m_bikFileHandle) == 0xA8, legal_file);

// FUNCTION: DRIVER 0x00799810
bool8_t LegalScreenFlowState::RequestAbort() {
    if (m_bikFileHandle != 0xFFFFFFFFu)
        FileLayer_WaitOrCancelIo(m_bikFileHandle);
    m_state = Aborting;
    return 1;
}
