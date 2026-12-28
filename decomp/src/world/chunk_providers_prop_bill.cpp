#include "world/ChunkProvidersPropBill.h"

// =========================================================================
// Group 1: BILL Provider & Position Map (0x0048BD70 .. 0x0048C130)
// =========================================================================

// FUNCTION: DRIVER 0x0048BD70
ObjectHandle<BillResourceWrapper> BillProvider::AcquireSharedWrapper() {
    return ObjectHandle<BillResourceWrapper>(&m_sharedWrapper);
}

// FUNCTION: DRIVER 0x0048BDF0
void BillProvider::DispatchAdd(ObjectHandle<BillResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 0;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x0048BE40
void BillProvider::DispatchRemove(ObjectHandle<BillResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 1;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x0048BEB0
__declspec(noinline) bool BillResourceWrapper::GetBillboardPosition(int16_t id, Vec4f *outPos) {
    BillPositionLink *found = m_positionMap.Find(&id);
    if (found != m_positionMap.End()) {
        *outPos = static_cast<BillPositionNode *>(found)->value.m_value;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0048BF20
bool BillProvider::GetBillboardPosition(int16_t id, Vec4f *outPos) {
    if (m_sharedWrapper.m_positionMap.m_activeCount <= 0) {
        return false;
    }
    return m_sharedWrapper.GetBillboardPosition(id, outPos);
}

// FUNCTION: DRIVER 0x0048C050
__declspec(noinline) BillPositionRange BillPositionMap::EqualRange(const int16_t *key) {
    BillPositionLink *lo = m_sentinel.next;
    BillPositionLink *endNode = End();
    while (lo != endNode && static_cast<BillPositionNode *>(lo)->value.m_key < *key) {
        lo = lo->next;
    }
    BillPositionLink *hi = lo;
    while (hi != endNode && !(*key < static_cast<BillPositionNode *>(hi)->value.m_key)) {
        hi = hi->next;
    }
    return BillPositionRange(lo, hi);
}

// FUNCTION: DRIVER 0x0048C130
ObjectHandle<BillProvider> __cdecl BillProvider_Create() {
    return ObjectHandle<BillProvider>(new BillProvider());
}

// =========================================================================
// Group 2: GEBI & GRTD Resource Wrappers & Registries
// =========================================================================

// FUNCTION: DRIVER 0x0048C180
uint32_t GebiResourceWrapper::GetType() {
    return 0x49424547u;
}

// FUNCTION: DRIVER 0x0048C190
__declspec(noinline) void GebiProvider::DispatchAdd(ObjectHandle<GebiResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 0;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x0048C1E0
__declspec(noinline) void GebiProvider::DispatchRemove(ObjectHandle<GebiResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 1;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x0048C230
ObjectHandle<GebiResourceWrapper> __cdecl GebiResourceWrapper_Create() {
    return ObjectHandle<GebiResourceWrapper>(new GebiResourceWrapper());
}

// FUNCTION: DRIVER 0x0048C260
ObjectHandle<GebiResourceWrapper> GebiProvider::AcquireWrapper() {
    GebiResourceWrapper *wrapper;
    ClassFactory_MakeObject(&wrapper, 0x70);
    ObjectHandle<GebiResourceWrapper> handle(wrapper);
    ClassFactory_GetClassInfo(0x70);
    m_wrappers.PushBack(handle.ptr);
    return ObjectHandle<GebiResourceWrapper>(m_wrappers.Back());
}

// FUNCTION: DRIVER 0x0048C2B0
void GebiResourceWrapper::LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex) {
    GebiChunkHeader *hdr = static_cast<GebiChunkHeader *>(chunkReader->GetPtr(entryIndex));
    int32_t ver = chunkReader->GetVersion(entryIndex);
    switch (ver) {
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        m_data = hdr;
        hdr->m_offset04 += reinterpret_cast<uint32_t>(hdr);
        if (ver >= 11) {
            hdr->m_offset20 += reinterpret_cast<uint32_t>(hdr);
            hdr->m_flags0C |= 0x8000u;
        }
        if (ver >= 16) {
            hdr->m_offset24 += reinterpret_cast<uint32_t>(hdr);
            hdr->m_offset28 += reinterpret_cast<uint32_t>(hdr);
        }
        break;
    }
    Engine::GetSingleton()->m_gebiProvider->DispatchAdd(ObjectHandle<GebiResourceWrapper>(this));
    Gebi_PostLoadNotify();
}

// FUNCTION: DRIVER 0x0048C330
void GebiResourceWrapper::UnloadAndDispatchRemove() {
    Engine::GetSingleton()->m_gebiProvider->DispatchRemove(ObjectHandle<GebiResourceWrapper>(this));
    m_data = NULL;
}

// FUNCTION: DRIVER 0x0048C3A0
uint32_t GrtdResourceWrapper::GetType() {
    return 0x44545247u;
}

// FUNCTION: DRIVER 0x0048C3B0
ObjectHandle<GrtdResourceWrapper> __cdecl GrtdResourceWrapper_Create() {
    return ObjectHandle<GrtdResourceWrapper>(new GrtdResourceWrapper());
}

// FUNCTION: DRIVER 0x0048C3E0
ObjectHandle<GrtdResourceWrapper> GrtdProvider::AcquireWrapper() {
    GrtdResourceWrapper *wrapper;
    ClassFactory_MakeObject(&wrapper, 0x71);
    ObjectHandle<GrtdResourceWrapper> handle(wrapper);
    ClassFactory_GetClassInfo(0x71);
    m_wrappers.PushBack(handle.ptr);
    return ObjectHandle<GrtdResourceWrapper>(static_cast<GrtdResourceWrapper *>(m_wrappers.Back()));
}

// FUNCTION: DRIVER 0x0048C430
void GebiProvider::RemoveWrapper(ObjectHandle<GebiResourceWrapper> *wrapper) {
    GebiResourceWrapper **it = std::find(m_wrappers.Begin(), m_wrappers.End(), wrapper->ptr);
    m_wrappers.Erase(it);
    GebiResourceWrapper *obj = wrapper->ptr;
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~GebiResourceWrapper();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
}

// FUNCTION: DRIVER 0x0048C4C0
void GrtdResourceWrapper::LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex) {
    void *data = chunkReader->GetPtr(entryIndex);
    uint8_t ver = chunkReader->GetVersion(entryIndex);
    if (ver >= 1 && ver <= 3) {
        m_data = data;
    }
    Engine::GetSingleton()->m_grtdProvider->DispatchAdd(ObjectHandle<IResourceWrapper>(this));
}

// FUNCTION: DRIVER 0x0048C520
void GrtdResourceWrapper::UnloadAndDispatchRemove() {
    Engine::GetSingleton()->m_grtdProvider->DispatchRemove(ObjectHandle<IResourceWrapper>(this));
    m_data = NULL;
}

// =========================================================================
// Group 3: Lua Vehicle Model Availability (0x0048C580 .. 0x0048C630)
// =========================================================================

// FUNCTION: DRIVER 0x0048C580
__declspec(noinline) void LuaVehicleAvailabilityHelper::PushVehicleModelAvailabilityEntry(
    const VsctRecord *rec, const char *paradigm) {
    lua_pushnumber(g_lua_State, static_cast<float>(rec->spoolId));
    lua_createtable(g_lua_State, 0, 0);
    lua_pushstring(g_lua_State, "name");
    lua_pushstring(g_lua_State, rec->name);
    lua_settable(g_lua_State, -3);
    lua_pushstring(g_lua_State, "paradigm");
    lua_pushstring(g_lua_State, paradigm);
    lua_settable(g_lua_State, -3);
    lua_settable(g_lua_State, -3);
}

// FUNCTION: DRIVER 0x0048C630 SIZE 0x75
void LuaVehicleAvailabilityHelper::PopulateVehiclesAvailableGlobal() {
    lua_createtable(g_lua_State, 0, 0);
    for (int32_t i = 0; i < 0x130; ++i) {
        const VsctRecord *rec = Engine::GetSingleton()->GetVehicleProvider()->HasModelInfo(i);
        if (rec != NULL) {
            PushVehicleModelAvailabilityEntry(rec, "racer");
        }
    }
    lua_setfield(g_lua_State, LUA_GLOBALSINDEX, "vehiclesAvailable");
}

// =========================================================================
// Group 4: PropHandle / PropUid64 / PropLuaWatchManager / StaticPropInstance
// =========================================================================

// FUNCTION: DRIVER 0x0048C790
PropHandle::PropHandle() : m_activeFlag(0) {
}

static inline int32_t PropUid64_Equal(const PropUid64 *a, const PropUid64 *b) {
    if (a->m_lo == b->m_lo && a->m_hi == b->m_hi) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0048C7A0
bool __cdecl PropUid64_NotEqual(const PropUid64 *a, const PropUid64 *b) {
    return !static_cast<bool8_t>(PropUid64_Equal(a, b));
}

// FUNCTION: DRIVER 0x0048C990
int32_t PropLuaWatchManager::RemoveWatchByCallbackAndContext(int32_t callbackRef, int32_t contextId) {
    int32_t removed = 0;
    lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, callbackRef);
    for (PropLuaWatchLink *link = m_watchPool.m_sentinel.next; link != &m_watchPool.m_sentinel; link = link->next) {
        PropLuaWatchNode *it = static_cast<PropLuaWatchNode *>(link);
        if (it->value.m_contextId == contextId) {
            lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, it->value.m_luaCallbackRef);
            bool eq = (lua_rawequal(g_lua_State, -1, -2) == 1);
            lua_settop(g_lua_State, -2);
            if (eq) {
                luaL_unref(g_lua_State, LUA_REGISTRYINDEX, it->value.m_luaCallbackRef);
                m_watchPool.RemoveByLuaRef(&it->value);
                lua_settop(g_lua_State, -2);
                removed = 1;
                break;
            }
        }
    }
    lua_settop(g_lua_State, -2);
    return removed;
}

// FUNCTION: DRIVER 0x0048CA80
int32_t PropLuaWatchManager::RemoveWatchByCallbackAndHandle(
    int32_t callbackRef, const PropUid64 *handle) {
    int32_t removed = 0;
    lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, callbackRef);
    for (PropLuaWatchLink *link = m_watchPool.m_sentinel.next; link != &m_watchPool.m_sentinel; link = link->next) {
        PropLuaWatchNode *it = static_cast<PropLuaWatchNode *>(link);
        if (it->value.m_runtimePropHandle.m_lo == handle->m_lo &&
            it->value.m_runtimePropHandle.m_hi == handle->m_hi) {
            lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, it->value.m_luaCallbackRef);
            bool eq = (lua_rawequal(g_lua_State, -1, -2) == 1);
            lua_settop(g_lua_State, -2);
            if (eq) {
                luaL_unref(g_lua_State, LUA_REGISTRYINDEX, it->value.m_luaCallbackRef);
                m_watchPool.RemoveByLuaRef(&it->value);
                lua_settop(g_lua_State, -2);
                removed = 1;
                break;
            }
        }
    }
    lua_settop(g_lua_State, -2);
    return removed;
}

// FUNCTION: DRIVER 0x0048CB80
int32_t PropLuaWatchManager::RemoveChildPropCreateWatch(int32_t callbackRef) {
    int32_t count = 0;
    lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, callbackRef);
    bool found;
    do {
        found = false;
        for (PropLuaWatchLink *link = m_watchPool.m_sentinel.next; link != &m_watchPool.m_sentinel; link = link->next) {
            PropLuaWatchNode *it = static_cast<PropLuaWatchNode *>(link);
            lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, it->value.m_luaCallbackRef);
            bool eq = (lua_rawequal(g_lua_State, -1, -2) == 1);
            lua_settop(g_lua_State, -2);
            if (eq) {
                luaL_unref(g_lua_State, LUA_REGISTRYINDEX, it->value.m_luaCallbackRef);
                m_watchPool.RemoveByLuaRef(&it->value);
                ++count;
                found = true;
                break;
            }
        }
    } while (found);
    lua_settop(g_lua_State, -2);
    return count;
}

