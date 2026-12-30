#ifndef DSF_UIHUDLEAVES_H
#define DSF_UIHUDLEAVES_H

#include "common/dsf_base.h"
#include "common/Vec4fInit.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>

#pragma intrinsic(strcmp)

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

// =========================================================================
// Shared MmDk & MenuController Base Declarations (matching landed symbols)
// =========================================================================

class MmDkObject;
class MmDkAnimation;
class MmDkCResSprite;
class MmDkMenu;

class MmDkPage {
public:
    const char *m_name; // +0x00
};

DSF_LAYOUT_ASSERT(offsetof(MmDkPage, m_name) == 0x00, MmDkPage_m_name);

class MenuController {
public:
    void     *m_vftable;           // +0x00
    void     *m_binaryDataPtr;     // +0x04
    MmDkMenu *m_mmdkMenu;          // +0x08
    int32_t   m_menuId;            // +0x0C
    void     *m_screenListProvider;// +0x10
    void     *m_callbackTable;     // +0x14
    uint32_t  m_field18;           // +0x18
    bool8_t   m_isLoaded;          // +0x1C
    bool8_t   m_isActive;          // +0x1D
    bool8_t   m_pad1E;             // +0x1E
    bool8_t   m_wantsInputEnabled; // +0x1F
    int32_t   m_screenCount;       // +0x20
    uint16_t  m_buttonStates[2][2];// +0x24
    uint8_t   m_inputBufferIndex;  // +0x2C
    uint8_t   m_inputFlags;        // +0x2D
    uint8_t   _pad_2E[2];          // +0x2E

    // Landed at 0x006CA340 (decomp/src/ui/mmdk_menu_controller.cpp)
    MmDkPage *GetCurrentPage() const;
};

DSF_LAYOUT_ASSERT(sizeof(MenuController) == 0x30, MenuController_size);
DSF_LAYOUT_ASSERT(offsetof(MenuController, m_isActive) == 0x1D, MenuController_m_isActive);
DSF_LAYOUT_ASSERT(offsetof(MenuController, m_pad1E) == 0x1E, MenuController_m_pad1E);

// =========================================================================
// MultiplayerHUD & EventFeed Fixed Queues
// =========================================================================

struct EventFeedEntry {
    int32_t  m_expiryMs;    // +0x00
    uint16_t m_message[64]; // +0x04..+0x83
    uint16_t m_title[64];   // +0x84..+0x103
};

DSF_LAYOUT_ASSERT(sizeof(EventFeedEntry) == 0x104, EventFeedEntry_size);
DSF_LAYOUT_ASSERT(offsetof(EventFeedEntry, m_message) == 0x04, EventFeedEntry_m_message);
DSF_LAYOUT_ASSERT(offsetof(EventFeedEntry, m_title) == 0x84, EventFeedEntry_m_title);

template <int Capacity>
struct FixedEventQueue {
    EventFeedEntry m_entries[Capacity];
    uint32_t       m_count;

    struct Iterator {
        EventFeedEntry *m_ptr;
    };

    Iterator Erase(Iterator pos);
    Iterator Insert(Iterator pos, const EventFeedEntry &val);
};

typedef FixedEventQueue<4>  FixedEventQueue4;
typedef FixedEventQueue<64> FixedEventQueue64;

DSF_LAYOUT_ASSERT(offsetof(FixedEventQueue4, m_count) == 0x410, FixedEventQueue4_m_count);
DSF_LAYOUT_ASSERT(sizeof(FixedEventQueue4) == 0x414, FixedEventQueue4_size);
DSF_LAYOUT_ASSERT(offsetof(FixedEventQueue64, m_count) == 0x4100, FixedEventQueue64_m_count);
DSF_LAYOUT_ASSERT(sizeof(FixedEventQueue64) == 0x4104, FixedEventQueue64_size);

struct MultiplayerMinimapSlot {
    bool8_t         m_rtBound;      // +0x00
    uint8_t         _pad_01[3];     // +0x01..+0x03
    MmDkCResSprite *m_spriteRes;    // +0x04
    uint32_t        m_field08;      // +0x08
    MmDkObject     *m_pageObj;      // +0x0C
    MmDkObject     *m_maskObj;      // +0x10
    float           m_cachedHeight; // +0x14

    __forceinline void Reset() {
        m_rtBound = 0;
        m_spriteRes = 0;
        m_pageObj = 0;
        m_maskObj = 0;
        m_cachedHeight = 0.0f;
        m_field08 = 0;
    }
};

