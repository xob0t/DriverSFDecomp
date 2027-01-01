#ifndef DSF_INPUT_CONTROL_MAP_H
#define DSF_INPUT_CONTROL_MAP_H
#include "common/dsf_base.h"
#include "profile/InputControlSlot.h"
#include <stddef.h>
struct CompiledActionTable;

extern float __cdecl InputControlDesc_Evaluate(
    const uint8_t **descCursor, uint32_t contextParam, int32_t padHandle, int32_t sensitivityMode); // 0x00863350

struct InputControlSlotOps : public InputControlSlot {
    __declspec(noinline) void Update(const uint8_t **descCursor, uint32_t contextParam);        // 0x00863450
    __declspec(noinline) void LatchIfActive(const uint8_t **descCursor, uint32_t contextParam); // 0x00863490
};

DSF_LAYOUT_ASSERT(sizeof(InputControlSlotOps) == 0x14, ICSO_size);

struct InputControlSlotArray {
    InputControlSlotOps m_items[256]; // +0x0000..+0x13FF
    uint32_t            m_count;      // +0x1400

    __forceinline InputControlSlotOps *Begin() { return m_items; }
    __forceinline InputControlSlotOps *End() { return m_items + m_count; }
};

DSF_LAYOUT_ASSERT(offsetof(InputControlSlotArray, m_count) == 0x1400, ICSA_count);
DSF_LAYOUT_ASSERT(sizeof(InputControlSlotArray) == 0x1404, ICSA_size);

struct InputControlDescTable {
    int32_t m_count;   // +0x00
    uint8_t m_data[1]; // +0x04
};

DSF_LAYOUT_ASSERT(offsetof(InputControlDescTable, m_data) == 0x04, ICDT_data);

class InputControlMap {
public:
    uint32_t               m_field00;       // +0x0000
    uint32_t               m_field04;       // +0x0004
    InputControlDescTable *m_descTable;     // +0x0008
    uint32_t               m_contextParam;  // +0x000C
    InputControlSlotArray  m_slots;         // +0x0010..+0x1413

    void Init(uint32_t header, CompiledActionTable *table, void *tableEnd, int32_t playerIndex);
    InputControlSlot **GetSlotByActionId(InputControlSlot **out, int32_t action);
    void InitDualPlayer(uint32_t controlSetId);

    void UpdateAll();                       // 0x00862E30
    void LatchAllActive();                  // 0x00862E80
    void SetAllEnabled(bool8_t enabled);    // 0x00862ED0
};

DSF_LAYOUT_ASSERT(offsetof(InputControlMap, m_descTable) == 0x0008, ICM_descTable);
DSF_LAYOUT_ASSERT(offsetof(InputControlMap, m_contextParam) == 0x000C, ICM_contextParam);
DSF_LAYOUT_ASSERT(offsetof(InputControlMap, m_slots) == 0x0010, ICM_slots);
DSF_LAYOUT_ASSERT(sizeof(InputControlMap) == 0x1414, ICM_size);

#endif
