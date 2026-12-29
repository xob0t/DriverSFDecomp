#ifndef DSF_UI_FRONTEND_OVERLAY_MANAGER_H
#define DSF_UI_FRONTEND_OVERLAY_MANAGER_H

#include "common/dsf_integer_types.h"

// Virtual interface used by the online HUDs and garage. Only the vfptr is visible here.
class FrontendOverlayManager {
public:
    virtual void f0_a_0();
    virtual void f0_a_1();
    virtual void f0_a_2();
    virtual void f0_a_3();
    virtual void f0_b_0();
    virtual void f0_b_1();
    virtual void f0_b_2();
    virtual void f0_b_3();
    virtual int32_t GetTimeMs(); // +0x20 (slot 8)
    virtual void f0_c_1();
    virtual void f0_c_2();
    virtual void f0_c_3();
    virtual void f0_d_0();
    virtual void f0_d_1();
    virtual void f0_d_2();
    virtual void f0_d_3();
    virtual void f1_0();
    virtual void f1_1();
    virtual void f1_2();
    virtual void OnMenuUnloading(); // +0x4C
};

#endif
