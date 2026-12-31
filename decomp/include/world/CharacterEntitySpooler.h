#ifndef DSF_CHARACTER_ENTITY_SPOOLER_H
#define DSF_CHARACTER_ENTITY_SPOOLER_H

#include "common/dsf_base.h"

struct CharacterSlotLink {
    CharacterSlotLink *prev;
    CharacterSlotLink *next;
};

struct CharacterSlotNode : CharacterSlotLink {
    uint16_t id;
    uint16_t reserved;
    int32_t status;
};

DSF_LAYOUT_ASSERT(sizeof(CharacterSlotLink) == 8, character_link_size);
DSF_LAYOUT_ASSERT(offsetof(CharacterSlotNode, id) == 8, character_slot_id);
DSF_LAYOUT_ASSERT(offsetof(CharacterSlotNode, status) == 12, character_slot_status);

class CharacterEntitySpooler {
public:
    void *vftable;                              // +0x00
    void *vftable_secondary;                    // +0x04
    uint8_t loaded_chunk_list[0x50];            // +0x08
    uint8_t entity_slot_list[0x4C];             // +0x58
    CharacterSlotLink entity_slot_end;          // +0xA4
    int32_t instance_counts[400];               // +0xAC
    int32_t upgraded_counts[400];               // +0x6EC

    int32_t GetAvailableUpgradedSlots() const;
    int32_t *IncInstanceCount(uint16_t entityId);
    int32_t *DecInstanceCount(uint16_t entityId);
    int32_t *IncUpgradedCount(uint16_t entityId);
    int32_t *DecUpgradedCount(uint16_t entityId);
};

DSF_LAYOUT_ASSERT(offsetof(CharacterEntitySpooler, vftable) == 0x00, CharacterEntitySpooler_vftable);
DSF_LAYOUT_ASSERT(offsetof(CharacterEntitySpooler, vftable_secondary) == 0x04, CharacterEntitySpooler_vftable_secondary);
DSF_LAYOUT_ASSERT(offsetof(CharacterEntitySpooler, loaded_chunk_list) == 0x08, CharacterEntitySpooler_loaded_chunk_list);
DSF_LAYOUT_ASSERT(offsetof(CharacterEntitySpooler, entity_slot_list) == 0x58, CharacterEntitySpooler_entity_slot_list);
DSF_LAYOUT_ASSERT(offsetof(CharacterEntitySpooler, instance_counts) == 0xAC, CharacterEntitySpooler_instance_counts);
DSF_LAYOUT_ASSERT(offsetof(CharacterEntitySpooler, upgraded_counts) == 0x6EC, CharacterEntitySpooler_upgraded_counts);
DSF_LAYOUT_ASSERT(sizeof(CharacterEntitySpooler) == 0xD2C, CharacterEntitySpooler_size);

DSF_LAYOUT_ASSERT(offsetof(CharacterEntitySpooler, entity_slot_end) == 0xA4, entity_slot_end);

struct CharacterEntityRecord {
    uint64_t uid;
    uint8_t unknown08[0x10];
};

struct CharacterEntityChunk {
    uint32_t unknown00;
    CharacterEntityRecord *records;
    uint32_t recordCount;

    uint32_t GetRecordCount() const;
    uint32_t GetFourCC() const;

    uint64_t GetRecordUid(int32_t index) const;
};

DSF_LAYOUT_ASSERT(sizeof(CharacterEntityRecord) == 0x18, character_record_stride);
DSF_LAYOUT_ASSERT(offsetof(CharacterEntityRecord, uid) == 0, character_record_uid);
DSF_LAYOUT_ASSERT(offsetof(CharacterEntityChunk, records) == 4, character_chunk_records);

DSF_LAYOUT_ASSERT(offsetof(CharacterEntityChunk, recordCount) == 0x8, CharacterEntityChunk_recordCount);

struct PedestrianModelChunk {
    uint32_t GetFourCC() const;
};

#endif
