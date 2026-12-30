/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

extern "C" void CController_Ctor(void *, void *, void *);
extern "C" void ControllerParams_Ctor(void *);
extern "C" void ControllerParams_SetType(void *, s32);
extern "C" u8 CLookAtController_vtable;

/* Constructor of the controller that keeps turning an actor toward another (type 4): no target at first. */
extern "C" void *CLookAtController_Ctor(void *self, void *arg1) {
    void *params;
    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    params          = (u8 *) self + 0x18;
    *(void **) self = (void *) &CLookAtController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 4);
    *(s32 *) ((u8 *) params + 0x10) = 0;
    *(u16 *) ((u8 *) self + 0x10)   = 4;
    ((VA *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    return self;
}
