#ifndef DSF_DECOMP_CAMERA_SCENE_MANAGER_H
#define DSF_DECOMP_CAMERA_SCENE_MANAGER_H

#include <stddef.h>
#include "dsf_decomp.h"
#include <new>

struct Mat44fOps : public Mat44f {
    Vec4f TransformVec4(const Vec4f &v) const;
    void SetIdentity();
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
    uint8_t                    m_sceneDebugGraphics;                   // +0x024E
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
    void Tick(int32_t stepType);

    // Batch target methods
    void SetParallelRemaining(uint32_t count);
    void SetSceneDebugGraphics(bool8_t value);
    void SetSyncToReplay(bool8_t value);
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

#define CAMERASCENEMANAGER_STATIC_ASSERT(cond, name) typedef char assert_CameraSceneManager_##name[(cond) ? 1 : -1]
CAMERASCENEMANAGER_STATIC_ASSERT(sizeof(Mat44fOps) == 0x40, Mat44fOps_size);
CAMERASCENEMANAGER_STATIC_ASSERT(sizeof(CameraSceneOutput) == 0x9C, CameraSceneOutput_size);
CAMERASCENEMANAGER_STATIC_ASSERT(sizeof(CameraSceneTrackingBlock) == 0x34, CameraSceneTrackingBlock_size);
CAMERASCENEMANAGER_STATIC_ASSERT(sizeof(CameraSceneTarget) == 0x10, CameraSceneTarget_size);
CAMERASCENEMANAGER_STATIC_ASSERT(sizeof(CameraSplineNode) == 0x50, CameraSplineNode_size);
CAMERASCENEMANAGER_STATIC_ASSERT(sizeof(CameraSplineNodeStorage) == 0x1F44, CameraSplineNodeStorage_size);
CAMERASCENEMANAGER_STATIC_ASSERT(sizeof(CameraSceneManager) == 0x21E0, size);
#if defined(_MSC_VER) && !defined(__clang__)
CAMERASCENEMANAGER_STATIC_ASSERT(offsetof(CameraSceneManager, m_outputState) == 0x16C, m_outputState);
CAMERASCENEMANAGER_STATIC_ASSERT(offsetof(CameraSceneManager, m_splineNodes) == 0x254, m_splineNodes);
CAMERASCENEMANAGER_STATIC_ASSERT(offsetof(CameraSceneManager, m_lastAudioListenerMatrix) == 0x2198, m_lastAudioListenerMatrix);
#endif
#undef CAMERASCENEMANAGER_STATIC_ASSERT

#endif // DSF_DECOMP_CAMERA_SCENE_MANAGER_H
