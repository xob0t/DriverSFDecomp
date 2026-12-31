#ifndef DSF_WORLD_SPOOL_ASYNC_IO_JOB_H
#define DSF_WORLD_SPOOL_ASYNC_IO_JOB_H

#include "common/dsf_base.h"

struct SpoolIoRequest {
    uint32_t m_kind;
    float m_deadline;
    uint8_t m_pad08[8];
    float m_explicitTime;
    uint8_t m_pad14[0x404];
    int32_t m_byteSize;
};

class SpoolIoClient {
public:
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual bool Poll(SpoolIoRequest *request) = 0;
    virtual void Cancel(SpoolIoRequest *request) = 0;
    virtual void OnFinished(SpoolIoRequest *request) = 0;
};

// The scheduler constructs a pool of sixteen 0x20-byte jobs. Only the
// recovered entries of the table at 0x00DE4920 have declarations here.
class SpoolAsyncIoJob {
public:
    void **m_vftable;
    SpoolIoClient *m_client;
    SpoolIoRequest *m_request;
    uint16_t m_seqId;
    uint8_t m_pad0E[2];
    uint32_t m_state;
    float m_deadline;
    float m_estDuration;
    bool8_t m_inFlight;
    bool8_t m_isComplete;
    bool8_t m_flag1E;
    bool8_t m_flag1F;

    void Bind(SpoolIoClient *client, SpoolIoRequest *request);
    void UpdateDeadline(uint32_t);
    float GetDeadline() const;
    float GetEstimatedDuration() const;
    void ClearOutput(uint32_t *out) const;
    void SetState(uint32_t state);
    uint32_t GetState() const;
    uint16_t GetSequence() const;
    void SetFlag1E();
    void ClearFlag1E();
    bool8_t GetFlag1E() const;
    void SetFlag1EFromSlot29();
    bool IsNotInFlight() const;
    bool8_t IsInFlight() const;
    bool8_t IsComplete() const;
    void Finish();
    const char *GetStatusName() const;
    const char *GetDefaultStatusName() const;
};

DSF_LAYOUT_ASSERT(sizeof(SpoolAsyncIoJob) == 0x20, spool_async_job_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolAsyncIoJob, m_client) == 0x4, SpoolAsyncIoJob_m_client);
DSF_LAYOUT_ASSERT(offsetof(SpoolAsyncIoJob, m_request) == 0x8, SpoolAsyncIoJob_m_request);
DSF_LAYOUT_ASSERT(offsetof(SpoolAsyncIoJob, m_seqId) == 0xC, SpoolAsyncIoJob_m_seqId);
DSF_LAYOUT_ASSERT(offsetof(SpoolAsyncIoJob, m_state) == 0x10, SpoolAsyncIoJob_m_state);
DSF_LAYOUT_ASSERT(offsetof(SpoolAsyncIoJob, m_deadline) == 0x14, SpoolAsyncIoJob_m_deadline);
DSF_LAYOUT_ASSERT(offsetof(SpoolAsyncIoJob, m_estDuration) == 0x18, SpoolAsyncIoJob_m_estDuration);
DSF_LAYOUT_ASSERT(offsetof(SpoolAsyncIoJob, m_inFlight) == 0x1C, SpoolAsyncIoJob_m_inFlight);
DSF_LAYOUT_ASSERT(offsetof(SpoolAsyncIoJob, m_isComplete) == 0x1D, SpoolAsyncIoJob_m_isComplete);
DSF_LAYOUT_ASSERT(offsetof(SpoolAsyncIoJob, m_flag1E) == 0x1E, SpoolAsyncIoJob_m_flag1E);
DSF_LAYOUT_ASSERT(offsetof(SpoolAsyncIoJob, m_flag1F) == 0x1F, SpoolAsyncIoJob_m_flag1F);
DSF_LAYOUT_ASSERT(offsetof(SpoolIoRequest, m_kind) == 0x0, SpoolIoRequest_m_kind);
DSF_LAYOUT_ASSERT(offsetof(SpoolIoRequest, m_deadline) == 0x4, SpoolIoRequest_m_deadline);
DSF_LAYOUT_ASSERT(offsetof(SpoolIoRequest, m_explicitTime) == 0x10, SpoolIoRequest_m_explicitTime);
DSF_LAYOUT_ASSERT(offsetof(SpoolIoRequest, m_byteSize) == 0x418, SpoolIoRequest_m_byteSize);

#endif
