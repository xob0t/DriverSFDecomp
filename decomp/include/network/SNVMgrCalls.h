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

#endif
