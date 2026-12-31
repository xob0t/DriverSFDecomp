#ifndef DSF_VEHICLE_VEHICLE_SPEC_MANAGER_H
#define DSF_VEHICLE_VEHICLE_SPEC_MANAGER_H

#include "common/dsf_integer_types.h"
#include "common/FixedContainerOperations.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_VSM_ASSERT
#endif

extern void *VehicleProviderEDEF_Vtable[];

template <unsigned NodesByteSize>
struct ProviderRecordList {
    struct Link { Link *prev; Link *next; };

    void    *m_poolHead;             // +0x00
    uint32_t m_freeCount;            // +0x04
    uint32_t m_activeCount;          // +0x08
    uint8_t  m_nodes[NodesByteSize]; // +0x0C..+0x0C+NodesByteSize-1
    Link     m_sentinel;             // +0x0C+NodesByteSize

    __forceinline ProviderRecordList()
        : m_poolHead(m_nodes)
        , m_freeCount(0)
        , m_activeCount(0)
    {
        m_sentinel.next = &m_sentinel;
        m_sentinel.prev = &m_sentinel;
    }
};

typedef ProviderRecordList<0x21C> ProviderPrimaryList;

DSF_LAYOUT_ASSERT(offsetof(ProviderPrimaryList, m_sentinel) == 0x228, prov_list_a_sentinel);
DSF_LAYOUT_ASSERT(sizeof(ProviderPrimaryList) == 0x230, prov_list_a_size);

struct VehicleProviderBase {
    void               **m_vftable;    // +0x000
    ProviderPrimaryList  m_listA;      // +0x004..+0x233
    uint32_t             m_providerId; // +0x234
    uint32_t             m_priority;   // +0x238

    __forceinline VehicleProviderBase(uint32_t providerId, uint32_t priority, void **vftable)
        : m_listA()
        , m_providerId(providerId)
        , m_priority(priority)
    {
        m_vftable = vftable;
    }
};

DSF_LAYOUT_ASSERT(sizeof(VehicleProviderBase) == 0x23C, prov_base_size);

struct SpidPayloadMap : public ModelAudioIndex {
    __forceinline SpidPayloadMap() {
        poolHead = reinterpret_cast<Node *>(nodes);
        freeCount = 0;
        activeCount = 0;
        sentinel.next = &sentinel;
        sentinel.prev = &sentinel;
    }

    void **OperatorIndex(const int32_t *key);
};

DSF_LAYOUT_ASSERT(sizeof(SpidPayloadMap) == 0x2E4, SpidPayloadMap_size);

struct VehicleProviderEF : VehicleProviderBase {
    SpidPayloadMap m_spidMap; // +0x23C..+0x51F

    VehicleProviderEF();
    void *FindBySpid(int32_t spid);
};

struct VehicleProviderED : VehicleProviderBase {
    SpidPayloadMap m_spidMap; // +0x23C..+0x51F

    VehicleProviderED();
};

DSF_LAYOUT_ASSERT(offsetof(VehicleProviderEF, m_spidMap) == 0x23C, prov_ef_list_b);
DSF_LAYOUT_ASSERT(sizeof(VehicleProviderEF) == 0x520, prov_ef_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleProviderED) == 0x520, prov_ed_size);

struct VehicleSpecNode : public VehicleSpecIndex::Link {
    int32_t m_modelId;   // +0x08
    void   *m_specPtr;   // +0x0C
    int32_t m_lockCount; // +0x10
};

DSF_LAYOUT_ASSERT(offsetof(VehicleSpecNode, m_modelId) == 0x08, VSN_modelId);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpecNode, m_specPtr) == 0x0C, VSN_specPtr);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpecNode, m_lockCount) == 0x10, VSN_lockCount);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpecNode) == 0x14, VSN_size);

struct VehicleSpecIndexOps : public VehicleSpecIndex {
    // Same-TU non-inlined body matching 0x0086BDC0 so VC9 mod-ref IPA proves *key is read-only.
    inline __declspec(noinline) Range *EqualRange(Range *out, const int32_t *key) {
        return FindRange(out, key);
    }

    int32_t Erase(const int32_t *key);

    __forceinline Link *Find(const int32_t *key) {
        Range r;
        VehicleSpecIndex::EqualRange(&r, key);
        if (r.first != r.last) {
            return r.first;
        }
        return &sentinel;
    }

    __forceinline Link *End() {
        return &sentinel;
    }
};

DSF_LAYOUT_ASSERT(sizeof(VehicleSpecIndexOps) == 0x44C, vspec_idx_ops_size);

struct VehicleSpecResourceInfo {
    uint8_t m_pad_00[0x14];
    int32_t m_modelId; // +0x14
};

DSF_LAYOUT_ASSERT(offsetof(VehicleSpecResourceInfo, m_modelId) == 0x14, vspec_res_model_id);

class VehicleSpecManager {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual uint32_t GetModelsForCategory(uint32_t *outModels, int32_t maxCount, uint32_t categoryId) = 0; // +0x18

    uint8_t             m_pad_004[0x250]; // +0x004..+0x253
    VehicleSpecIndexOps m_specMap;        // +0x254..+0x69F

    void CreateAndInsertSpec(int32_t modelId, const VehicleSpecResourceInfo *info, int32_t variant);
    void LoadResource(const VehicleSpecResourceInfo *info);
    int32_t IsModelAvailable(int32_t modelId);
};

DSF_LAYOUT_ASSERT(offsetof(VehicleSpecManager, m_specMap) == 0x254, vspec_mgr_map);

#ifdef DSF_LOCAL_VSM_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_VSM_ASSERT
#endif

#endif // DSF_VEHICLE_VEHICLE_SPEC_MANAGER_H
