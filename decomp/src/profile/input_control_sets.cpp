#include "profile/ControlRemapper.h"
#include "profile/InputControlSets.h"
#include <stddef.h>

// VC9 otherwise emits scalar calls for the localized key array.
// Both array operators have distinct CRT entries that forward to scalar ones.
__declspec(noinline) inline void * __cdecl operator new[](size_t size) {
    return ::operator new(size);
}

__declspec(noinline) inline void __cdecl operator delete[](void *ptr) {
    ::operator delete(ptr);
}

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
    if (g_Engine == NULL) {
        g_Engine = Engine_GetSingleton();
    }
    IPlatformHost *platformHost = g_Engine->m_platformHost;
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

// FUNCTION: DRIVER 0x00862A00
bool8_t ControlRemapper::IsListening() const {
    return slot_flag_listening_completed[1];
}

// FUNCTION: DRIVER 0x00862A10
bool8_t ControlRemapper::IsRemapCompleted() const {
    return slot_flag_listening_completed[2];
}

// FUNCTION: DRIVER 0x00862A20
void ControlRemapper::ClearRemapCompleted() {
    slot_flag_listening_completed[2] = 0;
}

// FUNCTION: DRIVER 0x00862A30
void ControlRemapper::MarkRemapCompleted() {
    slot_flag_listening_completed[2] = 1;
}

// FUNCTION: DRIVER 0x00863160
void __cdecl InputControlDesc_Skip(const uint8_t **cursor) {
    if ((*cursor)[0]) {
        *cursor += 28;
    } else {
        uint32_t count = (*cursor)[1];
        *cursor += 4;
        if (count)
            *cursor += count * 4;
    }
}

