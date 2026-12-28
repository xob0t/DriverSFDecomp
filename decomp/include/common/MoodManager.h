#ifndef DSF_COMMON_MOOD_MANAGER_H
#define DSF_COMMON_MOOD_MANAGER_H

#include <stddef.h>
#include "dsf_decomp.h"
#include <string.h>

struct MoodInstanceName;

struct FixedString28 {
    char     m_buf[28];
    uint32_t m_len;

    const char *c_str() {
        m_buf[m_len] = '\0';
        return m_buf;
    }

    FixedString28() : m_len(0) {}

    __forceinline FixedString28(const FixedString28 &rhs) {
        m_len = rhs.m_len;
        memcpy_s(m_buf, m_len, rhs.m_buf, m_len);
    }

    __forceinline FixedString28 &operator=(const FixedString28 &rhs) {
        memcpy_s(m_buf, rhs.m_len, rhs.m_buf, rhs.m_len);
        m_len = rhs.m_len;
        return *this;
    }
};

struct MoodBlendSlot {
    uint16_t m_a;
    uint16_t m_b;
    float    m_weight;
};

__forceinline MoodBlendSlot MakeMoodBlendSlot(uint16_t a, uint16_t b, float w) {
    MoodBlendSlot s;
    s.m_a = a;
    s.m_b = b;
    s.m_weight = w;
    return s;
}

struct MoodState {
    Vec4f         vec4_params[20];     // +0x000
    float         scalar_params[48];   // +0x140
    MoodBlendSlot blend_slots[2];      // +0x200
    float         group_weights[14];   // +0x210
    float         discrete_threshold;  // +0x248

    MoodState();
    MoodState(const MoodState &rhs);

    void ZeroAll();
};

struct MoodParams8 {
    uint32_t words[2];
};

struct MoodParams16 {
    MoodParams8 first;
    MoodParams8 second;
};

struct MoodParams20 {
    MoodParams16 prefix;
    uint32_t last;
};

struct MoodParameters {
    MoodParams20 storage;

    __forceinline MoodParameters(const MoodParameters &rhs) {
        *this = rhs;
    }

    __forceinline MoodParameters &operator=(const MoodParameters &rhs) {
        // VC9 copies the five overlapping parameter views in declaration order.
        storage.prefix = rhs.storage.prefix;
        storage = rhs.storage;
        storage.prefix = rhs.storage.prefix;
        storage.prefix.first = rhs.storage.prefix.first;
        storage.prefix.first = rhs.storage.prefix.first;
        return *this;
    }
};

#define MOOD_STATIC_ASSERT(expr, name) typedef char name[(expr) ? 1 : -1]
MOOD_STATIC_ASSERT(sizeof(MoodParams20) == 0x14, assert_mood_params_size);
#undef MOOD_STATIC_ASSERT

struct MoodEntryMeta {
    MoodParameters params;
    int32_t       mood_type;      // +0x14
    float         weight;         // +0x18
    bool8_t       is_fading_out;  // +0x1C
    bool8_t       is_finished;    // +0x1D
    uint8_t       pad_1E[2];      // +0x1E
    FixedString28 name;           // +0x20 (size 0x20)

    __declspec(noinline) MoodEntryMeta(const MoodEntryMeta &rhs);
    __declspec(noinline) MoodEntryMeta &operator=(const MoodEntryMeta &rhs);
};

struct MoodEntry {
    MoodState     state; // +0x000 (size 0x24C)
    MoodEntryMeta meta;  // +0x24C (size 0x40)
};

// =========================================================================
// Fixed-Capacity Queue & Pool Lists
// =========================================================================

struct MoodCallbackQueue {
    int32_t m_items[16]; // +0x00
    int32_t m_count;     // +0x40

    void Push(const int32_t &val);
};

template <typename T>
struct TU04PoolNode {
    TU04PoolNode<T> *prev;  // +0x00
    TU04PoolNode<T> *next;  // +0x04
    T                value; // +0x08
};

template <typename T>
struct TU04PoolSentinel {
    TU04PoolNode<T> *prev; // +0x00
    TU04PoolNode<T> *next; // +0x04
};

template <typename T, int Capacity>
struct TU04PoolStorage {
    typedef TU04PoolNode<T> Node;

    Node               *pool_free_head;  // +0x00
    uint32_t            free_count;      // +0x04
    uint32_t            active_count;    // +0x08
    uint8_t             storage[Capacity * sizeof(Node)]; // +0x0C

    __forceinline TU04PoolStorage()
        : pool_free_head(reinterpret_cast<Node *>(storage))
        , free_count(0)
        , active_count(0) {}
};

