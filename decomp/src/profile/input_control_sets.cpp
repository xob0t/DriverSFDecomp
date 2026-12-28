#include "profile/InputControlSets.h"
#include <stddef.h>

// FUNCTION: DRIVER 0x00500D90
InputControlSetManager::~InputControlSetManager() {
    delete[] m_localizedKeyTable;
    m_localizedKeyTable = NULL;
    if (m_serializedBlobBuf != NULL) {
        free(m_serializedBlobBuf);
        m_serializedBlobBuf = NULL;
    }
    for (int32_t player = 0; player < 2; ++player) {
        for (int32_t group = 0; group < 4; ++group) {
            free(m_compiledPlayerMaps[player].m_groups[group].m_table);
        }
    }
}

// FUNCTION: DRIVER 0x00500E00 SIZE 0x142
void InputControlSetManager::RemapKeyGlyph_French(InputKeyNameEntry *entry) {
    switch (entry->m_inputCode) {
    case 0x10: entry->m_uiIconGlyphId = 0xE000; break;
    case 0x1E: entry->m_uiIconGlyphId = 0xE010; break;
    case 0x11: entry->m_uiIconGlyphId = 0xE019; break;
    case 0x2C: entry->m_uiIconGlyphId = 0xE016; break;
    case 0x29: entry->m_uiIconGlyphId = 0xE0A0; break;
    case 0x0C: entry->m_uiIconGlyphId = 0xE0A2; break;
    case 0x1A: entry->m_uiIconGlyphId = 0xE09E; break;
    case 0x1B: entry->m_uiIconGlyphId = 0xE094; break;
    case 0x27: entry->m_uiIconGlyphId = 0xE00C; break;
    case 0x28: entry->m_uiIconGlyphId = 0xE085; break;
    case 0x2B: entry->m_uiIconGlyphId = 0xE0A3; break;
    case 0x32: entry->m_uiIconGlyphId = 0xE06D; break;
    case 0x33: entry->m_uiIconGlyphId = 0xE069; break;
    case 0x34: entry->m_uiIconGlyphId = 0xE0B4; break;
    case 0x35: entry->m_uiIconGlyphId = 0xE0B5; break;
    }
}

// FUNCTION: DRIVER 0x00500F50 SIZE 0xDE
void InputControlSetManager::RemapKeyGlyph_Spanish(InputKeyNameEntry *entry) {
    switch (entry->m_inputCode) {
    case 0x29: entry->m_uiIconGlyphId = 0xE06B; break;
    case 0x0C: entry->m_uiIconGlyphId = 0xE0A4; break;
    case 0x0D: entry->m_uiIconGlyphId = 0xE087; break;
    case 0x1A: entry->m_uiIconGlyphId = 0xE086; break;
    case 0x1B: entry->m_uiIconGlyphId = 0xE088; break;
    case 0x27: entry->m_uiIconGlyphId = 0xE083; break;
    case 0x28: entry->m_uiIconGlyphId = 0xE084; break;
    case 0x2B: entry->m_uiIconGlyphId = 0xE085; break;
    case 0x35: entry->m_uiIconGlyphId = 0xE024; break;
    }
}

// FUNCTION: DRIVER 0x00501030 SIZE 0x102
void InputControlSetManager::RemapKeyGlyph_German(InputKeyNameEntry *entry) {
    switch (entry->m_inputCode) {
    case 0x15: entry->m_uiIconGlyphId = 0xE019; break;
    case 0x2C: entry->m_uiIconGlyphId = 0xE018; break;
    case 0x29: entry->m_uiIconGlyphId = 0xE09E; break;
    case 0x0C: entry->m_uiIconGlyphId = 0xE0B9; break;
    case 0x0D: entry->m_uiIconGlyphId = 0xE0A4; break;
    case 0x1A: entry->m_uiIconGlyphId = 0xE0A5; break;
    case 0x1B: entry->m_uiIconGlyphId = 0xE088; break;
    case 0x27: entry->m_uiIconGlyphId = 0xE0A6; break;
    case 0x28: entry->m_uiIconGlyphId = 0xE0A7; break;
    case 0x2B: entry->m_uiIconGlyphId = 0xE04F; break;
    case 0x35: entry->m_uiIconGlyphId = 0xE024; break;
    }
}

