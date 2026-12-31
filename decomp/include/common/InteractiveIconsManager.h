#ifndef DSF_COMMON_INTERACTIVE_ICONS_MANAGER_H
#define DSF_COMMON_INTERACTIVE_ICONS_MANAGER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct InteractiveIconEntry {
    uint32_t m_iconId;         // +0x00
    int32_t  m_cellIndex;      // +0x04
    float    m_worldPos[3];    // +0x08..+0x13
    float    m_worldPosW;      // +0x14
    float    m_activationDist; // +0x18
    int32_t  m_iconType;       // +0x1C
};

struct ActiveInteractiveIcon {
    InteractiveIconEntry m_entry;                // +0x00..+0x1F
    uint8_t              m_flags[4];             // +0x20..+0x23
    float                m_activeProximities[3]; // +0x24..+0x2F
    int32_t              m_activeProximityCount; // +0x30
};

class InteractiveIconsManager {
public:
    InteractiveIconEntry  m_sortedIcons[310];       // +0x0000..+0x26BF
    int32_t               m_totalIconCount;         // +0x26C0
    ActiveInteractiveIcon m_activeBuffer[50];       // +0x26C4..+0x30EB
    int32_t               m_activeBufferCount;      // +0x30EC
    float                 m_gridCellSizes[4];       // +0x30F0..+0x30FF
    float                 m_gridWorldBounds[4];     // +0x3100..+0x310F
    uint32_t              m_pad_3110;               // +0x3110
    int32_t               m_queryRadiusCellsXZ[2];  // +0x3114..+0x311B
    bool8_t               m_enabled;                // +0x311C
    bool8_t               m_isInZapMode;            // +0x311D
    uint8_t               m_pad_311E[2];            // +0x311E..+0x311F
    int32_t               m_lastPlayerCellIndex;    // +0x3120
    float                 m_drawDistance;           // +0x3124
    float                 m_maxQueryDistance;       // +0x3128
    uint8_t               m_pad_312C[0x10C];        // +0x312C..+0x3237

    ~InteractiveIconsManager();
    void SetEnabled(bool8_t enabled);
    void SetZapMode(bool8_t enabled);
    int32_t GatherNeighborCells(int32_t centerCell, int32_t *outCells) const;
};

DSF_LAYOUT_ASSERT(sizeof(InteractiveIconEntry) == 0x20, InteractiveIconEntry_size);
DSF_LAYOUT_ASSERT(offsetof(InteractiveIconEntry, m_iconId) == 0x00, InteractiveIconEntry_iconId);
DSF_LAYOUT_ASSERT(offsetof(InteractiveIconEntry, m_cellIndex) == 0x04, InteractiveIconEntry_cellIndex);
DSF_LAYOUT_ASSERT(offsetof(InteractiveIconEntry, m_activationDist) == 0x18, InteractiveIconEntry_activationDist);
DSF_LAYOUT_ASSERT(offsetof(InteractiveIconEntry, m_iconType) == 0x1C, InteractiveIconEntry_iconType);
DSF_LAYOUT_ASSERT(sizeof(ActiveInteractiveIcon) == 0x34, ActiveInteractiveIcon_size);
DSF_LAYOUT_ASSERT(offsetof(ActiveInteractiveIcon, m_entry) == 0x00, ActiveInteractiveIcon_entry);
DSF_LAYOUT_ASSERT(offsetof(ActiveInteractiveIcon, m_activeProximities) == 0x24, ActiveInteractiveIcon_prox);
DSF_LAYOUT_ASSERT(offsetof(ActiveInteractiveIcon, m_activeProximityCount) == 0x30, ActiveInteractiveIcon_proxCount);
DSF_LAYOUT_ASSERT(offsetof(InteractiveIconsManager, m_isInZapMode) == 0x311D, iim_zap_mode);
DSF_LAYOUT_ASSERT(sizeof(InteractiveIconsManager) == 0x3238, InteractiveIconsManager_size);
DSF_LAYOUT_ASSERT(offsetof(InteractiveIconsManager, m_totalIconCount) == 0x26C0, iim_total);
DSF_LAYOUT_ASSERT(offsetof(InteractiveIconsManager, m_activeBufferCount) == 0x30EC, iim_active);
DSF_LAYOUT_ASSERT(offsetof(InteractiveIconsManager, m_queryRadiusCellsXZ) == 0x3114, iim_radXZ);

#endif // DSF_COMMON_INTERACTIVE_ICONS_MANAGER_H
