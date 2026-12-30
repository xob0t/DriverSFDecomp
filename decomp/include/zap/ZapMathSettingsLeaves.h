#ifndef DSF_SPIKE_000F07E0_ZAP_MATH_SETTINGS_LEAVES_H
#define DSF_SPIKE_000F07E0_ZAP_MATH_SETTINGS_LEAVES_H

#include "dsf_decomp.h"
#include "ai/AIVec4.h"
#include "zap/ZapLevelSettings.h"
#include <stddef.h>
#include <string.h>
#include <float.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(cond, name) typedef char dsf_layout_assert_##name[(cond) ? 1 : -1]
#endif

extern float __cdecl Math_FastSin(float rad);

class PlayerZapController;

struct LineQueryVec4 {
    float x;
    float y;
    float z;
    float w;

    LineQueryVec4() {}
    LineQueryVec4(float vx, float vy, float vz, float vw) : x(vx), y(vy), z(vz), w(vw) {}
    LineQueryVec4 &operator=(const LineQueryVec4 &o) {
        memcpy(this, &o, sizeof(LineQueryVec4));
        return *this;
    }
};

// Matches decomp/include/citylock/CityLockBarriers.h layout identically (sizeof == 0x74).
struct LineSegmentQuery {
    LineQueryVec4 m_segStart;      // +0x00
    LineQueryVec4 m_segEnd;        // +0x10
    LineQueryVec4 m_queryPoint;    // +0x20
    LineQueryVec4 m_segDelta;      // +0x30
    LineQueryVec4 m_clampedT;      // +0x40
    LineQueryVec4 m_offsetToPoint; // +0x50
    LineQueryVec4 m_closestPoint;  // +0x60
    float         m_distSq;        // +0x70

    void Init();
    LineSegmentQuery &Copy(const LineSegmentQuery &src);
};

// Matches decomp/include/zap/ZapSettings.h layout identically (sizeof == 0x380).
class ZapSettings {
public:
    ZapLevelSettings     m_levels[9];        // +0x000..+0x2F3
    float                m_param2F4;         // +0x2F4
    float                m_param2F8;         // +0x2F8
    uint8_t              m_pad_2FC[8];       // +0x2FC..+0x303
    float                m_param304;         // +0x304
    float                m_param308;         // +0x308
    float                m_param30C;         // +0x30C
    float                m_param310;         // +0x310
    float                m_param314;         // +0x314
    float                m_param318;         // +0x318
    bool8_t              m_flag31C;          // +0x31C
    uint8_t              m_pad_31D[3];       // +0x31D..+0x31F
    float                m_param320;         // +0x320 (0.01f)
    float                m_param324;         // +0x324 (0.82f)
    float                m_param328;         // +0x328 (0.1f)
    float                m_param32C;         // +0x32C (0.002f)
    float                m_param330;         // +0x330 (0.5f)
    float                m_param334;         // +0x334 (1.0f)
    float                m_param338;         // +0x338 (40.0f)
    float                m_param33C;         // +0x33C (0.0f)
    float                m_param340;         // +0x340 (0.0f)
    float                m_param344;         // +0x344 (0.0f)
    float                m_param348;         // +0x348 (0.0f)
    float                m_param34C;         // +0x34C (0.0f)
    float                m_param350;         // +0x350 (0.0f)
    uint32_t             m_pad_354;          // +0x354
    float                m_param358;         // +0x358 (0.0f)
    float                m_param35C;         // +0x35C (0.0f)
    float                m_leaveLevel0Param; // +0x360 (1.0f)
    float                m_param364;         // +0x364 (0.5f)
    float                m_angleRateClamp;   // +0x368 (2.0e9f)
    PlayerZapController *m_ownerPlayerZap;   // +0x36C
    float                m_boostVelScale;    // +0x370
    float                m_boostVelFactor;   // +0x374
    float                m_boostDotMin;      // +0x378
    float                m_boostDotGain;     // +0x37C

    ZapSettings();
};

float __stdcall ZapSpawn_ComputeClosestApproachDistSq(
    const Vec4f *posA,
    const Vec4f *velA,
    const Vec4f *posB,
    const Vec4f *velB,
    float maxTime);

AIVec4 *__cdecl ZapCamera_ComputeOrbitOffsetPoint(
    AIVec4 *outPos,
    const AIVec4 *center,
    float radius,
    float angleRad,
    float yOffset);

DSF_LAYOUT_ASSERT(sizeof(LineSegmentQuery) == 0x74, LineSegmentQuery_size);
DSF_LAYOUT_ASSERT(offsetof(LineSegmentQuery, m_segStart) == 0x00, LineSegmentQuery_m_segStart);
DSF_LAYOUT_ASSERT(offsetof(LineSegmentQuery, m_segEnd) == 0x10, LineSegmentQuery_m_segEnd);
DSF_LAYOUT_ASSERT(offsetof(LineSegmentQuery, m_queryPoint) == 0x20, LineSegmentQuery_m_queryPoint);
DSF_LAYOUT_ASSERT(offsetof(LineSegmentQuery, m_segDelta) == 0x30, LineSegmentQuery_m_segDelta);
DSF_LAYOUT_ASSERT(offsetof(LineSegmentQuery, m_clampedT) == 0x40, LineSegmentQuery_m_clampedT);
DSF_LAYOUT_ASSERT(offsetof(LineSegmentQuery, m_offsetToPoint) == 0x50, LineSegmentQuery_m_offsetToPoint);
DSF_LAYOUT_ASSERT(offsetof(LineSegmentQuery, m_closestPoint) == 0x60, LineSegmentQuery_m_closestPoint);
DSF_LAYOUT_ASSERT(offsetof(LineSegmentQuery, m_distSq) == 0x70, LineSegmentQuery_m_distSq);
DSF_LAYOUT_ASSERT(sizeof(ZapSettings) == 0x380, ZapSettings_size);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_param2F4) == 0x2F4, ZapSettings_m_param2F4);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_param320) == 0x320, ZapSettings_m_param320);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_leaveLevel0Param) == 0x360, ZapSettings_m_leaveLevel0Param);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_param364) == 0x364, ZapSettings_m_param364);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_angleRateClamp) == 0x368, ZapSettings_m_angleRateClamp);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_ownerPlayerZap) == 0x36C, ZapSettings_m_ownerPlayerZap);

#endif // DSF_SPIKE_000F07E0_ZAP_MATH_SETTINGS_LEAVES_H
