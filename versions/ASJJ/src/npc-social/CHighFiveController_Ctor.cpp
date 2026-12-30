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
extern "C" M2C_UNK CHighFiveController_vtable;

/* Constructor of the high five gesture controller (type 0xB): no partner by default. */
extern "C" void *CHighFiveController_Ctor(void *self, void *owner) {
    void *params;

    CController_Ctor(self, owner, (u8 *) self + 0x18);
    params          = (u8 *) self + 0x18;
    *(void **) self = (void *) &CHighFiveController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0xB);
    *(s32 *) ((u8 *) params + 0x10) = 0;
    *(u16 *) ((u8 *) self + 0x10)   = 0xB;
    ((VA *) self)->f3(*(void **) ((u8 *) owner + 4));
    return self;
}
