#ifndef DSF_PROFILE_INPUT_CONTROL_SET_MANAGER_H
#define DSF_PROFILE_INPUT_CONTROL_SET_MANAGER_H

#include "profile/InputControlSetTypes.h"
#include <stddef.h>

class InputControlSetManager {
public:
    void                 *m_serializedBlobBuf;       // +0x000
    uint32_t              m_serializedBlobSize;      // +0x004
    TextFileReader        m_textReader;              // +0x008
    ControlSetGroupTable  m_rawControlSets[3];       // +0x014
    ControlSetGroupTable  m_compiledPlayerMaps[2];   // +0x0D4
    int32_t               m_activeDeviceType[2];     // +0x154
    InputKeyNameEntry    *m_localizedKeyTable;       // +0x15C

    InputControlSetManager();
    ~InputControlSetManager();

    void RemapKeyGlyph_French(InputKeyNameEntry *entry);
    void RemapKeyGlyph_Spanish(InputKeyNameEntry *entry);
    void RemapKeyGlyph_German(InputKeyNameEntry *entry);
    void RemapKeyGlyph_Italian(InputKeyNameEntry *entry);
    void RemapKeyGlyph_Lang6(InputKeyNameEntry *entry);
    void RemapKeyGlyph_Lang7(InputKeyNameEntry *entry);
    void RemapKeyGlyph_Lang10(InputKeyNameEntry *entry);
    void RemapKeyGlyph_Lang9(InputKeyNameEntry *entry);
    void RemapKeyGlyph_Lang11(InputKeyNameEntry *entry);
    void RemapKeyGlyph_Lang12(InputKeyNameEntry *entry);

    InputKeyNameEntry LocalizeKeyEntry(const InputKeyNameEntry &entry);
    void RebuildLocalizedKeyTable();
    void LoadControlSetTextFile(int32_t deviceType, const char *filename);
    void LoadDefaultControlSetFile(int32_t deviceType);
    void SerializeToBuffer();
    void DeserializeFromBuffer();
    uint32_t SerializeAndGetSize();
    bool LoadActionsCtrlFile(const char *filename);
    bool SaveActionsCtrlFile(const char *filename);

    void *GetCompiledActionTable(int32_t playerIdx, int32_t groupIdx, int32_t *outFirstActionId) const;
    bool IsActionBoundToAxis(int32_t playerIdx, int32_t actionId) const;
    void SetButtonBinding(int32_t deviceType, int32_t groupIdx, int32_t actionId, uint16_t code, bool isPrimary);
    void SetAxisBinding(int32_t deviceType, int32_t groupIdx, int32_t actionId, uint16_t code, bool inverted, uint16_t slotIdx);
    void ClearBindingsForCode(int32_t deviceType, int32_t groupIdx, uint32_t code);
    uint32_t GetActionBindingCode(int32_t deviceType, int32_t groupIdx, int32_t actionId, bool isPrimary) const;
    ActionBindingSlot *GetActionBindingSlotPtr(int32_t deviceType, int32_t groupIdx, int32_t actionId, bool isPrimary) const;
    ControlSetRawEntry *FindActionByName(int32_t deviceType, int32_t groupIdx, const char *actionName) const;

    uint16_t LookupAxisCodeByName(const char *axisName) const;
    const char *FindButtonNameByCode(uint16_t code) const;
    uint16_t FindButtonIconByCode(uint16_t code) const;
    const char *FindAxisNameByCode(uint16_t code) const;
    uint16_t FindAxisIconByCode(uint16_t code) const;

    const char *GetActionBindingName(int32_t deviceType, int32_t groupIdx, int32_t actionId, bool isPrimary) const;
    uint32_t GetActionBindingIcon(int32_t deviceType, int32_t groupIdx, int32_t actionId, bool isPrimary) const;
    void RegisterActionRange(int32_t deviceType, int32_t groupIdx, uint8_t *table, int32_t firstActionId, int32_t endActionId);
};

#define CONTROL_STATIC_ASSERT(cond, name) typedef char control_check_##name[(cond) ? 1 : -1]
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_serializedBlobBuf) == 0x00, blob_buf);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_serializedBlobSize) == 0x04, blob_size);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_textReader) == 0x08, reader);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_rawControlSets) == 0x14, raw_sets);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_compiledPlayerMaps) == 0xD4, compiled_maps);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_activeDeviceType) == 0x154, active_device);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_localizedKeyTable) == 0x15C, key_table);
CONTROL_STATIC_ASSERT(sizeof(InputControlSetManager) == 0x160, manager_size);
CONTROL_STATIC_ASSERT(__alignof(InputControlSetManager) == 4, manager_align);
#undef CONTROL_STATIC_ASSERT

#endif
