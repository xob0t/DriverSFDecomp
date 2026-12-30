#ifndef DSF_DECOMP_AI_ROUTE_H
#define DSF_DECOMP_AI_ROUTE_H

#include "ai/AIVec4.h"
#include "ai/PtrHandleArg.h"
#include <stddef.h>

class AIRouteNode;
struct AIRoadHandle;
class AIRoute;
typedef PtrHandleArg<AIRouteNode> AIRouteNodeHandle;

struct AIRouteIterator {
    AIRoute *m_route;         // +0x00
    int32_t  m_nodeIndex;     // +0x04
    bool8_t  m_wrapIfLooping; // +0x08
    uint8_t  m_pad_09[3];

    AIRouteIterator() {}
    AIRouteIterator(AIRoute *r, int32_t idx, bool8_t wrap = 0)
        : m_route(r), m_nodeIndex(idx), m_wrapIfLooping(wrap) {}

    AIRouteNodeHandle GetCurrentNode() const;
    AIRouteIterator  &Advance();
    bool              operator!=(const AIRouteIterator &other) const;
    bool              Equals(const AIRouteIterator *other) const;
};

extern void __cdecl GameAllocator_Free(void *ptr);

struct AIVec4ZeroInit : public AIVec4 {
    AIVec4ZeroInit() {
        *static_cast<AIVec4 *>(this) = AIVec4(0.0f, 0.0f, 0.0f, 0.0f);
    }
};

DSF_LAYOUT_ASSERT(sizeof(AIVec4ZeroInit) == 0x10, ai_vec4_zero_init_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIVec4ZeroInit) == 4, ai_vec4_zero_init_align);
#endif

class AIRoute {
public:
    AIRouteNode *m_nodes[128];   // +0x000..+0x1FF
    uint32_t     m_nodeCount;    // +0x200
    AIVec4ZeroInit m_anchorPos;       // +0x204
    AIRouteIterator m_anchorIter;   // +0x214
    float        m_anchorLocalDist; // +0x220
    float        m_totalLength;     // +0x224
    int32_t      m_loopIndex;       // +0x228
    uint32_t     m_hash;            // +0x22C
    bool8_t      m_flag230;         // +0x230
    bool8_t      m_isLooping;    // +0x231
    uint8_t      m_pad_232[2];

    AIRoute();
    ~AIRoute() {
        Clear();
    }

    static void operator delete(void *p) {
        GameAllocator_Free(p);
    }

    inline AIRouteIterator End() const;

    AIRouteIterator GetAnchorIter() const;
    int32_t         GetNodeCount() const;
    AIRouteIterator FindNodeByRoad(const AIRoadHandle &road, int32_t dirMode, bool8_t flag) const;
    void            SetAnchorPos(const uint32_t *pos);
    void            Clear();
    void            ComputeCornerSpeeds(float maxCornerAccel, float corneringAccuracy);
};

#define DSF_AIROUTE_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRoute, m_nodeCount) == 0x200, dsf_ai_static_assert_airoute_nodecount);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRoute, m_isLooping) == 0x231, dsf_ai_static_assert_airoute_islooping);
DSF_AIROUTE_STATIC_ASSERT(sizeof(AIRouteIterator) == 0xC, AIRouteIterator_size);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRouteIterator, m_route) == 0, AIRouteIterator_m_route);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRouteIterator, m_nodeIndex) == 4, AIRouteIterator_m_nodeIndex);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRouteIterator, m_wrapIfLooping) == 8, AIRouteIterator_m_wrapIfLooping);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRoute, m_anchorPos) == 0x204, route_anchor_pos);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRoute, m_anchorIter) == 0x214, route_anchor_iter);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRoute, m_anchorLocalDist) == 0x220, route_anchor_dist);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRoute, m_totalLength) == 0x224, route_total_length);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRoute, m_loopIndex) == 0x228, route_loop_index);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRoute, m_hash) == 0x22C, route_hash);
DSF_AIROUTE_STATIC_ASSERT(sizeof(AIRoute) == 0x234, route_size);
#undef DSF_AIROUTE_STATIC_ASSERT

#endif
