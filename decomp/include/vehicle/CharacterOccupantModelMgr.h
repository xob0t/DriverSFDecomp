#ifndef DSF_CHARACTER_OCCUPANT_MODEL_MGR_H
#define DSF_CHARACTER_OCCUPANT_MODEL_MGR_H

#include "common/dsf_base.h"

struct OccupantModelEntry {
    char m_name[0x48];
};

struct OccupantModelPot {
    uint32_t hash;
    uint8_t pad04[12];
};

struct OccupantModelTable {
    uint8_t m_pad_00[0x0C];
    OccupantModelEntry *m_entries; // +0x0C
    uint16_t m_pad_10;
    uint16_t m_count;             // +0x12
    uint8_t m_pad_14[0x20];
    OccupantModelPot *m_pots;
    uint16_t m_potCount;
};

class OccupantModelIdSet {
public:
    int16_t m_modelIds[100]; // +0x00..+0xC7
    uint16_t m_numEntries;    // +0xC8
    uint16_t m_pad_CA;        // +0xCA

    void Add(int16_t modelId);
    void Remove(int16_t modelId);
};

// Known prefix through the set of active model IDs.
class CharacterOccupantModelMgr {
public:
    uint8_t m_pad_00[0x0C];
    OccupantModelTable *m_table;      // +0x0C
    OccupantModelPot *m_selectedPot;
    OccupantModelIdSet m_modelIdSet;  // +0x14

    bool SelectPot(uint32_t hash);
    const char *GetOccupantModelEntry(uint16_t modelId);
};

DSF_LAYOUT_ASSERT(sizeof(OccupantModelEntry) == 0x48, occupant_entry_size);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelTable, m_entries) == 0x0C, occupant_table_entries);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelTable, m_count) == 0x12, occupant_table_count);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelIdSet, m_modelIds) == 0, occupant_set_ids);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelIdSet, m_pad_CA) == 0xCA, occupant_set_padding);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelIdSet, m_numEntries) == 0xC8, occupant_set_count);
DSF_LAYOUT_ASSERT(sizeof(OccupantModelIdSet) == 0xCC, occupant_set_size);
DSF_LAYOUT_ASSERT(offsetof(CharacterOccupantModelMgr, m_table) == 0x0C, occupant_mgr_table);
DSF_LAYOUT_ASSERT(offsetof(CharacterOccupantModelMgr, m_modelIdSet) == 0x14, occupant_mgr_set);

DSF_LAYOUT_ASSERT(sizeof(OccupantModelPot) == 0x10, occupant_pot_stride);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelTable, m_pots) == 0x34, OccupantModelTable_m_pots);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelTable, m_potCount) == 0x38, OccupantModelTable_m_potCount);
DSF_LAYOUT_ASSERT(offsetof(CharacterOccupantModelMgr, m_selectedPot) == 0x10, CharacterOccupantModelMgr_m_selectedPot);

#endif
