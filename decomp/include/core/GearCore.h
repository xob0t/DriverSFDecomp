#ifndef GEAR_CORE_H
#define GEAR_CORE_H

#include "dsf_decomp.h"
#include <string.h>

// Declare interlocked intrinsics directly without <intrin.h>, because including
// <intrin.h> in MSVC 2008 SP1 disables ebx custom-CC promotion across the TU.
extern "C" {
    long __cdecl _InterlockedIncrement(long volatile *Addend);
    long __cdecl _InterlockedDecrement(long volatile *Addend);
}
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedDecrement)

typedef void (__cdecl *GearLastErrorHandlerFn)(uint32_t channel, uint32_t *errorCode);

extern GearLastErrorHandlerFn g_GearLastErrorHandler;

extern "C" {
    __declspec(dllimport) int __stdcall CloseHandle(void *hObject);
    __declspec(dllimport) int __stdcall closesocket(uint32_t s);
    uint32_t __cdecl Gear_StrLen(const char *str);
    void __cdecl Gear_MemFree(uint32_t kind, void *ptr, const char *file, uint32_t line);
    void __stdcall GearFile_ClearLastError(class GearFile *file);
    void * __cdecl Gear_OpaqueExternal(void *a, void *b);
}

class GearAllocator {
public:
    virtual ~GearAllocator() {}
    GearAllocator *ScalarDeletingDtor(uint8_t flags);
};

extern GearAllocator *g_GearDefaultAllocator;

class GearMemoryManager {
public:
    virtual ~GearMemoryManager();
    virtual void *Alloc(
        uint32_t kind,
        uint32_t size,
        GearAllocator *allocator,
        uint32_t a4,
        uint32_t a5,
        uint32_t a6,
        uint32_t a7,
        uint32_t a8);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Free(uint32_t kind, void *ptr, GearAllocator *allocator, const char *file, uint32_t line);
};

extern GearMemoryManager **g_GearMemoryManager;

struct GearDeviceMgr {
    uint32_t m_dummy;
};

extern GearDeviceMgr *g_GearSystemManager;

struct GearAllocatorTable {
    uint8_t        m_pad000[0x1B4];
    uint8_t       *m_pageTables[256];
    GearAllocator *m_allocators[128];
    uint8_t        m_defaultAllocIdx;
};

extern GearAllocatorTable *g_GearAllocatorTable;

class GearDevice {
public:
    virtual ~GearDevice();
    bool UnsupportedBoolStub();
};

class GearFileDevice {
public:
    virtual ~GearFileDevice() {}
};

class GearFile {
public:
    virtual ~GearFile() {}
    GearFile *ScalarDeletingDtor(uint8_t flags);
    bool UnsupportedGetUInt64Stub(uint64_t *outValue);

    uint32_t    m_field04;
    uint32_t    m_field08;
    uint32_t    m_field0C;
    uint32_t    m_openFlags;
    GearDevice *m_ownerDevice;
    uint32_t    m_field18;
};

class GearDiskFile : public GearFile {
public:
    virtual ~GearDiskFile() {
        CloseHandle(m_nativeHandle);
    }
    GearDiskFile *ScalarDeletingDtor(uint8_t flags);

    void    *m_nativeHandle;
    uint32_t m_field20;
    uint32_t m_field24;
};

class GearObject004010D0 {
public:
    virtual ~GearObject004010D0();
    GearObject004010D0 *ScalarDeletingDtor(uint8_t flags);
};

class GearHashDevice {
public:
    virtual ~GearHashDevice();
    GearHashDevice *ScalarDeletingDtor(uint8_t flags);
};

class GearObject00401130 {
public:
    virtual ~GearObject00401130();
    GearObject00401130 *ScalarDeletingDtor(uint8_t flags);
};

class GearObject004012E0 {
public:
    virtual ~GearObject004012E0();
    GearObject004012E0 *ScalarDeletingDtor(uint8_t flags);
};

class GearObject00401360 {
public:
    virtual ~GearObject00401360();
    GearObject00401360 *ScalarDeletingDtor(uint8_t flags);
};

class GearDefaultAllocator {
public:
    virtual ~GearDefaultAllocator();
    GearDefaultAllocator *ScalarDeletingDtor(uint8_t flags);
};

class GearFileOwnerA {
public:
    virtual ~GearFileOwnerA();
    GearFileOwnerA *ScalarDeletingDtor(uint8_t flags);
};