template <typename T, int Capacity>
struct TU04FixedPoolList : TU04PoolStorage<T, Capacity>, TU04PoolSentinel<T> {
    typedef TU04PoolNode<T> Node;

    __forceinline TU04FixedPoolList() {
        Node *end = End();
        this->next = end;
        this->prev = end;
    }

    TU04FixedPoolList(const TU04FixedPoolList &rhs);

    __forceinline void Clear() {
        this->pool_free_head = reinterpret_cast<Node *>(this->storage);
        this->free_count = 0;
        this->active_count = 0;
        Node *end = End();
        this->next = end;
        this->prev = end;
    }

    __forceinline Node *Begin() { return this->next; }
    __forceinline Node *End() { return reinterpret_cast<Node *>(&this->prev); }

    Node *AllocNode(const T &val);
    void Remove(const T &val);
};

struct PlayerMoodStack {
    TU04FixedPoolList<MoodEntry, 16> active_moods;          // +0x0000 (size 0x2954)
    MoodState                        blended_state;         // +0x2954 (size 0x24C)
    Vec4f                            cached_player_pos;     // +0x2BA0 (size 0x10)
    int32_t                          zap_level_primary;     // +0x2BB0
    int32_t                          zap_level_secondary;   // +0x2BB4
    bool8_t                          is_dirty;              // +0x2BB8
    bool8_t                          was_dirty_last_frame;  // +0x2BB9
    bool8_t                          in_car_camera_active;  // +0x2BBA
    bool8_t                          pause_override_active; // +0x2BBB
    float                            cached_zap_level_float;// +0x2BBC
};

// =========================================================================
// MoodManager
// =========================================================================

class MoodManager {
public:
    virtual ~MoodManager() {
        for (int i = 0; i < 2; ++i) {
            m_playerMoodStacks[i].active_moods.Clear();
        }
    }

    MoodCallbackQueue m_pendingLuaCallbacks; // +0x0004 (size 0x44)
    bool8_t           m_suppressZapMoods;    // +0x0048
    uint8_t           m_pad_0049[3];
    PlayerMoodStack   m_playerMoodStacks[2]; // +0x004C (2 * 0x2BC0)
    void             *m_replayMoodClient;    // +0x57CC

    // External methods
    void RemoveMood(const MoodInstanceName &name, float fadeTime, int32_t arg3, int32_t playerIdx);
    void SetGlobalOverrideActive(bool8_t active, int32_t playerIdx);
    void SetInCarCameraActive(bool active, int32_t playerIdx);
    bool CheckNeedsReblend(int32_t playerIdx);
    float GetEffectiveZapLevelFloat(int32_t playerIdx);
    void EvaluateAndBlendStack(MoodState *outState, int32_t playerIdx);
    void CapturePlayerPosAndZapLevel(int32_t playerIdx);
    void FlushLuaCallbacks();

    // Target methods
    void UpdateAndGetBlendedState(MoodState *outState, int32_t playerIdx);
    MoodManager *ScalarDeletingDtor(uint8_t flags);
};

#define MOOD_VIEW_STATIC_ASSERT(cond, name) typedef char assert_mood_view_##name[(cond) ? 1 : -1]
MOOD_VIEW_STATIC_ASSERT(offsetof(FixedString28, m_len) == 0x1C, name_length);
MOOD_VIEW_STATIC_ASSERT(sizeof(FixedString28) == 0x20, name_size);
MOOD_VIEW_STATIC_ASSERT(offsetof(MoodState, discrete_threshold) == 0x248, threshold);
MOOD_VIEW_STATIC_ASSERT(sizeof(MoodState) == 0x24C, state);
MOOD_VIEW_STATIC_ASSERT(offsetof(MoodEntryMeta, name) == 0x20, entry_name);
MOOD_VIEW_STATIC_ASSERT(sizeof(MoodEntryMeta) == 0x40, metadata);
MOOD_VIEW_STATIC_ASSERT(offsetof(MoodEntry, meta) == 0x24C, entry_meta);
MOOD_VIEW_STATIC_ASSERT(offsetof(MoodCallbackQueue, m_count) == 0x40, queue_count);
MOOD_VIEW_STATIC_ASSERT(sizeof(PlayerMoodStack) == 0x2BC0, stack_stride);
MOOD_VIEW_STATIC_ASSERT(sizeof(MoodManager) == 0x57D0, manager);
#undef MOOD_VIEW_STATIC_ASSERT

#endif // DSF_COMMON_MOOD_MANAGER_H