const char *g_InputActionNameTable[168] = { // 0x00F049A0
    "Camera_LookLeftRight",
    "Camera_LookUpDown",
    "Camera_FlyLeftRight",
    "Camera_FlyForwardBack",
    "Frontend_Begin",
    "PauseButton",
    "Menu_Up",
    "Menu_Down",
    "Menu_Left",
    "Menu_Right",
    "Menu_Select",
    "Menu_SelectExt",
    "Menu_Cancel",
    "Menu_ExtraFirst",
    "Menu_ExtraSecond",
    "Menu_Shoulder_L1",
    "Menu_Shoulder_R1",
    "Menu_Left_Thumb",
    "Menu_Right_Thumb",
    "Menu_Start",
    "Menu_Back",
    "Menu_Shoulder_L2",
    "Menu_Shoulder_R2",
    "Menu_Stick_Up",
    "Menu_Stick_Down",
    "Menu_Stick_Left",
    "Menu_Stick_Right",
    "Scroll_Stick_Up",
    "Scroll_Stick_Down",
    "Scroll_Stick_Left",
    "Scroll_Stick_Right",
    "Movie_Skip",
    "Player_List",
    "Dare_Accept",
    "Dare_Cancel",
    "MissionComplete_Continue",
    "MissionComplete_Retry",
    "MissionComplete_Analog_Up",
    "MissionComplete_Analog_Down",
    "MissionComplete_DPad_Up",
    "MissionComplete_DPad_Down",
    "MissionPreivew_Accept",
    "MissionPreview_Reject",
    "MissionPreview_Skip",
    "Menu_Mouse_Right_Click",
    "Menu_Mouse_Middle_Click",
    "Menu_Mouse_Left_Click",
    "Menu_Mouse_X",
    "Menu_Mouse_Y",
    "Menu_Mouse_Z",
    "Menu_Mouse_WX",
    "Menu_Mouse_WY",
    "Menu_Mouse_WZ",
    "Menu_Mouse_Multi_Touch",
    "Menu_Circular",
    "Menu_TEXT",
    "Menu_TEXT_NEWLINE",
    "Menu_TEXT_DELETE",
    "Menu_TEXT_INSERT",
    "Menu_TEXT_BACKSPACE",
    "Menu_TEXT_NEXT_WORD",
    "Menu_TEXT_PREVIEOUS_WORD",
    "Menu_TEXT_PAGE_UP",
    "Menu_TEXT_PAGE_DOWN",
    "Menu_TEXT_START_LINE",
    "Menu_TEXT_END_LINE",
    "Menu_TEXT_START_TEXT",
    "Menu_TEXT_END_TEXT",
    "Menu_TEXT_COPY",
    "Menu_TEXT_CUT",
    "Menu_TEXT_PASTE",
    "Frontend_End",
    "Simulation_Begin",
    "Vehicle_Steer",
    "Vehicle_Digital_Steer_Left",
    "Vehicle_Digital_Steer_Right",
    "Vehicle_Accelerate",
    "Vehicle_Accelerate_Alt",
    "Vehicle_HandBrake",
    "Vehicle_Reverse",
    "Vehicle_Reverse_Alt",
    "Vehicle_Horn",
    "Vehicle_LeanFB",
    "Vehicle_Detach_Waggle_Horz",
    "Vehicle_Detach_Waggle_Vert",
    "ActionButton",
    "Jukebox_NextTrack",
    "Jukebox_PrevTrack",
    "Jukebox_Pause",
    "Zap_In",
    "Zap_In_Ext",
    "Zap_In_Alt",
    "Zap_Out",
    "Zap_Preview",
    "Zap_Cancel",
    "Zap_Look_LeftRight",
    "Zap_Look_UpDown",
    "Zap_Move_BackForward",
    "Zap_Move_LeftRight",
    "Zap_Move_BackForward_Ext",
    "Zap_Move_LeftRight_Ext",
    "Zap_Up",
    "Zap_Down",
    "Zap_ActiveVehicle_One",
    "Zap_ActiveVehicle_Two",
    "Zap_Attack",
    "Zap_Swap",
    "Car_Swap",
    "Car_Swap1",
    "Car_Swap2",
    "Zap_Slowdown",
    "Zap_Return",
    "Trigger_Ability",
    "Activate_Ram",
    "Activate_Boost",
    "Zoom_Minimap",
    "Focus",
    "DPad_Up",
    "DPad_Down",
    "DPad_Left",
    "DPad_Right",
    "Open_Trunk",
    "HeliCam_Move_LeftRight",
    "HeliCam_Move_BackForward",
    "HeliCam_Scan_Vehicle",
    "Simulation_End",
    "Visuals_Begin",
    "Camera_Change",
    "Camera_LookLeft",
    "Camera_LookRight",
    "Camera_LookUp",
    "Camera_LookDown",
    "Camera_LookRound",
    "Camera_FlyLeft",
    "Camera_FlyRight",
    "Camera_FlyForward",
    "Camera_FlyBack",
    "Camera_Action",
    "Camera_LookBack",
    "Camera_DisableControl",
    "LuaCamera_Move_BackForward",
    "LuaCamera_Move_LeftRight",
    "LuaCamera_Rotate_LeftRight",
    "LuaCamera_Rotate_UpDown",
    "LuaCamera_Move_Up",
    "LuaCamera_Move_Down",
    "Visuals_End",
    "Replay_Begin",
    "Replay_Pause",
    "Replay_DebugFlyCamera",
    "Replay_SkipBack",
    "Replay_SkipForward",
    "Replay_SlowPlayback",
    "Replay_FastPlayback",
    "Replay_Stick_TrimStartLeft",
    "Replay_Stick_TrimStartRight",
    "Replay_Stick_TrimEndLeft",
    "Replay_Stick_TrimEndRight",
    "Replay_TrimStart",
    "Replay_TrimEnd",
    "Replay_FreeCam_ForwardBack",
    "Replay_FreeCam_LeftRight",
    "Replay_FreeCam_Pitch",
    "Replay_FreeCam_Yaw",
    "Replay_FreeCam_Climb",
    "Replay_FreeCam_Sprint",
    "Replay_FreeCam_FOV",
    "Replay_DropCam_LookAt"
};

const char *g_InputAxisPlaceholderNames[1] = { "Need to define these somehow!" };

