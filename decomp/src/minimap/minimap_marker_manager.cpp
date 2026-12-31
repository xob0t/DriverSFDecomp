#include <new>
#include "minimap/MinimapMarkerManager.h"

// ===========================================================================
// Part 1 - Minimap & World Marker Leaves (000F07C0, 18 functions)
// ===========================================================================

// Linker aliases for caller headers using divergent parameter types on the same PC 1.04 ABI:
// - 0x00815050 SetWorldMarkerVisible: (uint32_t, bool) [6 sites], (uint32_t, bool8_t) [2 sites], (int32_t, bool8_t) [1 site]
// - 0x00814E80 SetWorldMarkerScale:   (uint32_t, const Vec4f *) [2 sites], (int32_t, const LuaVec4f &) [1 site]
#pragma comment(linker, "/alternatename:?SetWorldMarkerVisible@MinimapMarkerManager@@QAEXHE@Z=?SetWorldMarkerVisible@MinimapMarkerManager@@QAEXI_N@Z")
#pragma comment(linker, "/alternatename:?SetWorldMarkerVisible@MinimapMarkerManager@@QAEXIE@Z=?SetWorldMarkerVisible@MinimapMarkerManager@@QAEXI_N@Z")
#pragma comment(linker, "/alternatename:?SetWorldMarkerScale@MinimapMarkerManager@@QAEXHABULuaVec4f@@@Z=?SetWorldMarkerScale@MinimapMarkerManager@@QAEXIPBUVec4f@@@Z")

template <typename Node, int Capacity, int NumBuckets>
static __forceinline Node *FindMarkerNodeReturn(
    const MarkerHashPool<Node, Capacity, NumBuckets> &pool, uint32_t key) {
    uint32_t bucket = key - (key / NumBuckets) * NumBuckets;
    Node *node = pool.m_buckets[bucket];
    while (node != 0) {
        if (node->m_key == key) {
            return node;
        }
        node = node->m_bucketNext;
    }
    return node;
}

template <typename Node, int Capacity, int NumBuckets>
static __forceinline Node *FindMarkerNodeBreak(
    const MarkerHashPool<Node, Capacity, NumBuckets> &pool, uint32_t key) {
    uint32_t bucket = key - (key / NumBuckets) * NumBuckets;
    Node *node = pool.m_buckets[bucket];
    while (node != 0) {
        if (node->m_key == key) {
            break;
        }
        node = node->m_bucketNext;
    }
    return node;
}

// FUNCTION: DRIVER 0x008143E0
void MinimapMarkerManager::AttachMinimapMarkerVehicle(int32_t id, GameVehicle *veh) {
    MinimapMarkerNode *node = FindMarkerNodeReturn(m_minimapMarkerPool, static_cast<uint32_t>(id));
    node->m_attachedVehicle = veh;
    node->m_isVehicleAttached = 1;
}

// FUNCTION: DRIVER 0x00814440
float MinimapMarkerManager::GetMinimapMarkerHeading(int32_t id) {
    return FindMarkerNodeBreak(m_minimapMarkerPool, static_cast<uint32_t>(id))->m_heading;
}

// FUNCTION: DRIVER 0x008144D0
float MinimapMarkerManager::GetMinimapMarkerRadius(int32_t id) {
    return FindMarkerNodeBreak(m_minimapMarkerPool, static_cast<uint32_t>(id))->m_sizeXy.x;
}

// FUNCTION: DRIVER 0x008145A0
void MinimapMarkerManager::SetPlayerMarkerColour(uint32_t markerHandle, const uint32_t *colour) {
    MinimapMarkerNode *node = FindMarkerNodeBreak(m_minimapMarkerPool, markerHandle);
    if (node != 0) {
        node->m_colourRgba8 = *colour;
    }
}

// FUNCTION: DRIVER 0x008146C0
void MinimapMarkerManager::SetMinimapMarkerAnimationType(int32_t id, int32_t animType) {
    MinimapMarkerNode *node = FindMarkerNodeReturn(m_minimapMarkerPool, static_cast<uint32_t>(id));
    node->m_animationType = static_cast<uint32_t>(animType);
}

// FUNCTION: DRIVER 0x008147B0
bool MinimapMarkerManager::IsMinimapMarkerFlashing(int32_t id) {
    return FindMarkerNodeBreak(m_minimapMarkerPool, static_cast<uint32_t>(id))->m_animationType == 5;
}

// FUNCTION: DRIVER 0x00814800
void MinimapMarkerManager::SetMinimapMarkerFlashing(int32_t id, bool flashing) {
    FindMarkerNodeBreak(m_minimapMarkerPool, static_cast<uint32_t>(id))->m_animationType = flashing ? 5 : 0;
}

// FUNCTION: DRIVER 0x00814890
void MinimapMarkerManager::SetMinimapMarkerViewportId(uint32_t markerHandle, int32_t viewportId) {
    MinimapMarkerNode *node = FindMarkerNodeReturn(m_minimapMarkerPool, markerHandle);
    node->m_localViewportId = viewportId;
}

// FUNCTION: DRIVER 0x00814BB0
void MinimapMarkerManager::SetWorldMarkerPosition(uint32_t handle, const Vec4f *pos) {
    WorldMarkerNode *node = FindMarkerNodeBreak(m_worldMarkerPool, handle);
    node->m_position = *pos;
    node->m_isVehicleAttached = 0;
    node->m_attachedVehicle = 0;
}

// FUNCTION: DRIVER 0x00814C70
void MinimapMarkerManager::AttachWorldMarkerVehicle(int32_t id, GameVehicle *veh) {
    WorldMarkerNode *node = FindMarkerNodeReturn(m_worldMarkerPool, static_cast<uint32_t>(id));
    node->m_attachedVehicle = veh;
    node->m_isVehicleAttached = 1;
}