// FUNCTION: DRIVER 0x0048CE70
int32_t PropLuaWatchManager::AddSpatialWatch(
    int32_t callbackRef,
    int32_t contextId,
    uint64_t spatialFilter,
    const Vec4f *pos,
    float radius,
    const PropUid64 *modelUid) {
    if (m_watchPool.m_activeCount >= 128) {
        return 0;
    }
    lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, callbackRef);
    PropLuaWatchEntry entry;
    entry.m_luaCallbackRef = luaL_ref(g_lua_State, LUA_REGISTRYINDEX);
    entry.m_contextId = contextId;
    entry.m_spatialFilter = spatialFilter;
    entry.m_position = *pos;
    entry.m_radius = radius;
    entry.m_modelUid = *modelUid;
    entry.m_runtimePropHandle.m_lo = g_InvalidPropHandleLo;
    entry.m_runtimePropHandle.m_hi = g_InvalidPropHandleHi;
    entry.m_isChildPropCreateWatch = 0;
    m_watchPool.PushBack(&entry);
    return 1;
}

// FUNCTION: DRIVER 0x0048CF40
int32_t PropLuaWatchManager::AddHandleWatch(int32_t callbackRef, const PropUid64 *handle) {
    if (m_watchPool.m_activeCount >= 128) {
        return 0;
    }
    lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, callbackRef);
    PropLuaWatchEntry entry;
    entry.m_luaCallbackRef = luaL_ref(g_lua_State, LUA_REGISTRYINDEX);
    entry.m_runtimePropHandle = *handle;
    entry.m_spatialFilter = ~0ULL;
    entry.m_isChildPropCreateWatch = 0;
    m_watchPool.PushBack(&entry);
    return 1;
}

