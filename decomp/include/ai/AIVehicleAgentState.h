#ifndef DSF_DECOMP_AI_VEHICLE_AGENT_STATE_H
#define DSF_DECOMP_AI_VEHICLE_AGENT_STATE_H

#include "ai/AIVec4.h"
#include <stddef.h>

#define DSF_AI_STATE_STATIC_ASSERT(cond, name) typedef char dsf_ai_state_static_assert_##name[(cond) ? 1 : -1]

struct AIVehicleSimState {
    uint8_t  m_pad_00[0x84];
    AIVec4   m_vec_84;   // +0x84..+0x93
    uint32_t m_field_94; // +0x94
    float    m_field_98; // +0x98

    void Reset(); // extern 0x008B6640
    AIVehicleSimState();
};
DSF_AI_STATE_STATIC_ASSERT(offsetof(AIVehicleSimState, m_vec_84) == 0x84, sim_vector);
DSF_AI_STATE_STATIC_ASSERT(offsetof(AIVehicleSimState, m_field_94) == 0x94, sim_94);
DSF_AI_STATE_STATIC_ASSERT(offsetof(AIVehicleSimState, m_field_98) == 0x98, sim_98);
DSF_AI_STATE_STATIC_ASSERT(__alignof(AIVehicleSimState) == 4, sim_align);
DSF_AI_STATE_STATIC_ASSERT(sizeof(AIVehicleSimState) == 0x9C, sim_state_size);

struct ZeroVec4 {
    AIVec4 v;
    ZeroVec4() {
        v = AIVec4(0.0f, 0.0f, 0.0f, 0.0f);
    }
};

struct AITrajectoryHistory {
    ZeroVec4 m_positions[52];   // +0x000..+0x33F
    ZeroVec4 m_directions[52];  // +0x340..+0x67F
    uint8_t  m_pad_680[0x424];  // +0x680..+0xAA3
    float    m_field_AA4;       // +0xAA4 (dword 0x2A9)
    uint32_t m_field_AA8;       // +0xAA8 (dword 0x2AA)
    int32_t  m_field_AAC;       // +0xAAC (dword 0x2AB)
    uint32_t m_field_AB0;       // +0xAB0 (dword 0x2AC)
    int32_t  m_field_AB4;       // +0xAB4 (dword 0x2AD)
    uint32_t m_field_AB8;       // +0xAB8 (dword 0x2AE)
    bool8_t  m_field_ABC;       // +0xABC
    bool8_t  m_field_ABD;       // +0xABD
    uint8_t  m_pad_ABE[2];      // +0xABE..+0xABF

    AITrajectoryHistory();
};
DSF_AI_STATE_STATIC_ASSERT(offsetof(AITrajectoryHistory, m_directions) == 0x340, hist_dirs);
DSF_AI_STATE_STATIC_ASSERT(offsetof(AITrajectoryHistory, m_field_AA4) == 0xAA4, hist_aa4);
DSF_AI_STATE_STATIC_ASSERT(offsetof(AITrajectoryHistory, m_field_ABD) == 0xABD, hist_abd);
DSF_AI_STATE_STATIC_ASSERT(__alignof(AITrajectoryHistory) == 4, hist_align);
DSF_AI_STATE_STATIC_ASSERT(sizeof(AITrajectoryHistory) == 0xAC0, hist_size);

#undef DSF_AI_STATE_STATIC_ASSERT

#endif