// FUNCTION: DRIVER 0x00814CD0
float MinimapMarkerManager::GetWorldMarkerHeading(int32_t id) {
    return FindMarkerNodeBreak(m_worldMarkerPool, static_cast<uint32_t>(id))->m_heading;
}

// FUNCTION: DRIVER 0x00814DC0
void MinimapMarkerManager::SetWorldMarkerOffset(int32_t id, const LuaVec4f &offset) {
    WorldMarkerNode *node = FindMarkerNodeBreak(m_worldMarkerPool, static_cast<uint32_t>(id));
    memcpy(&node->m_offset, &offset, sizeof(Vec4f));
}

// FUNCTION: DRIVER 0x00814E20
LuaVec4f MinimapMarkerManager::GetWorldMarkerScale(int32_t id) {
    WorldMarkerNode *node = FindMarkerNodeBreak(m_worldMarkerPool, static_cast<uint32_t>(id));
    LuaVec4f out;
    memcpy(&out, &node->m_scale, sizeof(LuaVec4f));
    return out;
}

// FUNCTION: DRIVER 0x00814E80
void MinimapMarkerManager::SetWorldMarkerScale(uint32_t handle, const Vec4f *scale) {
    WorldMarkerNode *node = FindMarkerNodeBreak(m_worldMarkerPool, handle);
    node->m_scale = *scale;
}

// FUNCTION: DRIVER 0x00814F20
void MinimapMarkerManager::SetWorldMarkerColour(uint32_t handle, const Vec4f *colour) {
    WorldMarkerNode *node = FindMarkerNodeBreak(m_worldMarkerPool, handle);
    node->m_colourRgba = *colour;
}

// FUNCTION: DRIVER 0x00814F80
int32_t MinimapMarkerManager::GetWorldMarkerWillpower(int32_t id) {
    return FindMarkerNodeBreak(m_worldMarkerPool, static_cast<uint32_t>(id))->m_willpower;
}

// FUNCTION: DRIVER 0x00815050 SIZE 0x115
void MinimapMarkerManager::SetWorldMarkerVisible(uint32_t handle, bool visible) {
    WorldMarkerNode *node = FindMarkerNodeBreak(m_worldMarkerPool, handle);
    if (node != 0) {
        if (visible) {
            if (node->m_animState.m_introType != 0) {
                if (node->m_animState.m_outroState == 2) {
                    node->m_animState.m_introState = 1;
                } else {
                    if (node->m_animState.m_introState != 2) {
                        node->m_animState.m_introState = 2;
                        node->m_animState.m_startTime = -1.0f;
                    }
                    node->m_animState.m_outroState = 0;
                }
            }
            node->m_visible = visible;
        } else {
            if (node->m_animState.m_outroType != 0) {
                if (node->m_animState.m_introState == 2) {
                    node->m_animState.m_outroState = 1;
                } else {
                    if (node->m_animState.m_outroState != 2) {
                        node->m_animState.m_outroState = 2;
                        node->m_animState.m_startTime = -1.0f;
                    }
                    node->m_animState.m_introState = 0;
                }
                node->m_animState.m_finishAction = 1;
            } else {
                node->m_visible = false;
            }
        }
        if (node->m_animState.m_outroState == 2 &&
            node->m_animState.m_introState == 1 &&
            node->m_animState.m_finishAction == 1) {
            node->m_animState.m_finishAction = 0;
        }
    }
}

// FUNCTION: DRIVER 0x00815170
bool MinimapMarkerManager::IsWorldMarkerFlashing(int32_t id) {
    return FindMarkerNodeBreak(m_worldMarkerPool, static_cast<uint32_t>(id))->m_flashEnabled;
}

// ===========================================================================
// Part 2 - World, Target & Shift Marker Leaves (000F07C1, 17 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x00815780
void MinimapMarkerManager::AttachTargetMarkerVehicle(int32_t id, GameVehicle *vehicle) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(static_cast<uint32_t>(id));
    node->m_attachedVehicle = vehicle;
    node->m_isVehicleAttached = 1;
}

// FUNCTION: DRIVER 0x00816150
void MinimapMarkerManager::SetShiftMarkerVehicle(int32_t id, GameVehicle *vehicle) {
    ShiftMarkerNode *node = m_shiftMarkerPool.Find(static_cast<uint32_t>(id));
    node->m_attachedVehicle = vehicle;
    node->m_isVehicleAttached = 1;
}

// FUNCTION: DRIVER 0x008151B0
void MinimapMarkerManager::SetWorldMarkerFlashing(int32_t id, bool flashing) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(static_cast<uint32_t>(id));
    node->m_flashEnabled = flashing;
}

// FUNCTION: DRIVER 0x00815240
void MinimapMarkerManager::SetWorldMarkerAnimationType(int32_t id, int32_t animType) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(static_cast<uint32_t>(id));
    node->m_animState.m_animationType = animType;
}

// FUNCTION: DRIVER 0x00815320
float MinimapMarkerManager::GetWorldMarkerUValue(int32_t id) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(static_cast<uint32_t>(id));
    return node->m_uValue;
}

// FUNCTION: DRIVER 0x008153B0
float MinimapMarkerManager::GetWorldMarkerVValue(int32_t id) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(static_cast<uint32_t>(id));
    return node->m_vValue;
}

// FUNCTION: DRIVER 0x008157F0
float MinimapMarkerManager::GetTargetMarkerRadius(int32_t id) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(static_cast<uint32_t>(id));
    return node->m_radius;
}