// FUNCTION: DRIVER 0x0048CFC0
bool PropLuaWatchManager::AddChildPropCreateWatch(int32_t callbackRef) {
    if (m_watchPool.m_activeCount >= 128) {
        return false;
    }
    lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, callbackRef);
    PropLuaWatchEntry entry;
    entry.m_runtimePropHandle.m_lo = 0;
    entry.m_runtimePropHandle.m_hi = 0;
    entry.m_luaCallbackRef = luaL_ref(g_lua_State, LUA_REGISTRYINDEX);
    entry.m_isChildPropCreateWatch = 1;
    m_watchPool.PushBack(&entry);
    return true;
}

// FUNCTION: DRIVER 0x0048D060 SIZE 0xB4
__declspec(noinline) PropLuaWatchManager::~PropLuaWatchManager() {
    for (PropLuaWatchLink *link = m_watchPool.m_sentinel.next; link != &m_watchPool.m_sentinel; link = link->next) {
        PropLuaWatchNode *it = static_cast<PropLuaWatchNode *>(link);
        luaL_unref(g_lua_State, LUA_REGISTRYINDEX, it->value.m_luaCallbackRef);
    }
    Engine::GetSingleton()->m_propSystem->m_listeners.Unregister(this);
}

// FUNCTION: DRIVER 0x0048D420
void PropLuaWatchManager::Init() {
    Engine::GetSingleton()->m_propSystem->RegisterListener(this);
    m_watchPool.m_poolFreeHead = m_watchPool.m_nodes;
    PropLuaWatchLink *endNode = &m_watchPool.m_sentinel;
    m_watchPool.m_freeCount = 0;
    m_watchPool.m_activeCount = 0;
    m_watchPool.m_sentinel.next = endNode;
    m_watchPool.m_sentinel.prev = endNode;
}

