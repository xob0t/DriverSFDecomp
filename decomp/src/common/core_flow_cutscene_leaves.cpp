#include "zap/ZapVehiclePool.h"
#include "common/FixedContainerOperations.h"
#include "common/CoreFlowCutsceneLeaves.h"
#include <string.h>

#pragma intrinsic(memcpy)

// Ubisoft Gear 3.16.00 (TU-01) was compiled with /Oy- (frame pointers preserved).
#pragma optimize("y", off)

// FUNCTION: DRIVER 0x00407000 SIZE 0x52
extern "C" uint32_t __cdecl Gear_StrLen(const char *str) {
    const char *p = str;
    while ((reinterpret_cast<uintptr_t>(p) & 3u) != 0) {
        if (*p == '\0') {
            return static_cast<uint32_t>(p - str);
        }
        ++p;
    }
    for (;;) {
        uint32_t word;
        memcpy(&word, p, sizeof(word));
        if ((((word + 0x7EFEFEFFu) ^ ~word) & 0x81010100u) == 0) {
            p += 4;
            continue;
        }
        for (int32_t i = 4; i != 0; --i) {
            if (*p == '\0') {
                return static_cast<uint32_t>(p - str);
            }
            ++p;
        }
    }
}

// FUNCTION: DRIVER 0x00402FF0
void __cdecl GearCallback_Invoke2(void (**callback)(void *, void *), void *first, void *second) {
    (*callback)(first, second);
}

// FUNCTION: DRIVER 0x00406F60
void __stdcall GearHelper_ZeroOutParam(uint32_t *outValue) {
    *outValue = 0;
}

// FUNCTION: DRIVER 0x00407D10
bool __stdcall Gear_IsValid2BitCode(uint8_t value) {
    return (value & 0xFC) == 0;
}

struct GearCallbackFlag {
    uint8_t m_pad00[5];
    bool8_t m_flag;
};
DSF_LAYOUT_ASSERT(offsetof(GearCallbackFlag, m_flag) == 5, gear_callback_flag);

// FUNCTION: DRIVER 0x004080C0
void __stdcall Gear_SetFlagByte05(GearCallbackFlag *object) {
    object->m_flag = 1;
}

// FUNCTION: DRIVER 0x004082B0
void __stdcall Array_Construct(uint8_t *array, uint32_t stride, int32_t count,
                               void (__thiscall *construct)(void *)) {
    while (--count >= 0) {
        construct(array);
        array += stride;
    }
}

// FUNCTION: DRIVER 0x00403CC0
int32_t __stdcall GearWString_CompareBufferToWCStr(const uint16_t *text, uint32_t length, const uint16_t *other) {
    while (length > 0) {
        uint16_t a = *text;
        uint16_t b = *other;
        --length;
        ++text;
        ++other;
        if (a != b) return static_cast<int32_t>(a) - static_cast<int32_t>(b);
        if (!b) return 0;
    }
    return *other ? -1 : 0;
}

#pragma optimize("y", on)

// FUNCTION: DRIVER 0x0040A760
const char * __cdecl Engine_GetBuildVersionString() {
    return "1.04.1114";
}

// FUNCTION: DRIVER 0x0085C990
FlowStateMachine::FlowStateMachine()
    : m_currentState(0),
      m_stateList(),
      m_serviceList(),
      m_pendingTransitionCmd(0),
      m_pendingTargetNode(m_stateList.End()),
      m_wrapFallbackNode(m_stateList.End()) {
}

// FUNCTION: DRIVER 0x0085DC50
AnimClipHandle::AnimClipHandle() {
}

// FUNCTION: DRIVER 0x0063EA00
LuaBindingManager::~LuaBindingManager() {
}

// FUNCTION: DRIVER 0x00846F20
AnimAssetHandle<AnimClipAsset> AnimClipBank::FindClipByIdAndRig(uint32_t clipId, const AnimRigAsset *rigAsset) const {
    for (AnimClipAsset *const *it = m_clips.Begin(); it != m_clips.End(); ++it) {
        if ((*it)->GetRigId().m_id == rigAsset->GetRigId().m_id && (*it)->GetClipId().m_id == clipId) {
            return AnimAssetHandle<AnimClipAsset>(*it);
        }
    }
    return AnimAssetHandle<AnimClipAsset>(0);
}

// FUNCTION: DRIVER 0x00847340
AnimAssetHandle<AnimRigAsset> AnimSkeletonBank::FindById(uint32_t rigId) const {
    AnimRigAsset *const *end = m_skeletons.End();
    for (AnimRigAsset *const *it = m_skeletons.Begin(); it != end; ++it) {
        if ((*it)->m_rigId == rigId) {
            return AnimAssetHandle<AnimRigAsset>(*it);
        }
    }
    return AnimAssetHandle<AnimRigAsset>(0);
}

// FUNCTION: DRIVER 0x0085C790
void FlowStateMachine::RequestNextState() {
    m_pendingTransitionCmd = 3;
    m_pendingTargetNode = m_stateList.End();
}

// FUNCTION: DRIVER 0x0085C7B0
void FlowStateMachine::RequestPreviousState() {
    m_pendingTransitionCmd = 2;
    m_pendingTargetNode = m_stateList.End();
}

// FUNCTION: DRIVER 0x0085C780
bool FlowStateMachine::HasActiveState() const {
    return m_currentState != 0;
}

