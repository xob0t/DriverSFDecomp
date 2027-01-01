#include "vehicle/VehicleManagerLeaves.h"
#include "vehicle/VehicleActorPoolMgr.h"
#include "vehicle/VehicleComponentMgr.h"
#include "common/ClassFactoryHandle.h"

extern uint32_t __cdecl ObjectPool_GetFreeCount(int32_t poolId);
extern ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t classId);
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t classId);

// FUNCTION: DRIVER 0x008DAE10
DynamicVehicleActorHandle VehicleActorPoolMgr::AllocDynamicActor() {
    if (ObjectPool_GetFreeCount(0x47) > 0u) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0xFB);
        DynamicVehicleActor *actor = static_cast<DynamicVehicleActor *>(h.m_ptr);
        ClassFactory_GetClassInfo(0xFB);
        return DynamicVehicleActorHandle(actor);
    }
    return DynamicVehicleActorHandle(0);
}

// FUNCTION: DRIVER 0x008DAE60
CarrierVehicleActorHandle VehicleActorPoolMgr::AllocCarrierActor() {
    if (ObjectPool_GetFreeCount(0x48) > 0u) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0xFC);
        CarrierVehicleActor *actor = static_cast<CarrierVehicleActor *>(h.m_ptr);
        ClassFactory_GetClassInfo(0xFC);
        return CarrierVehicleActorHandle(actor);
    }
    return CarrierVehicleActorHandle(0);
}

template <typename HandleT, typename ObjT>
static __forceinline HandleT CreateFromFactory(uint32_t classId) {
    ClassFactoryHandle h = ClassFactory_MakeObject(classId);
    HandleT out(static_cast<ObjT *>(h.m_ptr));
    ClassFactory_GetClassInfo(classId);
    return out;
}

// FUNCTION: DRIVER 0x008E5790
LightsComponentHandle VehicleComponentMgr::AllocLightsComponent() {
    if (ObjectPool_GetFreeCount(0x50) == 0) {
        return LightsComponentHandle(0);
    }
    return CreateFromFactory<LightsComponentHandle, VehicleLightsComponent>(0x107);
}

// FUNCTION: DRIVER 0x008E57E0
TrailComponentAllocHandle VehicleComponentMgr::AllocTrailComponent() {
    if (ObjectPool_GetFreeCount(0x51) > 0) {
        return CreateFromFactory<TrailComponentAllocHandle, VehicleTrailComponent>(0x108);
    }
    return TrailComponentAllocHandle(0);
}

// FUNCTION: DRIVER 0x008E5830
PulseOverlayHandle VehicleComponentMgr::AllocPulseOverlayComponent() {
    if (ObjectPool_GetFreeCount(0x52) > 0) {
        return CreateFromFactory<PulseOverlayHandle, VehiclePulseOverlayComponent>(0x109);
    }
    return PulseOverlayHandle(0);
}

// FUNCTION: DRIVER 0x008E5880
ZapFlashComponentHandle VehicleComponentMgr::AllocZapFlashComponent() {
    if (ObjectPool_GetFreeCount(0x53) > 0) {
        return CreateFromFactory<ZapFlashComponentHandle, VehicleZapFlashComponent>(0x10A);
    }
    return ZapFlashComponentHandle(0);
}

// FUNCTION: DRIVER 0x008E58D0
AlertFxComponentHandle VehicleComponentMgr::AllocAlertFxComponent() {
    if (ObjectPool_GetFreeCount(0x54) > 0) {
        return CreateFromFactory<AlertFxComponentHandle, VehicleAlertFxComponent>(0x10B);
    }
    return AlertFxComponentHandle(0);
}

// FUNCTION: DRIVER 0x008ED400
TrailerPathBufferHandle TrailerPathPoolMgr::AllocLongBuffer() {
    if (ObjectPool_GetFreeCount(0x4E) > 0) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0x105);
        TrailerPathBufferBase *buf = static_cast<TrailerPathBufferBase *>(h.m_ptr);
        ClassFactory_GetClassInfo(0x105);
        buf->Init();
        return TrailerPathBufferHandle(buf);
    }
    return TrailerPathBufferHandle(0);
}

// FUNCTION: DRIVER 0x008ED460
TrailerPathBufferHandle TrailerPathPoolMgr::AllocShortBuffer() {
    if (ObjectPool_GetFreeCount(0x4D) > 0) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0x104);
        TrailerPathBufferBase *buf = static_cast<TrailerPathBufferBase *>(h.m_ptr);
        ClassFactory_GetClassInfo(0x104);
        buf->Init();
        return TrailerPathBufferHandle(buf);
    }
    return TrailerPathBufferHandle(0);
}