// FUNCTION: DRIVER 0x0048D470
__declspec(noinline) void PropLuaWatchPool::RemoveByLuaRef(const PropLuaWatchEntry *target) {
    PropLuaWatchLink *link = m_sentinel.next;
    while (link != &m_sentinel) {
        PropLuaWatchNode *it = static_cast<PropLuaWatchNode *>(link);
        if (target->m_luaCallbackRef == it->value.m_luaCallbackRef) {
            PropLuaWatchLink *prev = it->prev;
            PropLuaWatchLink *next = it->next;
            next->prev = prev;
            prev->next = next;
            it->nextFree = m_poolFreeHead;
            ++m_freeCount;
            --m_activeCount;
            m_poolFreeHead = it;
            link = next;
        } else {
            link = it->next;
        }
    }
}

// FUNCTION: DRIVER 0x0048D4C0
Vec4fVal StaticPropInstance::UnpackPosition() const {
    float x = static_cast<float>(static_cast<int32_t>((m_word1 & 0xFFFFFu) - 0x5A000u)) * 0.015625f;
    float y = static_cast<float>(static_cast<int32_t>((m_word2 & 0xFFFFu) - 0x3200u)) * 0.0078125f;
    float z = static_cast<float>(static_cast<int32_t>((m_word3 & 0xFFFFFu) - 0x5A000u)) * 0.015625f;
    Vec4fVal out;
    out = Vec4fVal(x, y, z, 1.0f);
    return out;
}

// FUNCTION: DRIVER 0x0048D560
__declspec(noinline) PropLuaWatchNode *PropLuaWatchPool::PushBack(const PropLuaWatchEntry *val) {
    PropLuaWatchNode *node = AllocNode(val);
    PropLuaWatchLink *endNode = &m_sentinel;
    node->prev = endNode->prev;
    node->next = endNode;
    endNode->prev->next = node;
    endNode->prev = node;
    return node;
}

