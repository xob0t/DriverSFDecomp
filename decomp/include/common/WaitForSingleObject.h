#ifndef DSF_DECOMP_COMMON_WAITFORSINGLEOBJECT_H
#define DSF_DECOMP_COMMON_WAITFORSINGLEOBJECT_H

extern "C" {
    __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *hHandle, unsigned long dwMilliseconds);
}

#endif // DSF_DECOMP_COMMON_WAITFORSINGLEOBJECT_H