// FUNCTION: DRIVER 0x00815AA0
void MinimapMarkerManager::SetTargetMarkerAnimationType(int32_t id, int32_t animType, float param) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(static_cast<uint32_t>(id));
    node->m_animationType = animType;
    node->m_animParam = param;
}

// FUNCTION: DRIVER 0x00815B00
bool MinimapMarkerManager::GetTargetMarkerShowDistance(int32_t id) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(static_cast<uint32_t>(id));
    return node->m_showDistance;
}

// FUNCTION: DRIVER 0x00815BB0
bool MinimapMarkerManager::GetTargetMarkerZapBackPrompt(int32_t id) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(static_cast<uint32_t>(id));
    return node->m_zapBackPrompt;
}

// FUNCTION: DRIVER 0x00815C60
bool MinimapMarkerManager::GetTargetMarkerZapBackPromptAboveCar(int32_t id) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(static_cast<uint32_t>(id));
    return node->m_zapBackPromptAboveCar;
}

// FUNCTION: DRIVER 0x00815D10
const char *MinimapMarkerManager::GetTargetMarkerText(int32_t id) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(static_cast<uint32_t>(id));
    return node->m_text;
}

// FUNCTION: DRIVER 0x00815D60
void MinimapMarkerManager::SetTargetMarkerText(uint32_t id, const char *text) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(id);
    node->m_text = text;
    node->m_hasText = (text != 0 && text[0] != '\0');
}

// FUNCTION: DRIVER 0x00815E20
void MinimapMarkerManager::SetTargetMarkerIcons(uint32_t id, uint32_t iconA, uint32_t iconB) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(id);
    node->m_modelUid.m_low = iconA;
    node->m_modelUid.m_high = iconB;
}

// FUNCTION: DRIVER 0x00815ED0
void MinimapMarkerManager::SetTargetMarkerStyle(uint32_t id, uint32_t style) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(id);
    node->m_targetType = style;
}

// FUNCTION: DRIVER 0x008161B0
float MinimapMarkerManager::GetShiftMarkerRadius(int32_t id) {
    ShiftMarkerNode *node = m_shiftMarkerPool.Find(static_cast<uint32_t>(id));
    return node->m_radius;
}

// FUNCTION: DRIVER 0x00816390
void MinimapMarkerManager::SetShiftMarkerAnimationType(int32_t id, int32_t animType, float param) {
    ShiftMarkerNode *node = m_shiftMarkerPool.Find(static_cast<uint32_t>(id));
    node->m_animationType = animType;
    node->m_animParam = param;
}

// ===========================================================================
// Part 3 - Minimap, World, Target, Shift & Checkpoint Leaves (000F07D6, 44 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x00813EC0
template <>
WorldMarkerPoolIter MarkerHashPool<WorldMarkerNode, 200, 211>::EraseNode(WorldMarkerPoolIter it) {
    uint32_t key = it.m_node->m_key;
    uint32_t bucketIdx = key - (key / 211u) * 211u;
    WorldMarkerNode *cur = m_buckets[bucketIdx];
    if (it.m_node == cur) {
        WorldMarkerNode *prev = m_listHead;
        if (it.m_node != prev) {
            cur = prev->m_iterNext;
            while (cur != it.m_node) {
                prev = cur;
                cur = cur->m_iterNext;
            }
            prev->m_iterNext = cur->m_iterNext;
        } else {
            m_listHead = cur->m_iterNext;
        }
        m_buckets[bucketIdx] = cur->m_bucketNext;
    } else {
        WorldMarkerNode *prev = cur;
        cur = cur->m_bucketNext;
        while (cur != it.m_node) {
            prev = cur;
            cur = cur->m_bucketNext;
        }
        prev->m_bucketNext = cur->m_bucketNext;
        prev->m_iterNext = cur->m_iterNext;
    }

    it.m_node = it.m_node->m_iterNext;
    cur->m_bucketNext = m_poolFreeHead;
    ++m_poolFreeCount;
    --m_activeCount;
    m_poolFreeHead = cur;
    return it;
}

// FUNCTION: DRIVER 0x00814310
Vec4f MinimapMarkerManager::GetMinimapMarkerPosition(uint32_t markerId) {
    MinimapMarkerNode *node = m_minimapMarkerPool.Find(markerId);
    return node->m_position;
}

// FUNCTION: DRIVER 0x00814370
void MinimapMarkerManager::SetMinimapMarkerPosition(uint32_t markerId, const Vec4f *pos) {
    MinimapMarkerNode *node = m_minimapMarkerPool.Find(markerId);
    node->m_position = *pos;
    node->m_isVehicleAttached = 0;
    node->m_attachedVehicle = 0;
}

// FUNCTION: DRIVER 0x00814480
void MinimapMarkerManager::SetMinimapMarkerHeading(uint32_t markerId, float heading) {
    MinimapMarkerNode *node = m_minimapMarkerPool.Find(markerId);
    node->m_heading = heading;
}

// FUNCTION: DRIVER 0x00814560
uint32_t *MinimapMarkerManager::GetMinimapMarkerColourPtr(uint32_t markerId) {
    MinimapMarkerNode *node = m_minimapMarkerPool.Find(markerId);
    return &node->m_colourRgba8;
}

// FUNCTION: DRIVER 0x008145F0
bool8_t MinimapMarkerManager::IsMinimapMarkerVisible(uint32_t markerId) {
    MinimapMarkerNode *node = m_minimapMarkerPool.Find(markerId);
    return node->m_visible;
}

