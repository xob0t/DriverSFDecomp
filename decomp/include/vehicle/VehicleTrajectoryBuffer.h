#ifndef DSF_DECOMP_VEHICLE_TRAJECTORY_BUFFER_H
#define DSF_DECOMP_VEHICLE_TRAJECTORY_BUFFER_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "vehicle/TrajectoryVector.h"
#include <bitset>
#include <stddef.h>

struct Mat44;
struct VehicleTrajectoryKeyframe;
struct VehicleTrajectoryControl;

class VehicleTrajectoryBuffer {
public:
    VehicleTrajectoryKeyframe *m_keyframes;         // +0x00
    VehicleTrajectoryControl  *m_controls;          // +0x04
    uint32_t                   m_sampleCount;       // +0x08
    uint32_t                   m_capacity;          // +0x0C
    float                      m_startTime;         // +0x10
    float                      m_endTime;           // +0x14
    float                      m_sampleDt;          // +0x18
    float                      m_invSampleDt;       // +0x1C
    float                      m_defaultBlendParam; // +0x20
    std::bitset<32>            m_flags;             // +0x24

    __declspec(noinline) VehicleTrajectoryBuffer();
    __declspec(noinline) ~VehicleTrajectoryBuffer();

    __declspec(noinline) void InitKeyframesOnly(VehicleTrajectoryKeyframe *keyframes, uint32_t capacity);
    __declspec(noinline) void InitWithControls(void *storage, uint32_t capacity);
    bool IsExpiredAtTime(float time) const;
    void DebugNoop(int32_t unused) const;

    Vec4 ComputeFiniteDiffVelocityAtIndex(int32_t index) const;
    __declspec(noinline) Vec4 SampleTangentAtIndex(int32_t index, float alpha) const;
    __declspec(noinline) Vec4 SampleVelocityAtIndex(int32_t index, float alpha) const;
    void TruncateAfterTime(float time);
    float SampleSpeedAtTime(float time) const;
    float SampleArcLengthAtTime(float time) const;
    Vec4 SampleTangentAtTime(float time) const;
    Vec4 SampleVelocityAtTime(float time) const;
    void SampleFiniteDiffVelocityAtTime(Vec4f *outVelocity, float time) const;
    Vec4 SampleAngularVelocityAtTime(float time) const;
    Vec4 SampleLinearAccelAtTime(float time) const;
    VehicleTrajectoryControl *GetControlAtTime(float time) const;
    Mat44 *SampleWorldMatrixAtIndex(Mat44 *out, int32_t index, float alpha) const;

    // External methods
    void FindSampleAtTime(float time, uint32_t *outIndex, float *outAlpha) const;
    Vec4 ComputeAngularVelocityAtIndex(uint32_t index) const;
    Vec4 ComputeLinearAccelAtIndex(uint32_t index) const;
};

#define DSF_VTB_STATIC_ASSERT(cond, name) typedef char dsf_vtb_assert_##name[(cond) ? 1 : -1]
DSF_VTB_STATIC_ASSERT(offsetof(VehicleTrajectoryBuffer, m_invSampleDt) == 0x1C, inv_sample_dt);
DSF_VTB_STATIC_ASSERT(sizeof(VehicleTrajectoryBuffer) == 0x28, vtb_size);
#undef DSF_VTB_STATIC_ASSERT

#endif