DSF_LAYOUT_ASSERT(sizeof(MultiplayerMinimapSlot) == 0x18, MultiplayerMinimapSlot_size);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerMinimapSlot, m_spriteRes) == 0x04, MultiplayerMinimapSlot_m_spriteRes);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerMinimapSlot, m_field08) == 0x08, MultiplayerMinimapSlot_m_field08);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerMinimapSlot, m_pageObj) == 0x0C, MultiplayerMinimapSlot_m_pageObj);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerMinimapSlot, m_maskObj) == 0x10, MultiplayerMinimapSlot_m_maskObj);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerMinimapSlot, m_cachedHeight) == 0x14, MultiplayerMinimapSlot_m_cachedHeight);

class MultiplayerHUD : public MenuController {
public:
    uint8_t                _pad_030[0x20];                 // +0x0030..+0x004F
    MmDkObject            *m_nameplateContainerObjs[8];    // +0x0050..+0x006F
    MmDkObject            *m_nameplateTextObjs[8];         // +0x0070..+0x008F
    MmDkObject            *m_nameplateSecondaryObjs[8];    // +0x0090..+0x00AF
    uint8_t                _pad_0B0[0x100];                // +0x00B0..+0x01AF
    float                  m_nameplateMinScale;            // +0x01B0
    float                  m_nameplateMaxScale;            // +0x01B4
    uint8_t                _pad_1B8[0x08];                 // +0x01B8..+0x01BF
    float                  m_nameplateOnscreenMaxDist;     // +0x01C0
    float                  m_nameplateOffscreenMaxDist;    // +0x01C4
    float                  m_nameplateFadeStartDist;       // +0x01C8
    float                  m_nameplateBaseAlpha;           // +0x01CC
    float                  m_markerScaleNearDist;          // +0x01D0
    float                  m_markerScaleFarDist;           // +0x01D4
    float                  m_markerScaleNear;              // +0x01D8
    float                  m_markerScaleFar;               // +0x01DC
    float                  m_worldYOffsetNear;             // +0x01E0
    float                  m_worldYOffsetFar;              // +0x01E4
    float                  m_worldYOffsetMinDist;          // +0x01E8
    float                  m_worldYOffsetMaxDist;          // +0x01EC
    float                  m_defaultNameplateRgba[4];      // +0x01F0..+0x01FF
    bool8_t                m_enable3DMarkers;              // +0x0200
    bool8_t                m_enableNameplates;             // +0x0201
    uint8_t                _pad_202[0x052];                // +0x0202..+0x0253
    FixedEventQueue4       m_activeEvents;                 // +0x0254..+0x0667
    FixedEventQueue64      m_pendingEvents;                // +0x0668..+0x476B
    int32_t                m_eventFeedAnimState;           // +0x476C
    bool8_t                m_zapThumbnailSuppressed;       // +0x4770
    uint8_t                _pad_4771[0x1B];                // +0x4771..+0x478B
    int32_t               *m_varSuppressNameplates;        // +0x478C
    int32_t               *m_varSpeedometerKm;             // +0x4790
    MultiplayerMinimapSlot m_minimapSlots[2];              // +0x4794..+0x47C3
    uint8_t                _pad_47C4[0x40];                // +0x47C4..+0x4803

    void ResetState();
};

DSF_LAYOUT_ASSERT(offsetof(MultiplayerHUD, m_nameplateContainerObjs) == 0x50, MultiplayerHUD_m_nameplateContainerObjs);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerHUD, m_nameplateMinScale) == 0x1B0, MultiplayerHUD_m_nameplateMinScale);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerHUD, m_enable3DMarkers) == 0x200, MultiplayerHUD_m_enable3DMarkers);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerHUD, m_activeEvents) == 0x254, MultiplayerHUD_m_activeEvents);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerHUD, m_pendingEvents) == 0x668, MultiplayerHUD_m_pendingEvents);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerHUD, m_zapThumbnailSuppressed) == 0x4770, MultiplayerHUD_m_zapThumbnailSuppressed);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerHUD, m_varSuppressNameplates) == 0x478C, MultiplayerHUD_m_varSuppressNameplates);
DSF_LAYOUT_ASSERT(offsetof(MultiplayerHUD, m_minimapSlots) == 0x4794, MultiplayerHUD_m_minimapSlots);
DSF_LAYOUT_ASSERT(sizeof(MultiplayerHUD) == 0x4804, MultiplayerHUD_size);

// =========================================================================
// PauseMapScreen & PauseMapHashTable (500 nodes, 503 buckets)
// =========================================================================

struct PauseMapMarkerPayload {
    uint32_t m_key;     // +0x00
    uint32_t m_val[4];  // +0x04..+0x13 (20 B total)
};

