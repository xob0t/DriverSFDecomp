#ifndef DSF_VEHICLE_TRAILERPATH_H
#define DSF_VEHICLE_TRAILERPATH_H

#include "common/dsf_base.h"

// Each vtable begins with a deleting destructor. Only the recovered slots are named here.
struct TrailerPathSample {
    Vec4f pos_xyz_and_time_w;
    Vec4f forward_xyz_and_handle_len_w;
};
DSF_LAYOUT_ASSERT(sizeof(TrailerPathSample) == 0x20, trailer_sample_size);
DSF_LAYOUT_ASSERT(offsetof(TrailerPathSample, pos_xyz_and_time_w) + offsetof(Vec4f, w) == 0x0C, trailer_sample_time);

struct TrailerPathBuffer96 {
    void **vftable;
    TrailerPathSample samples[96];
    uint32_t sample_count;
    float startTime;
    float sampleDt;
    float invSampleDt;

    void ResetTiming();
    void Clear();
    bool HasSamples() const;
    float GetStartTime() const;
    void SetStartTime(float value);
    float GetSampleDt() const;
    void SetSampleDt(float value);
    uint32_t GetCount() const;
    uint32_t GetCapacity() const;
    TrailerPathSample *GetSample(uint32_t index);
    // The caller must supply a nonempty path.
    float GetEndTime() const;
};
DSF_LAYOUT_ASSERT(offsetof(TrailerPathBuffer96, samples) == 0x4, TrailerPathBuffer96_samples);
DSF_LAYOUT_ASSERT(offsetof(TrailerPathBuffer96, sample_count) == 0xC04, TrailerPathBuffer96_sample_count);
DSF_LAYOUT_ASSERT(offsetof(TrailerPathBuffer96, startTime) == 0xC08, TrailerPathBuffer96_startTime);
DSF_LAYOUT_ASSERT(offsetof(TrailerPathBuffer96, sampleDt) == 0xC0C, TrailerPathBuffer96_sampleDt);
DSF_LAYOUT_ASSERT(offsetof(TrailerPathBuffer96, invSampleDt) == 0xC10, TrailerPathBuffer96_invSampleDt);
DSF_LAYOUT_ASSERT(sizeof(TrailerPathBuffer96) == 0xC14, TrailerPathBuffer96_size);

struct TrailerPathBuffer20 {
    void **vftable;
    TrailerPathSample samples[20];
    uint32_t sample_count;
    float startTime;
    float sampleDt;
    float invSampleDt;

    void ResetTiming();
    void Clear();
    bool HasSamples() const;
    float GetStartTime() const;
    void SetStartTime(float value);
    float GetSampleDt() const;
    void SetSampleDt(float value);
    uint32_t GetCount() const;
    // The caller must supply a nonempty path.
    float GetEndTime() const;
};
DSF_LAYOUT_ASSERT(offsetof(TrailerPathBuffer20, samples) == 0x4, TrailerPathBuffer20_samples);
DSF_LAYOUT_ASSERT(offsetof(TrailerPathBuffer20, sample_count) == 0x284, TrailerPathBuffer20_sample_count);
DSF_LAYOUT_ASSERT(offsetof(TrailerPathBuffer20, startTime) == 0x288, TrailerPathBuffer20_startTime);
DSF_LAYOUT_ASSERT(offsetof(TrailerPathBuffer20, sampleDt) == 0x28C, TrailerPathBuffer20_sampleDt);
DSF_LAYOUT_ASSERT(offsetof(TrailerPathBuffer20, invSampleDt) == 0x290, TrailerPathBuffer20_invSampleDt);
DSF_LAYOUT_ASSERT(sizeof(TrailerPathBuffer20) == 0x294, TrailerPathBuffer20_size);

#endif
