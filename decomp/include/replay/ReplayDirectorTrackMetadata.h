#ifndef DSF_REPLAYDIRECTORTRACKMETADATA_H
#define DSF_REPLAYDIRECTORTRACKMETADATA_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct SerializedVec3 {
    float x;
    float y;
    float z;

    SerializedVec3() {}
    SerializedVec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};

struct SerializedVec4 {
    float x;
    float y;
    float z;
    float w;

    SerializedVec4() {}
    SerializedVec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
};

struct SerializedDirectorShot {
    SerializedVec3 m_position;         // +0x00
    SerializedVec4 m_orientation;      // +0x0C
    float          m_fov;              // +0x1C
    uint16_t       m_startTime50Hz;    // +0x20
    uint16_t       m_duration50Hz;     // +0x22
    uint8_t        m_cameraMode;       // +0x24
    uint8_t        m_speedPreset;      // +0x25
    uint8_t        m_cameraOptionFlag; // +0x26
    uint8_t        m_pad_27;           // +0x27
};

struct ReplayDirectorTrackMetadata {
    void ByteSwap();
    uint32_t               m_recordedEntryCount;     // +0x0000
    uint32_t               m_customShotCount;        // +0x0004
    SerializedDirectorShot m_customShots[128];       // +0x0008..+0x1407
    uint16_t               m_recordedTimes50Hz[2048];// +0x1408..+0x2407
    uint8_t                m_recordedCamModes[2048]; // +0x2408..+0x2C07
    uint8_t                m_recordedExtras[2048];   // +0x2C08..+0x3407
};

DSF_LAYOUT_ASSERT(sizeof(SerializedVec3) == 0x0C, SerializedVec3_shared_size);
DSF_LAYOUT_ASSERT(sizeof(SerializedVec4) == 0x10, SerializedVec4_shared_size);
DSF_LAYOUT_ASSERT(sizeof(SerializedDirectorShot) == 0x28, SerializedDirectorShot_shared_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrackMetadata, m_customShots) == 0x08, Meta_shared_shots);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrackMetadata, m_recordedTimes50Hz) == 0x1408, Meta_shared_times);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrackMetadata, m_recordedCamModes) == 0x2408, Meta_shared_modes);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrackMetadata, m_recordedExtras) == 0x2C08, Meta_shared_extras);
DSF_LAYOUT_ASSERT(sizeof(ReplayDirectorTrackMetadata) == 0x3408, Meta_shared_size);

#endif
