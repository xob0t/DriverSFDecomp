#ifndef DSF_DECOMP_REPLAY_CORE_TYPES_H
#define DSF_DECOMP_REPLAY_CORE_TYPES_H

#include "dsf_decomp.h"

class Camera {
public:
    uint8_t m_pad_00[0x1FC];
    bool8_t m_flag1FC; // +0x1FC
    bool8_t m_flag1FD; // +0x1FD
};

struct ReplayStreamHeader {
    uint32_t m_version; // ReplayStream+0x10
};

class ReplayStream {
public:
    void    **m_vftable;               // +0x00
    int32_t   m_mode;                  // +0x04
    uint32_t  m_endianFlag;            // +0x08
    uint32_t  m_validEndOffset;        // +0x0C
    ReplayStreamHeader m_header;       // +0x10
};

class ReplayCamera {
public:
    int32_t   m_mode;          // +0x00
    uint32_t  m_cameraHandle;  // +0x04
    Camera   *m_currentCamera; // +0x08
    bool8_t   m_cameraFlag1FD; // +0x0C

    void SetCameraFlag1FD(bool8_t enabled);
    void ApplyTransform(const Mat44f *mat, float fov);
    void SetCustomTransform(const Mat44f *mat, float fov);
    static bool __cdecl IsVehicleAttachedMode(int32_t mode);
};

class ReplaySystem {
public:
    uint8_t       m_pad_00[0x4E588];
    int32_t       m_mode;         // +0x4E588
    ReplayStream *m_activeStream; // +0x4E58C
    uint8_t       m_pad_4E590[0x414];
    ReplayStream *m_saveStream;   // +0x4E9A4

    ReplayStreamHeader *GetActiveStreamHeader() const;
    ReplayStreamHeader *GetSaveStreamHeader() const;
};

#endif // DSF_DECOMP_REPLAY_CORE_TYPES_H
