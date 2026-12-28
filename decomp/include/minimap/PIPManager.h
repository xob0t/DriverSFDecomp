#ifndef DSF_MINIMAP_PIP_MANAGER_H
#define DSF_MINIMAP_PIP_MANAGER_H

#include <stddef.h>
#include "dsf_decomp.h"
#include "minimap/QuadBatcher.h"

struct RenderTarget;
class GameVehicle;
struct PipAnimEventRequest;

class IActiveLifeBehaviour {
public:
    virtual ~IActiveLifeBehaviour() {}
};

// Engine +0x74C. Commentary_Available (0x007328A0) calls IsActive (0x0076CCB0).
class PIPManager : public IActiveLifeBehaviour {
public:
    RenderTarget *m_renderTarget;           // +0x004
    void         *m_renderView;             // +0x008
    bool8_t       m_isActive;               // +0x00C
    bool8_t       m_isVideoPlaying;         // +0x00D
    bool8_t       m_pendingPipAudioTrigger; // +0x00E
    uint8_t       m_pad_00F;                // +0x00F
    float         m_field_010;              // +0x010
    float         m_field_014;              // +0x014
    float         m_overlayRect[4];         // +0x018
    uint32_t      m_field_028;              // +0x028
    int32_t       m_pipMode;                // +0x02C
    int32_t       m_cameraSlotId;           // +0x030
    Mat44f        m_cameraLocalMatrix;      // +0x034
    Vec4f         m_smoothedSwayVec;        // +0x074
    Vec4f         m_prevVehicleVelocity;    // +0x084
    Vec4f         m_filteredAccelVec;       // +0x094
    char          m_activePayloadStr[1024]; // +0x0A4
    int32_t       m_luaCallbackRef;         // +0x4A4
    uint32_t      m_luaCallbackArg;         // +0x4A8
    uint8_t       m_pad_4AC[0xC4];          // +0x4AC .. +0x570
    QuadBatcher   m_quadBatcher;            // +0x570

    virtual ~PIPManager();

    bool8_t IsActive() const;
    int32_t GetMode() const;
    int32_t ParseActivateCommand(const char *cmd);
    uint64_t GetRenderTargetTexture();
    bool CheckOccupantAnimEvent(GameVehicle *vehicle, const PipAnimEventRequest *req);
    int32_t ResolveCameraName(const char *name);
    void AttachCameraToPlayerVehicle(int32_t slotId);
    void SetCamera(const char *name);
    bool8_t IsReadyToDisplay();
    void *ScalarDeletingDtor(uint8_t flags);
};

#define PIP_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]
PIP_STATIC_ASSERT(sizeof(PIPManager) == 0x5F8, pip_size);
PIP_STATIC_ASSERT(__alignof(PIPManager) == 8, pip_alignment);
#undef PIP_STATIC_ASSERT

#endif