// Input tokens, device codes and glyphs in native lookup order.
const InputKeyNameEntry g_DefaultKeyboardKeyTable[143] = {
    { "ESCAPE", 0x0001, 0xE06F },
    { "F1", 0x003B, 0xE026 },
    { "F2", 0x003C, 0xE027 },
    { "F3", 0x003D, 0xE028 },
    { "F4", 0x003E, 0xE029 },
    { "F5", 0x003F, 0xE02A },
    { "F6", 0x0040, 0xE02B },
    { "F7", 0x0041, 0xE02C },
    { "F8", 0x0042, 0xE02D },
    { "F9", 0x0043, 0xE02E },
    { "F10", 0x0044, 0xE02F },
    { "F11", 0x0057, 0xE030 },
    { "F12", 0x0058, 0xE031 },
    { "F13", 0x0064, 0xE032 },
    { "F14", 0x0065, 0xE033 },
    { "F15", 0x0066, 0xE034 },
    { "0", 0x000B, 0xE023 },
    { "1", 0x0002, 0xE01A },
    { "2", 0x0003, 0xE01B },
    { "3", 0x0004, 0xE01C },
    { "4", 0x0005, 0xE01D },
    { "5", 0x0006, 0xE01E },
    { "6", 0x0007, 0xE01F },
    { "7", 0x0008, 0xE020 },
    { "8", 0x0009, 0xE021 },
    { "9", 0x000A, 0xE022 },
    { "A", 0x001E, 0xE000 },
    { "B", 0x0030, 0xE001 },
    { "C", 0x002E, 0xE002 },
    { "D", 0x0020, 0xE003 },
    { "E", 0x0012, 0xE004 },
    { "F", 0x0021, 0xE005 },
    { "G", 0x0022, 0xE006 },
    { "H", 0x0023, 0xE007 },
    { "I", 0x0017, 0xE008 },
    { "J", 0x0024, 0xE009 },
    { "K", 0x0025, 0xE00A },
    { "L", 0x0026, 0xE00B },
    { "M", 0x0032, 0xE00C },
    { "N", 0x0031, 0xE00D },
    { "O", 0x0018, 0xE00E },
    { "P", 0x0019, 0xE00F },
    { "Q", 0x0010, 0xE010 },
    { "R", 0x0013, 0xE011 },
    { "S", 0x001F, 0xE012 },
    { "T", 0x0014, 0xE013 },
    { "U", 0x0016, 0xE014 },
    { "V", 0x002F, 0xE015 },
    { "W", 0x0011, 0xE016 },
    { "X", 0x002D, 0xE017 },
    { "Y", 0x0015, 0xE018 },
    { "Z", 0x002C, 0xE019 },
    { "SYSRQ", 0x00B7, 0x0000 },
    { "SCROLLLOCK", 0x0046, 0xE03D },
    { "PAUSE", 0x00C5, 0xE04E },
    { "MINUS", 0x000C, 0xE024 },
    { "EQUALS", 0x000D, 0xE025 },
    { "BACKSPACE", 0x000E, 0xE04D },
    { "TAB", 0x000F, 0xE070 },
    { "LBRACKET", 0x001A, 0xE067 },
    { "RBRACKET", 0x001B, 0xE068 },
    { "RETURN", 0x001C, 0xE064 },
    { "CAPSLOCK", 0x003A, 0xE03E },
    { "SEMICOLON", 0x0027, 0xE069 },
    { "APOSTROPHE", 0x0028, 0xE06A },
    { "GRAVE", 0x0029, 0xE08A },
    { "LSHIFT", 0x002A, 0xE042 },
    { "BACKSLASH", 0x002B, 0xE06C },
    { "COMMA", 0x0033, 0xE06D },
    { "PERIOD", 0x0034, 0xE06E },
    { "SLASH", 0x0035, 0xE06B },
    { "RSHIFT", 0x0036, 0xE043 },
    { "LCONTROL", 0x001D, 0xE044 },
    { "RCONTROL", 0x009D, 0xE045 },
    { "LWIN", 0x00DB, 0xE03A },
    { "RWIN", 0x00DC, 0xE03A },
    { "LALT", 0x0038, 0xE040 },
    { "RALT", 0x00B8, 0xE041 },
    { "SPACE", 0x0039, 0xE046 },
    { "APPS", 0x00DD, 0xE03B },
    { "INSERT", 0x00D2, 0xE047 },
    { "DELETE", 0x00D3, 0xE048 },
    { "HOME", 0x00C7, 0xE04B },
    { "END", 0x00CF, 0xE04C },
    { "PGUP", 0x00C9, 0xE049 },
    { "PGDN", 0x00D1, 0xE04A },
    { "UP", 0x00C8, 0xE060 },
    { "DOWN", 0x00D0, 0xE061 },
    { "LEFT", 0x00CB, 0xE062 },
    { "RIGHT", 0x00CD, 0xE063 },
    { "NUMPAD0", 0x0052, 0xE059 },
    { "NUMPAD1", 0x004F, 0xE050 },
    { "NUMPAD2", 0x0050, 0xE051 },
    { "NUMPAD3", 0x0051, 0xE052 },
    { "NUMPAD4", 0x004B, 0xE053 },
    { "NUMPAD5", 0x004C, 0xE054 },
    { "NUMPAD6", 0x004D, 0xE055 },
    { "NUMPAD7", 0x0047, 0xE056 },
    { "NUMPAD8", 0x0048, 0xE057 },
    { "NUMPAD9", 0x0049, 0xE058 },
    { "NUMLOCK", 0x0045, 0xE03C },
    { "NUMPADSLASH", 0x00B5, 0xE05B },
    { "NUMPADSTAR", 0x0037, 0xE05C },
    { "NUMPADMINUS", 0x004A, 0xE05D },
    { "NUMPADPLUS", 0x004E, 0xE05E },
    { "NUMPADENTER", 0x009C, 0xE05F },
    { "NUMPADPERIOD", 0x0053, 0xE06E },
    { "NUMPADCOMMA", 0x00B3, 0xE06D },
    { "KANA", 0x0070, 0x0000 },
    { "ABNT_C1", 0x0073, 0x0000 },
    { "CONVERT", 0x0079, 0x0000 },
    { "NOCONVERT", 0x007B, 0x0000 },
    { "YEN", 0x007D, 0x0000 },
    { "ABNT_C2", 0x007E, 0x0000 },
    { "NUMPADEQUALS", 0x008D, 0x0000 },
    { "PREVTRACK", 0x0090, 0x0000 },
    { "AT", 0x0091, 0x0000 },
    { "COLON", 0x0092, 0x0000 },
    { "UNDERLINE", 0x0093, 0x0000 },
    { "KANJI", 0x0094, 0x0000 },
    { "STOP", 0x0095, 0x0000 },
    { "AX", 0x0096, 0x0000 },
    { "UNLABELED", 0x0097, 0x0000 },
    { "NEXTTRACK", 0x0099, 0x0000 },
    { "MUTE", 0x00A0, 0x0000 },
    { "CALCULATOR", 0x00A1, 0x0000 },
    { "PLAYPAUSE", 0x00A2, 0x0000 },
    { "MEDIASTOP", 0x00A4, 0x0000 },
    { "VOLUMEDOWN", 0x00AE, 0x0000 },
    { "VOLUMEUP", 0x00B0, 0x0000 },
    { "WEBHOME", 0x00B2, 0x0000 },
    { "POWER", 0x00DE, 0x0000 },
    { "SLEEP", 0x00DF, 0x0000 },
    { "WAKE", 0x00E3, 0x0000 },
    { "WEBSEARCH", 0x00E5, 0x0000 },
    { "WEBFAVORITES", 0x00E6, 0x0000 },
    { "WEBREFRESH", 0x00E7, 0x0000 },
    { "WEBSTOP", 0x00E8, 0x0000 },
    { "WEBFORWARD", 0x00E9, 0x0000 },
    { "WEBBACK", 0x00EA, 0x0000 },
    { "MYCOMPUTER", 0x00EB, 0x0000 },
    { "MAIL", 0x00EC, 0x0000 },
    { "MEDIASELECT", 0x00ED, 0x0000 },
};