// FUNCTION: DRIVER 0x00814630
void MinimapMarkerManager::SetMinimapMarkerVisible(uint32_t markerId, bool8_t visible) {
    MinimapMarkerNode *node = m_minimapMarkerPool.Find(markerId);
    if (node != 0) {
        node->m_visible = visible;
    }
}

// FUNCTION: DRIVER 0x00814760
void MinimapMarkerManager::SetMinimapMarkerSize(uint32_t markerId, const Vec2f *sizeXy) {
    MinimapMarkerNode *node = m_minimapMarkerPool.Find(markerId);
    node->m_sizeXy = *sizeXy;
}

// FUNCTION: DRIVER 0x00814930
uint32_t MinimapMarkerManager::AllocMinimapMarkerId() {
    uint32_t id = m_nextMinimapId + 1;
    for (;;) {
        if (id == 0xFFFFFFFFu) {
            id = 0;
            continue;
        }
        if (!m_minimapMarkerPool.Contains(id)) {
            break;
        }
        ++id;
    }
    m_nextMinimapId = id;
    return id;
}

// FUNCTION: DRIVER 0x00814B50
Vec4f MinimapMarkerManager::GetWorldMarkerPosition(uint32_t markerId) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(markerId);
    return node->m_position;
}

// FUNCTION: DRIVER 0x00814C20
void MinimapMarkerManager::SetWorldMarkerNoRollInheritance(uint32_t markerId, bool8_t noRollInheritance) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(markerId);
    node->m_noRollInheritance = noRollInheritance;
}

// FUNCTION: DRIVER 0x00814D10
void MinimapMarkerManager::SetWorldMarkerHeading(uint32_t markerId, float heading) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(markerId);
    node->m_heading = heading;
}

// FUNCTION: DRIVER 0x00814EE0
Vec4f *MinimapMarkerManager::GetWorldMarkerColourPtr(uint32_t markerId) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(markerId);
    return &node->m_colourRgba;
}

// FUNCTION: DRIVER 0x00815010
bool8_t MinimapMarkerManager::IsWorldMarkerVisible(uint32_t markerId) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(markerId);
    return node->m_visible;
}

// FUNCTION: DRIVER 0x00815290
uint64_t MinimapMarkerManager::GetWorldMarkerModelUid(uint32_t markerId) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(markerId);
    return node->m_modelUid;
}

// FUNCTION: DRIVER 0x00815360
void MinimapMarkerManager::SetWorldMarkerUValue(uint32_t markerId, float uValue) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(markerId);
    node->m_uValue = uValue;
}

// FUNCTION: DRIVER 0x008153F0
void MinimapMarkerManager::SetWorldMarkerVValue(uint32_t markerId, float vValue) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(markerId);
    node->m_vValue = vValue;
}

// FUNCTION: DRIVER 0x00815440
uint32_t MinimapMarkerManager::AllocWorldMarkerId() {
    uint32_t id = m_nextWorldId + 1;
    for (;;) {
        if (id == 0xFFFFFFFFu) {
            id = 0;
            continue;
        }
        if (!m_worldMarkerPool.Contains(id)) {
            break;
        }
        ++id;
    }
    m_nextWorldId = id;
    return id;
}

// FUNCTION: DRIVER 0x008155F0
Vec4f MinimapMarkerManager::GetTargetMarkerPosition(uint32_t markerId) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(markerId);
    return node->m_position;
}

// FUNCTION: DRIVER 0x00815660 SIZE 0x72
void MinimapMarkerManager::SetTargetMarkerPosition(uint32_t markerId, const Vec4f *pos) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(markerId);
    node->m_position = *pos;
    node->m_isVehicleAttached = 0;
    node->m_attachedVehicle = 0;
}

// FUNCTION: DRIVER 0x00815840
TargetMarkerData *MinimapMarkerManager::FindTargetMarkerData(uint32_t markerId) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(markerId);
    if (node != 0) {
        return static_cast<TargetMarkerData *>(node);
    }
    return 0;
}

// FUNCTION: DRIVER 0x008158E0
Vec4f *MinimapMarkerManager::GetTargetMarkerColourPtr(uint32_t markerId) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(markerId);
    return &node->m_colourRgba;
}

// FUNCTION: DRIVER 0x00815930
void MinimapMarkerManager::SetTargetMarkerColour(uint32_t markerId, const Vec4f *colourRgba) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(markerId);
    node->m_colourRgba = *colourRgba;
}

// FUNCTION: DRIVER 0x008159A0
bool8_t MinimapMarkerManager::IsTargetMarkerVisible(uint32_t markerId) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(markerId);
    return node->m_visible;
}

// FUNCTION: DRIVER 0x008159F0
void MinimapMarkerManager::SetTargetMarkerVisible(uint32_t markerId, bool8_t visible) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(markerId);
    node->m_visible = visible;
}

// FUNCTION: DRIVER 0x00815F30
uint32_t MinimapMarkerManager::AllocTargetMarkerId() {
    uint32_t id = m_nextTargetId + 1;
    for (;;) {
        if (id == 0xFFFFFFFFu) {
            id = 0;
            continue;
        }
        if (!m_targetMarkerPool.Contains(id)) {
            break;
        }
        ++id;
    }
    m_nextTargetId = id;
    return id;
}

// FUNCTION: DRIVER 0x008160A0
Vec4f MinimapMarkerManager::GetShiftMarkerPosition(uint32_t markerId) {
    ShiftMarkerNode *node = m_shiftMarkerPool.Find(markerId);
    return node->m_position;
}

