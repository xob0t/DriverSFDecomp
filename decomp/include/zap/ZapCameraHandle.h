#ifndef DSF_DECOMP_ZAP_CAMERA_HANDLE_H
#define DSF_DECOMP_ZAP_CAMERA_HANDLE_H

class ZapCamera;

template <typename T>
struct WeakHandle {
    T *ptr;
    WeakHandle() : ptr(0) {}
    WeakHandle(T *p) : ptr(p) {}
    WeakHandle(const WeakHandle &o) : ptr(o.ptr) {}
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
};

struct ZapCameraHandle {
    ZapCamera *ptr;
};

typedef char assert_WeakZapCamera_size[sizeof(WeakHandle<ZapCamera>) == 4 ? 1 : -1];
typedef char assert_ZapCameraHandle_size[sizeof(ZapCameraHandle) == 4 ? 1 : -1];

#endif