const InputKeyNameEntry g_MouseButtonKeyTable[8] = {
    { "MOUSE_1", 0x2000, 0x012C },
    { "MOUSE_2", 0x2001, 0x012D },
    { "MOUSE_3", 0x2002, 0x012E },
    { "MOUSE_4", 0x2003, 0x012F },
    { "MOUSE_5", 0x2004, 0x0130 },
    { "MOUSE_6", 0x2005, 0x0131 },
    { "MOUSE_7", 0x2006, 0x0132 },
    { "MOUSE_8", 0x2007, 0x0133 },
};

const InputKeyNameEntry g_XInputButtonKeyTable[16] = {
    { "XI_A", 0x400A, 0x0253 },
    { "XI_B", 0x400B, 0x0252 },
    { "XI_X", 0x400C, 0x0250 },
    { "XI_Y", 0x400D, 0x0251 },
    { "XI_START", 0x4004, 0x0258 },
    { "XI_BACK", 0x4005, 0x0259 },
    { "XI_LEFT_SHOULDER", 0x4008, 0x0254 },
    { "XI_RIGHT_SHOULDER", 0x4009, 0x0255 },
    { "XI_LEFT_THUMB", 0x4006, 0x025A },
    { "XI_RIGHT_THUMB", 0x4007, 0x025B },
    { "XI_DPAD_UP", 0x4000, 0x025D },
    { "XI_DPAD_DOWN", 0x4001, 0x025E },
    { "XI_DPAD_LEFT", 0x4002, 0x028E },
    { "XI_DPAD_RIGHT", 0x4003, 0x028F },
    { "XI_LEFT_TRIGGER", 0x400E, 0x0256 },
    { "XI_RIGHT_TRIGGER", 0x400F, 0x0257 },
};