// FUNCTION: DRIVER 0x008160F0
void MinimapMarkerManager::SetShiftMarkerPosition(uint32_t markerId, const Vec4f *pos) {
    ShiftMarkerNode *node = m_shiftMarkerPool.Find(markerId);
    node->m_position = *pos;
    node->m_isVehicleAttached = 0;
    node->m_attachedVehicle = 0;
}

// FUNCTION: DRIVER 0x00816230
Vec4f *MinimapMarkerManager::GetShiftMarkerColour(uint32_t markerId) {
    ShiftMarkerNode *node = m_shiftMarkerPool.Find(markerId);
    return &node->m_colourRgba;
}

// FUNCTION: DRIVER 0x00816270
void MinimapMarkerManager::SetShiftMarkerColour(uint32_t markerId, const Vec4f *colour) {
    ShiftMarkerNode *node = m_shiftMarkerPool.Find(markerId);
    node->m_colourRgba = *colour;
}

// FUNCTION: DRIVER 0x008162C0
bool8_t MinimapMarkerManager::GetShiftMarkerVisible(uint32_t markerId) {
    ShiftMarkerNode *node = m_shiftMarkerPool.Find(markerId);
    return node->m_visible;
}

// FUNCTION: DRIVER 0x00816300
void MinimapMarkerManager::SetShiftMarkerVisible(uint32_t markerId, bool8_t visible) {
    ShiftMarkerNode *node = m_shiftMarkerPool.Find(markerId);
    node->m_visible = visible;
}

// FUNCTION: DRIVER 0x008163E0
uint32_t MinimapMarkerManager::AllocShiftMarkerId() {
    uint32_t id = m_nextShiftId + 1;
    for (;;) {
        if (id == 0xFFFFFFFFu) {
            id = 0;
            continue;
        }
        if (!m_shiftMarkerPool.Contains(id)) {
            break;
        }
        ++id;
    }
    m_nextShiftId = id;
    return id;
}

// FUNCTION: DRIVER 0x00816430
uint32_t MinimapMarkerManager::AllocCheckpointMarkerId() {
    uint32_t id = m_nextCheckpointId + 1;
    for (;;) {
        if (id == 0xFFFFFFFFu) {
            id = 0;
            continue;
        }
        if (!m_checkpointMarkerPool.Contains(id)) {
            break;
        }
        ++id;
    }
    m_nextCheckpointId = id;
    return id;
}

// FUNCTION: DRIVER 0x00816510
void MinimapMarkerManager::SetCheckpointMarkerPosition(uint32_t markerId, const Vec4f *pos) {
    CheckpointMarkerNode *node = m_checkpointMarkerPool.Find(markerId);
    node->m_position = *pos;
}

// FUNCTION: DRIVER 0x00816560
void MinimapMarkerManager::SetCheckpointMarkerColour(uint32_t markerId, const Vec4f *colour) {
    CheckpointMarkerNode *node = m_checkpointMarkerPool.Find(markerId);
    node->m_colourRgba = *colour;
}

// FUNCTION: DRIVER 0x008165C0
void MinimapMarkerManager::SetCheckpointMarkerVisible(uint32_t markerId, bool8_t visible) {
    CheckpointMarkerNode *node = m_checkpointMarkerPool.Find(markerId);
    node->m_visible = visible;
}

// FUNCTION: DRIVER 0x00816610
Vec4f MinimapMarkerManager::GetCheckpointMarkerPosition(uint32_t markerId) {
    CheckpointMarkerNode *node = m_checkpointMarkerPool.Find(markerId);
    return node->m_position;
}

// FUNCTION: DRIVER 0x00816660
Vec4f *MinimapMarkerManager::GetCheckpointMarkerColour(uint32_t markerId) {
    CheckpointMarkerNode *node = m_checkpointMarkerPool.Find(markerId);
    return &node->m_colourRgba;
}

// FUNCTION: DRIVER 0x008166A0
bool8_t MinimapMarkerManager::GetCheckpointMarkerVisible(uint32_t markerId) {
    CheckpointMarkerNode *node = m_checkpointMarkerPool.Find(markerId);
    return node->m_visible;
}

// FUNCTION: DRIVER 0x008166E0
Vec2f MinimapMarkerManager::GetTargetMarkerScreenPos(uint32_t markerId) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(markerId);
    return node->m_screenPos;
}

// FUNCTION: DRIVER 0x00816740
void MinimapMarkerManager::SetWorldMarkerFadeState(uint32_t markerId, bool state) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(markerId);
    node->m_fadeState = state;
}

// FUNCTION: DRIVER 0x00816830
void MinimapMarkerManager::UpdateTargetMarkerNameplate(
    uint32_t markerId, int32_t playerSlot, const Vec4f *colour, Vec4f pos,
    bool onScreen, float alpha, float scale, bool showText,
    const Vec4f *screenRect, bool active) {
    TargetMarkerNode *node = m_targetMarkerPool.Find(markerId);
    node->m_screenRect = *screenRect;
    if (active) {
        if (node->m_targetType != 9) {
            if (onScreen) {
                node->m_playerSlot = playerSlot;
                node->m_visible = 1;
                node->m_colourRgba = *colour;
                node->m_colourRgba.w = alpha;
                node->m_radius = m_targetDefaultRadius;
                node->m_position = pos;
                node->m_isVehicleAttached = 0;
                GameVehicle * volatile &attached = node->m_attachedVehicle;
                attached = 0;
                node->m_nameplateScale = scale;
                node->m_nameplateAlpha = alpha;
                node->m_hasText = showText;
            } else {
                node->m_hasText = false;
                node->m_visible = 0;
                node->m_playerSlot = -1;
            }
        } else {
            node->m_playerSlot = playerSlot;
            node->m_visible = 1;
            node->m_colourRgba = *colour;
            node->m_radius = m_targetPriorityRadius;
            node->m_position = pos;
            node->m_isVehicleAttached = 0;
            GameVehicle * volatile &attached = node->m_attachedVehicle;
            attached = 0;
            node->m_nameplateScale = scale;
            node->m_nameplateAlpha = alpha;
            if (onScreen) {
                node->m_showDistance = false;
                node->m_hasText = showText;
            } else {
                node->m_hasText = false;
                node->m_showDistance = true;
            }
        }
    } else {
        node->m_visible = 0;
        node->m_playerSlot = -1;
    }
}

