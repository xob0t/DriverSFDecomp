#ifndef DSF_DECOMP_COMMON_INPUT_ACTION_MAP_H
#define DSF_DECOMP_COMMON_INPUT_ACTION_MAP_H

#include "dsf_decomp.h"
#include <stddef.h>

struct DigitalActionState;
struct InputActionHandle;

// ClassFactory 0x0B. The constructor at 0x00861C90 initializes the three
// pool sentinels and the counts following the two evaluator arrays.
class InputActionMap {
public:
    uint8_t  m_actionPool0[0xA14];      // +0x0000
    uint8_t  m_pad_A14[4];              // +0x0A14
    uint8_t  m_actionPool1[0x814];      // +0x0A18
    uint8_t  m_pad_122C[4];             // +0x122C
    uint8_t  m_actionPool2[0x814];      // +0x1230
    uint8_t  m_pad_1A44[4];             // +0x1A44
    void    *m_actionProfileObj;        // +0x1A48
    void    *m_actionRemapService;      // +0x1A4C
    void    *m_inputPadHandle;          // +0x1A50
    void    *m_ownedDigitalEvals[128];  // +0x1A54
    uint32_t m_ownedDigitalEvalCount;   // +0x1C54
    void    *m_ownedAnalogEvals[128];   // +0x1C58
    uint32_t m_ownedAnalogEvalCount;    // +0x1E58

    ~InputActionMap();
    void Init(uint32_t localId, uint32_t contextClassId);
    void Update();
    DigitalActionState GetDigitalAction(uint32_t actionId);
    InputActionHandle FindAction(uint32_t actionId);
    int32_t IsActionJustReleased(uint32_t actionId);
};

#define INPUT_MAP_STATIC_ASSERT(cond, name) typedef char assert_input_map_##name[(cond) ? 1 : -1]
INPUT_MAP_STATIC_ASSERT(sizeof(InputActionMap) == 0x1E5C, size);
INPUT_MAP_STATIC_ASSERT(__alignof(InputActionMap) == 4, align);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_actionPool0) == 0x0000, pool0);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_actionPool1) == 0x0A18, pool1);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_actionPool2) == 0x1230, pool2);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_actionProfileObj) == 0x1A48, profile);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_actionRemapService) == 0x1A4C, remap);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_inputPadHandle) == 0x1A50, pad_handle);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_ownedDigitalEvals) == 0x1A54, digital);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_ownedDigitalEvalCount) == 0x1C54, digital_count);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_ownedAnalogEvals) == 0x1C58, analog);
INPUT_MAP_STATIC_ASSERT(offsetof(InputActionMap, m_ownedAnalogEvalCount) == 0x1E58, analog_count);
INPUT_MAP_STATIC_ASSERT(sizeof(((InputActionMap *)0)->m_ownedDigitalEvals) == 0x200, digital_storage);
INPUT_MAP_STATIC_ASSERT(sizeof(((InputActionMap *)0)->m_ownedAnalogEvals) == 0x200, analog_storage);
#undef INPUT_MAP_STATIC_ASSERT

#endif // DSF_DECOMP_COMMON_INPUT_ACTION_MAP_H
