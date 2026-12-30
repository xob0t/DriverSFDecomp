#ifndef DSF_CHARACTER_ENTITY_SPOOLER_H
#define DSF_CHARACTER_ENTITY_SPOOLER_H

#include "common/dsf_base.h"

class CharacterEntitySpooler {
public:
    void *vftable;                              // +0x00
    void *vftable_secondary;                    // +0x04
    uint8_t loaded_chunk_list[0x50];            // +0x08
    uint8_t entity_slot_list[0x50];             // +0x58
    uint8_t opaque_A8[0x4];                     // +0xA8
    int32_t instance_counts[400];               // +0xAC
    int32_t upgraded_counts[400];               // +0x6EC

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

struct CharacterEntityRecord {
    uint64_t uid;
    uint8_t unknown08[0x10];
};

struct CharacterEntityChunk {
    uint32_t unknown00;
    CharacterEntityRecord *records;

    uint64_t GetRecordUid(int32_t index) const;
};

DSF_LAYOUT_ASSERT(sizeof(CharacterEntityRecord) == 0x18, character_record_stride);
DSF_LAYOUT_ASSERT(offsetof(CharacterEntityRecord, uid) == 0, character_record_uid);
DSF_LAYOUT_ASSERT(offsetof(CharacterEntityChunk, records) == 4, character_chunk_records);

#endif