// FUNCTION: DRIVER 0x0048D5C0
__declspec(noinline) void PropSystemListenerArray::Register(
    IPropSystemListener *listener, ListenerUserData userData) {
    FixedArrayIter<PropSystemListenerPair> end = End();
    FixedArrayIter<PropSystemListenerPair> it = Find(listener);
    if (it != end) {
        it->m_userData = userData;
    } else {
        if (end.m_ptr != NULL) {
            new (end.m_ptr) PropSystemListenerPair(listener, userData);
        }
        ++m_count;
    }
}

// FUNCTION: DRIVER 0x0048D610
PropLuaWatchManager *PropLuaWatchManager::ScalarDeletingDtor(uint8_t flags) {
    this->PropLuaWatchManager::~PropLuaWatchManager();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// Group 5: PropProvider / PropTypeTable / AnodResourceWrapper
// =========================================================================

// FUNCTION: DRIVER 0x0048D6C0
__declspec(noinline) PropTypeRecord * __cdecl PropTypeTable_LowerBoundByUid64(
    PropTypeRecord *first, PropTypeRecord *last, const uint64_t *uid, int32_t unusedPred) {
    (void)unusedPred;
    int32_t count = static_cast<int32_t>(last - first);
    while (count > 0) {
        int32_t half = count / 2;
        PropTypeRecord *mid = first + half;
        if (mid->m_uid64 < *uid) {
            first = mid + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x0048D730
ObjectHandle<PropResourceWrapper> PropProvider::AcquireWrapper() {
    PropResourceWrapper *wrapper;
    ClassFactory_MakeObject(&wrapper, 0x73);
    ObjectHandle<PropResourceWrapper> handle(wrapper);
    ClassFactory_GetClassInfo(0x73);
    m_wrappers.PushBack(handle.ptr);
    return ObjectHandle<PropResourceWrapper>(static_cast<PropResourceWrapper *>(m_wrappers.Back()));
}

__forceinline bool PropResourceWrapper::FindTypeByUid64Inline(
    uint64_t uid, PropTypeProxy *outProxy) {
    PropTypeRecord *first = m_header->m_lookupTypes;
    PropTypeRecord *last = first + m_header->m_typeCount;
    PropTypeRecord *it = PropTypeTable_LowerBoundByUid64(first, last, &uid, 0);
    if (it != last && it->m_uid64 == uid) {
        outProxy->Init(m_header, it);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0048D780
bool PropResourceWrapper::FindTypeByUid64(uint64_t uid, PropTypeProxy *outProxy) {
    PropTypeRecord *first = m_header->m_lookupTypes;
    PropTypeRecord *last = first + m_header->m_typeCount;
    PropTypeRecord *it = PropTypeTable_LowerBoundByUid64(first, last, &uid, 0);
    if (it != last && it->m_uid64 == uid) {
        outProxy->Init(m_header, it);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0048D7E0
bool PropProvider::QueryOwnedWrappers(uint64_t uid, PropTypeProxy *outProxy) {
    IResourceWrapper **it = m_wrappers.Begin();
    IResourceWrapper **end = m_wrappers.End();
    for (; it != end; ++it) {
        PropResourceWrapper *w = static_cast<PropResourceWrapper *>(*it);
        if (w->m_header != NULL && w->FindTypeByUid64Inline(uid, outProxy)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x0048D880
void PropResourceWrapper::LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex) {
    if (chunkReader->GetVersion(entryIndex) == 3) {
        PropResourceHeader *hdr = static_cast<PropResourceHeader *>(chunkReader->GetPtr(entryIndex));
        m_header = hdr;
        uint32_t base = reinterpret_cast<uint32_t>(hdr);
        hdr->m_lookupTypesOffset += base;
        hdr->m_offset0C += base;
        hdr->m_offset10 += base;
        hdr->m_offset14 += base;
        hdr->m_offset18 += base;
    }
    Engine::GetSingleton()->m_propProvider->DispatchAdd(ObjectHandle<IResourceWrapper>(this));
}

// FUNCTION: DRIVER 0x0048D910
ObjectHandle<PropProvider> __cdecl PropProvider_Create() {
    return ObjectHandle<PropProvider>(new PropProvider());
}

// FUNCTION: DRIVER 0x0048D940
uint32_t AnodResourceWrapper::GetType() {
    return 0x444F4E41u;
}

// FUNCTION: DRIVER 0x0048D9D0
__declspec(noinline) void ResourceRegistry::DispatchRemove(ObjectHandle<IResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 1;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}