// FUNCTION: DRIVER 0x0085CCB0
template <>
void FlowPoolList<void *, 12>::PushHistoryNode(void **value) {
    IntrusiveNode<void *> *node = pool_free_head;
    if (free_count) {
        IntrusiveNode<void *> *nextFree = node->prev;
        if (&node->value) node->value = *value;
        --free_count;
        pool_free_head = nextFree;
    } else {
        if (&node->value) node->value = *value;
        ++pool_free_head;
    }
    ++active_count;
    node->prev = sentinel.prev;
    node->next = End();
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x0055B230
PedestrianSlots::Slot* PedestrianSlots::Allocate() {
    return TakeFreeSlot();
}

// FUNCTION: DRIVER 0x0055B2D0
VehicleOccupantSlots::Slot* VehicleOccupantSlots::Allocate() {
    return TakeFreeSlot();
}

// FUNCTION: DRIVER 0x0055B410
CutsceneCharacterSlots::Slot* CutsceneCharacterSlots::Allocate() {
    return TakeFreeSlot();
}

// FUNCTION: DRIVER 0x0056EA20
PedSidewalkSlots::Slot* PedSidewalkSlots::Allocate() {
    return TakeFreeSlot();
}

// FUNCTION: DRIVER 0x00570110
InCarArmsTaskSlots::Slot* InCarArmsTaskSlots::Allocate() {
    return TakeFreeSlot();
}

// FUNCTION: DRIVER 0x005701B0
PedestrianTaskSlots::Slot* PedestrianTaskSlots::Allocate() {
    return TakeFreeSlot();
}

// FUNCTION: DRIVER 0x00570250
OccupantTaskSlots::Slot* OccupantTaskSlots::Allocate() {
    return TakeFreeSlot();
}

// FUNCTION: DRIVER 0x005702F0
CirclingBirdTaskSlots::Slot* CirclingBirdTaskSlots::Allocate() {
    return TakeFreeSlot();
}

// FUNCTION: DRIVER 0x004AE030
void PooledWords50::PushBack(const Value *source) {
    Append(source);
}

// FUNCTION: DRIVER 0x004FC120
void PidRecordList::PushBack(const Value *source) {
    Append(source);
}

// FUNCTION: DRIVER 0x005567D0
void CharacterPointerList::PushBack(const Value *source) {
    Append(source);
}

// FUNCTION: DRIVER 0x004D1BF0
void PooledPairs30::PushBack(const Value *source) {
    Append(source);
}

// FUNCTION: DRIVER 0x004FC180
void ProfileSyncRecords::PushBack(const Value *source) {
    Append(source);
}

// FUNCTION: DRIVER 0x0077B320
void TrafficVehicleRecords::PushBack(const Value *source) {
    Append(source);
}

// FUNCTION: DRIVER 0x0077BD30
void TrafficSlotRecords::PushBack(const Value *source) {
    Append(source);
}

// FUNCTION: DRIVER 0x00556F10 SIZE 0x49
ModelAudioIndex::Range* ModelAudioIndex::EqualRange(Range *out, const int32_t *key) {
    return FindRange(out, key);
}

// FUNCTION: DRIVER 0x007D9B60 SIZE 0x49
VehicleModelStatsIndex::Range* VehicleModelStatsIndex::EqualRange(Range *out, const int32_t *key) {
    return FindRange(out, key);
}

// FUNCTION: DRIVER 0x007EE0A0 SIZE 0x49
TrafficEventWeightIndex::Range* TrafficEventWeightIndex::EqualRange(Range *out, const int32_t *key) {
    return FindRange(out, key);
}

// FUNCTION: DRIVER 0x0086BDC0 SIZE 0x49
VehicleSpecIndex::Range* VehicleSpecIndex::EqualRange(Range *out, const int32_t *key) {
    return FindRange(out, key);
}

// FUNCTION: DRIVER 0x004CF140 SIZE 0x49
PresenceCategoryIndex::Range* PresenceCategoryIndex::EqualRange(Range *out, const uint32_t *key) {
    return FindRange(out, key);
}

// FUNCTION: DRIVER 0x004CF190 SIZE 0x49
PresenceStringIndex::Range* PresenceStringIndex::EqualRange(Range *out, const uint32_t *key) {
    return FindRange(out, key);
}

// FUNCTION: DRIVER 0x007EF8E0 SIZE 0x49
TrafficEventParamIndex::Range* TrafficEventParamIndex::EqualRange(Range *out, const uint32_t *key) {
    return FindRange(out, key);
}

// FUNCTION: DRIVER 0x00599620
template <>
void FixedPoolList<GameVehicle *, 16>::PushBack(GameVehicle *const &val) {
    IntrusiveNode<GameVehicle *> *node = pool_free_head;
    if (free_count != 0) {
        IntrusiveNode<GameVehicle *> *nextFree = node->prev;
        new (&node->value) GameVehicle *(val);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) GameVehicle *(val);
        ++pool_free_head;
    }
    ++active_count;
    IntrusiveNode<GameVehicle *> *end = reinterpret_cast<IntrusiveNode<GameVehicle *> *>(&sentinel);
    node->prev = sentinel.prev;
    node->next = end;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x00628C30
ReflectedLocalPlayerMap::Node *ReflectedLocalPlayerMap::AllocNode(const Value *src) {
    return Take(src);
}

// FUNCTION: DRIVER 0x0064E6D0
TrafficInterloperPool::Node *TrafficInterloperPool::AllocNode(const Value *src) {
    return Take(src);
}

// FUNCTION: DRIVER 0x00839910
RecordPool32::Node *RecordPool32::AllocNode(const Value *src) {
    return Take(src);
}