class GearThreadDerived {
public:
    virtual ~GearThreadDerived();
    GearThreadDerived *ScalarDeletingDtor(uint8_t flags);
};

class GearStream {
public:
    virtual ~GearStream() {}
};

class GearMemoryStream : public GearStream {
public:
    virtual ~GearMemoryStream() {
        if (m_ownsBuffer) {
            (*g_GearMemoryManager)->Free(4, m_buffer, m_allocator, 0, 0);
        }
    }
    GearMemoryStream *ScalarDeletingDtor(uint8_t flags);

    GearAllocator *m_allocator;
    uint32_t       m_field08;
    void          *m_buffer;
    bool8_t        m_ownsBuffer;
};

class GearSocket {
public:
    virtual ~GearSocket() {}
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual bool IsOpen();

    GearSocket *ScalarDeletingDtor(uint8_t flags);

    uint32_t m_field04;
    uint8_t  m_isClosed;
    uint8_t  m_pad09[3];
    uint32_t m_state;
};

class GearSocketDerivedA : public GearSocket {
public:
    virtual ~GearSocketDerivedA() {
        Close();
        m_field04 = 0;
    }
    virtual void Slot01() = 0;
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual bool IsOpen();
    void Close() {
        if (IsOpen()) {
            closesocket(m_socket);
            m_socket = 0xFFFFFFFFu;
            m_isClosed = 1;
            m_state = 0xFFFFFFFFu;
        }
    }
    GearSocketDerivedA *ScalarDeletingDtor(uint8_t flags);

    uint32_t m_socket;
};

class GearSocketDerivedB : public GearSocket {
public:
    virtual ~GearSocketDerivedB() {
        Close();
        m_field04 = 0;
    }
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual bool IsOpen();
    void Close() {
        if (IsOpen()) {
            closesocket(m_socket);
            m_socket = 0xFFFFFFFFu;
            m_isClosed = 1;
            m_state = 0xFFFFFFFFu;
        }
    }
    GearSocketDerivedB *ScalarDeletingDtor(uint8_t flags);

    uint32_t m_field10;
    uint32_t m_socket;
};

class GearThreadEntry {
public:
    virtual ~GearThreadEntry();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void OnThreadInit();

    uint32_t m_field04;
};

class GearThreadBase {
public:
    virtual ~GearThreadBase();

    uint8_t  m_pad04[0x08];
    uint32_t m_threadId;
    uint8_t  m_pad10[0x20];
    uint32_t m_state;
    void    *m_stateMutex;
    uint8_t  m_pad38[0x64];
    void    *m_startEvent;
    uint8_t  m_padA0[0x1C];
    void    *m_endEvent;
    uint8_t  m_padC0[0x2D];
    uint8_t  m_autoJoin;
    uint8_t  m_padEE[0x02];
};

class GearThread : public GearThreadBase {
public:
    virtual ~GearThread();
    GearThread *ScalarDeletingDtor(uint8_t flags);

    void *m_threadHandle;
};

struct GearStringData {
    volatile long ref_count;
    uint32_t      length;
    uint32_t      capacity;
    char          chars[1];
};

class GearString {
public:
    GearAllocator  *m_allocator;
    GearStringData *m_data;

    GearString()
        : m_allocator(g_GearDefaultAllocator)
        , m_data(0) {}
    GearString(const char *str);
    GearString(const GearString &other);
    ~GearString() {
        if (m_data != 0) {
            if (_InterlockedDecrement(&m_data->ref_count) == 0) {
                Gear_MemFree(4, m_data, 0, 0);
            }
        }
    }

    uint32_t GetLength() const {
        return m_data != 0 ? m_data->length : 0;
    }

    void Assign(const char *str, uint32_t len);
    void Append(const char *str, uint32_t len);
    void AllocBuffer(uint32_t len, uint32_t keepContent);
    int32_t CompareBuffers(const char *a, uint32_t lenA, const char *b, uint32_t lenB) const;
    uint32_t HashMod(uint32_t mod) const;

    void AppendCStr(const char *str);
    GearString Substr(uint32_t pos, uint32_t count) const;
    bool IsEmpty() const;
    GearString ConcatCStr(const char *str) const;
    GearString Concat(const GearString &other) const;
    bool Equals(const GearString &other) const;
};

struct GearStringHashNode {
    GearString          m_key;
    uint32_t            m_value;
    GearStringHashNode *m_next;
};

