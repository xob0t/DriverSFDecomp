#include "minimap/RoadLinkFields.h"
#include "minimap/TrafficLaneMovie.h"
#include "minimap/RoadPavement.h"

// =========================================================================
// MinimapPlayerMarker / RoadJunction / MinimapRoadMeshBuilder / MinimapRoadTileGrid
// =========================================================================

// FUNCTION: DRIVER 0x00765220
void MinimapPlayerMarker::SetColour(const uint32_t *colour) {
    m_colour = *colour;
    Engine::Get()->m_minimapMarkerManager->SetPlayerMarkerColour(m_markerHandle, &m_colour);
}

// FUNCTION: DRIVER 0x007652D0
int32_t RoadJunctionCluster::FindSegmentIndex(const RoadSegment *seg) const {
    const RoadEndpointList::Link *it = m_endpoints.next;
    const RoadEndpointList::Link *end = &m_endpoints;
    int32_t index = 0;
    while (it != end) {
        if (static_cast<const RoadEndpointList::Node *>(it)->value.m_segment == seg) {
            return index;
        }
        it = it->next;
        ++index;
    }
    return index;
}

static __forceinline Vec4f MakeOriginPoint() {
    Vec4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    return v;
}

// FUNCTION: DRIVER 0x00765340
RoadJunctionEndpoint::RoadJunctionEndpoint(RoadSegment *seg, uint32_t endpointIdx) {
    m_segment = seg;
    m_endpointIdx = endpointIdx;
    Vec4f v = MakeOriginPoint();
    // VC9 spills the float lanes and reloads them as words before the endpoint lookup.
    uint32_t words[4];
    memcpy(words, &v, sizeof(words));
    WriteVolatile(m_pos[0], words[0]);
    WriteVolatile(m_pos[1], words[1]);
    m_pos[2] = words[2];
    m_pos[3] = words[3];
    WriteVolatile(m_angle, 0.0f);
    Mat44f mat = seg->GetEndpointMatrix(endpointIdx);
    memcpy(m_pos, &mat.row3, sizeof(m_pos));
}

// FUNCTION: DRIVER 0x007658A0
void MinimapRoadTile::ReleaseMeshes() {
    for (int32_t i = 0; i < 2; ++i) {
        if (m_meshUids[i] != ~0ULL) {
            Engine::GetGraphicsManager()->ReleaseDynamicMesh(m_meshUids[i]);
            m_meshUids[i] = ~0ULL;
        }
    }
}

// FUNCTION: DRIVER 0x00766130
FixedPoolListEx<RoadJunctionEndpoint, 8>::FixedPoolListEx(const FixedPoolListEx<RoadJunctionEndpoint, 8> &other)
    : RoadEndpointPoolNodes()
    , dsf::PoolListLink<RoadJunctionEndpoint>(other) {
    Link *end = this;
    this->next = end;
    this->prev = end;
    Link *tail = end;
    const Link *it = other.next;
    const Link *otherEnd = &other;
    for (; it != otherEnd; it = it->next) {
        Node *node = AllocAndCopy(static_cast<const Node *>(it)->value);
        node->prev = tail;
        node->next = end;
        tail->next = node;
        this->prev = node;
        tail = node;
    }
}

// FUNCTION: DRIVER 0x007661F0
void MinimapRoadMeshBuilder::PushVertex(const Vec4f *pos, uint32_t colour) {
    MinimapRoadVertex v;
    v.pos.x = pos->x;
    v.pos.y = pos->y;
    v.pos.z = pos->z;
    v.pos.w = pos->w;
    v.colour = colour;
    m_vertices.PushBack(v);
}

