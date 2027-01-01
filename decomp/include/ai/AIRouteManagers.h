#ifndef DSF_AI_ROUTE_MANAGERS_H
#define DSF_AI_ROUTE_MANAGERS_H

#include "common/dsf_integer_types.h"
#include "ai/PtrHandleArg.h"
#include <iterator>
#include <stddef.h>

class AIVehicleController;
class AIRoute;
class HighLevelAIRoute;
class LowLevelAIPathRequest;
class LowLevelAIDynamic;
class VehicleTrajectoryBuffer;
typedef PtrHandleArg<AIVehicleController> ControllerHandle;

struct RequestPtrArray24 {
    void    *m_items[24]; // +0x00..+0x5F
    uint32_t m_count;     // +0x60

    struct Iter {
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef void *value_type;
        typedef ptrdiff_t difference_type;
        typedef void **pointer;
        typedef void *&reference;

        void **ptr;

        void *&operator*() const { return *ptr; }
        Iter &operator++() { ++ptr; return *this; }
        Iter operator+(ptrdiff_t n) const { Iter r = { ptr + n }; return r; }
        bool operator!=(const Iter &o) const { return ptr != o.ptr; }
        bool operator==(const Iter &o) const { return ptr == o.ptr; }
    };

    Iter Begin() { Iter r = { m_items }; return r; }
    Iter End() { Iter r = { m_items + m_count }; return r; }

    __declspec(noinline) Iter Erase(Iter it);
};

struct RequestPtrArray25 {
    HighLevelAIRoute *m_items[25]; // +0x00..+0x63
    uint32_t          m_count;     // +0x64

    struct Iter {
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef HighLevelAIRoute *value_type;
        typedef ptrdiff_t difference_type;
        typedef HighLevelAIRoute **pointer;
        typedef HighLevelAIRoute *&reference;

        HighLevelAIRoute **ptr;

        HighLevelAIRoute *&operator*() const { return *ptr; }
        Iter &operator++() { ++ptr; return *this; }
        Iter operator+(ptrdiff_t n) const { Iter r = { ptr + n }; return r; }
        bool operator!=(const Iter &o) const { return ptr != o.ptr; }
        bool operator==(const Iter &o) const { return ptr == o.ptr; }
    };

    Iter Begin() { Iter r = { m_items }; return r; }
    Iter End() { Iter r = { m_items + m_count }; return r; }

    Iter Erase(Iter it); // extern 0x008F8CB0
};

class HighLevelAIRouteManager {
public:
    void             **m_vftable;       // +0x00
    RequestPtrArray25  m_activeRequests;// +0x04..+0x6B (m_count at +0x68)
    uint32_t           m_field_6C;      // +0x6C
    HighLevelAIRoute  *m_asyncTasks[1]; // +0x70
    uint8_t            m_pad_74[0x1018C];

    PtrHandleArg<HighLevelAIRoute> PeekNextPending();
    bool8_t CancelRequest(const int32_t &requestId);
    bool8_t CancelRequest(const int32_t *reqId);
    void    CancelRequest(int32_t *queryHandle);
    int32_t RequestRoute(AIVehicleController *ctrl, void *callback, uint32_t flags);
    void    OnPassedFrontNode(ControllerHandle ctrl, AIRoute *route, uint32_t passedCount);
};

class LowLevelAIPathManager {
public:
    void                  **m_vftable;       // +0x00
    LowLevelAIPathRequest  *m_pendingTasks[24]; // +0x04..+0x63
    uint32_t                m_pendingTaskCount; // +0x64
    uint32_t                m_nextRequestId; // +0x68
    LowLevelAIPathRequest  *m_activeTasks[1];// +0x6C
    uint8_t                 m_pad_70[0x61870];

    __declspec(noinline) bool8_t IsCurrentRequest(PtrHandleArg<LowLevelAIPathRequest> req) const;
    __declspec(noinline) PtrHandleArg<LowLevelAIPathRequest> FindRequestById(const int32_t &requestId);
    __declspec(noinline) bool8_t CancelRequest(const int32_t *requestId);
    int32_t SubmitRequest(AIVehicleController *ctrl, void *cb, float spliceStart, float planStart, float sampleDt, bool isReverseRecovery);
    void    BuildNetworkOrExtrapolatedTrajectory(AIVehicleController *ctrl, VehicleTrajectoryBuffer *buf, uint32_t flags);
    void    BuildLinearTrajectory(AIVehicleController *ctrl, VehicleTrajectoryBuffer *buf, float speed, uint32_t flags);
};

class LowLevelAIDynamicManager {
public:
    void              **m_vftable;       // +0x00
    LowLevelAIDynamic  *m_activeRequests[24]; // +0x04..+0x63
    uint32_t            m_activeCount; // +0x64
    LowLevelAIDynamic  *m_lastUpdated;   // +0x68
    LowLevelAIDynamic  *m_activeTasks[1];// +0x6C
    void               *m_asyncHandle;   // +0x70

    __declspec(noinline) bool8_t CancelRequest(const int32_t &requestId);
    void QueueRequest(AIVehicleController *ctrl, void *callback);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_AIRM_ASSERT
#endif
DSF_LAYOUT_ASSERT(offsetof(RequestPtrArray24, m_count) == 0x60, airm_arr24);
DSF_LAYOUT_ASSERT(offsetof(RequestPtrArray25, m_count) == 0x64, airm_arr25);
DSF_LAYOUT_ASSERT(offsetof(HighLevelAIRouteManager, m_activeRequests) == 0x04, airm_hl_arr);
DSF_LAYOUT_ASSERT(offsetof(HighLevelAIRouteManager, m_asyncTasks) == 0x70, airm_hl_async);
DSF_LAYOUT_ASSERT(sizeof(HighLevelAIRouteManager) == 0x10200, airm_hl_size);
DSF_LAYOUT_ASSERT(offsetof(LowLevelAIPathManager, m_pendingTasks) == 0x04, airm_llp_arr);
DSF_LAYOUT_ASSERT(offsetof(LowLevelAIPathManager, m_pendingTaskCount) == 0x64, airm_llp_count);
DSF_LAYOUT_ASSERT(offsetof(LowLevelAIPathManager, m_activeTasks) == 0x6C, airm_llp_active);
DSF_LAYOUT_ASSERT(sizeof(LowLevelAIPathManager) == 0x618E0, airm_llp_size);
DSF_LAYOUT_ASSERT(offsetof(LowLevelAIDynamicManager, m_activeRequests) == 0x04, airm_lld_arr);
DSF_LAYOUT_ASSERT(offsetof(LowLevelAIDynamicManager, m_activeCount) == 0x64, airm_lld_count);
DSF_LAYOUT_ASSERT(offsetof(LowLevelAIDynamicManager, m_activeTasks) == 0x6C, airm_lld_active);
DSF_LAYOUT_ASSERT(sizeof(LowLevelAIDynamicManager) == 0x74, airm_lld_size);
#ifdef DSF_LOCAL_AIRM_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_AIRM_ASSERT
#endif

#endif // DSF_AI_ROUTE_MANAGERS_H
