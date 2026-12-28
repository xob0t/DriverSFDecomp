#ifndef DSF_SPIKE_CAMERA_CONTROLLER_SCENE_H
#define DSF_SPIKE_CAMERA_CONTROLLER_SCENE_H

#include "dsf_decomp.h"
#include "camera/CameraPtr.h"
#include <new>

// ============================================================================
// Forward declarations
// ============================================================================

class Camera;
class CameraSystem;
class CameraController;
class CameraSceneManager;
class GameSoundManager;
class PlatformHost;

// ============================================================================
// Math extensions
// ============================================================================

struct Vec4fInit : public Vec4f {
    Vec4fInit() {}
    Vec4fInit(float vx, float vy, float vz, float vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
};

struct Mat44fOps : public Mat44f {
    Vec4f TransformVec4(const Vec4f &v) const;
    void SetIdentity();
};

// ============================================================================
// Smart pointer / handle wrappers (user-defined copy ctor -> sret ABI in VC9)
// ============================================================================

template <typename T>
struct ServiceProxy {
    T *m_ptr;

    ServiceProxy(T *p) : m_ptr(p) {}
    T *operator->() { return m_ptr; }
};

// ============================================================================
// External runtime / engine helpers
// ============================================================================

extern void __cdecl ObjectPool_Create(int32_t poolId, int32_t capacity);
extern void __cdecl ObjectPool_Destroy(int32_t poolId);
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t poolId, void *obj);
extern void __cdecl Sim_SetSpeed(float speed);

// ============================================================================
// Global camera registry (render listener registration)
// ============================================================================

class ICameraRenderListener {
public:
    virtual void OnRenderCameraEvent() = 0;
};

struct CameraRegistry {
    ICameraRenderListener *m_entries[128];
    uint32_t               m_count;

    bool8_t Remove(ICameraRenderListener *listener);
};

extern CameraRegistry g_CameraRegistry;

// ============================================================================
// PlatformHost & GameSoundManager interfaces
// ============================================================================

class PlatformHost {
public:
    virtual void VSlot0() = 0;
    virtual void VSlot1() = 0;
    virtual void VSlot2() = 0;
    virtual void VSlot3() = 0;
    virtual void VSlot4() = 0;
    virtual void VSlot5() = 0;
    virtual void VSlot6() = 0;
    virtual void VSlot7() = 0;
    virtual int32_t IsWidescreen() = 0; // +0x20
};

class GameSoundManager {
public:
    void EnterSimulationPause(int32_t param1, uint32_t param2);
};

// ============================================================================
// Engine directory (verified offsets from types/include/Engine.h)
// ============================================================================

struct CameraEngineDirectory {
    uint8_t                      m_pad_000[0x1C];        // +0x000..+0x01B
    PlatformHost                *m_platformHost;         // +0x01C
    uint8_t                      m_pad_020[0x23C];       // +0x020..+0x25B
    GameSoundManager * volatile  m_gameSoundManager;     // +0x25C
    uint8_t                      m_pad_260[0xE8];        // +0x260..+0x347
    CameraSystem * volatile      m_cameraSystem;         // +0x348
    CameraController * volatile  m_cameraController;     // +0x34C
    CameraSceneManager          *m_cameraSceneManager;   // +0x350
};

extern CameraEngineDirectory *g_Engine;
extern CameraEngineDirectory * __cdecl Engine_GetSingleton();

static __forceinline CameraEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

static inline ServiceProxy<CameraSystem> GetCameraSystemProxy() {
    return ServiceProxy<CameraSystem>(GetEngine()->m_cameraSystem);
}

static inline ServiceProxy<CameraController> GetCameraControllerProxy() {
    return ServiceProxy<CameraController>(GetEngine()->m_cameraController);
}

static inline ServiceProxy<GameSoundManager> GetGameSoundManagerProxy() {
    return ServiceProxy<GameSoundManager>(GetEngine()->m_gameSoundManager);
}

// ============================================================================
// CameraSystem interface (calls used by CameraController / CameraSceneManager)
// ============================================================================

class CameraSystem {
public:
    uint32_t AllocateCameraHandle();
    CameraPtr CreateIntelligentCamera(uint32_t handle);
    void DeleteCamera(uint32_t handle);
};

// ============================================================================
// Camera (primary vtable @ +0x000, ICameraRenderListener @ +0x004)
// ============================================================================

class CameraBase {
public:
    virtual ~CameraBase() {}
    virtual void VSlot1() {}
    virtual void SyncToRenderCamera() {}
    virtual void VSlot3() {}
    virtual void VSlot4() {}
    virtual void CopyStateFrom(uint32_t handle, CameraPtr other, bool8_t keepTransform) {}
    virtual void OnDeactivate() {}
    virtual void SnapshotPreviousState() {}
    virtual void SetViewport(int32_t viewport) {}
};