DSF_LAYOUT_ASSERT(sizeof(PauseMapMarkerPayload) == 0x14, PauseMapMarkerPayload_size);

struct PauseMapHashNode {
    PauseMapHashNode     *m_bucketNext; // +0x00
    PauseMapHashNode     *m_listNext;   // +0x04
    PauseMapMarkerPayload m_payload;    // +0x08..+0x1B
};

DSF_LAYOUT_ASSERT(sizeof(PauseMapHashNode) == 0x1C, PauseMapHashNode_size);
DSF_LAYOUT_ASSERT(offsetof(PauseMapHashNode, m_payload) == 0x08, PauseMapHashNode_m_payload);

struct PauseMapHashTable {
    struct Iterator {
        PauseMapHashNode *m_node;
    };

    struct InsertResult {
        Iterator m_iter;
        bool8_t  m_inserted;
        uint8_t  _pad[3];

        InsertResult() {}
        InsertResult(Iterator it, bool8_t inserted) : m_iter(it), m_inserted(inserted) {}
    };

    struct BucketTable {
        PauseMapHashNode *m_buckets[503]; // +0x000..+0x7DB
        PauseMapHashNode *m_head;         // +0x7DC
    };

    PauseMapHashNode *m_poolFreeHead; // +0x0000
    uint32_t          m_poolFreeCount;// +0x0004
    uint32_t          m_activeCount;  // +0x0008
    PauseMapHashNode  m_nodes[500];   // +0x000C..+0x36BB
    BucketTable       m_table;        // +0x36BC..+0x3E9B

    // Matches 0x007D7F60 (Pool28_AllocAndCopy20, COMDAT-folded with TrafficReservationMap::AllocAndCopy20)
    __declspec(noinline) PauseMapHashNode *AllocNode(const PauseMapMarkerPayload *src) {
        PauseMapHashNode *node = m_poolFreeHead;
        if (m_poolFreeCount != 0) {
            PauseMapHashNode *nextFree = node->m_bucketNext;
            new (&node->m_payload) PauseMapMarkerPayload(*src);
            --m_poolFreeCount;
            ++m_activeCount;
            m_poolFreeHead = nextFree;
        } else {
            new (&node->m_payload) PauseMapMarkerPayload(*src);
            ++m_poolFreeHead;
            ++m_activeCount;
        }
        return node;
    }

    InsertResult FindOrInsert(const PauseMapMarkerPayload *payload);
};

DSF_LAYOUT_ASSERT(sizeof(PauseMapHashTable::InsertResult) == 0x08, PauseMapHashTable_InsertResult_size);
DSF_LAYOUT_ASSERT(offsetof(PauseMapHashTable::InsertResult, m_inserted) == 0x04, PauseMapHashTable_InsertResult_m_inserted);

DSF_LAYOUT_ASSERT(offsetof(PauseMapHashTable, m_table) == 0x36BC, PauseMapHashTable_m_table);
DSF_LAYOUT_ASSERT(offsetof(PauseMapHashTable, m_table) + offsetof(PauseMapHashTable::BucketTable, m_head) == 0x3E98, PauseMapHashTable_m_head);
DSF_LAYOUT_ASSERT(sizeof(PauseMapHashTable) == 0x3E9C, PauseMapHashTable_size);

class PauseMapScreen : public MenuController {
public:
    uint8_t  _pad_0030[0x5624];        // +0x0030..+0x5653
    int32_t *m_varAction5654;          // +0x5654
    int32_t *m_varAction5658;          // +0x5658
    int32_t *m_varAction565C;          // +0x565C
    int32_t *m_varAction5660;          // +0x5660
    int32_t *m_varAction5664;          // +0x5664
    int32_t *m_varAction5668;          // +0x5668
    int32_t *m_varActionOpt566C;       // +0x566C
    int32_t *m_varActionOpt5670;       // +0x5670
    int32_t *m_varAction5674;          // +0x5674
    int32_t *m_varAvail5678;           // +0x5678
    int32_t *m_varAvail567C;           // +0x567C
    int32_t *m_varAvail5680;           // +0x5680
    int32_t *m_varAvail5684;           // +0x5684
    int32_t *m_varAvail5688;           // +0x5688
    int32_t *m_varAction568C;          // +0x568C
    uint8_t  _pad_5690[0x0174];        // +0x5690..+0x5803
    Vec4f    m_garageCoords[16];       // +0x5804..+0x5903
    int32_t  m_garageMarkerIds[16];    // +0x5904..+0x5943
    uint8_t  _pad_5944[0x0400];        // +0x5944..+0x5D43
    int32_t  m_hiddenMarkerCount;      // +0x5D44
    Vec4f    m_camTargetPos;           // +0x5D48..+0x5D57
    uint8_t  _pad_5D58[0x0010];        // +0x5D58..+0x5D67
    float    m_camZoomDistance;        // +0x5D68
    bool8_t  m_flag5D6C;               // +0x5D6C
    bool8_t  m_flag5D6D;               // +0x5D6D
    bool8_t  m_flag5D6E;               // +0x5D6E
    bool8_t  m_flag5D6F;               // +0x5D6F
    bool8_t  m_flag5D70;               // +0x5D70
    bool8_t  m_flag5D71;               // +0x5D71
    uint8_t  _pad_5D72[2];             // +0x5D72..+0x5D73