class GearStringHashMap {
public:
    uint32_t             m_field00;
    uint32_t             m_field04;
    uint32_t             m_count;
    uint32_t             m_bucketCount;
    GearStringHashNode **m_buckets;
};

#include "common/GearArray.h"

class GearTokenizer {
public:
    GearAllocator *m_allocator;
    GearArray      m_delimiters;
    uint32_t       m_field14;
    char          *m_buffer;
    char          *m_cursor;
    bool8_t        m_ownsBuffer;
    bool8_t        m_skipWhitespace;
    uint8_t        m_pad22[2];
    uint32_t       m_quoteDelimStartIdx;
    bool8_t        m_inQuote;

    ~GearTokenizer();
};

struct GearIntrusiveNode {
    uint32_t           m_value;
    GearIntrusiveNode *m_next;
    GearIntrusiveNode *m_prev;
};

struct GearIntrusiveList {
    GearIntrusiveNode *m_head;
    GearIntrusiveNode *m_tail;
};

class IGearEventListener {
public:
    virtual ~IGearEventListener();
    virtual uint32_t OnEvent(uint32_t channel, void *eventData) = 0;
};

typedef uint32_t (__cdecl *GearEventCallbackFn)(uint32_t channel, void *eventData, void *userData);

struct GearEventListenerEntry {
    union {
        IGearEventListener *m_object;
        GearEventCallbackFn m_callback;
    };
    uint8_t m_isObject;
    uint8_t m_pad05[3];
    void   *m_userData;

    GearEventListenerEntry()
        : m_isObject(0)
        , m_userData(0) {}
};

template <typename T, uint32_t Capacity>
struct GearFixedVector {
    T        m_items[Capacity];
    uint32_t m_pad;
    uint32_t m_count;

    GearFixedVector()
        : m_count(0) {}

    GearFixedVector &operator=(const GearFixedVector &rhs) {
        if (&rhs != this) {
            memcpy(m_items, rhs.m_items, rhs.m_count * sizeof(T));
            m_count = rhs.m_count;
        }
        return *this;
    }
};

struct GearTlsEventListeners {
    GearFixedVector<GearFixedVector<GearEventListenerEntry, 8>, 2> m_channels;
};

struct GearDeviceEventListeners {
    GearFixedVector<GearFixedVector<GearEventListenerEntry, 4>, 7> m_channels;
};

class GearObject {
public:
    virtual ~GearObject();
};

#include <stddef.h>
#define DSF_GEAR_CORE_STATIC_ASSERT(cond, name) typedef char dsf_gear_core_sa_##name[(cond) ? 1 : -1]
DSF_GEAR_CORE_STATIC_ASSERT(sizeof(GearFile) == 0x1C, GearFile_size);
DSF_GEAR_CORE_STATIC_ASSERT(sizeof(GearDiskFile) == 0x28, GearDiskFile_size);
DSF_GEAR_CORE_STATIC_ASSERT(sizeof(GearSocket) == 0x10, GearSocket_size);
DSF_GEAR_CORE_STATIC_ASSERT(sizeof(GearThreadBase) == 0xF0, GearThreadBase_size);
DSF_GEAR_CORE_STATIC_ASSERT(sizeof(GearThread) == 0xF4, GearThread_size);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearStringHashMap, m_count) == 0x8, GearStringHashMap_m_count);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearStringHashMap, m_bucketCount) == 0xC, GearStringHashMap_m_bucketCount);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearStringHashMap, m_buckets) == 0x10, GearStringHashMap_m_buckets);
DSF_GEAR_CORE_STATIC_ASSERT(sizeof(GearTokenizer) == 0x2C, GearTokenizer_size);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearTokenizer, m_allocator) == 0, GearTokenizer_m_allocator);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearTokenizer, m_delimiters) == 0x4, GearTokenizer_m_delimiters);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearTokenizer, m_buffer) == 0x18, GearTokenizer_m_buffer);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearTokenizer, m_cursor) == 0x1C, GearTokenizer_m_cursor);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearTokenizer, m_ownsBuffer) == 0x20, GearTokenizer_m_ownsBuffer);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearTokenizer, m_skipWhitespace) == 0x21, GearTokenizer_m_skipWhitespace);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearTokenizer, m_quoteDelimStartIdx) == 0x24, GearTokenizer_m_quoteDelimStartIdx);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearTokenizer, m_inQuote) == 0x28, GearTokenizer_m_inQuote);
DSF_GEAR_CORE_STATIC_ASSERT(sizeof(GearEventListenerEntry) == 0xC, GearEventListenerEntry_size);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearEventListenerEntry, m_isObject) == 0x4, GearEventListenerEntry_m_isObject);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearEventListenerEntry, m_userData) == 0x8, GearEventListenerEntry_m_userData);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearAllocatorTable, m_pageTables) == 0x1B4, GearAllocatorTable_m_pageTables);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearAllocatorTable, m_allocators) == 0x5B4, GearAllocatorTable_m_allocators);
DSF_GEAR_CORE_STATIC_ASSERT(offsetof(GearAllocatorTable, m_defaultAllocIdx) == 0x7B4, GearAllocatorTable_m_defaultAllocIdx);
#undef DSF_GEAR_CORE_STATIC_ASSERT

