#include "world/ChunkProvidersAsync.h"
#include "ai/AIVec4.h"
#include <string.h>

// =========================================================================
// ShiftAsrdAtrdOwner / DynamicAtrdSpatialGrid / AsrdProvider / AtrdProvider
// =========================================================================

// FUNCTION: DRIVER 0x00488B90
bool ShiftAsrdAtrdOwner::QueryOwnedWrappers(
    uint32_t uidLo, uint32_t uidHi, const void **outBegin, const void **outEnd) {
    AsrdResourceWrapper **it = m_asrdWrappers.Begin();
    AsrdResourceWrapper **end = m_asrdWrappers.End();
    for (; it != end; ++it) {
        if ((*it)->m_header != NULL) {
            const uint32_t words[2] = { uidLo, uidHi };
            uint64_t uid;
            memcpy(&uid, words, sizeof(uid));
            if ((*it)->FindRangeByUid(uid, outBegin, outEnd)) {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00488BF0
void ShiftAsrdAtrdOwner::ClearAll() {
    m_asrdWrappers.m_size = 0;
    m_atrdWrappers.m_size = 0;
    m_dynamicAtrdGrid.Clear();
}

// FUNCTION: DRIVER 0x00488DC0
DynamicAtrdSpatialGrid::~DynamicAtrdSpatialGrid() {
}

// FUNCTION: DRIVER 0x00488E40
ObjectHandle<AsrdProvider> __cdecl AsrdProvider_Create() {
    return ObjectHandle<AsrdProvider>(new AsrdProvider());
}

// FUNCTION: DRIVER 0x00488E70
ObjectHandle<AtrdProvider> __cdecl AtrdProvider_Create() {
    return ObjectHandle<AtrdProvider>(new AtrdProvider());
}

// FUNCTION: DRIVER 0x00488EA0
ObjectHandle<AsrdResourceWrapper> AsrdProvider::AcquireWrapper() {
    ShiftAsrdAtrdOwner *owner = Engine::GetSingleton()->m_shiftAsrdAtrdOwner;
    ClassFactoryHandle factoryHandle = ClassFactory_MakeObject(0x74);
    AsrdResourceWrapper *wrapper = static_cast<AsrdResourceWrapper *>(factoryHandle.m_ptr);
    ObjectHandle<AsrdResourceWrapper> handle(wrapper);
    ClassFactory_GetClassInfo(0x74);
    owner->m_asrdWrappers.PushBack(handle.ptr);
    return ObjectHandle<AsrdResourceWrapper>(owner->m_asrdWrappers.Back());
}

// FUNCTION: DRIVER 0x00488F00 SIZE 0x1E
void AsrdProvider::RemoveWrapper(ObjectHandle<AsrdResourceWrapper> *wrapper) {
    Engine::GetSingleton()->m_shiftAsrdAtrdOwner->RemoveAsrdWrapper(wrapper);
}

// FUNCTION: DRIVER 0x00488F20
ObjectHandle<AtrdResourceWrapper> AtrdProvider::AcquireWrapper() {
    ShiftAsrdAtrdOwner *owner = Engine::GetSingleton()->m_shiftAsrdAtrdOwner;
    ClassFactoryHandle factoryHandle = ClassFactory_MakeObject(0x75);
    AtrdResourceWrapper *wrapper = static_cast<AtrdResourceWrapper *>(factoryHandle.m_ptr);
    ObjectHandle<AtrdResourceWrapper> handle(wrapper);
    ClassFactory_GetClassInfo(0x75);
    owner->m_atrdWrappers.PushBack(handle.ptr);
    return ObjectHandle<AtrdResourceWrapper>(owner->m_atrdWrappers.Back());
}

// FUNCTION: DRIVER 0x00488F90 SIZE 0x1E
void AtrdProvider::RemoveWrapper(ObjectHandle<AtrdResourceWrapper> *wrapper) {
    Engine::GetSingleton()->m_shiftAsrdAtrdOwner->RemoveAtrdWrapper(wrapper);
}

// =========================================================================
// ATRD Packed Types & Subtype Tables & HavokStreamSlice
// =========================================================================

// FUNCTION: DRIVER 0x00489050
Int16Pair AtrdPackedInt8Pair::UnpackInt16() const {
    return Int16Pair(static_cast<int16_t>(m_x), static_cast<int16_t>(m_y));
}

// FUNCTION: DRIVER 0x004890A0
void AtrdPackedU16::Set(uint16_t val) {
    m_value = val;
}

// FUNCTION: DRIVER 0x004893B0
Vec4fVal AtrdPackedColor565::UnpackVec4() const {
    uint16_t u = m_packed;
    Vec4fVal out;
    out = Vec4fVal(
        static_cast<float>(static_cast<uint16_t>(u >> 11)) / 31.0f,
        static_cast<float>((u >> 5) & 0x3F) / 63.0f,
        static_cast<float>(u & 0x1F) / 31.0f,
        1.0f);
    return out;
}

// FUNCTION: DRIVER 0x004894D0
Vec4fVal AtrdPackedScale10x3::UnpackVec4() const {
    uint32_t combined = (static_cast<uint32_t>(m_hi) << 16) | m_lo;
    float fx = static_cast<float>(((combined >> 20) & 0x3FFu) * 20u) / 1023.0f;
    float fy = static_cast<float>(((combined >> 10) & 0x3FFu) * 20u) / 1023.0f;
    float fz = static_cast<float>((combined & 0x3FFu) * 20u) / 1023.0f;
    Vec4fVal out;
    out = Vec4fVal(fx * fx, fy * fy, fz * fz, 0.0f);
    return out;
}

// FUNCTION: DRIVER 0x00489940
Mat44fEx *AtrdPackedQuat::UnpackRotationMat4(Mat44fEx *outMat) const {
    Vec4f quat;
    Quat_UnpackSmallestThree32(&quat, (static_cast<uint32_t>(m_hi) << 16) | m_lo);
    AIVec4 trans;
    trans = AIVec4(0.0f, 0.0f, 0.0f, 1.0f);
    outMat->FromQuatAndTranslation(&quat, &trans);
    return outMat;
}

// FUNCTION: DRIVER 0x00489B00 SIZE 0xD4
__declspec(noinline) uint32_t __cdecl AtrdType_GetSubtypeBaseId(uint32_t attrType) {
    switch (attrType) {
    case 0:  return 1;
    case 1:  return 0x65;
    case 2:  return 0xC9;
    case 3:  return 0x12D;
    case 4:  return 0x191;
    case 5:  return 0x1F5;
    case 6:  return 0x259;
    case 7:  return 0x2BD;
    case 8:  return 0x321;
    case 9:  return 0x385;
    case 10: return 0x3E9;
    case 11: return 0x44D;
    case 12: return 0x4B1;
    case 13: return 0x515;
    case 14: return 0x579;
    case 15: return 0x5DD;
    case 16: return 0x641;
    case 17: return 0x6A5;
    case 18: return 0x709;
    default: return 0;
    }
}

// FUNCTION: DRIVER 0x00489BE0 SIZE 0xD4
__declspec(noinline) uint32_t __cdecl AtrdType_GetSubtypeEndId(uint32_t attrType) {
    switch (attrType) {
    case 0:  return 1;
    case 1:  return 0x68;
    case 2:  return 0xD0;
    case 3:  return 0x12D;
    case 4:  return 0x191;
    case 5:  return 0x1F5;
    case 6:  return 0x25A;
    case 7:  return 0x2BD;
    case 8:  return 0x324;
    case 9:  return 0x385;
    case 10: return 0x3EA;
    case 11: return 0x44D;
    case 12: return 0x4B1;
    case 13: return 0x529;
    case 14: return 0x579;
    case 15: return 0x5E0;
    case 16: return 0x641;
    case 17: return 0x6A5;
    case 18: return 0x723;
    default: return 0;
    }
}

// FUNCTION: DRIVER 0x00489CC0
void HavokStreamSlice::Init(float x, float y, float z) {
    m_vec = Vec4fVal(x, y, z, 0.0f);
}

// =========================================================================
// ParticleSystem / LevelChunkLoader / VehicleSpec / Core Services
// =========================================================================

// FUNCTION: DRIVER 0x0048A590
void ParticleSystemPackageHandle::ReloadPackage(uint32_t arg) {
    m_package->ReloadPackage(arg);
}

// FUNCTION: DRIVER 0x0048AEB0
void LevelChunkLoader::UnloadCoreArchives() {
    Engine::GetSingleton()->m_asyncFChunkLoader->ReleaseRequest(&m_coreRequest);
}

// FUNCTION: DRIVER 0x0048AEE0
bool __cdecl AsyncFChunkLoader_IsIdle() {
    return Engine::GetSingleton()->m_asyncFChunkLoader->m_isTaskEnqueued == 0;
}

// FUNCTION: DRIVER 0x0048AF10
void __cdecl VehicleSpec_GetModelNameOrUnknown(uint32_t modelId, char *dst, uint32_t dstSize) {
    const VsctRecord *rec = Engine::GetSingleton()->GetVehicleProvider()->HasModelInfo(modelId);
    if (rec == NULL) {
        Str_CopySafe(dst, dstSize, "unknown");
        return;
    }
    Str_CopySafe(dst, dstSize, rec->name);
}

// FUNCTION: DRIVER 0x0048AF70
LevelChunkLoader::LevelChunkLoader() {
    MountCoreArchives();
}

// FUNCTION: DRIVER 0x0048AF80
LevelChunkLoader::~LevelChunkLoader() {
    Engine::GetSingleton()->m_worldAudioZoneService->Shutdown();
    Engine_DestroySlot_WorldAudioZoneService(0x9A);
    Engine_DestroyServiceSlot(0x68);
    Engine_DestroyServiceSlot(0x1E);
    Engine_DestroyServiceSlot(0xBF);
    Engine_DestroyIntrusiveListServiceSlot(0xC0);
    Engine_DestroyServiceSlot(0xC1);
    Engine_DestroyServiceSlot(0xC3);
    Engine_DestroyServiceSlot(0xC4);
    Engine_DestroyServiceSlot(0xC5);
    Engine_DestroyTrivialServiceSlot(0xC8);
    Engine_DestroyServiceSlot(0xC7);
    Engine_DestroyPodServiceSlot(0xD6);
    Engine_DestroySlot_ExplosionManager(0xD7);
    Engine_DestroyServiceSlot(0xC9);
    Engine_DestroyServiceSlot(0xF0);
    Engine_DestroyServiceSlot(0x77);
    Engine_DestroyServiceSlot(0x4B);
    Engine_DestroyServiceSlot(0x4A);
    Engine_DestroyTrivialServiceSlot(0x7C);
}

template <typename T>
static __forceinline void ReleaseEngineServiceSlotImpl(int32_t slotIndex) {
    T *obj = static_cast<T *>(Engine::GetSingleton()->m_serviceSlots[slotIndex]);
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~T();
        ClassFactory_FreeObject(classId, obj);
    } else {
        if (obj != NULL) {
            obj->~T();
            operator delete(obj);
        }
    }
    Engine::GetSingleton()->m_serviceSlots[slotIndex] = NULL;
}

// FUNCTION: DRIVER 0x0048B060
__declspec(noinline) void __cdecl Engine_DestroySlot_WorldAudioZoneService(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<WorldAudioZoneService>(slotIndex);
}

// FUNCTION: DRIVER 0x0048B0E0
__declspec(noinline) void __cdecl Engine_DestroySlot_ExplosionManager(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<ExplosionManager>(slotIndex);
}

// FUNCTION: DRIVER 0x0048B190
__declspec(noinline) void __cdecl Engine_DestroyPodServiceSlot(int32_t slotIndex) {
    void *obj = Engine::GetSingleton()->m_serviceSlots[slotIndex];
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        ClassFactory_FreeObject(classId, obj);
    } else if (obj != NULL) {
        operator delete(obj);
    }
    Engine::GetSingleton()->m_serviceSlots[slotIndex] = NULL;
}

// =========================================================================
// AsyncFChunkLoader & FixedPtrVector8 & StdRemove*
// =========================================================================

// FUNCTION: DRIVER 0x0048B200
AsyncFChunkLoader::~AsyncFChunkLoader() {
    LoadingPump_WaitForAsyncSpoolQueue();
}

// FUNCTION: DRIVER 0x0048B220
AsyncFChunkLoader::AsyncFChunkLoader()
    : m_activeRequest(NULL),
      m_isTaskEnqueued(0) {
}

// FUNCTION: DRIVER 0x0048B250
ObjectHandle<ChunkBatchLoader> AsyncFChunkLoader::CreateRequest(FChunkRequestFlags flags) {
    ClassFactoryHandle factoryHandle = ClassFactory_MakeObject(0x80);
    ChunkBatchLoader *req = static_cast<ChunkBatchLoader *>(factoryHandle.m_ptr);
    ObjectHandle<ChunkBatchLoader> handle(req);
    ClassFactory_GetClassInfo(0x80);
    handle.ptr->SetCompletionCallback(&m_chunkReader, flags.m_flags);
    m_allRequests.PushBack(handle.ptr);
    return ObjectHandle<ChunkBatchLoader>(handle.ptr);
}

// FUNCTION: DRIVER 0x0048B2B0
bool AsyncFChunkLoader::IsRequestLoaded(const ChunkBatchLoader *request) const {
    return std::find(m_pendingLoadQueue.Begin(), m_pendingLoadQueue.End(), request)
               == m_pendingLoadQueue.End()
        && request != m_activeRequest;
}

// FUNCTION: DRIVER 0x0048B300
void __cdecl AsyncFChunkLoader_DestroyRequestFromList(
    FixedArray<ChunkBatchLoader *, 8> *list, ObjectHandle<ChunkBatchLoader> *request) {
    ChunkBatchLoader **it = std::find(list->Begin(), list->End(), request->ptr);
    list->Erase(it);
    ChunkBatchLoader *obj = request->ptr;
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~ChunkBatchLoader();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
}

// FUNCTION: DRIVER 0x0048B380
void AsyncFChunkLoader::SubmitRequest(ChunkBatchLoader *request) {
    if (request != NULL) {
        m_pendingLoadQueue.PushBack(request);
        if (!m_isTaskEnqueued) {
            m_isTaskEnqueued = 1;
            Engine::GetSingleton()->m_asyncSpoolTaskQueue->EnqueueTask(
                ObjectHandle<IAsyncSpoolTask>(this));
        }
    }
}

// FUNCTION: DRIVER 0x0048B5C0
template <>
FixedArrayIter<ChunkBatchLoader *> FixedArray<ChunkBatchLoader *, 8>::EraseRange(
    FixedArrayIter<ChunkBatchLoader *> first, FixedArrayIter<ChunkBatchLoader *> last) {
    ChunkBatchLoader **src = last.m_ptr;
    ChunkBatchLoader **dst = first.m_ptr;
    ChunkBatchLoader **end = Data() + m_size;
    for (; src != end; ++src, ++dst) {
        *dst = *src;
    }
    m_size -= static_cast<uint32_t>(src - dst);
    return first;
}

// FUNCTION: DRIVER 0x0048B640
__declspec(noinline) PodPtrIter<PodHandle<ChunkBatchLoader> > __cdecl StdRemoveCopy_Ptr(
    PodPtrIter<PodHandle<ChunkBatchLoader> > first,
    PodPtrIter<PodHandle<ChunkBatchLoader> > last,
    PodPtrIter<PodHandle<ChunkBatchLoader> > dest,
    PodHandle<ChunkBatchLoader> val,
    UncheckedIteratorTag) {
    for (; first != last; ++first) {
        PodHandle<ChunkBatchLoader> cur = *first;
        if (val.ptr != cur.ptr) {
            *dest++ = *first;
        }
    }
    return dest;
}

// FUNCTION: DRIVER 0x0048B680
AsyncFChunkLoader *AsyncFChunkLoader::ScalarDeletingDtor(uint8_t flags) {
    this->AsyncFChunkLoader::~AsyncFChunkLoader();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

static inline PodPtrIter<PodHandle<ChunkBatchLoader> > FindChunkBatchPtr(
    PodPtrIter<PodHandle<ChunkBatchLoader> > first,
    PodPtrIter<PodHandle<ChunkBatchLoader> > last,
    PodHandle<ChunkBatchLoader> val) {
    for (; first != last; ++first) {
        if (val == *first) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x0048B6C0
PodPtrIter<PodHandle<ChunkBatchLoader> > __cdecl StdRemove_Ptr(
    PodPtrIter<PodHandle<ChunkBatchLoader> > first,
    PodPtrIter<PodHandle<ChunkBatchLoader> > last,
    PodHandle<ChunkBatchLoader> val) {
    first = FindChunkBatchPtr(first, last, val);
    if (first != last) {
        PodPtrIter<PodHandle<ChunkBatchLoader> > next = first;
        UncheckedIteratorTag tag;
        tag.m_dummy = 0;
        return StdRemoveCopy_Ptr(++next, last, first, val, tag);
    }
    return first;
}

// =========================================================================
// ResourceRegistry / JnrProvider / GepmProvider / BillProvider
// =========================================================================

// FUNCTION: DRIVER 0x0048B8C0
__declspec(noinline) void ResourceRegistry::DispatchAdd(ObjectHandle<IResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 0;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x0048B940
ObjectHandle<JnrResourceWrapper> JnrProvider::AcquireWrapper() {
    ClassFactoryHandle factoryHandle = ClassFactory_MakeObject(0x6F);
    JnrResourceWrapper *wrapper = static_cast<JnrResourceWrapper *>(factoryHandle.m_ptr);
    ObjectHandle<JnrResourceWrapper> handle(wrapper);
    ClassFactory_GetClassInfo(0x6F);
    m_wrappers.PushBack(handle.ptr);
    return ObjectHandle<JnrResourceWrapper>(static_cast<JnrResourceWrapper *>(m_wrappers.Back()));
}

// FUNCTION: DRIVER 0x0048B990
void JnrResourceWrapper::LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex) {
    if (chunkReader->GetVersion(entryIndex) == 7) {
        m_data = Jnr_ParsePayload(chunkReader->GetPtr(entryIndex));
    }
    Engine::GetSingleton()->m_jnrProvider->DispatchAdd(ObjectHandle<IResourceWrapper>(this));
}

// FUNCTION: DRIVER 0x0048BA20
ObjectHandle<JnrProvider> __cdecl JnrProvider_Create() {
    return ObjectHandle<JnrProvider>(new JnrProvider());
}

// FUNCTION: DRIVER 0x0048BA80
__declspec(noinline) void GepmProvider::DispatchAdd(ObjectHandle<GepmResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 0;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x0048BAD0
void GepmProvider::DispatchRemove(ObjectHandle<GepmResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 1;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x0048BB50
ObjectHandle<GepmResourceWrapper> GepmProvider::AcquireWrapper() {
    ClassFactoryHandle factoryHandle = ClassFactory_MakeObject(0x6E);
    GepmResourceWrapper *wrapper = static_cast<GepmResourceWrapper *>(factoryHandle.m_ptr);
    ObjectHandle<GepmResourceWrapper> handle(wrapper);
    ClassFactory_GetClassInfo(0x6E);
    m_wrappers.PushBack(handle.ptr);
    return ObjectHandle<GepmResourceWrapper>(m_wrappers.Back());
}

// FUNCTION: DRIVER 0x0048BBA0
void GepmProvider::RemoveWrapper(ObjectHandle<GepmResourceWrapper> *wrapper) {
    GepmResourceWrapper **it = std::find(m_wrappers.Begin(), m_wrappers.End(), wrapper->ptr);
    m_wrappers.Erase(it);
    GepmResourceWrapper *obj = wrapper->ptr;
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~GepmResourceWrapper();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
}

// FUNCTION: DRIVER 0x0048BC40
void GepmResourceWrapper::LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex) {
    if (chunkReader->GetVersion(entryIndex) == 5) {
        GepmChunkHeader *hdr = static_cast<GepmChunkHeader *>(chunkReader->GetPtr(entryIndex));
        hdr->m_offset += reinterpret_cast<uint32_t>(hdr);
        m_id = hdr->m_id;
        m_parsed = Gepm_ParsePayload(hdr->m_ptr);
    }
    PhysicsWorld_RegisterGepm(g_PhysicsWorldHandle, m_parsed, m_id);
    Engine::GetSingleton()->m_gepmProvider->DispatchAdd(ObjectHandle<GepmResourceWrapper>(this));
}

// FUNCTION: DRIVER 0x0048BD10
ObjectHandle<GepmProvider> __cdecl GepmProvider_Create() {
    return ObjectHandle<GepmProvider>(new GepmProvider());
}

// FUNCTION: DRIVER 0x0048BD60
void BillProvider::ReleaseSharedWrapper(void *wrapper) {
}

// FUNCTION: DRIVER 0x00858690
PodPtrIter<IResourceWrapper *> __cdecl ResourceWrapperArray_FindFirstReady(
    PodPtrIter<IResourceWrapper *> first,
    PodPtrIter<IResourceWrapper *> last,
    IsResourceWrapperReady pred) {
    for (; first != last; ++first) {
        if (pred(*first)) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x008586D0
PodPtrIter<IResourceWrapper *> __cdecl ResourceWrapperArray_CompactPending(
    PodPtrIter<IResourceWrapper *> first,
    PodPtrIter<IResourceWrapper *> last,
    PodPtrIter<IResourceWrapper *> dst,
    IsResourceWrapperReady pred,
    UncheckedIteratorTag) {
    for (; first != last; ++first) {
        if (!pred(*first)) {
            *dst++ = *first;
        }
    }
    return dst;
}
