#include "core/GearCore.h"

// Ubisoft Gear 3.16.00 (TU-01) was compiled with /Oy- (frame pointers preserved).
#pragma optimize("y", off)

// Internal helper stubs reproducing the LTCG custom register calling conventions
// of Gear's internal callees (0x00CEF4E0, 0x00CFB5A0, 0x00CF4E10, 0x00CF2900,
// 0x004050F0, 0x00405330, 0x00407880).
static __declspec(noinline) void GearDeviceMgr_UnregisterDevice(GearDevice *dev, GearDeviceMgr *mgr) {
    void *s = Gear_OpaqueExternal(dev, 0);
    Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, (void *)mgr->m_dummy);
    Gear_OpaqueExternal(s, (void *)mgr->m_dummy);
}

static __declspec(noinline) void GearHashDevice_DtorInternal(GearHashDevice *self) {
    void *s = Gear_OpaqueExternal(0, 0);
    void *t = Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, t);
    Gear_OpaqueExternal(s, t);
    uint32_t *p = reinterpret_cast<uint32_t *>(self);
    Gear_OpaqueExternal(s, (void *)p[0]);
    Gear_OpaqueExternal(s, (void *)p[1]);
}

static __declspec(noinline) void GearBaseAllocator_ClearPools(GearAllocator *alloc) {
    void *s = Gear_OpaqueExternal(0, 0);
    Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, alloc);
    Gear_OpaqueExternal(s, alloc);
}

static __declspec(noinline) void __stdcall GearAllocatorTable_Unregister(GearAllocator *alloc, GearAllocatorTable *tbl) {
    void *s = Gear_OpaqueExternal(&alloc, 0);
    Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, tbl);
    Gear_OpaqueExternal(s, tbl);
}

static __declspec(noinline) void GearThread_StopAndJoin(GearThread *self) {
    void *s = Gear_OpaqueExternal(0, 0);
    Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, self);
    Gear_OpaqueExternal(s, self);
}

static __declspec(noinline) void __stdcall GearThread_RunLifecycle(
    GearThread *thread, GearThread *threadStack, uint32_t *field04) {
    void *s = Gear_OpaqueExternal(&threadStack, field04);
    Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, s);
    Gear_OpaqueExternal(s, thread);
    Gear_OpaqueExternal(s, thread);
}

static __declspec(noinline) void Gear_RefString_ReleaseThisEsi(GearStringHashNode *node) {
    Gear_OpaqueExternal(node, 0);
    Gear_OpaqueExternal(node, 0);
}

class GearDebugDevice : public GearFileDevice {
public:
    virtual ~GearDebugDevice() {
        GearDeviceMgr_UnregisterDevice(reinterpret_cast<GearDevice *>(this), g_GearSystemManager);
    }
    GearDebugDevice *ScalarDeletingDtor(uint8_t flags);
};

class GearMemDevice : public GearFileDevice {
public:
    virtual ~GearMemDevice() {
        GearDeviceMgr_UnregisterDevice(reinterpret_cast<GearDevice *>(this), g_GearSystemManager);
    }
    GearMemDevice *ScalarDeletingDtor(uint8_t flags);
};

class GearStdioDevice : public GearFileDevice {
public:
    virtual ~GearStdioDevice() {
        GearDeviceMgr_UnregisterDevice(reinterpret_cast<GearDevice *>(this), g_GearSystemManager);
    }
    GearStdioDevice *ScalarDeletingDtor(uint8_t flags);
};

class GearTcpClientDevice : public GearFileDevice {
public:
    virtual ~GearTcpClientDevice() {
        GearDeviceMgr_UnregisterDevice(reinterpret_cast<GearDevice *>(this), g_GearSystemManager);
    }
    GearTcpClientDevice *ScalarDeletingDtor(uint8_t flags);
};

class GearDiskDevice : public GearFileDevice {
public:
    virtual ~GearDiskDevice() {
        GearDeviceMgr_UnregisterDevice(reinterpret_cast<GearDevice *>(this), g_GearSystemManager);
    }
    GearDiskDevice *ScalarDeletingDtor(uint8_t flags);
};

