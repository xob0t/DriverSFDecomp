#include "citylock/RouteArrowsTracking.h"

// FUNCTION: DRIVER 0x007D58D0
void __cdecl RouteArrowArray_PushHeap(
    RouteArrowIter first,
    ptrdiff_t hole,
    ptrdiff_t top,
    RouteArrowEntry val,
    RouteArrowCmpFn pred)
{
    for (ptrdiff_t idx = (hole - 1) / 2;
         top < hole && pred(first.m_ptr[idx], val);
         idx = (hole - 1) / 2)
    {
        *(first + hole) = *(first + idx);
        hole = idx;
    }
    *(first + hole) = val;
}

// FUNCTION: DRIVER 0x007D5950
RouteArrowIter __cdecl RouteArrowArray_CopyBackward(
    RouteArrowIter first,
    RouteArrowIter last,
    RouteArrowIter dest,
    std::forward_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    while (first != last) {
        *--dest = *--last;
    }
    return dest;
}
