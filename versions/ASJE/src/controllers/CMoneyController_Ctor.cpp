/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *a);
};

extern "C" void CController_Ctor(void *, void *, void *);
extern "C" void ControllerParams_Ctor(void *);
extern "C" void ControllerParams_SetType(void *, s32);
extern "C" M2C_UNK CMoneyController_vtable;

/* Constructor of the controller that adds or removes money (type 0x4A): zero amount by default. */
extern "C" void *CMoneyController_Ctor(void *self, void *arg1) {
    void *params;

    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    params          = (u8 *) self + 0x18;
    *(void **) self = (void *) &CMoneyController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x4A);
    *(s32 *) ((u8 *) params + 0x10) = 0;
    *(u16 *) ((u8 *) self + 0x10)   = 0x4A;
    ((VA *) self)->f3(*(void **) ((u8 *) arg1 + 4));
    return self;
}