class GearBaseAllocator : public GearAllocator {
public:
    uint8_t  m_pad04[0x2C];
    uint32_t m_field30;
    uint32_t m_field34;
    uint32_t m_field38;

    virtual ~GearBaseAllocator() {
        m_field34 = 0;
        m_field30 = 0;
        m_field38 = 0;
        GearBaseAllocator_ClearPools(this);
        GearAllocatorTable_Unregister(this, g_GearAllocatorTable);
    }
    GearBaseAllocator *ScalarDeletingDtor(uint8_t flags);
};

class GearCompositeAllocator : public GearAllocator {
public:
    uint8_t           m_pad04[0x14];
    GearBaseAllocator m_subAllocator;

    virtual ~GearCompositeAllocator() {}
    GearCompositeAllocator *ScalarDeletingDtor(uint8_t flags);
};

__forceinline GearThreadBase::~GearThreadBase() {
    CloseHandle(m_endEvent);
    CloseHandle(m_startEvent);
}

__forceinline GearThread::~GearThread() {
    GearThread_StopAndJoin(this);
    if (m_threadHandle != 0) {
        CloseHandle(m_threadHandle);
    }
    m_state = 0;
    m_threadHandle = 0;
}

static inline const char *Gear_FindChar(const char *str, uint32_t len, char ch) {
    for (uint32_t i = 0; i < len; ++i) {
        if (str[i] == ch) {
            return &str[i];
        }
    }
    return 0;
}

// ============================================================================
// 36/48 EXACT MATCH functions for TU-01 (Ubisoft Gear 3.16.00 Devices/Paths/Strings)
// ============================================================================

// FUNCTION: DRIVER 0x00401000
bool GearDevice::UnsupportedBoolStub() {
    uint32_t err = 4;
    g_GearLastErrorHandler(0, &err);
    return false;
}

