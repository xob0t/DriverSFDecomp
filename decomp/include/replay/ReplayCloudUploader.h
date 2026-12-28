#ifndef DSF_DECOMP_REPLAY_CLOUD_UPLOADER_H
#define DSF_DECOMP_REPLAY_CLOUD_UPLOADER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class ReplaySaveBufferRef;

// Known prefix of the service at Engine +0x600. The constructor at
// 0x004B6390 installs the vftable in the first word and sets state 3 (idle).
class ReplayCloudUploader {
public:
    uint32_t m_pad_00;         // +0x00
    int32_t  m_uploadFsmState; // +0x04

    void QueueClipUpload(ReplaySaveBufferRef *bufRef, uint32_t byteSize, const char *clipName); // 0x004B6450
};

#define REPLAY_UPLOAD_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
REPLAY_UPLOAD_STATIC_ASSERT(offsetof(ReplayCloudUploader, m_uploadFsmState) == 0x04, assert_replay_upload_state);
#undef REPLAY_UPLOAD_STATIC_ASSERT

#endif
