#include "render/SkidmarkRibbon.h"

struct SkidmarkPriorityPair { float priority; SkidmarkRibbon *ribbon; };
int32_t __cdecl SkidmarkPriorityPair_Partition(SkidmarkPriorityPair *, int32_t, int32_t, int32_t);

// FUNCTION: DRIVER 0x005301B0
void __cdecl SkidmarkPriorityPair_QuickSelect(SkidmarkPriorityPair *arr, int32_t left, int32_t right, int32_t kth) {
    while (left < right && left < kth && right > kth) {
        int32_t pivot = SkidmarkPriorityPair_Partition(arr, left, right, left + (right - left) / 2);
        SkidmarkPriorityPair_QuickSelect(arr, left, pivot - 1, kth);
        left = pivot + 1;
    }
}