// FUNCTION: DRIVER 0x00401020
GearDebugDevice *GearDebugDevice::ScalarDeletingDtor(uint8_t flags) {
    this->GearDebugDevice::~GearDebugDevice();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401060
GearFile *GearFile::ScalarDeletingDtor(uint8_t flags) {
    this->GearFile::~GearFile();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401090
GearMemDevice *GearMemDevice::ScalarDeletingDtor(uint8_t flags) {
    this->GearMemDevice::~GearMemDevice();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

extern void __fastcall Gear_GearObject004010D0_Dtor(GearObject004010D0 *self);
extern void __fastcall Gear_GearObject00401130_Dtor(GearObject00401130 *self);
extern void __fastcall Gear_GearObject004012E0_Dtor(GearObject004012E0 *self);
extern void __fastcall Gear_GearObject00401360_Dtor(GearObject00401360 *self);
extern void __fastcall Gear_GearDefaultAllocator_Dtor(GearDefaultAllocator *self);
extern void __fastcall Gear_GearFileOwnerA_Dtor(GearFileOwnerA *self);
extern void __fastcall Gear_GearThreadDerived_Dtor(GearThreadDerived *self);

// FUNCTION: DRIVER 0x004010D0
GearObject004010D0 *GearObject004010D0::ScalarDeletingDtor(uint8_t flags) {
    Gear_GearObject004010D0_Dtor(this);
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401100
GearHashDevice *GearHashDevice::ScalarDeletingDtor(uint8_t flags) {
    GearHashDevice_DtorInternal(this);
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401130
GearObject00401130 *GearObject00401130::ScalarDeletingDtor(uint8_t flags) {
    Gear_GearObject00401130_Dtor(this);
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401160
bool GearFile::UnsupportedGetUInt64Stub(uint64_t *outValue) {
    *outValue = 0;
    uint32_t err = 4;
    g_GearLastErrorHandler(0, &err);
    return false;
}

// FUNCTION: DRIVER 0x004011A0
GearStdioDevice *GearStdioDevice::ScalarDeletingDtor(uint8_t flags) {
    this->GearStdioDevice::~GearStdioDevice();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004011E0
GearTcpClientDevice *GearTcpClientDevice::ScalarDeletingDtor(uint8_t flags) {
    this->GearTcpClientDevice::~GearTcpClientDevice();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401260
GearDiskFile *GearDiskFile::ScalarDeletingDtor(uint8_t flags) {
    this->GearDiskFile::~GearDiskFile();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004012A0
GearDiskDevice *GearDiskDevice::ScalarDeletingDtor(uint8_t flags) {
    this->GearDiskDevice::~GearDiskDevice();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004012E0
GearObject004012E0 *GearObject004012E0::ScalarDeletingDtor(uint8_t flags) {
    Gear_GearObject004012E0_Dtor(this);
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401310
GearMemoryStream *GearMemoryStream::ScalarDeletingDtor(uint8_t flags) {
    this->GearMemoryStream::~GearMemoryStream();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401360
GearObject00401360 *GearObject00401360::ScalarDeletingDtor(uint8_t flags) {
    Gear_GearObject00401360_Dtor(this);
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401390
GearCompositeAllocator *GearCompositeAllocator::ScalarDeletingDtor(uint8_t flags) {
    this->GearCompositeAllocator::~GearCompositeAllocator();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004013F0
GearDefaultAllocator *GearDefaultAllocator::ScalarDeletingDtor(uint8_t flags) {
    Gear_GearDefaultAllocator_Dtor(this);
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401420
GearAllocator *GearAllocator::ScalarDeletingDtor(uint8_t flags) {
    this->GearAllocator::~GearAllocator();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401450
GearBaseAllocator *GearBaseAllocator::ScalarDeletingDtor(uint8_t flags) {
    this->GearBaseAllocator::~GearBaseAllocator();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004014A0
GearSocketDerivedA *GearSocketDerivedA::ScalarDeletingDtor(uint8_t flags) {
    this->GearSocketDerivedA::~GearSocketDerivedA();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004014F0
GearSocket *GearSocket::ScalarDeletingDtor(uint8_t flags) {
    this->GearSocket::~GearSocket();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401520
GearSocketDerivedB *GearSocketDerivedB::ScalarDeletingDtor(uint8_t flags) {
    this->GearSocketDerivedB::~GearSocketDerivedB();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401570
GearFileOwnerA *GearFileOwnerA::ScalarDeletingDtor(uint8_t flags) {
    Gear_GearFileOwnerA_Dtor(this);
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004015A0
uint32_t __stdcall GearThread_Win32EntryTrampoline(GearThreadEntry *thread) {
    thread->OnThreadInit();
    GearThread_RunLifecycle(
        reinterpret_cast<GearThread *>(thread),
        reinterpret_cast<GearThread *>(thread),
        &thread->m_field04);
    return 0;
}

// FUNCTION: DRIVER 0x004015C0
GearThread *GearThread::ScalarDeletingDtor(uint8_t flags) {
    this->GearThread::~GearThread();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401630
GearThreadDerived *GearThreadDerived::ScalarDeletingDtor(uint8_t flags) {
    Gear_GearThreadDerived_Dtor(this);
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00401A70
static __declspec(noinline) uint32_t __stdcall GearDeviceEventListeners_Invoke(
    GearDeviceEventListeners *self, uint32_t channel, void *eventData) {
    uint32_t result = 0;
    GearFixedVector<GearEventListenerEntry, 4> &ch = self->m_channels.m_items[channel];
    if (ch.m_count != 0) {
        GearEventListenerEntry *it = ch.m_items;
        while (it != ch.m_items + ch.m_count) {
            uint32_t r;
            if (it->m_isObject != 0) {
                r = it->m_object->OnEvent(channel, eventData);
            } else {
                r = it->m_callback(channel, eventData, it->m_userData);
            }
            result |= r;
            ++it;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00401AF0
GearString::GearString(const char *str) {
    m_allocator = g_GearDefaultAllocator;
    m_data = 0;
    uint32_t len = (str != 0) ? Gear_StrLen(str) : 0;
    Assign(str, len);
}

// FUNCTION: DRIVER 0x00401C70
static __declspec(noinline) int32_t GearString_FindColon(const GearString *str) {
    if (str->m_data == 0 || str->m_data->length == 0) {
        return -1;
    }
    const char *found = Gear_FindChar(str->m_data->chars, str->m_data->length, ':');
    if (found == 0) {
        return -1;
    }
    return (int32_t)(found - str->m_data->chars);
}

// FUNCTION: DRIVER 0x00401CB0
void GearString::AppendCStr(const char *str) {
    if (str != 0) {
        Append(str, Gear_StrLen(str));
    }
}

// FUNCTION: DRIVER 0x00401E60
bool GearString::IsEmpty() const {
    return GetLength() == 0;
}

// FUNCTION: DRIVER 0x00401E80
GearString GearString::ConcatCStr(const char *str) const {
    GearString result(*this);
    if (str != 0) {
        result.Append(str, Gear_StrLen(str));
    }
    return result;
}

// FUNCTION: DRIVER 0x00401ED0
GearString GearString::Concat(const GearString &other) const {
    GearString result(*this);
    if (other.m_data != 0) {
        result.Append(other.m_data->chars, other.m_data->length);
    }
    return result;
}

// FUNCTION: DRIVER 0x00401F20
bool GearString::Equals(const GearString &other) const {
    if ((m_data == 0 && other.m_data == 0) ||
        (m_data != 0 && m_data->length == 0 && other.m_data == 0) ||
        (m_data == 0 && other.m_data != 0 && other.m_data->length == 0)) {
        return true;
    }
    if (m_data != 0 && other.m_data != 0) {
        return CompareBuffers(m_data->chars, m_data->length, other.m_data->chars, other.m_data->length) == 0;
    }
    return false;
}

// FUNCTION: DRIVER 0x00401FA0
static __declspec(noinline) void *GearMem_NewArray_0xF4(uint32_t count, GearAllocator *allocator) {
    return (*g_GearMemoryManager)->Alloc(2, count * 0xF4, allocator, 0, 0, 0, 0, 0);
}

// FUNCTION: DRIVER 0x00402180
static __declspec(noinline) bool __stdcall GearStringHashMap_Erase(
    GearStringHashMap *self, const GearString &key) {
    GearStringHashNode **buckets = self->m_buckets;
    if (buckets != 0) {
        uint32_t bucket = key.HashMod(self->m_bucketCount);
        GearStringHashNode *node = buckets[bucket];
        if (node != 0) {
            if (key.Equals(node->m_key)) {
                buckets[bucket] = node->m_next;
                Gear_RefString_ReleaseThisEsi(node);
                Gear_MemFree(4, node, 0, 0);
                --self->m_count;
                return true;
            }
            GearStringHashNode *prev = node;
            GearStringHashNode *cur = node->m_next;
            while (cur != 0) {
                if (key.Equals(cur->m_key)) {
                    break;
                }
                prev = cur;
                cur = cur->m_next;
            }
            if (cur != 0) {
                prev->m_next = cur->m_next;
                Gear_RefString_ReleaseThisEsi(cur);
                Gear_MemFree(4, cur, 0, 0);
                --self->m_count;
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x004024A0
GearTokenizer::~GearTokenizer() {
    if (m_ownsBuffer) {
        (*g_GearMemoryManager)->Free(4, m_buffer, m_allocator, 0, 0);
    }
}

// Anchor external callers so VC9 emits the internal static custom-CC functions.
void GearCore_AnchorStaticCallers(
    const GearString *str,
    uint32_t count,
    GearAllocator *alloc,
    GearStringHashMap *map,
    const GearString &key,
    int32_t *outIdx,
    void **outPtr,
    bool *outErased) {
    *outIdx = GearString_FindColon(str);
    *outPtr = GearMem_NewArray_0xF4(count, alloc);
    *outErased = GearStringHashMap_Erase(map, key);
}

uint32_t GearCore_AnchorDeviceInvoke(GearDeviceEventListeners *dev, uint32_t ch, void *ev) {
    return GearDeviceEventListeners_Invoke(dev, ch, ev)
         + GearDeviceEventListeners_Invoke(dev, ch + 1, ev);
}

// FUNCTION: DRIVER 0x004031B0
int32_t GearString::CompareBuffers(const char *a, uint32_t lenA, const char *b, uint32_t lenB) const {
    if (lenA == 0 && lenB == 0) {
        return 0;
    }
    while (lenA != 0 && lenB != 0) {
        if (*a++ != *b++) {
            break;
        }
        --lenA;
        --lenB;
    }
    if (lenA != 0) {
        if (lenB != 0) {
            return static_cast<int32_t>(a[-1]) - static_cast<int32_t>(b[-1]);
        }
        return 1;
    }
    if (lenB != 0) {
        return -1;
    }
    return static_cast<int32_t>(a[-1]) - static_cast<int32_t>(b[-1]);
}

// FUNCTION: DRIVER 0x00407FC0
void __stdcall Gear_InterfaceTrampoline_Vt04(uint32_t, uint32_t a, GearCallbackInterface *target, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    target->Slot04(a);
}

// FUNCTION: DRIVER 0x00407FE0
void __stdcall Gear_InterfaceTrampoline_Vt08(uint32_t, uint32_t a, uint32_t b, GearCallbackInterface *target, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    target->Slot08(a, b);
}

// FUNCTION: DRIVER 0x00408000
void __stdcall Gear_InterfaceTrampoline_Vt0C(uint32_t a, uint32_t b, GearCallbackInterface *target, uint32_t, uint32_t) {
    target->Slot0C(a, b);
}

// FUNCTION: DRIVER 0x00408020
void __stdcall Gear_InterfaceTrampoline_Vt10(uint32_t a, uint32_t b, uint32_t c, GearCallbackInterface *target, uint32_t, uint32_t) {
    target->Slot10(a, b, c);
}

// FUNCTION: DRIVER 0x00408040
void __stdcall Gear_InterfaceTrampoline_Vt14(uint32_t, uint32_t a, GearCallbackInterface *target, uint32_t, uint32_t) {
    target->Slot14(a);
}

// FUNCTION: DRIVER 0x00408060
void __stdcall Gear_InterfaceTrampoline_Vt3C(GearCallbackInterface *target, uint32_t, uint32_t) {
    target->Slot3C();
}

// FUNCTION: DRIVER 0x00408080
void __stdcall Gear_InterfaceTrampoline_Vt40(uint32_t a, GearCallbackInterface *target, uint32_t, uint32_t) {
    target->Slot40(a);
}

// FUNCTION: DRIVER 0x004080A0
void __stdcall Gear_InterfaceTrampoline_Vt1C(uint32_t a, GearCallbackInterface *target, uint32_t b) {
    target->Slot1C(a, b);
}

uint32_t g_GearDefaultTlsValue;              // 0x01D726D4
GearMemoryManager **g_GearMemoryManager;     // 0x01D726EC
GearAllocatorTable *g_GearAllocatorTable;    // 0x01D726F0

// FUNCTION: DRIVER 0x004081F0
void __cdecl Gear_DefaultTlsAccessor(bool get, uint32_t *value) {
    if (get) *value = g_GearDefaultTlsValue;
    else g_GearDefaultTlsValue = *value;
}

// FUNCTION: DRIVER 0x00404F00
void *GearFixedSizeAllocator::Realloc(void *ptr, size_t size) {
    if (ptr) {
        if (!size) {
            Free(ptr);
            return 0;
        }
        return ptr;
    }
    return Alloc(size);
}

#pragma optimize("y", on)

// PC 1.04 zero-filled storage.
GearDeviceMgr *g_GearSystemManager = 0; // 0x01D726E0
GearAllocator *g_GearDefaultAllocator = 0; // 0x01D726E8

// FUNCTION: DRIVER 0x00407510
void *Gear_GetSystemManager() {
    return g_GearSystemManager;
}

#pragma optimize("y", off)
// FUNCTION: DRIVER 0x00404F30
void *GearFixedSizeAllocator::AllocAligned(size_t size, uint32_t alignment) {
    if (!size) return 0;
    if (alignment > max_alignment) return 0;
    return Alloc(size);
}
#pragma optimize("y", on)

#pragma optimize("y", off)
// FUNCTION: DRIVER 0x00408100
void GearProxyForward::Vt04(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7) {
    target->Slot04(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}

// FUNCTION: DRIVER 0x00408110
void GearProxyForward::Vt08(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8) {
    target->Slot08(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
}

// FUNCTION: DRIVER 0x00408120
void GearProxyForward::Vt0C(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4) {
    target->Slot0C(arg0, arg1, arg2, arg3, arg4);
}

// FUNCTION: DRIVER 0x00408130
void GearProxyForward::Vt10(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5) {
    target->Slot10(arg0, arg1, arg2, arg3, arg4, arg5);
}

// FUNCTION: DRIVER 0x00408140
void GearProxyForward::Vt14(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4) {
    target->Slot14(arg0, arg1, arg2, arg3, arg4);
}

// FUNCTION: DRIVER 0x00408150
void GearProxyForward::Vt18(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    target->Slot18(arg0, arg1, arg2);
}

// FUNCTION: DRIVER 0x00408160
void GearProxyForward::Vt1C(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) {
    target->Slot1C(arg0, arg1, arg2, arg3);
}

// FUNCTION: DRIVER 0x00408170
void GearProxyForward::Vt20(uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    target->Slot20(arg0, arg1, arg2);
}

// FUNCTION: DRIVER 0x00408180
uint32_t GearProxyForward::Vt24(uint32_t arg0) {
    return target->Slot24(arg0);
}

// FUNCTION: DRIVER 0x00408190
void GearProxyForward::Vt28(uint32_t arg0) {
    target->Slot28(arg0);
}

// FUNCTION: DRIVER 0x004081B0
void GearProxyForward::Vt30(uint32_t arg0) {
    target->Slot30(arg0);
}

// FUNCTION: DRIVER 0x004081C0
void GearProxyForward::Vt34(uint32_t arg0) {
    target->Slot34(arg0);
}

// FUNCTION: DRIVER 0x004081D0
uint32_t GearProxyForward::Vt38(uint32_t arg0) {
    return target->Slot38(arg0);
}

// FUNCTION: DRIVER 0x004081E0
uint32_t GearProxyForward::Vt3C(uint32_t arg0) {
    return target->Slot3C(arg0);
}
#pragma optimize("y", on)

#pragma optimize("y", off)
// FUNCTION: DRIVER 0x00406BF0
GearString::GearString(const GearString &other) {
    m_allocator = other.m_allocator;
    if (other.m_data != 0) {
        _InterlockedIncrement(&other.m_data->ref_count);
        m_data = other.m_data;
    } else {
        m_data = 0;
    }
}
#pragma optimize("y", on)

// FUNCTION: DRIVER 0x00404E40 SIZE 6
const char *GearFixedSizeAllocator::GetVersion() const {
    return "1.00";
}

// FUNCTION: DRIVER 0x00404E50 SIZE 6
const char *GearFixedSizeAllocator::GetName() const {
    return "Gear Fixed-Size Allocator";
}

// FUNCTION: DRIVER 0x00404F80 SIZE 4
uint32_t GearFixedSizeAllocator::GetMaxAlignment() const {
    return max_alignment;
}

// FUNCTION: DRIVER 0x00407B80 SIZE 6
const char *GearDlMallocAllocator::GetName() const {
    return "Gear DL Malloc";
}

// FUNCTION: DRIVER 0x00407B90 SIZE 6
const char *GearDlMallocAllocator::GetVersion() const {
    return "2.83";
}

#pragma optimize("y", off)
// FUNCTION: DRIVER 0x004050B0 SIZE 0x3E
uint32_t GearString::HashMod(uint32_t mod) const {
    uint32_t hash = 0;
    uint32_t length = GetLength();
    for (uint32_t i = 0; i < length; ++i) {
        hash = hash * 33 + static_cast<signed char>(m_data->chars[i]);
    }
    return hash % mod;
}
#pragma optimize("y", on)