// FUNCTION: DRIVER 0x00501140 SIZE 0xCE
void InputControlSetManager::RemapKeyGlyph_Italian(InputKeyNameEntry *entry) {
    switch (entry->m_inputCode) {
    case 0x29: entry->m_uiIconGlyphId = 0xE0AE; break;
    case 0x0C: entry->m_uiIconGlyphId = 0xE0A4; break;
    case 0x0D: entry->m_uiIconGlyphId = 0xE090; break;
    case 0x1A: entry->m_uiIconGlyphId = 0xE039; break;
    case 0x1B: entry->m_uiIconGlyphId = 0xE088; break;
    case 0x27: entry->m_uiIconGlyphId = 0xE097; break;
    case 0x2B: entry->m_uiIconGlyphId = 0xE0A8; break;
    case 0x35: entry->m_uiIconGlyphId = 0xE024; break;
    }
}

// FUNCTION: DRIVER 0x00501210 SIZE 0xDE
void InputControlSetManager::RemapKeyGlyph_Lang6(InputKeyNameEntry *entry) {
    switch (entry->m_inputCode) {
    case 0x29: entry->m_uiIconGlyphId = 0xE093; break;
    case 0x0C: entry->m_uiIconGlyphId = 0xE06C; break;
    case 0x0D: entry->m_uiIconGlyphId = 0xE0B7; break;
    case 0x1A: entry->m_uiIconGlyphId = 0xE0B8; break;
    case 0x1B: entry->m_uiIconGlyphId = 0xE0A3; break;
    case 0x27: entry->m_uiIconGlyphId = 0xE088; break;
    case 0x28: entry->m_uiIconGlyphId = 0xE039; break;
    case 0x2B: entry->m_uiIconGlyphId = 0xE073; break;
    case 0x35: entry->m_uiIconGlyphId = 0xE024; break;
    }
}

// FUNCTION: DRIVER 0x005012F0 SIZE 0xDE
void InputControlSetManager::RemapKeyGlyph_Lang7(InputKeyNameEntry *entry) {
    switch (entry->m_inputCode) {
    case 0x29: entry->m_uiIconGlyphId = 0xE092; break;
    case 0x0C: entry->m_uiIconGlyphId = 0xE088; break;
    case 0x0D: entry->m_uiIconGlyphId = 0xE0A4; break;
    case 0x1A: entry->m_uiIconGlyphId = 0xE0BF; break;
    case 0x1B: entry->m_uiIconGlyphId = 0xE0B7; break;
    case 0x27: entry->m_uiIconGlyphId = 0xE07A; break;
    case 0x28: entry->m_uiIconGlyphId = 0xE07B; break;
    case 0x2B: entry->m_uiIconGlyphId = 0xE039; break;
    case 0x35: entry->m_uiIconGlyphId = 0xE024; break;
    }
}

// FUNCTION: DRIVER 0x005013D0 SIZE 0xDE
void InputControlSetManager::RemapKeyGlyph_Lang10(InputKeyNameEntry *entry) {
    switch (entry->m_inputCode) {
    case 0x29: entry->m_uiIconGlyphId = 0xE095; break;
    case 0x0C: entry->m_uiIconGlyphId = 0xE088; break;
    case 0x0D: entry->m_uiIconGlyphId = 0xE06B; break;
    case 0x1A: entry->m_uiIconGlyphId = 0xE0BF; break;
    case 0x1B: entry->m_uiIconGlyphId = 0xE0DF; break;
    case 0x27: entry->m_uiIconGlyphId = 0xE053; break;
    case 0x28: entry->m_uiIconGlyphId = 0xE07B; break;
    case 0x2B: entry->m_uiIconGlyphId = 0xE039; break;
    case 0x35: entry->m_uiIconGlyphId = 0xE024; break;
    }
}

