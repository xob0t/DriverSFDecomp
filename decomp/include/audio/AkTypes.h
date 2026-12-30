#ifndef DSF_AUDIO_AK_TYPES_H
#define DSF_AUDIO_AK_TYPES_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace Wwise AkVector & AkListenerPosition structs.
struct AkVector {
    float x;
    float y;
    float z;
};

struct AkListenerPosition {
    AkVector orientationFront;
    AkVector orientationTop;
    AkVector position;
};

DSF_LAYOUT_ASSERT(sizeof(AkVector) == 0x0C, AkVector_size);
DSF_LAYOUT_ASSERT(offsetof(AkVector, x) == 0x00, AkVector_x);
DSF_LAYOUT_ASSERT(offsetof(AkVector, y) == 0x04, AkVector_y);
DSF_LAYOUT_ASSERT(offsetof(AkVector, z) == 0x08, AkVector_z);
DSF_LAYOUT_ASSERT(sizeof(AkListenerPosition) == 0x24, AkListenerPosition_size);
DSF_LAYOUT_ASSERT(offsetof(AkListenerPosition, orientationFront) == 0x00, AkListenerPosition_orientationFront);
DSF_LAYOUT_ASSERT(offsetof(AkListenerPosition, orientationTop) == 0x0C, AkListenerPosition_orientationTop);
DSF_LAYOUT_ASSERT(offsetof(AkListenerPosition, position) == 0x18, AkListenerPosition_position);

#endif // DSF_AUDIO_AK_TYPES_H
