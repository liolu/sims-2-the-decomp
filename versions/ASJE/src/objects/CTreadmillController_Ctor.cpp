/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};
extern "C" void CController_Ctor(void *, s32, void *);
extern "C" void ControllerParams_Ctor(void *, void *);
extern "C" void ControllerParams_SetType(void *, s32);
extern u8 CTreadmillController_vtable;

/* Constructs controller 65 (treadmill): no Sim (+0x28), state +0x2C and frame counter +0x2D set to 0. */
extern "C" void *CTreadmillController_Ctor(void *arg0, void *createInfo) {
    void *self;
    void *a1;
    void *params;
    self = arg0;
    a1   = createInfo;
    CController_Ctor(self, (s32) a1, (u8 *) self + 0x18);
    params          = (u8 *) self + 0x18;
    *(void **) self = &CTreadmillController_vtable;
    ControllerParams_Ctor(params, &CTreadmillController_vtable);
    ControllerParams_SetType(params, 0x41);
    *(u16 *) ((u8 *) self + 0x10) = 0x41;
    ((VA *) self)->f3(*(s32 *) ((u8 *) a1 + 4));
    *(s32 *) ((u8 *) self + 0x28) = 0;
    *(s8 *) ((u8 *) self + 0x2c)  = 0;
    *(s8 *) ((u8 *) self + 0x2d)  = 0;
    return self;
}