// FUNCTION: DRIVER 0x005014B0 SIZE 0xDE
void InputControlSetManager::RemapKeyGlyph_Lang9(InputKeyNameEntry *entry) {
    switch (entry->m_inputCode) {
    case 0x29: entry->m_uiIconGlyphId = 0xE095; break;
    case 0x0C: entry->m_uiIconGlyphId = 0xE088; break;
    case 0x0D: entry->m_uiIconGlyphId = 0xE039; break;
    case 0x1A: entry->m_uiIconGlyphId = 0xE0BF; break;
    case 0x1B: entry->m_uiIconGlyphId = 0xE0DF; break;
    case 0x27: entry->m_uiIconGlyphId = 0xE0A6; break;
    case 0x28: entry->m_uiIconGlyphId = 0xE0A7; break;
    case 0x2B: entry->m_uiIconGlyphId = 0xE0A4; break;
    case 0x35: entry->m_uiIconGlyphId = 0xE024; break;
    }
}

// FUNCTION: DRIVER 0x00501590 SIZE 0xCE
void InputControlSetManager::RemapKeyGlyph_Lang11(InputKeyNameEntry *entry) {
    switch (entry->m_inputCode) {
    case 0x29: entry->m_uiIconGlyphId = 0xE0A4; break;
    case 0x0C: entry->m_uiIconGlyphId = 0xE088; break;
    case 0x0D: entry->m_uiIconGlyphId = 0xE0A4; break;
    case 0x1A: entry->m_uiIconGlyphId = 0xE0BD; break;
    case 0x1B: entry->m_uiIconGlyphId = 0xE0BA; break;
    case 0x27: entry->m_uiIconGlyphId = 0xE0BB; break;
    case 0x28: entry->m_uiIconGlyphId = 0xE0BC; break;
    case 0x2B: entry->m_uiIconGlyphId = 0xE083; break;
    case 0x35: entry->m_uiIconGlyphId = 0xE024; break;
    }
}

// FUNCTION: DRIVER 0x00501660 SIZE 0xCE
void InputControlSetManager::RemapKeyGlyph_Lang12(InputKeyNameEntry *entry) {
    switch (entry->m_inputCode) {
    case 0x0C: entry->m_uiIconGlyphId = 0xE025; break;
    case 0x0D: entry->m_uiIconGlyphId = 0xE0A4; break;
    case 0x1A: entry->m_uiIconGlyphId = 0xE085; break;
    case 0x1B: entry->m_uiIconGlyphId = 0xE0A2; break;
    case 0x27: entry->m_uiIconGlyphId = 0xE0BE; break;
    case 0x28: entry->m_uiIconGlyphId = 0xE095; break;
    case 0x2B: entry->m_uiIconGlyphId = 0xE0B8; break;
    case 0x35: entry->m_uiIconGlyphId = 0xE024; break;
    }
}

// FUNCTION: DRIVER 0x005018B0
void *InputControlSetManager::GetCompiledActionTable(int32_t playerIdx, int32_t groupIdx, int32_t *outFirstActionId) const {
    *outFirstActionId = m_compiledPlayerMaps[playerIdx].m_groups[groupIdx].m_firstActionId;
    return m_compiledPlayerMaps[playerIdx].m_groups[groupIdx].m_table;
}

