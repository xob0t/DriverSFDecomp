#ifndef DSF_DECOMP_COMMON_FILELAYER_H
#define DSF_DECOMP_COMMON_FILELAYER_H

#include "common/dsf_integer_types.h"

extern int32_t __cdecl FileLayer_Open(const char *path, int32_t mode);
extern uint32_t __cdecl FileLayer_GetSize(int32_t handle);
extern void __cdecl FileLayer_Read(int32_t handle, void *dst, uint32_t size);
extern bool8_t __cdecl FileLayer_IsBusy(int32_t handle);
extern bool __cdecl FileLayer_IsHandleInvalid(int32_t handle);
extern void __cdecl FileLayer_Close(int32_t handle);

extern bool __cdecl FileLayer_WaitOrCancelIo(uint32_t handle);
extern void __cdecl FileLayer_Write(uint32_t handle, void *buffer, int32_t size);

#endif // DSF_DECOMP_COMMON_FILELAYER_H
