#ifndef DSF_CAMERA_REGISTRY_H
#define DSF_CAMERA_REGISTRY_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace camera render listener interface and global registry (size 0x204).
class ICameraRenderListener {
public:
    virtual void OnResolutionChanged(uint32_t width, uint32_t height) = 0;
};

struct CameraRegistry {
    ICameraRenderListener *m_entries[128];
    uint32_t               m_count;

    bool8_t Remove(ICameraRenderListener *listener);
};

DSF_LAYOUT_ASSERT(sizeof(ICameraRenderListener) == 0x04, ICameraRenderListener_size);
DSF_LAYOUT_ASSERT(sizeof(CameraRegistry) == 0x204, CameraRegistry_size);
DSF_LAYOUT_ASSERT(offsetof(CameraRegistry, m_entries) == 0x00, CameraRegistry_m_entries);
DSF_LAYOUT_ASSERT(offsetof(CameraRegistry, m_count) == 0x200, CameraRegistry_m_count);

#endif // DSF_CAMERA_REGISTRY_H