class Camera : public CameraBase, public ICameraRenderListener {
public:
    Mat44fOps m_viewMatrix;            // +0x008
    Mat44fOps m_projMatrix;            // +0x048
    Mat44fOps m_viewProjMatrix;        // +0x088
    Mat44fOps m_renderMatrix;          // +0x0C8
    Mat44fOps m_matrix;                // +0x108
    Mat44fOps m_prevMatrix;            // +0x148
    Vec4f     m_auxVectors188[4];      // +0x188
    Vec4f     m_projRow3Offset;        // +0x1C8
    float     m_nearZ;                 // +0x1D8
    float     m_farZ;                  // +0x1DC
    float     m_fovRadians;            // +0x1E0
    float     m_prevFovRadians;        // +0x1E4
    float     m_aspectRatio;           // +0x1E8
    int32_t   m_viewport;              // +0x1EC
    int32_t   m_behaviourType;         // +0x1F0
    uint32_t  m_handle;                // +0x1F4
    int32_t   m_stepType;              // +0x1F8
    bool8_t   m_flag1fc;               // +0x1FC
    bool8_t   m_flag1fd;               // +0x1FD
    uint8_t   m_pad_1FE[6];            // +0x1FE
    bool8_t   m_matricesDirty;         // +0x204
    bool8_t   m_fovScaleNearZ;         // +0x205
    uint8_t   m_pad_206[2];            // +0x206

    Camera();
    virtual ~Camera();
    virtual void OnRenderCameraEvent() {}

    Camera *ScalarDeletingDtor(uint32_t flags);

    // Already matched / external methods
    int32_t GetViewport() const;
    const Mat44f &GetMatrix() const;
    float GetFov() const;
    void UpdateMatrices();

    // Batch target methods
    float GetFarZ() const;
    void SetFarZ(float farZ);
    __declspec(noinline) int32_t GetBehaviourType() const;
    void SetBehaviourType(int32_t behaviourType);
    uint32_t GetHandle() const;
    int32_t GetStepType() const;
    __declspec(noinline) void SetStepType(int32_t stepType);
    float GetEffectiveNearZ() const;
    void SetRenderWorldMatrix(const Mat44f &matrix);
    const Mat44f &GetRenderWorldMatrix() const;
    Vec4f GetPosition() const;
    Vec4f GetForwardVector() const;
    virtual void CopyStateFrom(uint32_t handle, CameraPtr other, bool8_t keepTransform);
    const Mat44f &GetViewProjMatrix();
    const Mat44f &GetViewMatrix();
    const Mat44f &GetProjectionMatrix();
    void ProjectWorldToScreenUV(Vec4f *out, Vec4f worldPos);
};

float __cdecl Camera_GetDisplayAspectRatio();

// ============================================================================
// CameraMap (KeyedMap16<uint32_t, CameraPtr, 10>, size 0xB4)
// ============================================================================

struct CameraMapPair {
    uint32_t  first;
    CameraPtr second;

    CameraMapPair() {}
    CameraMapPair(uint32_t k, Camera *v) : first(k), second(v) {}
};

struct CameraMapNode {
    CameraMapNode *prev;   // +0x00
    CameraMapNode *next;   // +0x04
    uint32_t       key;    // +0x08
    Camera        *value;  // +0x0C
};

struct CameraMapSentinel {
    CameraMapNode *prev;   // +0x00
    CameraMapNode *next;   // +0x04
};

struct CameraMapIterator {
    CameraMapNode *m_node;

    CameraMapIterator() {}
    CameraMapIterator(CameraMapNode *n) : m_node(n) {}
    CameraMapIterator(const CameraMapIterator &other) : m_node(other.m_node) {}

    bool operator!=(const CameraMapIterator &other) const { return m_node != other.m_node; }
    bool operator==(const CameraMapIterator &other) const { return m_node == other.m_node; }
};

struct CameraMapRange {
    CameraMapNode *first;
    CameraMapNode *second;
};

struct CameraMapInsertResult {
    CameraMapNode *first;
    bool8_t        second;
    uint8_t        m_pad[3];
};

struct CameraMap {
    void              *m_poolHead;       // +0x00
    uint32_t           m_freeCount;      // +0x04
    uint32_t           m_activeCount;    // +0x08
    CameraMapNode      m_inlineNodes[10];// +0x0C (160 bytes)
    CameraMapSentinel  m_sentinel;       // +0xAC (8 bytes)

    CameraMapNode *End() {
        return reinterpret_cast<CameraMapNode *>(&m_sentinel);
    }

    CameraMapIterator EndIter() {
        return CameraMapIterator(End());
    }

