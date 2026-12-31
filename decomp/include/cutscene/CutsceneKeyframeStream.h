#ifndef DSF_CUTSCENE_KEYFRAME_STREAM_H
#define DSF_CUTSCENE_KEYFRAME_STREAM_H

#include "common/dsf_integer_types.h"
#include <stddef.h>
#include <string.h>

struct CutsceneKeyframeEntry;

class CutsceneKeyframeStream {
public:
    uint32_t m_entryStride; // +0x04
    uint32_t m_keyCount;    // +0x08
    uint8_t *m_keyData;     // +0x0C

    virtual ~CutsceneKeyframeStream() {}

    void SetComponentCount(uint32_t componentCount);
    void SetData(uint32_t keyCount, void *keyData);

    __forceinline CutsceneKeyframeEntry *GetEntry(uint32_t index) const {
        return reinterpret_cast<CutsceneKeyframeEntry *>(m_keyData + index * m_entryStride);
    }

    __forceinline uint32_t *GetKeyPayload(uint32_t index) const {
        return reinterpret_cast<uint32_t *>(m_keyData + index * m_entryStride + 8);
    }

    __forceinline float GetKeyTime(uint32_t index) const {
        float time;
        memcpy(&time, m_keyData + index * m_entryStride, sizeof(time));
        return time;
    }
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_CKS_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(CutsceneKeyframeStream) == 0x10, cks_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(CutsceneKeyframeStream, m_entryStride) == 0x04, cks_stride);
DSF_LAYOUT_ASSERT(offsetof(CutsceneKeyframeStream, m_keyData) == 0x0C, cks_data);
#endif
#ifdef DSF_LOCAL_CKS_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_CKS_ASSERT
#endif

#endif // DSF_CUTSCENE_KEYFRAME_STREAM_H