void *Gear_GetSystemManager();

// Only the invoked slots have recovered signatures. The remaining positions
// reserve vtable indices and are never called through this interface.
struct GearCallbackInterface {
    virtual void Reserved00() = 0;
    virtual void Slot04(uint32_t) = 0;
    virtual void Slot08(uint32_t, uint32_t) = 0;
    virtual void Slot0C(uint32_t, uint32_t) = 0;
    virtual void Slot10(uint32_t, uint32_t, uint32_t) = 0;
    virtual void Slot14(uint32_t) = 0;
    virtual void Reserved18() = 0;
    virtual void Slot1C(uint32_t, uint32_t) = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved2C() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved38() = 0;
    virtual void Slot3C() = 0;
    virtual void Slot40(uint32_t) = 0;
};

class GearFixedSizeAllocator {
public:
    const char *GetVersion() const;
    const char *GetName() const;
    uint32_t GetMaxAlignment() const;

    virtual void Reserved00() = 0;
    virtual void *Alloc(uint32_t size) = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved0C() = 0;
    virtual void Reserved10() = 0;
    virtual void Free(void *ptr) = 0;

    uint8_t pad04[0x28];
    uint32_t max_alignment;

    void *AllocAligned(size_t size, uint32_t alignment);
    void *Realloc(void *ptr, size_t size);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif
DSF_LAYOUT_ASSERT(offsetof(GearFixedSizeAllocator, max_alignment) == 0x2C, gear_max_alignment);

// Forwarded stack words follow the callee cleanup sizes in the companion
// table at 0x00EE1D18. The individual argument types are not yet known.
struct GearProxyTarget {
    virtual void Reserved00() = 0;
    virtual void Slot04(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7) = 0;
    virtual void Slot08(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8) = 0;
    virtual void Slot0C(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4) = 0;
    virtual void Slot10(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5) = 0;
    virtual void Slot14(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4) = 0;
    virtual void Slot18(uint32_t arg0, uint32_t arg1, uint32_t arg2) = 0;
    virtual void Slot1C(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3) = 0;
    virtual void Slot20(uint32_t arg0, uint32_t arg1, uint32_t arg2) = 0;
    virtual uint32_t Slot24(uint32_t arg0) = 0;
    virtual void Slot28(uint32_t arg0) = 0;
    virtual void Slot2C() = 0;
    virtual void Slot30(uint32_t arg0) = 0;
    virtual void Slot34(uint32_t arg0) = 0;
    virtual uint32_t Slot38(uint32_t arg0) = 0;
    virtual uint32_t Slot3C(uint32_t arg0) = 0;
};

struct GearProxyForward {
    uint8_t pad00[8];
    GearProxyTarget *target;

    void Vt04(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7);
    void Vt08(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8);
    void Vt0C(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4);
    void Vt10(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5);
    void Vt14(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4);
    void Vt18(uint32_t arg0, uint32_t arg1, uint32_t arg2);
    void Vt1C(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3);
    void Vt20(uint32_t arg0, uint32_t arg1, uint32_t arg2);
    uint32_t Vt24(uint32_t arg0);
    void Vt28(uint32_t arg0);
    void Vt2C();
    void Vt30(uint32_t arg0);
    void Vt34(uint32_t arg0);
    uint32_t Vt38(uint32_t arg0);
    uint32_t Vt3C(uint32_t arg0);
};

DSF_LAYOUT_ASSERT(offsetof(GearProxyForward, target) == 8, gear_proxy_target);

class GearDlMallocAllocator {
public:
    const char *GetName() const;
    const char *GetVersion() const;
};

#endif // GEAR_CORE_H
