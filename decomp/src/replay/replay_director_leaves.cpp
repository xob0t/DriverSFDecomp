#include "replay/ReplayDirectorLeaves.h"

// FUNCTION: DRIVER 0x0073D340
void __cdecl ReplayVec3_Assign(SerializedVec3 *dst, float x, float y, float z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

// FUNCTION: DRIVER 0x0073D4A0
void ReplayDirectorTrack::SerializeRecordedEntries(void *headerMeta, float baseTime) const {
    ReplayDirectorTrackMetadata *meta = static_cast<ReplayDirectorTrackMetadata *>(headerMeta);
    meta->m_recordedEntryCount = m_recordedEntries.m_count;
    uint32_t idx = 0;
    for (ReplayRecordedEntryList::ConstIterator it = m_recordedEntries.begin();
         it != m_recordedEntries.end();
         ++it) {
        if (idx >= 2048u) {
            break;
        }
        meta->m_recordedTimes50Hz[idx] = static_cast<uint16_t>(static_cast<int32_t>((it->m_time - baseTime) * 50.0f));
        meta->m_recordedCamModes[idx] = static_cast<uint8_t>(it->m_camMode);
        meta->m_recordedExtras[idx] = static_cast<uint8_t>(it->m_extra);
        ++idx;
    }
}

// FUNCTION: DRIVER 0x0073D6C0
ReplayRecordedEntryList::Iterator ReplayDirectorTrack::FindRecordedEntryAtTime(float time) {
    if (m_recordedEntries.m_count == 0) {
        return m_recordedEntries.end();
    }
    ReplayRecordedEntryList::Iterator it = m_recordedEntries.begin();
    if (it->m_time > time) {
        return m_recordedEntries.end();
    }
    for (; it != m_recordedEntries.end(); ++it) {
        if (it->m_time > time) {
            --it;
            return it;
        }
    }
    ReplayRecordedEntryList::Iterator last = m_recordedEntries.end();
    --last;
    return last;
}

// FUNCTION: DRIVER 0x0073D720
ReplayRecordedEntryList::ConstIterator ReplayDirectorTrack::FindRecordedEntryAtTime(float time) const {
    if (m_recordedEntries.m_count == 0) {
        return m_recordedEntries.end();
    }
    ReplayRecordedEntryList::ConstIterator it = m_recordedEntries.begin();
    if (it->m_time > time) {
        return m_recordedEntries.end();
    }
    for (; it != m_recordedEntries.end(); ++it) {
        if (it->m_time > time) {
            --it;
            return it;
        }
    }
    ReplayRecordedEntryList::ConstIterator last = m_recordedEntries.end();
    --last;
    return last;
}

// FUNCTION: DRIVER 0x0073D780
ReplayDirectorShotList::ConstIterator ReplayDirectorTrack::FindShotAtTime(float time) const {
    for (ReplayDirectorShotList::ConstIterator it = m_customShots.begin();
         it != m_customShots.end();
         ++it) {
        float dt = time - (*it)->m_startTime;
        if (dt < 0.0f) {
            return m_customShots.end();
        }
        if (dt <= (*it)->m_duration) {
            return it;
        }
    }
    return m_customShots.end();
}

// FUNCTION: DRIVER 0x0073D840
ReplayDirectorShotList::ConstIterator ReplayDirectorTrack::FindFirstShotAfterTime(float time) const {
    for (ReplayDirectorShotList::ConstIterator it = m_customShots.begin();
         it != m_customShots.end();
         ++it) {
        if ((*it)->m_startTime > time) {
            return it;
        }
    }
    return m_customShots.end();
}

// FUNCTION: DRIVER 0x0073D900
void ReplayDirectorTrack::ClearRecordedEntries(bool resetCamState) {
    m_recordedEntries.Clear();
    if (resetCamState) {
        m_recordedBaseCamMode = 0;
        m_shiftOrCutsceneCamOverride = 0;
        m_scriptedCamActive = 0;
    }
}

// FUNCTION: DRIVER 0x0073D940
void ReplayDirectorTrack::SetLastRecordedSpeedPreset(int32_t speedPreset) {
    ReplayRecordedEntryList::Node *endNode = reinterpret_cast<ReplayRecordedEntryList::Node *>(&m_recordedEntries.m_sentinel);
    ReplayRecordedEntryList::Node *tail = m_recordedEntries.m_sentinel.prev;
    if (tail != endNode) {
        tail->value.m_extra = static_cast<uint32_t>(speedPreset);
    }
}

// FUNCTION: DRIVER 0x0073DB10
ReplayDirectorShotList::ConstIterator ReplayDirectorTrack::FindPrevShotNode(float time) const {
    if (m_customShots.m_count == 0) {
        return m_customShots.end();
    }
    ReplayDirectorShotList::ConstIterator it = m_customShots.begin();
    ReplayDirectorShotList::ConstIterator end = m_customShots.end();
    while (it != end) {
        if ((*it)->m_startTime > time) {
            goto found;
        }
        ++it;
    }
    it = end;
found:
    if (it != m_customShots.begin()) {
        --it;
        return it;
    }
    return end;
}


// FUNCTION: DRIVER 0x0073DC20 SIZE 0x5B
void ReplayDirectorTrack::TrimRecordedEnd(float trimEndTime) {
    for (ReplayRecordedEntryList::Iterator it = m_recordedEntries.begin();
         it != m_recordedEntries.end();
         ++it) {
        if (it->m_time > trimEndTime) {
            m_recordedEntries.EraseRangeInline(it, m_recordedEntries.end());
            return;
        }
    }
}

// FUNCTION: DRIVER 0x0073E360
ReplayDirectorTrack::ReplayDirectorTrack() {
    m_recordedEntries.m_freeHead = m_recordedEntries.m_nodes;
    m_recordedEntries.m_freeCount = 0;
    m_recordedEntries.m_count = 0;
    _ReadWriteBarrier();
    ReplayRecordedEntryList::Node *recEnd = reinterpret_cast<ReplayRecordedEntryList::Node *>(&m_recordedEntries.m_sentinel);
    m_recordedEntries.m_sentinel.next = recEnd;
    m_recordedEntries.m_sentinel.prev = recEnd;
    _ReadWriteBarrier();

    m_customShots.m_freeCount = 0;
    m_customShots.m_count = 0;
    _ReadWriteBarrier();
    m_customShots.m_freeHead = m_customShots.m_nodes;
    ReplayDirectorShotList::Node *shotEnd = reinterpret_cast<ReplayDirectorShotList::Node *>(&m_customShots.m_sentinel);
    m_customShots.m_sentinel.next = shotEnd;
    m_customShots.m_sentinel.prev = shotEnd;

    m_recordedBaseCamMode = 0;
    m_playbackShotPtr = 0;
    m_playbackShotTime = 0;
    m_fieldA634 = 0;
    m_playbackShotActive = 0;
    m_shiftOrCutsceneCamOverride = 0;
    m_scriptedCamActive = 0;
    m_preserveTrackOnReload = 0;
}

// FUNCTION: DRIVER 0x0073F080
void __cdecl ReplayMath_UnpackVec3ToVec4(Vec4f *outVec4, const SerializedVec3 *inVec3) {
    Vec4f tmp;
    tmp.x = inVec3->x;
    tmp.y = inVec3->y;
    tmp.z = inVec3->z;
    tmp.w = 0.0f;
    *outVec4 = tmp;
}

// FUNCTION: DRIVER 0x0073F120 SIZE 0xCE
void KeyedIntrusiveList::MergeSortByKey() {
    KeyedIntrusiveLink *sentinel = this;
    int32_t insize = 1;
    int32_t nmerges;
    do {
        KeyedIntrusiveLink *p = sentinel->m_next;
        nmerges = 0;
        KeyedIntrusiveLink *q = p;
        while (true) {
            ++nmerges;
            int32_t psize = insize;
            while (psize != 0 && q != sentinel) {
                --psize;
                q = q->m_next;
            }
            if (q == sentinel) {
                break;
            }
            int32_t qsize = insize;
            while (p != q && q != sentinel && qsize != 0) {
                if (static_cast<KeyedIntrusiveNode *>(q)->m_key < static_cast<KeyedIntrusiveNode *>(p)->m_key) {
                    KeyedIntrusiveLink *node = q;
                    q = node->m_next;
                    node->m_prev->m_next = node->m_next;
                    node->m_next->m_prev = node->m_prev;
                    node->m_prev = p->m_prev;
                    node->m_next = p;
                    node->m_prev->m_next = node;
                    p->m_prev = node;
                    --qsize;
                } else {
                    p = p->m_next;
                }
            }
            while (q != sentinel && qsize-- != 0) {
                q = q->m_next;
            }
            p = q;
        }
        insize *= 2;
    } while (nmerges != 1);
}


// FUNCTION: DRIVER 0x0073F220
template <>
void ReplayDirectorShotList::PushBack(const DirectorShotRef &val) {
    Node *node = static_cast<Node *>(m_freeHead);
    if (m_freeCount != 0) {
        void *nextFree = node->prev;
        new (&node->value) DirectorShotRef(val);
        --m_freeCount;
        m_freeHead = nextFree;
    } else {
        new (&node->value) DirectorShotRef(val);
        m_freeHead = static_cast<uint8_t *>(m_freeHead) + sizeof(Node);
    }
    ++m_count;
    node->prev = m_sentinel.prev;
    node->next = reinterpret_cast<Node *>(&m_sentinel);
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// FUNCTION: DRIVER 0x0073F7A0
uint32_t ReplayZLibScratchHeap::AllocBestFit(uint32_t reqSize) {
    uint32_t result = 0xFFFFFFFFu;
    ReplayZLibBlockDesc *best = 0;
    ReplayZLibBlockDesc *end = m_blocks + m_blockCount;
    for (ReplayZLibBlockDesc *it = m_blocks; it != end; ++it) {
        if (it->m_isFree != 0 && it->m_size >= reqSize) {
            if (best == 0) {
                best = it;
            } else if ((it->m_size - reqSize) < (best->m_size - reqSize)) {
                best = it;
            }
        }
    }
    if (best != 0) {
        if (best->m_size > reqSize) {
            ReplayZLibBlockDesc rem;
            rem.m_isFree = 1;
            rem.m_ptr = best->m_ptr + reqSize;
            rem.m_size = best->m_size - reqSize;
            best->m_size = reqSize;
            ReplayZLibBlockDesc *slot = m_blocks + m_blockCount;
            if (slot != 0) {
                *slot = rem;
            }
            ++m_blockCount;
        }
        result = best->m_ptr;
        best->m_isFree = 0;
    }
    return result;
}

// FUNCTION: DRIVER 0x0073F850
void ReplayZLibScratchHeap::Init(void *basePtr, uint32_t totalSize) {
    m_basePtr = reinterpret_cast<uint32_t>(basePtr);
    m_blockCount = 0;
    m_totalSize = totalSize;
    ReplayZLibBlockDesc *slot = m_blocks + m_blockCount;
    if (slot != 0) {
        memset(slot, 0, sizeof(ReplayZLibBlockDesc));
    }
    m_blockCount += 1;
    m_blocks[m_blockCount - 1].m_isFree = 1;
    m_blocks[m_blockCount - 1].m_ptr = m_basePtr;
    m_blocks[m_blockCount - 1].m_size = m_totalSize;
}

// FUNCTION: DRIVER 0x0073DA60
DirectorShotRef ReplayDirectorTrack::GetShotAtTime(float time) {
    ReplayDirectorShotList::ConstIterator it = FindShotAtTime(time);
    if (it != static_cast<const ReplayDirectorShotList &>(m_customShots).end()) {
        return *it;
    }
    return DirectorShotRef(0);
}

// FUNCTION: DRIVER 0x0073D960
int32_t ReplayDirectorTrack::GetRecordedCameraModeAtTime(float time) const {
    ReplayRecordedEntryList::ConstIterator it = FindRecordedEntryAtTime(time);
    if (it != m_recordedEntries.end()) return it->m_camMode;
    return 1;
}

// FUNCTION: DRIVER 0x0073D9A0
void ReplayDirectorTrack::SetRecordedCameraModeAtTime(float time, int32_t mode) {
    ReplayRecordedEntryList::Iterator it = FindRecordedEntryAtTime(time);
    if (it != m_recordedEntries.end()) it->m_camMode = mode;
}

#include "common/IoCodecLeaves.h"
extern void __cdecl ByteSwap_StructByFormat(void *data, uint32_t count, const char *fmt, uint32_t repeat);

// FUNCTION: DRIVER 0x0073D880
void ReplayDirectorTrackMetadata::ByteSwap() {
    m_recordedEntryCount = ByteSwap_U32(m_recordedEntryCount);
    m_customShotCount = ByteSwap_U32(m_customShotCount);
    ByteSwap_StructByFormat(m_customShots, 0, "tttvt ssbbbb", m_customShotCount);
    ByteSwap_StructByFormat(m_recordedTimes50Hz, 0, "s", m_recordedEntryCount);
}

// FUNCTION: DRIVER 0x0073D8D0
void ReplayDirectorTrack::SerializeToHeader(void *headerMeta, float baseTime) {
    ReplayDirectorTrackMetadata *meta = static_cast<ReplayDirectorTrackMetadata *>(headerMeta);
    SerializeRecordedEntries(meta, baseTime);
    meta->m_customShotCount = SerializeCustomShots(meta->m_customShots, baseTime);
}

// FUNCTION: DRIVER 0x0073D9D0
bool ReplayDirectorTrack::IsTimeEditable(float time) const {
    ReplayRecordedEntryList::ConstIterator it = FindRecordedEntryAtTime(time);
    if (it == m_recordedEntries.end()) return false;
    return !IsRestrictedCamMode(it->m_camMode);
}

// FUNCTION: DRIVER 0x0073DA30
bool ReplayDirectorTrack::HasShotAtTime(float time) const {
    return FindShotAtTime(time) != m_customShots.end();
}

// FUNCTION: DRIVER 0x0073DE30
bool ReplayDirectorTrack::CanInsertShotAtTime(float time) const {
    if (m_customShots.m_count == 128u) return false;
    if (HasShotAtTime(time)) return false;
    return IsTimeEditable(time);
}