    // Header-defined template COMDAT (0x007EF8E0) enables VC9 escape analysis
    // for RegisterOrReplaceCamera stack-slot packing while remaining non-inlined.
    __declspec(noinline) CameraMapRange EqualRange(const uint32_t &key) {
        CameraMapNode *end = End();
        CameraMapNode *first = m_sentinel.next;
        while (first != end && first->key < key) {
            first = first->next;
        }
        CameraMapNode *last = first;
        while (last != end && !(key < last->key)) {
            last = last->next;
        }
        CameraMapRange r;
        r.first = first;
        r.second = last;
        return r;
    }

    CameraMapIterator InsertBefore(CameraMapNode *pos, const CameraMapPair &entry);
    __declspec(noinline) CameraMapInsertResult FindOrInsert(const CameraMapPair &entry);

    inline CameraMapNode *Find(const uint32_t &key) {
        CameraMapRange range = EqualRange(key);
        if (range.first == range.second) {
            return End();
        }
        return range.first;
    }

    inline CameraMapIterator FindIter(const uint32_t &key) {
        CameraMapRange range = EqualRange(key);
        if (range.first == range.second) {
            return EndIter();
        }
        return CameraMapIterator(range.first);
    }

    inline void Erase(CameraMapNode *node) {
        CameraMapNode *prev = node->prev;
        CameraMapNode *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = static_cast<CameraMapNode *>(m_poolHead);
        m_freeCount = m_freeCount + 1;
        m_activeCount = m_activeCount - 1;
        m_poolHead = node;
    }

    inline CameraMapNode *FindInlined(uint32_t key) {
        CameraMapNode *end = End();
        CameraMapNode *first = m_sentinel.next;
        while (first != end && first->key < key) {
            first = first->next;
        }
        CameraMapNode *last = first;
        if (first != end) {
            do {
                if (key < last->key) {
                    break;
                }
                last = last->next;
            } while (last != end);
            if (first != last) {
                return first;
            }
        }
        return end;
    }
};

// ============================================================================
// CameraController (size 0xCC)
// ============================================================================

class CameraController {
public:
    uint32_t  m_lastAllocatedId;      // +0x004
    CameraMap m_cameraMap;            // +0x008..+0x0BB
    uint32_t  m_pad_0BC;              // +0x0BC
    int32_t   m_luaSimTickCounter;    // +0x0C0
    int32_t   m_luaSimTickInterval;   // +0x0C4
    bool8_t   m_luaSimUpdateEnabled;  // +0x0C8
    bool8_t   m_tickDisabled;         // +0x0C9
    uint8_t   m_pad_0CA[2];           // +0x0CA

    virtual __declspec(noinline) ~CameraController();
    CameraController *ScalarDeletingDtor(uint32_t flags);

    CameraPtr FindByViewport(int32_t viewport);
    CameraPtr FindByBehaviorType(int32_t behaviourType);
    void SetAllCamerasFlag1FC(bool8_t value);
    CameraPtr FindById(uint32_t handle);
    uint32_t AllocateCameraId();
    void Initialize();
    void RegisterOrReplaceCamera(CameraPtr camera, const uint32_t &handle, int32_t copyFlag);
    void DeleteCamera(uint32_t handle);
};

// ============================================================================
// CameraSceneManager support types
// ============================================================================

struct CameraActionPoolList : public FixedPoolList<void *, 25> {
    CameraActionPoolList() {
        pool_free_head = nodes;
        free_count = 0;
        active_count = 0;
        IntrusiveNode<void *> *end = reinterpret_cast<IntrusiveNode<void *> *>(&sentinel);
        sentinel.next = end;
        sentinel.prev = end;
    }
};

struct CameraSceneOutput {
    float     m_fovRadians;      // +0x00
    Mat44fOps m_worldMatrix;     // +0x04
    Mat44fOps m_prevWorldMatrix; // +0x44
    Vec4f     m_upVector;        // +0x84
    int32_t   m_behaviourType;   // +0x94
    uint32_t  m_extraParam438;   // +0x98

    __declspec(noinline) CameraSceneOutput();
};

struct CameraSceneTrackingTarget {
    void    *m_targetPtr; // +0x00
    int32_t  m_mode;      // +0x04
    Vec4f    m_offset;    // +0x08
};

struct CameraSceneTrackingBlock {
    CameraSceneTrackingTarget m_primary;       // +0x00..+0x17
    CameraSceneTrackingTarget m_secondary;     // +0x18..+0x2F
    bool8_t                   m_overrideFlag;  // +0x30
    uint8_t                   m_pad_31[3];     // +0x31

    __declspec(noinline) CameraSceneTrackingBlock();
};

struct CameraSceneTarget {
    void    *m_targetPtr;          // +0x00
    uint32_t m_targetCameraId;     // +0x04
    int32_t  m_targetCameraMode;   // +0x08
    bool8_t  m_targetCameraCreated;// +0x0C
    uint8_t  m_pad_0d[3];          // +0x0D