// FUNCTION: DRIVER 0x00817F00
MinimapMarker::MinimapMarker(const MinimapMarker &src)
    : m_viewportSlot0(src.m_viewportSlot0),
      m_viewportSlot1(src.m_viewportSlot1),
      m_position(src.m_position),
      m_unk_110(src.m_unk_110),
      m_sizeXy(src.m_sizeXy),
      m_modelUid(src.m_modelUid),
      m_attachedVehicle(src.m_attachedVehicle),
      m_colourRgba8(src.m_colourRgba8),
      m_unk_138(src.m_unk_138),
      m_unk_13C(src.m_unk_13C),
      m_heading(src.m_heading),
      m_unk_144(src.m_unk_144),
      m_unk_148(src.m_unk_148),
      m_unk_150(src.m_unk_150),
      m_unk_158(src.m_unk_158),
      m_unk_15C(src.m_unk_15C),
      m_unk_160(src.m_unk_160),
      m_unk_164(src.m_unk_164),
      m_localViewportId(src.m_localViewportId),
      m_unk_16C(src.m_unk_16C),
      m_unk_170(src.m_unk_170),
      m_unk_174(src.m_unk_174),
      m_animationType(src.m_animationType),
      m_unk_17C(src.m_unk_17C),
      m_unk_180(src.m_unk_180),
      m_unk_184(src.m_unk_184),
      m_unk_188(src.m_unk_188),
      m_unk_18C(src.m_unk_18C),
      m_visible(src.m_visible),
      m_unk_191(src.m_unk_191),
      m_unk_192(src.m_unk_192),
      m_isVehicleAttached(src.m_isVehicleAttached),
      m_unk_194(src.m_unk_194),
      m_unk_195(src.m_unk_195),
      m_unk_196(src.m_unk_196),
      m_unk_197(src.m_unk_197),
      m_unk_199(src.m_unk_199),
      m_unk_19A(src.m_unk_19A) {
}

// ===========================================================================
// Part 4 - Consolidated from 000F07F1 (TU23_p2: World Markers Core, 7 funcs)
// ===========================================================================

