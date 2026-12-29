#ifndef DSF_DECOMP_AI_ROUTE_H
#define DSF_DECOMP_AI_ROUTE_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class AIRouteNode;
struct AIRoadHandle;
struct AIRouteIterator;

extern void __cdecl GameAllocator_Free(void *ptr);

class AIRoute {
public:
    AIRouteNode *m_nodes[128];   // +0x000..+0x1FF
    uint32_t     m_nodeCount;    // +0x200
    uint8_t      m_pad_204[0x2D];
    bool8_t      m_isLooping;    // +0x231
    uint8_t      m_pad_232[2];

    ~AIRoute() {
        Clear();
    }

    static void operator delete(void *p) {
        GameAllocator_Free(p);
    }

    inline AIRouteIterator End() const;

    int32_t         GetNodeCount() const;
    AIRouteIterator FindNodeByRoad(const AIRoadHandle &road, int32_t dirMode, bool8_t flag) const;
    void            SetAnchorPos(const uint32_t *pos);
    void            Clear();
    void            ComputeCornerSpeeds(float maxCornerAccel, float corneringAccuracy);
};

#define DSF_AIROUTE_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRoute, m_nodeCount) == 0x200, dsf_ai_static_assert_airoute_nodecount);
DSF_AIROUTE_STATIC_ASSERT(offsetof(AIRoute, m_isLooping) == 0x231, dsf_ai_static_assert_airoute_islooping);
#undef DSF_AIROUTE_STATIC_ASSERT

#endif
