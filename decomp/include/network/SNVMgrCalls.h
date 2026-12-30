#ifndef DSF_NETWORK_SNV_MGR_CALLS_H
#define DSF_NETWORK_SNV_MGR_CALLS_H

#include "common/dsf_integer_types.h"
#include "network/ObjPtrHandle.h"

class GameVehicle;
class SNV;
struct TrafficVehicleId;
template <typename T> struct WeakHandle;

// Pointer-only callers. SnoSnvManagers.h owns the manager layout.
class SNVMgr {
public:
    void **m_vftable; // +0x00
    ObjPtrHandle<SNV> FindByGameVehicle(ObjPtrHandle<GameVehicle> veh);
    void SetMigrationTypeDirect(SNV *snv, int32_t type);
    void DeleteSNVPtr(SNV *snv, int32_t reason);
    void SetMigrationType(uint32_t snvId, int32_t type);
    void DeleteSNVById(uint32_t snvId, int32_t reason);
    void OnTrafficEventRemoved(TrafficVehicleId ids);
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(offsetof(SNVMgr, m_vftable) == 0, snv_mgr_calls_vftable);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