    void Reset();
    void ResetMenuVarFlags();
};

DSF_LAYOUT_ASSERT(offsetof(PauseMapScreen, m_varAction5654) == 0x5654, PauseMapScreen_m_varAction5654);
DSF_LAYOUT_ASSERT(offsetof(PauseMapScreen, m_varAction568C) == 0x568C, PauseMapScreen_m_varAction568C);
DSF_LAYOUT_ASSERT(offsetof(PauseMapScreen, m_garageCoords) == 0x5804, PauseMapScreen_m_garageCoords);
DSF_LAYOUT_ASSERT(offsetof(PauseMapScreen, m_garageMarkerIds) == 0x5904, PauseMapScreen_m_garageMarkerIds);
DSF_LAYOUT_ASSERT(offsetof(PauseMapScreen, m_hiddenMarkerCount) == 0x5D44, PauseMapScreen_m_hiddenMarkerCount);
DSF_LAYOUT_ASSERT(offsetof(PauseMapScreen, m_camTargetPos) == 0x5D48, PauseMapScreen_m_camTargetPos);
DSF_LAYOUT_ASSERT(offsetof(PauseMapScreen, m_camZoomDistance) == 0x5D68, PauseMapScreen_m_camZoomDistance);
DSF_LAYOUT_ASSERT(offsetof(PauseMapScreen, m_flag5D71) == 0x5D71, PauseMapScreen_m_flag5D71);

// =========================================================================
// ReplayDirectorMenuVars & ReplayDirectorHUD
// =========================================================================

struct ReplayDirectorMenuVars {
    int32_t *m_var00; // +0x00 (HUD +0x30)
    int32_t *m_var04; // +0x04 (HUD +0x34)
    int32_t *m_var08; // +0x08 (HUD +0x38)
    int32_t *m_var0C; // +0x0C (HUD +0x3C)
    int32_t *m_var10; // +0x10 (HUD +0x40)
    int32_t *m_var14; // +0x14 (HUD +0x44)
    int32_t *m_var18; // +0x18 (HUD +0x48)
    int32_t *m_var1C; // +0x1C (HUD +0x4C)
    int32_t *m_var20; // +0x20 (HUD +0x50)
    int32_t *m_var24; // +0x24 (HUD +0x54)
    int32_t *m_var28; // +0x28 (HUD +0x58)
    int32_t *m_var2C; // +0x2C (HUD +0x5C)
    int32_t *m_var30; // +0x30 (HUD +0x60)
    int32_t *m_var34; // +0x34 (HUD +0x64)
    uint32_t _pad_38; // +0x38 (HUD +0x68)
    int32_t *m_var3C; // +0x3C (HUD +0x6C)
    int32_t *m_var40; // +0x40 (HUD +0x70)
    int32_t *m_varLoadingIconVisible;       // +0x44 (HUD +0x74)
    uint32_t _pad_48[2];                    // +0x48..+0x4F (HUD +0x78..+0x7F)
    int32_t *m_varTrimmingTrianglePressed;  // +0x50 (HUD +0x80)
    int32_t *m_varTrimmingSquarePressed;    // +0x54 (HUD +0x84)
    int32_t *m_var58; // +0x58 (HUD +0x88)
    int32_t *m_var5C; // +0x5C (HUD +0x8C)
    int32_t *m_var60; // +0x60 (HUD +0x90)
    int32_t *m_var64; // +0x64 (HUD +0x94)
    int32_t *m_var68; // +0x68 (HUD +0x98)
    int32_t *m_varSaveSlotTrianglePressed;  // +0x6C (HUD +0x9C)
    int32_t *m_varSaveSlotSquarePressed;    // +0x70 (HUD +0xA0)
    uint32_t _pad_74; // +0x74 (HUD +0xA4)
    int32_t *m_var78; // +0x78 (HUD +0xA8)
    int32_t *m_var7C; // +0x7C (HUD +0xAC)