// FUNCTION: DRIVER 0x00768410
void *MinimapRoadMeshBuilder::ScalarDeletingDtor(uint8_t flags) {
    this->MinimapRoadMeshBuilder::~MinimapRoadMeshBuilder();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00768440
void *MinimapRoadTile::ScalarDeletingDtor(uint8_t flags) {
    this->MinimapRoadTile::~MinimapRoadTile();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00768470
void MinimapRoadTileList::Clear() {
    MinimapRoadTile *end = Data() + m_count;
    MinimapRoadTile *it = Data();
    while (it != end) {
        (it++)->~MinimapRoadTile();
    }
    m_count = 0;
}

// FUNCTION: DRIVER 0x00768610
MinimapRoadTileGrid::MinimapRoadTileGrid() {
    const TileUidHandle initVal = { -1 };
    for (size_t i = 0; i < sizeof(m_tileUidIndices) / sizeof(m_tileUidIndices[0]); ++i) {
        m_tileUidIndices[i] = initVal;
    }
    for (int32_t i = 0; i < kGridSide; ++i) {
        for (int32_t j = 0; j < kGridSide; ++j) {
            m_tileUidIndices[i * kGridSide + j].Set(~0ULL);
        }
    }
}

// FUNCTION: DRIVER 0x00768670 SIZE 0x76
void MinimapRoadTileGrid::Reset() {
    m_tiles.Clear();
    Engine::Get()->DebugNoop();
    for (int32_t i = 0; i < kGridSide; ++i) {
        for (int32_t j = 0; j < kGridSide; ++j) {
            if (m_tileUidIndices[i * kGridSide + j].Get() != ~0ULL) {
                m_tileUidIndices[i * kGridSide + j].Set(~0ULL);
            }
        }
    }
}

// FUNCTION: DRIVER 0x00768980
MinimapRoadTileGrid::~MinimapRoadTileGrid() {
    Reset();
}

// FUNCTION: DRIVER 0x007689C0
void MinimapRoadTileGrid::LoadTileHashes(void *, float, bool, uint32_t, bool, uint32_t, float) {
    Reset();
    for (int32_t i = 0; i < kGridSide; ++i) {
        for (int32_t j = 0; j < kGridSide; ++j) {
            char buf[4];
            Game_Snprintf(buf, 4, "%d", (i + 1) + j * kGridSide);
            uint32_t hash = Hash_ComputeCrc32DefaultSeed(buf, static_cast<uint32_t>(strlen(buf)));
            uint64_t uid = Engine::Get()->m_uidlManager->LookupUidByHash(&hash);
            m_tileUidIndices[i * kGridSide + j].Set(uid);
        }
    }
}

// =========================================================================
// TrafficLaneTrack / TrafficSplineIter / TrafficSplineEvalCache / TrafficRoadOverlay
// =========================================================================

// FUNCTION: DRIVER 0x00768AD0
float TrafficLaneTrack::ShortestCyclicDistance(float a, float b) const {
    b = WrapDistance(b);
    float wa = WrapDistance(a);
    double absDiff = fabs(static_cast<double>(b) - static_cast<double>(wa));
    *reinterpret_cast<volatile float *>(&b) = static_cast<float>(absDiff);
    float res;
    if (absDiff > m_halfLength) {
        res = m_totalLength - b;
    } else {
        res = b;
    }
    return res;
}

// FUNCTION: DRIVER 0x00768B40
void TrafficLaneTrack::GetSurroundingIntervalBounds(float dist, float *outA, float *outB, float *outC, float *outD) const {
    bool inside = m_initialZoneFlag;
    const float *begin = m_zoneBoundaries;
    const float *end = m_zoneBoundaries + m_boundaryCount;
    const float *it = begin;
    for (; it != end; ++it) {
        if (*it > dist) {
            break;
        }
        inside = !inside;
    }
    if (inside) {
        const float *prev = it;
        if (begin == prev) {
            prev = end;
        }
        *outA = *(prev - 1);
        if (end == it) {
            it = begin;
        }
        *outB = *it;
        ++it;
    } else {
        const float *prev = it;
        if (begin == prev) {
            prev = end;
        }
        --prev;
        *outB = *prev;
        if (begin == prev) {
            prev = end;
        }
        --prev;
        *outA = *prev;
    }
    if (end == it) {
        it = begin;
    }
    *outC = *it;
    ++it;
    if (end == it) {
        it = begin;
    }
    *outD = *it;
    _ReadWriteBarrier();
}

// FUNCTION: DRIVER 0x00769110
void TrafficLaneTrack::InitZoneBoundaries(uint32_t param) {
    m_field144 = param;
    m_field148 = 1;
    BuildZoneBoundaries();
}

// FUNCTION: DRIVER 0x007691C0
TrafficLaneMeta * __cdecl TrafficLaneTrack_GetLaneMeta(const RoadLane *lane) {
    return &g_TrafficLaneMetaTable[lane - g_TrafficSettingsTable->m_lanes];
}

// FUNCTION: DRIVER 0x00769AF0
float TrafficSplineIter::GetSegmentEndDist() const {
    if (m_roadLane != 0) {
        return TrafficLaneTrack_GetLaneMeta(m_roadLane)->m_endDist;
    }
    const TrafficLaneConnector *conn = m_connector;
    if (conn != 0) {
        const TrafficLaneMeta *meta = TrafficLaneTrack_GetLaneMeta(conn->GetSourceLane());
        return m_connector->m_length + meta->m_endDist;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x00769B30
void TrafficSplineEvalCache::SetLane(const TrafficLaneTrack *track, const TrafficSplineIter &iter, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    m_track = track;
    m_iter = iter;
    m_spanCache.m_ptr0 = reinterpret_cast<void *>(a);
    m_spanCache.m_val1 = b;
    m_spanCache.m_ptr2 = reinterpret_cast<void *>(c);
    m_spanCache.m_val3 = d;
}

// FUNCTION: DRIVER 0x00769B70
void TrafficSplineEvalCache::SetConnector(const TrafficLaneTrack *track, const TrafficSplineIter &iter) {
    m_track = track;
    m_iter = iter;
    m_spanCache.m_ptr0 = 0;
    m_spanCache.m_ptr2 = 0;
}

// FUNCTION: DRIVER 0x00769BA0
void TrafficSplineEvalCache::SetWithExtra(const TrafficLaneTrack *track, const TrafficSplineIter &iter, const RoadSplineSpanCache &span) {
    m_track = track;
    m_iter = iter;
    m_spanCache = span;
}

// FUNCTION: DRIVER 0x00769DA0
TrafficLaneTrackPool * __cdecl TrafficLaneTrackPool_Get() {
    return &g_TrafficLaneTrackPool;
}

// FUNCTION: DRIVER 0x00769DC0
TrafficLaneTrack::TrafficLaneTrack()
    : m_boundaryCount(0)
    , m_field144(0)
    , m_field148(0)
    , m_initialZoneFlag(0)
    , m_totalLength(0.0f)
    , m_invTotalLength(0.0f)
    , m_halfLength(0.0f)
    , m_field158(0)
    , m_field15C(0)
    , m_field160(0)
    , m_startLanePtr(0)
    , m_field168(0) {
}

// FUNCTION: DRIVER 0x0076A500
TrafficLaneTrack * __cdecl TrafficLaneTrackPool_GetTrack(int32_t index) {
    return &g_TrafficLaneTrackPool.m_tracks[index];
}

// FUNCTION: DRIVER 0x0076ABB0
TrafficSplineIter TrafficLaneTrack::FindIterAtDistanceInPlace(float dist, TrafficSplineEvalCache *cache) const {
    return FindIterAtDistance(dist, cache, cache);
}

// FUNCTION: DRIVER 0x0076ACB0
Mat44f TrafficLaneTrack::EvaluateTransformInPlace(float dist, TrafficSplineEvalCache *cache) const {
    return EvaluateTransformAtDistance(dist, cache, cache);
}

// FUNCTION: DRIVER 0x0076ADC0
Vec4f TrafficLaneTrack::EvaluatePositionInPlace(float dist, TrafficSplineEvalCache *cache) const {
    return EvaluatePositionAtDistance(dist, cache, cache);
}

static __forceinline float ClampFloat(float v, float lo, float hi) {
    float r = (v > hi) ? hi : v;
    return (r < lo) ? lo : r;
}

struct TrackDistValue {
    float value;

    TrackDistValue(float v) : value(v) {}
    TrackDistValue operator-(TrackDistValue rhs) const {
        return TrackDistValue(value - rhs.value);
    }
};

// FUNCTION: DRIVER 0x0076B890
void TrafficLaneTrack::RefreshSplineSpanCache(float dist, TrafficSplineEvalCache *cache) const {
    dist = WrapDistance(dist);
    TrafficSplineIter iter = FindIterAtDistance(dist, cache, cache);
    const RoadLane *lane = ReadVolatile(iter.m_roadLane);
    if (lane != 0) {
        RoadSegment *seg = lane->m_offsetCurve.GetRoadSegment();
        TrackDistValue d(dist);
        TrackDistValue s(TrafficLaneTrack_GetLaneMeta(lane)->m_startDist);
        float localDist = (d - s).value;
        float clamped = ClampFloat(localDist, 0.0f, lane->m_offsetCurve.GetRoadLength());
        if (iter.m_directionFlags == 1) {
            clamped = seg->m_totalLength - clamped;
        }
        seg->RefreshSplineSpanCache(clamped, &cache->m_spanCache);
    } else {
        cache->m_spanCache.m_ptr0 = 0;
        cache->m_spanCache.m_ptr2 = 0;
    }
}

// FUNCTION: DRIVER 0x0076B9E0
void *TrafficRoadOverlay::GetDirectionNode(int32_t dir) const {
    return m_directionNodes[dir];
}

// FUNCTION: DRIVER 0x0076B9F0
TrafficRoadOverlay * __cdecl TrafficRoadOverlay_GetEntry(const RoadSegment *seg) {
    return &g_TrafficRoadOverlayTable[seg - g_TrafficSettingsTable->m_roads];
}

// FUNCTION: DRIVER 0x0076BA20
const TrafficRoadOverlay * __cdecl TrafficRoadOverlay_GetEntryConst(const RoadSegment *seg) {
    return &g_TrafficRoadOverlayTable[seg - g_TrafficSettingsTable->m_roads];
}

// FUNCTION: DRIVER 0x0076BA50
void __cdecl TrafficRoadOverlay_ResetAll() {
    g_TrafficRoadOverlayCount = 0;
}

// =========================================================================
// MoviePlayer
// =========================================================================

// FUNCTION: DRIVER 0x0076BF20
void __cdecl MoviePlayer_InitStub() {
}

// FUNCTION: DRIVER 0x0076BF30
bool MoviePlayer::Play(bool8_t loopFlag, uint32_t param) {
    if (m_isOpen && !m_isPlaying) {
        m_pendingPlay = 1;
        m_loopFlag = loopFlag;
        m_isPaused = 0;
        m_playParam = param;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0076BF70
int32_t MoviePlayer::GetCurrentFrame() const {
    return m_currentFrame;
}

// FUNCTION: DRIVER 0x0076BF80
float MoviePlayer::GetFrameRateOrTime() const {
    return m_frameRateOrTime;
}

// FUNCTION: DRIVER 0x0076BF90
void MoviePlayer::SetShaderUID(uint64_t uid) {
    m_quadBatcher.m_shaderUid = uid;
}

// FUNCTION: DRIVER 0x0076BFB0
void MoviePlayer::Pause() {
    if (m_isPlaying) {
        m_binkPlayer->SetPaused(true);
    }
    m_isPaused = 1;
}

// FUNCTION: DRIVER 0x0076BFE0
void MoviePlayer::Resume() {
    if (m_isPlaying) {
        m_binkPlayer->SetPaused(false);
    }
    m_isPaused = 0;
}

// FUNCTION: DRIVER 0x0076C010
int32_t MoviePlayer::IsPaused() const {
    if (!m_binkPlayer->m_isPaused && !m_isPaused) {
        return 0;
    }
    return 1;
}

// FUNCTION: DRIVER 0x0076C040
void MoviePlayer::SetVideoEnabled(bool8_t enabled) {
    m_binkPlayer->SetVideoEnabled(enabled);
}

// FUNCTION: DRIVER 0x0076C070
void MoviePlayer::SetEndFrame(uint32_t endFrame) {
    m_binkPlayer->SetEndFrame(endFrame);
}

// FUNCTION: DRIVER 0x0076C090
void MoviePlayer::RequestSeek(int32_t frame, bool8_t keyframe) {
    m_binkPlayer->RequestSeek(frame, keyframe);
}

// FUNCTION: DRIVER 0x0076C240
bool MoviePlayer::OpenFromHandle(void *handle) {
    bool ok;
    if (m_binkPlayer->OpenFromMemory(handle)) {
        Engine::Get()->DebugNoop();
        m_fieldB0 = 0;
        m_isOpen = 1;
        m_isPlaying = 0;
        m_completedNaturally = 0;
        m_currentFrame = -1;
        ok = true;
    } else {
        m_isOpen = 0;
        m_completedNaturally = 1;
        ok = false;
    }
    m_playParam = 0;
    m_subtitleStarted = 0;
    m_hasSubtitles = 0;
    m_loopFlag = 0;
    m_syncedTrackCrc32 = 0;
    return ok;
}

// FUNCTION: DRIVER 0x0076C2D0
void MoviePlayer::StopAndClose() {
    if (m_isOpen) {
        m_completedNaturally = (m_binkPlayer->m_playbackState == 8);
        m_binkPlayer->CloseAsync();
        SubtitleManager *sub = Engine::Get()->m_subtitleManager;
        if (sub != 0 && m_hasSubtitles) {
            sub->StopTrack(m_syncedTrackCrc32);
        }
        if (m_fieldB0) {
            Engine::Get()->DebugNoop();
        }
        m_syncedTrackCrc32 = 0;
        m_frameRateOrTime = 1.0f;
        m_currentFrame = -1;
        m_playParam = 0;
        m_isOpen = 0;
        m_pendingPlay = 0;
        m_isPlaying = 0;
        m_loopFlag = 0;
        m_hasSubtitles = 0;
        m_subtitleStarted = 0;
        m_isPaused = 0;
        m_fieldB0 = 0;
    }
}

// FUNCTION: DRIVER 0x0076C3B0
bool MoviePlayer::Update() {
    bool updated = m_binkPlayer->Update();
    if (!m_isOpen) {
        return false;
    }
    SubtitleManager *sub = Engine::Get()->m_subtitleManager;
    if (sub != 0 && m_hasSubtitles && !m_subtitleStarted) {
        m_subtitleStarted = sub->IsMovieTrackPlaying(m_syncedTrackCrc32);
        if (!m_subtitleStarted) {
            m_completedNaturally = 0;
            return true;
        }
    }
    if (m_pendingPlay && !m_isPaused) {
        m_pendingPlay = 0;
        m_isPlaying = ServiceProxy<BinkPlayer>(m_binkPlayer)->StartPlayback(m_loopFlag);
        if (!m_isPlaying) {
            StopAndClose();
            return false;
        }
    }
    if (updated) {
        m_completedNaturally = m_binkPlayer->IsFinished();
        return true;
    }
    StopAndClose();
    return false;
}

// FUNCTION: DRIVER 0x0076C580
MoviePlayer::~MoviePlayer() {
    StopAndClose();
    m_binkPlayer->StopAndClearFlag512();
    Engine::Get()->m_binkManager->DestroyPlayer(&m_binkPlayer);
}

// FUNCTION: DRIVER 0x0084EA80
void BinkPlayer::SetDecodeHeight(uint32_t unusedWidth, uint32_t decodeHeight) {
    (void)unusedWidth;
    m_decodeHeight = decodeHeight;
    m_pendingConfigDirty = 1;
}

// FUNCTION: DRIVER 0x0084EB30
int32_t BinkPlayer::HasReachedEndFrame() const {
    uint32_t totalFrames = (m_hbink != 0) ? m_hbink->m_frames : 0;
    if (m_endFrame1Based <= totalFrames && static_cast<uint32_t>(m_currentFrame1Based) >= m_endFrame1Based) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0084ECC0
bool BinkPlayer::GetRenderFrameInfo(BinkRenderFrameInfo *outInfo) const {
    if (m_isPlaying != 0 && m_currentFrame1Based != -1) {
        BinkVideoHandle *hbink = m_hbink;
        uint32_t slotIdx = m_activeFrameSlotIdx;
        outInfo->m_frameRate = static_cast<float>(hbink->m_frameRate) / static_cast<float>(hbink->m_frameRateDiv);
        outInfo->m_frameIndex0Based = static_cast<uint32_t>(m_currentFrame1Based) - 1;
        outInfo->m_videoWidth = m_hbink->m_width;
        outInfo->m_videoHeight = m_hbink->m_height;
        outInfo->m_decodeWidth = m_decodeWidth;
        outInfo->m_decodeHeight = m_decodeHeight;
        outInfo->m_chromaWidth = m_decodeWidth >> 1;
        outInfo->m_chromaHeight = m_decodeHeight >> 1;
        outInfo->m_textures.m_planeY = m_frameSlots[slotIdx].m_planeTextureHandles[0];
        outInfo->m_textures.m_planeCR = m_frameSlots[slotIdx].m_planeTextureHandles[1];
        outInfo->m_textures.m_planeCB = m_frameSlots[slotIdx].m_planeTextureHandles[2];
        outInfo->m_textures.m_planeAlpha = m_frameSlots[slotIdx].m_planeTextureHandles[3];
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008501B0
void BinkPlayer::InitDefaultSoundTracks() {
    m_activeTrackIds[0] = m_localizedSpeechTrackId;
    m_activeTrackIds[1] = 1;
    m_activeTrackCount = 2;
}

// FUNCTION: DRIVER 0x0084EB00
__declspec(noinline) void BinkPlayer::SetEndFrame(uint32_t endFrame) {
    uint32_t numFrames = (m_hbink != 0) ? m_hbink->m_frames : 0;
    if (endFrame < numFrames) {
        m_endFrame1Based = endFrame + 1;
    } else {
        m_endFrame1Based = 0xFFFFFFFFu;
    }
}

// FUNCTION: DRIVER 0x0090C2C0
void JunctionLaneBezier::SetEndpointFlags(uint32_t, int32_t sourceEnd, int32_t destinationEnd) {
    endpoint_flags = (static_cast<uint16_t>(sourceEnd != 0) & 1) |
                     ((static_cast<uint16_t>(destinationEnd != 0) & 1) << 1);
}

// FUNCTION: DRIVER 0x0090D920
uint16_t RoadLaneLink::GetDirection() const {
    return lane_ref >> 15;
}

// FUNCTION: DRIVER 0x0090EFB0
uint16_t RoadPavementLink::GetEnd() const {
    return pavement_ref >> 15;
}

// FUNCTION: DRIVER 0x0090F1E0
uint16_t RoadPavementCorner::GetEndA() const {
    return pavement_a_ref >> 15;
}

// FUNCTION: DRIVER 0x0090F210
uint16_t RoadPavementCorner::GetEndB() const {
    return pavement_b_ref >> 15;
}

// FUNCTION: DRIVER 0x0090FF10
uint16_t RoadOverlapLink::GetTargetRoadId() const {
    return target_road_id;
}

// Zero-filled .data in PC 1.04.
uint32_t g_TrafficRoadOverlayCount = 0; // 0x013C1D9C

// PC 1.04 zero-filled storage.
TrafficLaneMeta g_TrafficLaneMetaTable[9000] = {}; // 0x0130CCB4
TrafficRoadOverlay g_TrafficRoadOverlayTable[2000] = {}; // 0x013B42DC

// FUNCTION: DRIVER 0x004629E0
float TrafficSplineIter::GetSegmentStartDist() const {
    if (m_roadLane)
        return TrafficLaneTrack_GetLaneMeta(m_roadLane)->m_startDist;
    if (m_connector)
        return TrafficLaneTrack_GetLaneMeta(m_connector->GetSourceLane())->m_endDist;
    return 0.0f;
}

RoadPavement *g_RoadPavementTable = 0;               // 0x016DA864
RoadPavementLink *g_RoadPavementLinkTable = 0;       // 0x016DA868
RoadPavementCorner *g_RoadPavementCornerTable = 0;   // 0x016DA86C
RoadPavement *g_RoadPavementCornerPavementTable = 0; // 0x016DA870

// FUNCTION: DRIVER 0x0090F190 SIZE 0xC
void RoadPavementCorner::SetPavementTable(uint32_t baseOffset, RoadPavement *pavements) {
    (void)baseOffset;
    g_RoadPavementCornerPavementTable = pavements;
}

// FUNCTION: DRIVER 0x0090F1C0 SIZE 0x1B
RoadPavement * RoadPavementCorner::GetPavementA() const {
    return &g_RoadPavementCornerPavementTable[pavement_a_ref & 0x7FFF];
}

// FUNCTION: DRIVER 0x0090F1F0 SIZE 0x1C
RoadPavement * RoadPavementCorner::GetPavementB() const {
    return &g_RoadPavementCornerPavementTable[pavement_b_ref & 0x7FFF];
}

// FUNCTION: DRIVER 0x0090EF90 SIZE 0x1B
RoadPavement * RoadPavementLink::GetPavement() const {
    return &g_RoadPavementTable[pavement_ref & 0x7FFF];
}

// FUNCTION: DRIVER 0x0090F030 SIZE 0xB
uint8_t RoadPavement::GetEndLinkCount(int32_t end) const {
    return m_endLinkCount[end];
}

// FUNCTION: DRIVER 0x0090F040 SIZE 0x15
RoadPavementLink * RoadPavement::GetEndLinks(int32_t end) const {
    return &g_RoadPavementLinkTable[m_endLinkStartIndex[end]];
}

// FUNCTION: DRIVER 0x0090F080 SIZE 0x26
RoadPavementCorner * RoadPavement::GetPrimaryCorner(int32_t end) const {
    uint16_t index = m_primaryCornerIndex[end];
    if (0xFFFF != index) return &g_RoadPavementCornerTable[index];
    return 0;
}

// FUNCTION: DRIVER 0x0090F0B0 SIZE 0x26
RoadPavementCorner * RoadPavement::GetSecondaryCorner(int32_t end) const {
    uint16_t index = m_secondaryCornerIndex[end];
    if (0xFFFF != index) return &g_RoadPavementCornerTable[index];
    return 0;
}
