#include "world/ChunkProvidersAudio.h"

// =========================================================================
// Group 1: ANOD Provider & Wrapper (6 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0048DA20
ObjectHandle<AnodResourceWrapper> __cdecl AnodResourceWrapper_Create() {
    return ObjectHandle<AnodResourceWrapper>(new AnodResourceWrapper());
}

// FUNCTION: DRIVER 0x0048DA50
__declspec(noinline) AnodEntry * __cdecl AnodEntryTable_LowerBoundByUid(
    AnodEntry *first, AnodEntry *last, const uint64_t *uid, int32_t unusedPred) {
    (void)unusedPred;
    int32_t count = static_cast<int32_t>(last - first);
    while (count > 0) {
        int32_t half = count / 2;
        AnodEntry *mid = first + half;
        if (mid->m_uid < *uid) {
            first = mid + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return first;
}

static __forceinline AnodEntry *AnodResourceWrapper_FindEntryInline(
    AnodResourceWrapper *wrapper, uint64_t uid) {
    AnodEntry *first = wrapper->m_header->m_entries;
    AnodEntry *last = first + wrapper->m_header->m_entryCount;
    AnodEntry *it = AnodEntryTable_LowerBoundByUid(first, last, &uid, 0);
    if (it != last && it->m_uid == uid) {
        return it;
    }
    return NULL;
}

// FUNCTION: DRIVER 0x0048DB40
AnodEntry *AnodProvider::FindOwnedWrapper(uint64_t uid) {
    IResourceWrapper **it = m_wrappers.Begin();
    IResourceWrapper **end = m_wrappers.End();
    for (; it != end; ++it) {
        AnodResourceWrapper *w = static_cast<AnodResourceWrapper *>(*it);
        if (w->m_header != NULL) {
            AnodEntry *found = AnodResourceWrapper_FindEntryInline(w, uid);
            if (found != NULL) {
                return found;
            }
        }
    }
    return NULL;
}

// FUNCTION: DRIVER 0x0048DBC0
void AnodResourceWrapper::Load(ChunkReader *chunkReader, uint32_t entryIndex) {
    if (chunkReader->GetVersion(entryIndex) == 5) {
        AnodChunkHeader *hdr = static_cast<AnodChunkHeader *>(chunkReader->GetPtr(entryIndex));
        m_header = hdr;
        hdr->RelocatePointers();
    }
    Engine::GetSingleton()->m_anodProvider->DispatchAdd(ObjectHandle<IResourceWrapper>(this));
}

// FUNCTION: DRIVER 0x0048DC20
void AnodResourceWrapper::Unload() {
    Engine::GetSingleton()->m_anodProvider->DispatchRemove(ObjectHandle<IResourceWrapper>(this));
    m_header = NULL;
}

// FUNCTION: DRIVER 0x0048DC50
ObjectHandle<AnodProvider> __cdecl AnodProvider_Create() {
    return ObjectHandle<AnodProvider>(new AnodProvider());
}

// =========================================================================
// Group 2: ATRD Broadcaster, KD-Tree, & Wrapper (4 matched; 0x0048DCC0 & 0x0048DE70 in wip.cpp)
// =========================================================================

// FUNCTION: DRIVER 0x0048DD70
void __cdecl AtrdKdTree_VisitNodeInRadius(
    AtrdKdTreeIter iter,
    const AtrdCircleQuery *query,
    IAtrdQueryVisitor *visitor) {
    float distSq = 0.0f;
    for (uint32_t axis = 0; axis < 2; ++axis) {
        Vec4fVal pos;
        const Vec4fVal *p = static_cast<const AtrdPackedPos *>(iter.m_ptr)->UnpackVec4(&pos);
        float d = (&p->x)[axis != 0 ? 2 : 0] - query->m_center[axis];
        distSq += d * d;
    }
    if (distSq <= query->m_radiusSq) {
        visitor->OnMatch(static_cast<const AtrdPackedPos *>(iter.m_ptr), distSq);
    }
}

// FUNCTION: DRIVER 0x0048DDF0
void AtrdResourceWrapper::Load(ChunkReader *chunkReader, uint32_t entryIndex) {
    if (chunkReader->GetVersion(entryIndex) == 4) {
        m_header = static_cast<AtrdChunkHeader *>(chunkReader->GetPtr(entryIndex));
    }
    if (m_header != NULL && m_header->m_versionMagic != 0x29u) {
        m_header = NULL;
    }
    if (m_header != NULL) {
        AtrdLoadEvent ev;
        ev.m_wrapper = this;
        ev.m_isLoaded = 1;
        AtrdEventBroadcaster_Dispatch(&ev);
    }
}

// FUNCTION: DRIVER 0x0048DE50
void AtrdResourceWrapper::Unload() {
    m_header = NULL;
    AtrdLoadEvent ev;
    ev.m_wrapper = this;
    ev.m_isLoaded = 0;
    AtrdEventBroadcaster_Dispatch(&ev);
}

// FUNCTION: DRIVER 0x0048E100
__declspec(noinline) void __cdecl AtrdKdTree_QueryCircle(
    AtrdKdTreeIter first,
    AtrdKdTreeIter last,
    const AtrdCircle2D &circle,
    IAtrdQueryVisitor *visitor) {
    AtrdCircleQuery q;
    q.m_center[0] = circle.m_x;
    q.m_center[1] = circle.m_z;
    q.m_radius = circle.m_radius;
    q.m_radiusSq = circle.m_radius * circle.m_radius;
    AtrdKdTree_TraverseCircleRecursive(first, last, &q, visitor);
}

// =========================================================================
// Group 3: ASRD Wrapper & LowerBound (3 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0048E190
void AsrdResourceWrapper::Load(ChunkReader *chunkReader, uint32_t entryIndex) {
    if (chunkReader->GetVersion(entryIndex) == 4) {
        m_header = static_cast<AsrdChunkHeader *>(chunkReader->GetPtr(entryIndex));
    }
    if (m_header != NULL && m_header->m_versionMagic != 0x29u) {
        m_header = NULL;
    }
}

// FUNCTION: DRIVER 0x0048E1D0
bool AsrdResourceWrapper::FindRangeByUid(uint64_t uid, const void **outBegin, const void **outEnd) const {
    AsrdEntry *first = m_header->m_entries;
    AsrdEntry *last = m_header->m_entries + m_header->m_entryCount;
    AsrdEntry *it = AsrdEntryTable_LowerBoundByUid(first, last, &uid, 0);
    if (it != m_header->m_entries + m_header->m_entryCount && it->m_uid == uid) {
        *outBegin = reinterpret_cast<const uint8_t *>(it) + it->m_dataOffset;
        AsrdEntry *next = it + 1;
        *outEnd = reinterpret_cast<const uint8_t *>(next) + next->m_dataOffset;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0048E270
__declspec(noinline) AsrdEntry * __cdecl AsrdEntryTable_LowerBoundByUid(
    AsrdEntry *first, AsrdEntry *last, const uint64_t *uid, int32_t unusedPred) {
    (void)unusedPred;
    int32_t count = static_cast<int32_t>(last - first);
    while (count > 0) {
        int32_t half = count / 2;
        AsrdEntry *mid = first + half;
        if (mid->m_uid < *uid) {
            first = mid + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return first;
}

// =========================================================================
// Group 4: SCND Provider & Wrapper (4 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0048E3B0
ObjectHandle<ScndProvider> __cdecl ScndProvider_Create() {
    return ObjectHandle<ScndProvider>(new ScndProvider());
}

// FUNCTION: DRIVER 0x0048E3E0
ObjectHandle<ScndResourceWrapper> ScndProvider::AcquireWrapper() {
    ScndProviderOwner *owner = Engine::GetSingleton()->m_scndProviderOwner;
    ScndResourceWrapper *wrapper;
    ClassFactory_MakeObject(&wrapper, 0x76);
    ObjectHandle<ScndResourceWrapper> handle(wrapper);
    ClassFactory_GetClassInfo(0x76);
    owner->m_wrappers.PushBack(handle.ptr);
    return ObjectHandle<ScndResourceWrapper>(owner->m_wrappers.Back());
}

// FUNCTION: DRIVER 0x0048E440 SIZE 0x1E
void ScndProvider::RemoveWrapper(ObjectHandle<ScndResourceWrapper> *wrapper) {
    Engine::GetSingleton()->m_scndProviderOwner->RemoveWrapper(wrapper);
}

// FUNCTION: DRIVER 0x0048E4D0
void ScndResourceWrapper::Load(ChunkReader *chunkReader, uint32_t entryIndex) {
    uint32_t ver = chunkReader->GetVersion(entryIndex);
    switch (ver) {
    case 1:
    case 2:
    case 3: {
        ScndChunkHeader *hdr = static_cast<ScndChunkHeader *>(chunkReader->GetPtr(entryIndex));
        m_data = hdr;
        uint32_t base = reinterpret_cast<uint32_t>(hdr);
        hdr->m_offset00 += base;
        hdr->m_offset04 = (hdr->m_count0C > 0u) ? (hdr->m_offset04 + base) : 0u;
        hdr->m_flags10 |= (ver << 16);
        break;
    }
    }
    Engine::GetSingleton()->m_scndProviderOwner->DispatchAdd(
        ObjectHandle<ScndResourceWrapper>(this), 0x76);
}

// =========================================================================
// Group 5: AmbienceBankProvider & SharedEmbedded / AmbvProvider (10 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0048E5A0
bool AmbienceBankProvider::IsBankLoaded() const {
    if (m_wrapper != NULL) {
        return m_wrapper->m_bankState == 4;
    }
    return false;
}

// FUNCTION: DRIVER 0x0048E5C0
bool AmbienceBankProvider::HasReadyBankHandle() const {
    if (m_wrapper != NULL) {
        return m_wrapper->m_bankState == 4 && m_wrapper->m_bankHandle != 0;
    }
    return false;
}

// FUNCTION: DRIVER 0x0048E6A0
void AmbvProvider::Load(ChunkReader *chunkReader, uint32_t entryIndex) {
    if (chunkReader->GetVersion(entryIndex) == 3) {
        m_zoneTable = static_cast<AmbvZoneTables *>(chunkReader->GetPtr(entryIndex));
    }
}

// FUNCTION: DRIVER 0x0048E6D0
void AmbvProvider::Unload() {
    m_zoneTable = NULL;
}

// FUNCTION: DRIVER 0x0048E6E0
void *AmbvProvider::GetAmbienceZoneTable() const {
    return m_zoneTable;
}

// FUNCTION: DRIVER 0x0048E6F0
void *AmbvProvider::GetEnvironmentZoneTable() const {
    if (m_zoneTable != NULL) {
        return m_zoneTable->m_environment;
    }
    return NULL;
}

// FUNCTION: DRIVER 0x0048E740
uint32_t SharedDescriptorWrapper::GetType() {
    return m_typeFourCC;
}

// FUNCTION: DRIVER 0x0048E750
ObjectHandle<IResourceWrapper> SharedEmbeddedProvider::AcquireWrapper() {
    return ObjectHandle<IResourceWrapper>(this);
}

// FUNCTION: DRIVER 0x0048E770
uint32_t AmbvProvider::GetType() {
    return 0x56424D41u;
}

// FUNCTION: DRIVER 0x0048E780
ObjectHandle<AmbvProvider> __cdecl AmbvProvider_Create() {
    return ObjectHandle<AmbvProvider>(new AmbvProvider());
}

// =========================================================================
// Group 6: CPRT Audio Provider & Wrapper (4 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0048E860
CprtEntry *CprtAudioProvider::FindCollisionImpactEntry(
    uint32_t surfaceA, uint32_t surfaceB, float impactSpeed) const {
    const FixedPtrListPool<CprtEntry *, 128>::Node *it = m_entries.m_sentinelNext;
    uint64_t maskA = 1ULL << surfaceA;
    uint64_t maskB = 1ULL << surfaceB;
    if (it != m_entries.End()) {
        do {
            CprtEntry *e = it->value;
            if (e->m_contactType == 0) {
                if ((((e->m_surfaceMaskA & maskA) != 0 && (e->m_surfaceMaskB & maskB) != 0) ||
                     ((e->m_surfaceMaskA & maskB) != 0 && (e->m_surfaceMaskB & maskA) != 0)) &&
                    impactSpeed >= e->m_minSpeed &&
                    impactSpeed <= e->m_maxSpeed) {
                    return e;
                }
            }
            it = it->next;
        } while (it != m_entries.End());
    }
    return NULL;
}

// FUNCTION: DRIVER 0x0048E930
CprtEntry *CprtAudioProvider::FindScrapeContactEntry(
    uint32_t surfaceA, uint32_t surfaceB, float impactSpeed) const {
    const FixedPtrListPool<CprtEntry *, 128>::Node *it = m_entries.m_sentinelNext;
    uint64_t maskA = 1ULL << surfaceA;
    uint64_t maskB = 1ULL << surfaceB;
    if (it != m_entries.End()) {
        do {
            CprtEntry *e = it->value;
            if (e->m_contactType != 0) {
                if ((((e->m_surfaceMaskA & maskA) != 0 && (e->m_surfaceMaskB & maskB) != 0) ||
                     ((e->m_surfaceMaskA & maskB) != 0 && (e->m_surfaceMaskB & maskA) != 0)) &&
                    impactSpeed >= e->m_minSpeed &&
                    impactSpeed <= e->m_maxSpeed) {
                    return e;
                }
            }
            it = it->next;
        } while (it != m_entries.End());
    }
    return NULL;
}

// FUNCTION: DRIVER 0x0048EA20
void CprtAudioProvider::LoadFromMemory(void *chunkData) {
    if (chunkData != NULL) {
        ChunkReader reader;
        if (reader.OpenFromMemory(chunkData, 1)) {
            for (uint32_t i = 0; i < reader.GetEntryCount(); ++i) {
                m_entries.PushBack(static_cast<CprtEntry *>(reader.GetPtr(i)));
            }
        }
    }
}

// FUNCTION: DRIVER 0x0048EB60
CprtAudioProvider * __cdecl CprtAudioProvider_Create() {
    return new CprtAudioProvider();
}

// =========================================================================
// Group 7: SpeechChunkProvider & SpeechChunkWrapper (12 matched; 0x0048EC00 & 0x0048EC40 in wip.cpp)
// =========================================================================

// FUNCTION: DRIVER 0x0048EBE0
SpeechChunkProvider::~SpeechChunkProvider() {
    ObjectPool_Destroy(0x17);
}

// FUNCTION: DRIVER 0x0048ECF0
SpeechChunkProvider::SpeechChunkProvider() {
    ObjectPool_Create(0x17, 2);
}

// FUNCTION: DRIVER 0x0048ED80
bool SpeechChunkProvider::IsBankLoaded(uint32_t bankId) const {
    if (!Engine::GetSingleton()->m_spoolManager->IsLoaded(5, bankId)) {
        return false;
    }
    const FixedPtrListPool<VolatilePtrSlot<SpeechChunkWrapper>, 2>::Node *it = m_wrappers.m_sentinelNext;
    const FixedPtrListPool<VolatilePtrSlot<SpeechChunkWrapper>, 2>::Node *end = m_wrappers.End();
    for (; it != end; it = it->next) {
        uint32_t kind = it->value->m_chunkKind;
        if (kind == 1) {
            SpeechMissionEntry *data = it->value->GetMissionData();
            if (data != NULL && data->m_missionId == static_cast<uint16_t>(bankId)) {
                return it->value->m_bankState == 3;
            }
        } else if (kind == 0) {
            SpeechFreeDriveEntry *data = it->value->GetFreeDriveData();
            if (data != NULL && data->m_freeDriveId == static_cast<uint16_t>(bankId)) {
                return it->value->m_bankState == 3;
            }
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x0048EE30
bool SpeechChunkProvider::IsBankUnloaded(uint32_t bankId) const {
    if (Engine::GetSingleton()->m_spoolManager->IsLoaded(5, bankId)) {
        return false;
    }
    const FixedPtrListPool<VolatilePtrSlot<SpeechChunkWrapper>, 2>::Node *it = m_wrappers.m_sentinelNext;
    const FixedPtrListPool<VolatilePtrSlot<SpeechChunkWrapper>, 2>::Node *end = m_wrappers.End();
    for (; it != end; it = it->next) {
        uint32_t kind = it->value->m_chunkKind;
        if (kind == 1) {
            SpeechMissionEntry *data = it->value->GetMissionData();
            if (data != NULL && data->m_missionId == static_cast<uint16_t>(bankId)) {
                return it->value->m_bankState == 0;
            }
        } else if (kind == 0) {
            SpeechFreeDriveEntry *data = it->value->GetFreeDriveData();
            if (data != NULL && data->m_freeDriveId == static_cast<uint16_t>(bankId)) {
                return it->value->m_bankState == 0;
            }
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x0048EEE0
SpeechChunkProvider *SpeechChunkProvider::ScalarDeletingDtor(uint8_t flags) {
    this->SpeechChunkProvider::~SpeechChunkProvider();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0048F050
void SpeechChunkWrapper::Unload() {
    if (m_wwiseBankId != 0) {
        m_bankState = 2;
        if (AK_SoundEngine_UnloadBank(m_wwiseBankId, &SpeechChunkWrapper_UnloadCallback, this) == 1) {
            return;
        }
        m_wwiseBankId = 0;
    }
    m_bankState = 0;
}

// FUNCTION: DRIVER 0x0048F090
__declspec(noinline) uint16_t SpeechChunkWrapper::ParseFreeDriveChunk(void *chunkData) {
    ChunkReader reader;
    if (reader.OpenFromMemory(chunkData, 1)) {
        uint8_t *cursor = static_cast<uint8_t *>(reader.GetPtr(0));
        m_parsedData = cursor;
        m_chunkKind = 0;
        cursor += sizeof(SpeechFreeDriveEntry);
        for (uint16_t i = 0; i < static_cast<SpeechFreeDriveEntry *>(m_parsedData)->m_groupCount; ++i) {
            SpeechGroupEntry **slot = &static_cast<SpeechFreeDriveEntry *>(m_parsedData)->m_groups[i];
            *slot = reinterpret_cast<SpeechGroupEntry *>(cursor);
            cursor += sizeof(SpeechGroupEntry);
            if ((*slot)->m_lineCount > 0) {
                (*slot)->m_lines = reinterpret_cast<SpeechLineEntry *>(cursor);
                cursor += (*slot)->m_lineCount * sizeof(SpeechLineEntry);
            }
        }
        return static_cast<SpeechFreeDriveEntry *>(m_parsedData)->m_freeDriveId;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0048F160
void SpeechChunkWrapper::RelocateMissionSubtree(uint8_t **cursorInOut, SpeechMissionEntry **outEntry) {
    *outEntry = reinterpret_cast<SpeechMissionEntry *>(*cursorInOut);
    *cursorInOut += sizeof(SpeechMissionEntry);
    for (uint16_t i = 0; i < (*outEntry)->m_groupCount; ++i) {
        SpeechGroupEntry **slot = &(*outEntry)->m_groups[i];
        *slot = reinterpret_cast<SpeechGroupEntry *>(*cursorInOut);
        *cursorInOut += sizeof(SpeechGroupEntry);
        if ((*slot)->m_lineCount > 0) {
            (*slot)->m_lines = reinterpret_cast<SpeechLineEntry *>(*cursorInOut);
            *cursorInOut += (*slot)->m_lineCount * sizeof(SpeechLineEntry);
        }
    }
}

// FUNCTION: DRIVER 0x0048F310
__declspec(noinline) void SpeechChunkWrapper::LoadBank(void *chunkData) {
    char bankName[32];
    ChunkReader reader;
    if (reader.OpenFromMemory(chunkData, 1)) {
        if (reader.GetTag(0) == 0x534D4D43u) {
            uint16_t id = ParseMissionChunk(chunkData);
            Game_Snprintf(bankName, sizeof(bankName), "Speech_%05d", id);
        } else if (reader.GetTag(0) == 0x44464D43u) {
            uint16_t id = ParseFreeDriveChunk(chunkData);
            Game_Snprintf(bankName, sizeof(bankName), "Speech_%02d", id);
        } else {
            return;
        }
        m_bankState = 1;
        m_wwiseBankId = AK_SoundEngine_GetIDFromString(bankName);
        if (AK_SoundEngine_LoadBank(m_wwiseBankId, &SpeechChunkWrapper_LoadCallback, this, -1) != 1) {
            m_bankState = 3;
        }
    }
}

// FUNCTION: DRIVER 0x0048F3F0
void SpeechChunkWrapper::Load(ChunkReader *chunkReader, uint32_t entryIndex) {
    if (chunkReader->GetVersion(entryIndex) == 2) {
        LoadBank(chunkReader->GetPtr(entryIndex));
    }
}

// =========================================================================
// Group 8: SFAR Audio Provider (1 function)
// =========================================================================

// FUNCTION: DRIVER 0x0048F470
SfarEntry *SfarAudioProvider::FindSurfaceEntry(uint32_t surfaceIndex) const {
    const FixedPtrListPool<SfarEntry *, 32>::Node *it = m_entries.m_sentinelNext;
    uint64_t mask = 1ULL << surfaceIndex;
    for (; it != m_entries.End(); it = it->next) {
        SfarEntry *e = it->value;
        if ((e->m_surfaceMask & mask) != 0) {
            return e;
        }
    }
    return NULL;
}