// FUNCTION: DRIVER 0x005018F0
bool InputControlSetManager::IsActionBoundToAxis(int32_t playerIdx, int32_t actionId) const {
    for (int32_t group = 0; group < 4; ++group) {
        int32_t firstActionId = m_compiledPlayerMaps[playerIdx].m_groups[group].m_firstActionId;
        if (actionId >= firstActionId &&
            actionId <= m_compiledPlayerMaps[playerIdx].m_groups[group].m_endActionId) {
            return m_compiledPlayerMaps[playerIdx].m_groups[group].m_table
                       ->m_entries[actionId - firstActionId]
                       .m_slots[0].m_isButton == 0;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00501950
void InputControlSetManager::SetButtonBinding(int32_t deviceType, int32_t groupIdx, int32_t actionId, uint16_t code, bool isPrimary) {
    ControlSetRawEntry &entry =
        m_rawControlSets[deviceType].m_groups[groupIdx].m_table
            ->m_entries[actionId - m_rawControlSets[deviceType].m_groups[groupIdx].m_firstActionId];
    if (isPrimary) {
        entry.m_slots[0].m_isButton = 1;
        entry.m_slots[0].m_code = code;
        entry.m_slots[0].m_inverted = 0;
    } else {
        entry.m_slots[1].m_isButton = 1;
        entry.m_slots[1].m_code = code;
        entry.m_slots[1].m_inverted = 0;
    }
}

// FUNCTION: DRIVER 0x005019A0
void InputControlSetManager::ClearBindingsForCode(int32_t deviceType, int32_t groupIdx, uint32_t code) {
    for (int32_t actionId = m_rawControlSets[deviceType].m_groups[groupIdx].m_firstActionId;
         actionId < m_rawControlSets[deviceType].m_groups[groupIdx].m_endActionId;
         ++actionId) {
        ControlSetRawEntry &entry =
            m_rawControlSets[deviceType].m_groups[groupIdx].m_table
                ->m_entries[actionId - m_rawControlSets[deviceType].m_groups[groupIdx].m_firstActionId];
        if (entry.m_slots[0].m_code == code) {
            entry.m_slots[0].m_code = 0x8000;
        }
        if (entry.m_slots[1].m_code == code) {
            entry.m_slots[1].m_code = 0x8000;
        }
    }
}

// FUNCTION: DRIVER 0x00501A00
uint32_t InputControlSetManager::GetActionBindingCode(int32_t deviceType, int32_t groupIdx, int32_t actionId, bool isPrimary) const {
    const ControlSetRawEntry &entry =
        m_rawControlSets[deviceType].m_groups[groupIdx].m_table
            ->m_entries[actionId - m_rawControlSets[deviceType].m_groups[groupIdx].m_firstActionId];
    if (isPrimary) {
        return entry.m_slots[0].m_code;
    }
    return entry.m_slots[1].m_code;
}

// FUNCTION: DRIVER 0x00501BB0
ActionBindingSlot *InputControlSetManager::GetActionBindingSlotPtr(int32_t deviceType, int32_t groupIdx, int32_t actionId, bool isPrimary) const {
    ControlSetRawEntry &entry =
        m_rawControlSets[deviceType].m_groups[groupIdx].m_table
            ->m_entries[actionId - m_rawControlSets[deviceType].m_groups[groupIdx].m_firstActionId];
    if (isPrimary) {
        return &entry.m_slots[0];
    }
    return &entry.m_slots[1];
}

// FUNCTION: DRIVER 0x00501BF0
ControlSetRawEntry *InputControlSetManager::FindActionByName(int32_t deviceType, int32_t groupIdx, const char *actionName) const {
    for (int32_t actionId = m_rawControlSets[deviceType].m_groups[groupIdx].m_firstActionId;
         actionId < m_rawControlSets[deviceType].m_groups[groupIdx].m_endActionId;
         ++actionId) {
        if (_stricmp(g_InputActionNameTable[actionId], actionName) == 0) {
            return &m_rawControlSets[deviceType].m_groups[groupIdx].m_table
                        ->m_entries[actionId - m_rawControlSets[deviceType].m_groups[groupIdx].m_firstActionId];
        }
    }
    return NULL;
}

// FUNCTION: DRIVER 0x00501D80 SIZE 0xD4
uint16_t InputControlSetManager::LookupAxisCodeByName(const char *axisName) const {
    for (uint16_t i = 0; i < 1; ++i) {
        if (_stricmp(g_InputAxisPlaceholderNames[i], axisName) == 0) {
            return i;
        }
    }
    for (uint16_t i = 0; i < 4; ++i) {
        if (_stricmp(g_XInputAxisKeyTable[i].m_tokenName, axisName) == 0) {
            return g_XInputAxisKeyTable[i].m_inputCode;
        }
    }
    for (uint16_t i = 0; i < 8; ++i) {
        if (_stricmp(g_DirectInputAxisKeyTable[i].m_tokenName, axisName) == 0) {
            return g_DirectInputAxisKeyTable[i].m_inputCode;
        }
    }
    for (uint16_t i = 0; i < 3; ++i) {
        if (_stricmp(g_MouseAxisKeyTable[i].m_tokenName, axisName) == 0) {
            return g_MouseAxisKeyTable[i].m_inputCode;
        }
    }
    return 0xFFFF;
}

// FUNCTION: DRIVER 0x00501E60
const char *InputControlSetManager::FindButtonNameByCode(uint16_t code) const {
    const char *result = NULL;
    for (uint16_t i = 0; result == NULL && i < 16; ++i) {
        if (g_XInputButtonKeyTable[i].m_inputCode == code) {
            result = g_XInputButtonKeyTable[i].m_tokenName;
        }
    }
    for (uint16_t i = 0; result == NULL && i < 48; ++i) {
        if (g_DirectInputButtonKeyTable[i].m_inputCode == code) {
            result = g_DirectInputButtonKeyTable[i].m_tokenName;
        }
    }
    for (uint16_t i = 0; i < 8; ++i) {
        if (g_MouseButtonKeyTable[i].m_inputCode == code) {
            result = g_MouseButtonKeyTable[i].m_tokenName;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00501EF0 SIZE 0xB8
uint16_t InputControlSetManager::FindButtonIconByCode(uint16_t code) const {
    uint16_t result = 0;
    for (uint16_t i = 0; result == 0 && i < 16; ++i) {
        if (g_XInputButtonKeyTable[i].m_inputCode == code) {
            result = g_XInputButtonKeyTable[i].m_uiIconGlyphId;
        }
    }
    for (uint16_t i = 0; result == 0 && i < 48; ++i) {
        if (g_DirectInputButtonKeyTable[i].m_inputCode == code) {
            result = g_DirectInputButtonKeyTable[i].m_uiIconGlyphId;
        }
    }
    for (uint16_t i = 0; result == 0 && i < 143; ++i) {
        if (m_localizedKeyTable[i].m_inputCode == code) {
            result = m_localizedKeyTable[i].m_uiIconGlyphId;
        }
    }
    for (uint16_t i = 0; i < 8; ++i) {
        if (g_MouseButtonKeyTable[i].m_inputCode == code) {
            result = g_MouseButtonKeyTable[i].m_uiIconGlyphId;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00501FB0
const char *InputControlSetManager::FindAxisNameByCode(uint16_t code) const {
    const char *result = NULL;
    for (uint16_t i = 0; result == NULL && i < 4; ++i) {
        if (g_XInputAxisKeyTable[i].m_inputCode == code) {
            result = g_XInputAxisKeyTable[i].m_tokenName;
        }
    }
    for (uint16_t i = 0; result == NULL && i < 8; ++i) {
        if (g_DirectInputAxisKeyTable[i].m_inputCode == code) {
            result = g_DirectInputAxisKeyTable[i].m_tokenName;
        }
    }
    for (uint16_t i = 0; result == NULL && i < 3; ++i) {
        if (g_MouseAxisKeyTable[i].m_inputCode == code) {
            result = g_MouseAxisKeyTable[i].m_tokenName;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00502050
uint16_t InputControlSetManager::FindAxisIconByCode(uint16_t code) const {
    uint16_t result = 0;
    for (uint16_t i = 0; result == 0 && i < 4; ++i) {
        if (g_XInputAxisKeyTable[i].m_inputCode == code) {
            result = g_XInputAxisKeyTable[i].m_uiIconGlyphId;
        }
    }
    for (uint16_t i = 0; result == 0 && i < 8; ++i) {
        if (g_DirectInputAxisKeyTable[i].m_inputCode == code) {
            result = g_DirectInputAxisKeyTable[i].m_uiIconGlyphId;
        }
    }
    for (uint16_t i = 0; result == 0 && i < 3; ++i) {
        if (g_MouseAxisKeyTable[i].m_inputCode == code) {
            result = g_MouseAxisKeyTable[i].m_uiIconGlyphId;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x005020F0
const char *InputControlSetManager::GetActionBindingName(int32_t deviceType, int32_t groupIdx, int32_t actionId, bool isPrimary) const {
    const ControlSetRawEntry &entry =
        m_rawControlSets[deviceType].m_groups[groupIdx].m_table
            ->m_entries[actionId - m_rawControlSets[deviceType].m_groups[groupIdx].m_firstActionId];
    const ActionBindingSlot &slot = entry.m_slotWords[isPrimary ? 1 : 2];
    if (deviceType > 0) {
        const char *axisName = g_InputControlSetManagerA.FindAxisNameByCode(slot.m_code);
        if (axisName != NULL) {
            return axisName;
        }
    }
    return g_InputControlSetManagerA.FindButtonNameByCode(slot.m_code);
}

// TODO(match): DRIVER 0x00502150 (currently fz=62.2% in spike)

// FUNCTION: DRIVER 0x00502420
void InputControlSetManager::RegisterActionRange(int32_t deviceType, int32_t groupIdx, uint8_t *table, int32_t firstActionId, int32_t endActionId) {
    m_rawControlSets[deviceType].m_groups[groupIdx].m_table = reinterpret_cast<ControlSetRawTable *>(table);
    m_rawControlSets[deviceType].m_groups[groupIdx].m_firstActionId = firstActionId;
    m_rawControlSets[deviceType].m_groups[groupIdx].m_endActionId = endActionId;

    const int32_t count = endActionId - firstActionId;
    memcpy(&table[offsetof(ControlSetRawTable, m_count)], &count, sizeof(count));
    table += offsetof(ControlSetRawTable, m_entries);

    // Leave the header padding and both inversion flags untouched.
    const uint16_t unbound = 0x8000;
    for (int32_t i = firstActionId; i < endActionId; ++i) {
        table[offsetof(ControlSetRawEntry, m_isAxis)] = 0;
        table[offsetof(ControlSetRawEntry, m_slotCount)] = 2;
        table += offsetof(ControlSetRawEntry, m_slots);
        table[offsetof(ActionBindingSlot, m_isButton)] = 1;
        memcpy(&table[offsetof(ActionBindingSlot, m_code)], &unbound, sizeof(unbound));
        table += sizeof(ActionBindingSlot);
        table[offsetof(ActionBindingSlot, m_isButton)] = 1;
        memcpy(&table[offsetof(ActionBindingSlot, m_code)], &unbound, sizeof(unbound));
        table += sizeof(ActionBindingSlot);
    }
    m_rawControlSets[deviceType].m_groups[groupIdx].m_tableByteSize =
        table - reinterpret_cast<uint8_t *>(m_rawControlSets[deviceType].m_groups[groupIdx].m_table);
}

// FUNCTION: DRIVER 0x00502830
void InputControlSetManager::SetAxisBinding(int32_t deviceType, int32_t groupIdx, int32_t actionId, uint16_t code, bool inverted, uint16_t slotIdx) {
    const int32_t index = actionId - m_rawControlSets[deviceType].m_groups[groupIdx].m_firstActionId;
    uint8_t *table = reinterpret_cast<uint8_t *>(m_rawControlSets[deviceType].m_groups[groupIdx].m_table);
    // The backing buffer holds a variable number of entries after the count.
    uint8_t *cursor = table + offsetof(ControlSetRawTable, m_entries) + index * sizeof(ControlSetRawEntry);
    cursor[offsetof(ControlSetRawEntry, m_isAxis)] = 1;
    cursor[offsetof(ControlSetRawEntry, m_slotCount)] = 2;
    cursor += offsetof(ControlSetRawEntry, m_slots);
    if (slotIdx > 0) {
        cursor += sizeof(ActionBindingSlot);
    }

    uint8_t &isButton = cursor[offsetof(ActionBindingSlot, m_isButton)];
    isButton = 0;
    memcpy(&cursor[offsetof(ActionBindingSlot, m_code)], &code, sizeof(code));
    cursor[offsetof(ActionBindingSlot, m_inverted)] = inverted ? 1 : 0;
}

// FUNCTION: DRIVER 0x00502880
void InputControlSetManager::LoadDefaultControlSetFile(int32_t deviceType) {
    char path[64] = { 0 };
    Game_Snprintf(path, sizeof(path), "Media\\defaultInputControlSet%d.txt", deviceType + 1);
    LoadControlSetTextFile(deviceType, path);
}

// FUNCTION: DRIVER 0x005028D0 SIZE 0x134
InputKeyNameEntry InputControlSetManager::LocalizeKeyEntry(const InputKeyNameEntry &entry) {
    if (g_EngineSingleton == NULL) {
        g_EngineSingleton = Engine::GetSingleton();
    }
    IPlatformHost *platformHost = g_EngineSingleton->m_platformHost;
    if (platformHost == NULL) {
        return entry;
    }
    InputKeyNameEntry localized = entry;
    switch (platformHost->GetLanguageId()) {
    case 1:
        RemapKeyGlyph_French(&localized);
        break;
    case 4:
        RemapKeyGlyph_Spanish(&localized);
        break;
    case 2:
        RemapKeyGlyph_German(&localized);
        break;
    case 3:
        RemapKeyGlyph_Italian(&localized);
        break;
    case 6:
        RemapKeyGlyph_Lang6(&localized);
        break;
    case 7:
        RemapKeyGlyph_Lang7(&localized);
        break;
    case 10:
        RemapKeyGlyph_Lang10(&localized);
        break;
    case 9:
        RemapKeyGlyph_Lang9(&localized);
        break;
    case 11:
        RemapKeyGlyph_Lang11(&localized);
        break;
    case 12:
        RemapKeyGlyph_Lang12(&localized);
        break;
    }
    return localized;
}

// FUNCTION: DRIVER 0x00502A10
void InputControlSetManager::RebuildLocalizedKeyTable() {
    for (int32_t i = 0; i < 143; ++i) {
        m_localizedKeyTable[i] = LocalizeKeyEntry(g_DefaultKeyboardKeyTable[i]);
    }
}

// FUNCTION: DRIVER 0x00502A60
InputControlSetManager::InputControlSetManager() {
    m_serializedBlobBuf = NULL;
    m_serializedBlobSize = 0;
    m_localizedKeyTable = new InputKeyNameEntry[143];
    RebuildLocalizedKeyTable();
}

// FUNCTION: DRIVER 0x00503420
bool InputControlSetManager::LoadActionsCtrlFile(const char *filename) {
    FILE *file = fopen(filename, "r+b");
    if (file == NULL) {
        return false;
    }
    fseek(file, 0, SEEK_END);
    uint32_t size = ftell(file);
    fseek(file, 0, SEEK_SET);
    if (m_serializedBlobSize < size) {
        if (m_serializedBlobBuf != NULL) {
            free(m_serializedBlobBuf);
            m_serializedBlobBuf = NULL;
        }
        m_serializedBlobBuf = malloc(size);
    }
    m_serializedBlobSize = size;
    fread(m_serializedBlobBuf, 1, size, file);
    fclose(file);
    DeserializeFromBuffer();
    return true;
}

// FUNCTION: DRIVER 0x005034B0
uint32_t InputControlSetManager::SerializeAndGetSize() {
    SerializeToBuffer();
    return m_serializedBlobSize;
}

// FUNCTION: DRIVER 0x005034C0
bool InputControlSetManager::SaveActionsCtrlFile(const char *filename) {
    FILE *file = fopen(filename, "w+b");
    if (file == NULL) {
        return false;
    }
    SerializeToBuffer();
    fwrite(m_serializedBlobBuf, 1, m_serializedBlobSize, file);
    fclose(file);
    return true;
}