    CameraSceneTarget() {
        m_targetPtr = 0;
        m_targetCameraMode = 0;
        m_targetCameraCreated = 0;
        m_targetCameraId = 0xFFFFFFFFu;
    }

    CameraSceneTarget(void *ptr, uint32_t camId, int32_t mode, bool8_t created) {
        m_targetPtr = ptr;
        m_targetCameraId = camId;
        m_targetCameraMode = mode;
        m_targetCameraCreated = created;
    }
};

struct CameraSplineNode {
    Mat44fOps m_transform;   // +0x00
    float     m_param40;     // +0x40
    float     m_fovRadians;  // +0x44
    float     m_param48;     // +0x48
    float     m_param4c;     // +0x4C

    CameraSplineNode() {
        Mat44fOps id;
        id.SetIdentity();
        m_transform = id;
        m_fovRadians = 1.308f;
        m_param48 = 0.0f;
        m_param4c = 0.0f;
    }
};

struct CameraSplineNodeStorage {
    uint8_t  m_rawNodes[100 * sizeof(CameraSplineNode)]; // +0x0000..+0x1F3F
    uint32_t m_count;                                    // +0x1F40

    CameraSplineNodeStorage() : m_count(0) {}

    CameraSplineNode *Nodes() {
        return reinterpret_cast<CameraSplineNode *>(m_rawNodes);
    }

    inline void PushBack(const CameraSplineNode &node) {
        CameraSplineNode *slot = &Nodes()[m_count];
        new (slot) CameraSplineNode(node);
        m_count = m_count + 1;
    }
};

// ============================================================================
// CameraSceneManager (size 0x21E0)
// ============================================================================

class CameraSceneManager {
public:
    uint32_t                   m_savedGameplayCameraId;     // +0x0004
    uint32_t                   m_sceneCameraId;             // +0x0008
    uint32_t                   m_parallelRemaining;         // +0x000C
    float                      m_parallelMaxDuration;       // +0x0010
    float                      m_timelineCursor;            // +0x0014
    float                      m_elapsedTime;               // +0x0018
    float                      m_sceneStartTime1c;          // +0x001C
    int32_t                    m_state;                     // +0x0020
    int32_t                    m_savedState;                // +0x0024
    CameraActionPoolList       m_actionList;                // +0x0028..+0x0167
    void                      *m_currentActionNode;         // +0x0168
    CameraSceneOutput          m_outputState;               // +0x016C..+0x0207
    CameraSceneTrackingBlock   m_trackingBlock;             // +0x0208..+0x023B
    CameraSceneTarget          m_activeTargetBinding;       // +0x023C..+0x024B
    bool8_t                    m_sceneCameraActive;         // +0x024C
    bool8_t                    m_snapshotCaptured;          // +0x024D
    uint8_t                    m_pad_24E;                   // +0x024E
    bool8_t                    m_hasActions;                // +0x024F
    bool8_t                    m_syncToReplay;              // +0x0250
    bool8_t                    m_audioPaused;               // +0x0251
    bool8_t                    m_applyToCamera;             // +0x0252
    uint8_t                    m_pad_253;                   // +0x0253
    CameraSplineNodeStorage    m_splineNodes;               // +0x0254..+0x2197
    Mat44fOps                  m_lastAudioListenerMatrix;   // +0x2198..+0x21D7
    int32_t                    m_lastAudioListenerBehaviour;// +0x21D8
    bool8_t                    m_useCustomClipPlanes;       // +0x21DC
    uint8_t                    m_pad_21DD[3];               // +0x21DD

    uint32_t ReadSceneCameraId() const {
        return *const_cast<const volatile uint32_t *>(&m_sceneCameraId);
    }

    CameraSceneManager();
    virtual ~CameraSceneManager();
    CameraSceneManager *ScalarDeletingDtor(uint32_t flags);

    // External methods
    void SetTargetBinding(const CameraSceneTarget &target);
    void DeactivateSceneCamera();
    void ResetState();

    // Batch target methods
    CameraSceneOutput *GetOutputState();
    CameraSceneTarget *GetActiveTargetBinding();
    void Suspend();
    uint32_t GetSplineNodeCount() const;
    CameraSplineNode *GetSplineNode(uint32_t index);
    void AppendSplineNode(CameraSplineNode node);
    void EnterPausedSceneMode(int32_t param1, uint32_t param2);
    void Resume();
    void CaptureInitialViewportCamera();
    void ClearScene();
    void SetTrackingTargets(CameraSceneTrackingBlock block);
};

#endif // DSF_SPIKE_CAMERA_CONTROLLER_SCENE_H