static __forceinline Vec4 MakeVec4(float x, float y, float z, float w) {
    Vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

// FUNCTION: DRIVER 0x008149C0
void MinimapMarkerManager::DeleteWorldMarker(uint32_t markerId, bool immediate) {
    WorldMarkerNode *node = m_worldMarkerPool.Find(markerId);
    if (node != 0) {
        if (!immediate && node->m_visible != 0 && node->m_animState.m_outroType != 0) {
            if (node->m_animState.m_introState == 2) {
                node->m_animState.m_outroState = 1;
                node->m_animState.m_finishAction = 2;
            } else {
                if (node->m_animState.m_outroState != 2) {
                    node->m_animState.m_outroState = 2;
                    node->m_animState.m_startTime = -1.0f;
                }
                node->m_animState.m_introState = 0;
                node->m_animState.m_finishAction = 2;
            }
        } else {
            m_worldMarkerPool.EraseNode(WorldMarkerPoolIter(node));
        }
    }
}

// FUNCTION: DRIVER 0x008183F0
void MinimapMarkerInitView::InitViewportSlots() {
    Align8Vec2f defaultScale(1.0f, 1.0f);
    for (int32_t i = 0; i < 2; ++i) {
        AIMat44 id;
        id.SetIdentity();
        m_matA[i] = id;
        id.SetIdentity();
        m_matB[i] = id;
        m_vpColour[i] = m_colourRgba8;
        m_vpScale[i] = defaultScale;
        m_vpFloat144[i] = 0.0f;
        m_vpFlag197[i] = 0;
    }
}

// FUNCTION: DRIVER 0x008184C0
WorldMarkerPayload::WorldMarkerPayload(
    const AIMat44 *baseMat, const Vec4f *pos, const Vec4f *offset, const Vec4f *scale,
    float heading, const Vec4f *colour, MarkerModelUid modelUid,
    bool8_t visible, bool8_t flagE6, bool8_t flagE7, bool8_t flagE8,
    float fD4, float fD8, float fDC, bool8_t flagE9, bool8_t flagEA,
    int32_t animType, int32_t introType, int32_t outroType, bool8_t startOutro,
    bool8_t flagEC, bool8_t flagED, float uValue, float vValue, uint32_t unkF8, uint32_t unkFC)
    : m_baseMat(*baseMat),
      m_position(*pos),
      m_offset(*offset),
      m_scale(*scale),
      m_modelUid(modelUid),
      m_colourRgba(*colour),
      m_heading(heading),
      m_unk_0D0(0.0f),
      m_unk_0D4(fD4),
      m_unk_0D8(fD8),
      m_unk_0DC(fDC),
      m_willpower(-1),
      m_visible(visible),
      m_isVehicleAttached(0),
      m_flag_0E6(flagE6),
      m_flag_0E7(flagE7),
      m_flag_0E8(flagE8),
      m_flag_0E9(flagE9),
      m_flag_0EA(flagEA),
      m_flashEnabled(0),
      m_flag_0EC(flagEC),
      m_flag_0ED(flagED),
      m_noRollInheritance(0),
      m_uValue(uValue),
      m_vValue(vValue),
      m_unk_0F8(unkF8),
      m_unk_0FC(unkFC),
      m_animState(animType, introType, outroType) {
    if (startOutro != 0 && m_animState.m_introState == 2 && outroType != 0) {
        m_visible = 1;
        m_animState.m_outroState = 1;
        m_animState.m_finishAction = 1;
    }
    m_fadeState = 0;
    m_unk_104 = 1.0f;
    m_unk_108 = 0.0f;
}

// FUNCTION: DRIVER 0x00818710
TargetMarkerPayload::TargetMarkerPayload(
    const char *text, const Vec4f *pos, float radius, float fB8, const Vec4f *colour,
    MarkerModelUid modelUid, bool8_t visible, bool8_t showDistance, bool8_t flyFromPrompt,
    bool8_t flagFD, bool8_t zapBackPrompt, bool8_t zapBackPromptAboveCar, bool8_t hasText,
    uint32_t targetType, int32_t animType, int32_t unkEC, int32_t unkF0,
    float animParam, int32_t unkDC, bool8_t flag103)
    : m_text(text),
      m_position(*pos),
      m_modelUid(modelUid),
      m_colourRgba(*colour),
      m_radius(radius),
      m_unk_0B8(fB8),
      m_unk_0BC(0.0f),
      m_unk_0C0(0.0f),
      m_unk_0C4(-1.0f),
      m_unk_0C8(-1.0f),
      m_animParam(animParam),
      m_nameplateScale(0.6f),
      m_nameplateAlpha(1.0f),
      m_playerSlot(-1),
      m_unk_0DC(unkDC),
      m_unk_0E0(0),
      m_targetType(targetType),
      m_animationType(animType),
      m_unk_0EC(unkEC),
      m_unk_0F0(unkF0),
      m_priorityRank(2),
      m_visible(visible),
      m_isVehicleAttached(0),
      m_showDistance(showDistance),
      m_flyFromPrompt(flyFromPrompt),
      m_flag_0FC(0),
      m_flag_0FD(flagFD),
      m_zapBackPrompt(zapBackPrompt),
      m_zapBackPromptAboveCar(zapBackPromptAboveCar),
      m_flag_100(1),
      m_flag_101(0),
      m_hasText(hasText),
      m_flag_103(flag103) {
    m_screenRect = TargetVec4();
    m_screenPos = Align8Vec2f();
    if (flyFromPrompt != 0) {
        m_mat0.row3 = MakeVec4(0.0f, 0.306f, 0.1f, 1.0f);
    }
}

// FUNCTION: DRIVER 0x00818940
ShiftMarkerPayload::ShiftMarkerPayload(
    const Vec4f *pos, float radius, const Vec4f *colour, MarkerModelUid modelUid,
    bool8_t visible, int32_t animType, int32_t unk8C, int32_t unk90,
    float animParam, int32_t unk80)
    : m_position(*pos),
      m_modelUid(modelUid),
      m_colourRgba(*colour),
      m_radius(radius),
      m_unk_70(-1.0f),
      m_unk_74(-1.0f),
      m_animParam(animParam),
      m_unk_7C(-1),
      m_unk_80(unk80),
      m_unk_84(0),
      m_animationType(animType),
      m_unk_8C(unk8C),
      m_unk_90(unk90),
      m_visible(visible),
      m_isVehicleAttached(0),
      m_flag_96(1),
      m_flag_97(0) {
}

// FUNCTION: DRIVER 0x00818B00
MinimapMarkerPoolIter MinimapMarkerPoolOps::EraseMinimapNode(MinimapMarkerPoolIter it) {
    uint32_t key = it.m_node->m_key;
    uint32_t bucketIdx = key - (key / 401u) * 401u;
    MinimapMarkerNode *cur = m_buckets[bucketIdx];
    if (it.m_node == cur) {
        MinimapMarkerNode *prev = m_listHead;
        if (it.m_node != prev) {
            cur = prev->m_iterNext;
            while (cur != it.m_node) {
                prev = cur;
                cur = cur->m_iterNext;
            }
            prev->m_iterNext = cur->m_iterNext;
        } else {
            m_listHead = cur->m_iterNext;
        }
        m_buckets[bucketIdx] = cur->m_bucketNext;
    } else {
        MinimapMarkerNode *prev = cur;
        cur = cur->m_bucketNext;
        while (cur != it.m_node) {
            prev = cur;
            cur = cur->m_bucketNext;
        }
        prev->m_bucketNext = cur->m_bucketNext;
        prev->m_iterNext = cur->m_iterNext;
    }

    it.m_node = it.m_node->m_iterNext;
    cur->m_bucketNext = m_poolFreeHead;
    ++m_poolFreeCount;
    --m_activeCount;
    m_poolFreeHead = cur;
    return it;
}

// FUNCTION: DRIVER 0x00818BB0
TargetMarkerPoolIter TargetMarkerPoolOps::EraseTargetNode(TargetMarkerPoolIter it) {
    uint32_t key = it.m_node->m_key;
    uint32_t bucketIdx = key - (key / 37u) * 37u;
    TargetMarkerNode *cur = m_buckets[bucketIdx];
    if (it.m_node == cur) {
        TargetMarkerNode *prev = m_listHead;
        if (it.m_node != prev) {
            cur = prev->m_iterNext;
            while (cur != it.m_node) {
                prev = cur;
                cur = cur->m_iterNext;
            }
            prev->m_iterNext = cur->m_iterNext;
        } else {
            m_listHead = cur->m_iterNext;
        }
        m_buckets[bucketIdx] = cur->m_bucketNext;
    } else {
        TargetMarkerNode *prev = cur;
        cur = cur->m_bucketNext;
        while (cur != it.m_node) {
            prev = cur;
            cur = cur->m_bucketNext;
        }
        prev->m_bucketNext = cur->m_bucketNext;
        prev->m_iterNext = cur->m_iterNext;
    }

    it.m_node = it.m_node->m_iterNext;
    cur->m_bucketNext = m_poolFreeHead;
    ++m_poolFreeCount;
    --m_activeCount;
    m_poolFreeHead = cur;
    return it;
}

// FUNCTION: DRIVER 0x00814510 SIZE 73
void MinimapMarkerManager::SetMinimapMarkerRadius(uint32_t id, float radius) {
    MinimapMarkerNode *marker = m_minimapMarkerPool.Find(id);
    marker->m_sizeXy.x = radius;
    marker->m_sizeXy.y = radius;
}

// FUNCTION: DRIVER 0x00814680 SIZE 57
int32_t MinimapMarkerManager::GetMinimapMarkerAnimationType(uint32_t id) {
    return m_minimapMarkerPool.Find(id)->m_animationType;
}

// FUNCTION: DRIVER 0x00815200 SIZE 57
int32_t MinimapMarkerManager::GetWorldMarkerAnimationType(uint32_t id) {
    return m_worldMarkerPool.Find(id)->m_animState.m_animationType;
}

// FUNCTION: DRIVER 0x00815890 SIZE 77
void MinimapMarkerManager::SetTargetMarkerRadius(uint32_t id, float radius) {
    m_targetMarkerPool.Find(id)->m_radius = radius;
}

// FUNCTION: DRIVER 0x00815A50 SIZE 69
int32_t MinimapMarkerManager::GetTargetMarkerAnimationType(uint32_t id) {
    return m_targetMarkerPool.Find(id)->m_animationType;
}

// FUNCTION: DRIVER 0x00815B50 SIZE 87
void MinimapMarkerManager::SetTargetMarkerShowDistance(uint32_t id, bool show) {
    m_targetMarkerPool.Find(id)->m_showDistance = show;
}

// FUNCTION: DRIVER 0x00815C00 SIZE 87
void MinimapMarkerManager::SetTargetMarkerZapBackPrompt(uint32_t id, bool show) {
    m_targetMarkerPool.Find(id)->m_zapBackPrompt = show;
}

// FUNCTION: DRIVER 0x00815CB0 SIZE 87
void MinimapMarkerManager::SetTargetMarkerZapBackPromptAboveCar(uint32_t id, bool above) {
    m_targetMarkerPool.Find(id)->m_zapBackPromptAboveCar = above;
}

// FUNCTION: DRIVER 0x008161F0 SIZE 62
void MinimapMarkerManager::SetShiftMarkerRadius(uint32_t id, float radius) {
    m_shiftMarkerPool.Find(id)->m_radius = radius;
}

// FUNCTION: DRIVER 0x00816350 SIZE 57
int32_t MinimapMarkerManager::GetShiftMarkerAnimationType(uint32_t id) {
    return m_shiftMarkerPool.Find(id)->m_animationType;
}

// FUNCTION: DRIVER 0x005B5910
void Vec2f::Zero() {
    x = 0.0f;
    y = 0.0f;
}

// FUNCTION: DRIVER 0x00818DD0
template <>
template <>
TargetMarkerNode *
MarkerHashPool<TargetMarkerNode, 32, 37>::AllocNode<TargetMarkerKeyAndEntry>(
    const TargetMarkerKeyAndEntry &entry) {
    TargetMarkerNode *node = m_poolFreeHead;
    if (m_poolFreeCount != 0) {
        TargetMarkerNode *nextFree = node->m_bucketNext;
        new (&node->m_key) TargetMarkerKeyAndEntry(entry);
        --m_poolFreeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
        return node;
    }
    new (&node->m_key) TargetMarkerKeyAndEntry(entry);
    m_poolFreeHead = m_poolFreeHead + 1;
    ++m_activeCount;
    return node;
}

// FUNCTION: DRIVER 0x00818E20
template <>
template <>
ShiftMarkerNode *
MarkerHashPool<ShiftMarkerNode, 200, 211>::AllocNode<ShiftMarkerKeyAndEntry>(
    const ShiftMarkerKeyAndEntry &entry) {
    ShiftMarkerNode *node = m_poolFreeHead;
    if (m_poolFreeCount != 0) {
        ShiftMarkerNode *nextFree = node->m_bucketNext;
        new (&node->m_key) ShiftMarkerKeyAndEntry(entry);
        --m_poolFreeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
        return node;
    }
    new (&node->m_key) ShiftMarkerKeyAndEntry(entry);
    m_poolFreeHead = m_poolFreeHead + 1;
    ++m_activeCount;
    return node;
}

// FUNCTION: DRIVER 0x00818E70
CheckpointMarkerNode *
CheckpointMarkerPool::AllocNode(const CheckpointMarkerKeyAndEntry &entry) {
    CheckpointMarkerNode *node = m_poolFreeHead;
    if (m_poolFreeCount != 0) {
        CheckpointMarkerNode *nextFree = node->m_bucketNext;
        new (&node->m_key) CheckpointMarkerKeyAndEntry(entry);
        --m_poolFreeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
        return node;
    }
    new (&node->m_key) CheckpointMarkerKeyAndEntry(entry);
    m_poolFreeHead = m_poolFreeHead + 1;
    ++m_activeCount;
    return node;
}