const InputKeyNameEntry g_DirectInputButtonKeyTable[48] = {
    { "DI_01", 0x1000, 0x01A0 },
    { "DI_02", 0x1001, 0x01A1 },
    { "DI_03", 0x1002, 0x01A2 },
    { "DI_04", 0x1003, 0x01A3 },
    { "DI_05", 0x1004, 0x01A4 },
    { "DI_06", 0x1005, 0x01A5 },
    { "DI_07", 0x1006, 0x01A6 },
    { "DI_08", 0x1007, 0x01A7 },
    { "DI_09", 0x1008, 0x01A8 },
    { "DI_10", 0x1009, 0x01A9 },
    { "DI_11", 0x100A, 0x01AA },
    { "DI_12", 0x100B, 0x01AB },
    { "DI_13", 0x100C, 0x01AC },
    { "DI_14", 0x100D, 0x01AD },
    { "DI_15", 0x100E, 0x01AE },
    { "DI_16", 0x100F, 0x01AF },
    { "DI_17", 0x1010, 0x01B0 },
    { "DI_18", 0x1011, 0x01B1 },
    { "DI_19", 0x1012, 0x01B2 },
    { "DI_20", 0x1013, 0x01B3 },
    { "DI_21", 0x1014, 0x01B4 },
    { "DI_22", 0x1015, 0x01B5 },
    { "DI_23", 0x1016, 0x01B6 },
    { "DI_24", 0x1017, 0x01B7 },
    { "DI_25", 0x1018, 0x01B8 },
    { "DI_26", 0x1019, 0x01B9 },
    { "DI_27", 0x101A, 0x01BA },
    { "DI_28", 0x101B, 0x01BB },
    { "DI_29", 0x101C, 0x01BC },
    { "DI_30", 0x101D, 0x01BD },
    { "DI_31", 0x101E, 0x01BE },
    { "DI_32", 0x101F, 0x01BF },
    { "DI_POV1_UP", 0x1020, 0x0190 },
    { "DI_POV1_DOWN", 0x1021, 0x0191 },
    { "DI_POV1_LEFT", 0x1022, 0x0192 },
    { "DI_POV1_RIGHT", 0x1023, 0x0193 },
    { "DI_POV2_UP", 0x1024, 0x0194 },
    { "DI_POV2_DOWN", 0x1025, 0x0195 },
    { "DI_POV2_LEFT", 0x1026, 0x0196 },
    { "DI_POV2_RIGHT", 0x1027, 0x0197 },
    { "DI_POV3_UP", 0x1028, 0x0198 },
    { "DI_POV3_DOWN", 0x1029, 0x0199 },
    { "DI_POV3_LEFT", 0x102A, 0x019A },
    { "DI_POV3_RIGHT", 0x102B, 0x019B },
    { "DI_POV4_UP", 0x102C, 0x019C },
    { "DI_POV4_DOWN", 0x102D, 0x019D },
    { "DI_POV4_LEFT", 0x102E, 0x019E },
    { "DI_POV4_RIGHT", 0x102F, 0x019F },
};

const InputKeyNameEntry g_MouseAxisKeyTable[3] = {
    { "MOUSE_X", 0x0008, 0x0134 },
    { "MOUSE_Y", 0x0009, 0x0135 },
    { "MOUSE_Z", 0x000A, 0x0136 },
};

const InputKeyNameEntry g_XInputAxisKeyTable[4] = {
    { "XI_LEFT_HORZ", 0x000B, 0x02C9 },
    { "XI_RIGHT_HORZ", 0x000C, 0x02CE },
    { "XI_LEFT_VERT", 0x000D, 0x02CA },
    { "XI_RIGHT_VERT", 0x000E, 0x02CF },
};

const InputKeyNameEntry g_DirectInputAxisKeyTable[8] = {
    { "DI_X", 0x0000, 0x02CA },
    { "DI_Y", 0x0001, 0x02C9 },
    { "DI_Z", 0x0002, 0x0100 },
    { "DI_RX", 0x0003, 0x02CF },
    { "DI_RY", 0x0004, 0x02CE },
    { "DI_RZ", 0x0005, 0x0103 },
    { "DI_SLIDER1", 0x0006, 0x0104 },
    { "DI_SLIDER2", 0x0007, 0x0105 },
};

uint32_t g_ControlRemapPageRowCounts[2];

// FUNCTION: DRIVER 0x00862790 SIZE 0xB
uint32_t ControlRemapper::GetRowCount() const {
    return g_ControlRemapPageRowCounts[pending_row_and_active_page[1]];
}

// FUNCTION: DRIVER 0x00862780
void ControlRemapper::NoOpDtor() {}
