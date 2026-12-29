#ifndef DSF_COMMON_READ_WRITE_BARRIER_H
#define DSF_COMMON_READ_WRITE_BARRIER_H

extern "C" {
    void __cdecl _ReadWriteBarrier(void);
}
#pragma intrinsic(_ReadWriteBarrier)

#endif
