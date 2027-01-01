#include "cutscene/CutsceneTrackTypes.h"
#include "vehicle/VehicleDynamicsLeaves.h"

// FUNCTION: DRIVER 0x00830970
void CutsceneVehicleTrack::SetTargetVehicle(VehicleHandle vehicle) {
    DespawnVehicle();
    m_externalVehicle = vehicle.ptr;
    if (vehicle.ptr) {
        SpawnVehicle(0.0f);
    }
}

// FUNCTION: DRIVER 0x00830600
void CutsceneVehicleTrack::Activate() {
    DespawnVehicle();
    m_vehicleSpawned = false;
    CutsceneTrackBase::Activate();
}

// FUNCTION: DRIVER 0x00830B10
void CutsceneVehicleTrack::SetProperty(uint32_t index, int32_t type, const uint32_t *value) {
    if (m_isActive && m_vehicleSpawned) {
        DespawnVehicle();
        m_vehicleSpawned = false;
    }
    CutsceneTrackBase::SetProperty(index, type, value);
    SyncSpoolHook();
}

// FUNCTION: DRIVER 0x00830B50
void CutsceneVehicleTrack::SetPropertiesBulk(uint32_t count, const uint32_t *values) {
    DespawnVehicle();
    m_vehicleSpawned = false;
    CutsceneTrackBase::SetPropertiesBulk(count, values);
    SyncSpoolHook();
}

// FUNCTION: DRIVER 0x0082EE40
void CutsceneVehicleTrack::LockPowertrain() {
    if (m_gameVehicle) {
        MutableVehicleDynamicsHandle dynamics = m_gameVehicle->GetVehicleDynamics();
        if (dynamics.ptr) {
            static_cast<VehiclePowertrain *>(dynamics.ptr->GetPowertrain())->lockFlags = 0xFFFFFFFF;
        }
    }
}

// FUNCTION: DRIVER 0x0082EE70
void CutsceneVehicleTrack::UnlockPowertrain() {
    if (m_gameVehicle) {
        MutableVehicleDynamicsHandle dynamics = m_gameVehicle->GetVehicleDynamics();
        if (dynamics.ptr) {
            static_cast<VehiclePowertrain *>(dynamics.ptr->GetPowertrain())->lockFlags = 0;
        }
    }
}

// FUNCTION: DRIVER 0x0082FE50
bool CutsceneVehicleTrack::ShouldUsePlayerVehicle() {
    if (m_isPlayer) {
        int32_t player = GetEngine()->m_cutsceneDirector->m_savedPlayerVehicleSnapshot.m_modelId;
        return (!m_matchOnly || player == m_modelId) && player != -1;
    }
    return false;
}

// FUNCTION: DRIVER 0x0082FEA0
int32_t CutsceneVehicleTrack::EffectiveVehicleModel() {
    if (ShouldUsePlayerVehicle())
        return GetEngine()->m_cutsceneDirector->m_savedPlayerVehicleSnapshot.m_modelId;
    return m_modelId;
}