    ReplayDirectorMenuVars();
};

DSF_LAYOUT_ASSERT(sizeof(ReplayDirectorMenuVars) == 0x80, ReplayDirectorMenuVars_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorMenuVars, m_varLoadingIconVisible) == 0x44, ReplayDirectorMenuVars_m_varLoadingIconVisible);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorMenuVars, m_varTrimmingTrianglePressed) == 0x50, ReplayDirectorMenuVars_m_varTrimmingTrianglePressed);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorMenuVars, m_varSaveSlotTrianglePressed) == 0x6C, ReplayDirectorMenuVars_m_varSaveSlotTrianglePressed);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorMenuVars, m_var7C) == 0x7C, ReplayDirectorMenuVars_m_var7C);

struct ReplayDirectorPlayerLabel {
    bool8_t m_active;       // +0x00
    uint8_t _pad_01[3];     // +0x01..+0x03
    Vec4f   m_worldPos;     // +0x04..+0x13
    Vec4f   m_color;        // +0x14..+0x23
    uint8_t _pad_24[0x28];  // +0x24..+0x4B
    float   m_heightOffset; // +0x4C
    uint8_t _pad_50;        // +0x50
    bool8_t m_visible;      // +0x51
    uint8_t _pad_52[6];     // +0x52..+0x57
};

DSF_LAYOUT_ASSERT(sizeof(ReplayDirectorPlayerLabel) == 0x58, ReplayDirectorPlayerLabel_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorPlayerLabel, m_worldPos) == 0x04, ReplayDirectorPlayerLabel_m_worldPos);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorPlayerLabel, m_color) == 0x14, ReplayDirectorPlayerLabel_m_color);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorPlayerLabel, m_heightOffset) == 0x4C, ReplayDirectorPlayerLabel_m_heightOffset);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorPlayerLabel, m_visible) == 0x51, ReplayDirectorPlayerLabel_m_visible);

class ReplayDirectorHUD : public MenuController {
public:
    ReplayDirectorMenuVars    m_hudMenuVars;        // +0x030..+0x0AF
    float                     m_totalPlayTime;      // +0x0B0
    bool8_t                   m_savingFlag;         // +0x0B4
    bool8_t                   m_timelineFlag;       // +0x0B5
    uint8_t                   _pad_B6[2];           // +0x0B6..+0x0B7
    int32_t                   m_labelMode;          // +0x0B8
    bool8_t                   m_labelEnabled;       // +0x0BC
    uint8_t                   _pad_BD[0x83];        // +0x0BD..+0x13F
    float                     m_labelMinScale;      // +0x140
    float                     m_labelMaxScale;      // +0x144
    float                     m_labelMaxDist;       // +0x148
    float                     m_labelOffscreenDist; // +0x14C
    float                     m_labelFadeStartDist; // +0x150
    float                     m_labelBaseAlpha;     // +0x154
    ReplayDirectorPlayerLabel m_hudPlayerLabels[8]; // +0x158..+0x417

    void Reset();
    void SetLoadingIconVisible(bool8_t visible);
    bool8_t ConsumeTrimmingTrianglePressed();
    bool8_t ConsumeTrimmingSquarePressed();
    bool8_t ConsumeSaveSlotTrianglePressed();
    bool8_t ConsumeSaveSlotSquarePressed();
    bool8_t IsTransportControlsPageActive();
    void SetPlayerLabelActive(int32_t slotIndex, bool8_t active);
    void SetPlayerLabelWorldPos(int32_t slotIndex, const Vec4f *worldPos);
    void SetPlayerLabelColor(int32_t slotIndex, const Vec4f *rgba);
    void SetPlayerLabelHeightOffset(int32_t slotIndex, float yOffset);
    void SetPlayerLabelVisible(int32_t slotIndex, bool8_t visible);
};

DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorHUD, m_hudMenuVars) == 0x30, ReplayDirectorHUD_m_hudMenuVars);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorHUD, m_totalPlayTime) == 0xB0, ReplayDirectorHUD_m_totalPlayTime);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorHUD, m_labelMinScale) == 0x140, ReplayDirectorHUD_m_labelMinScale);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorHUD, m_hudPlayerLabels) == 0x158, ReplayDirectorHUD_m_hudPlayerLabels);
DSF_LAYOUT_ASSERT(sizeof(ReplayDirectorHUD) == 0x418, ReplayDirectorHUD_size);

#endif // DSF_UIHUDLEAVES_H
