/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CStatPanelController_vtable[];

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *a);
};

extern "C" void CController_Ctor(void *, void *, void *);
extern "C" void ControllerParams_Ctor(void *);
extern "C" void ControllerParams_SetType(void *, s32);

/* Constructor of controller 59 (wall panel): type 0x3B, menu to open read from the parameters (+0x10). */
extern "C" void *CStatPanelController_Ctor(u8 *self, u8 *arg1) {
    u8 *params;

    CController_Ctor(self, arg1, self + 0x18);
    params        = self + 0x18;
    *(u8 **) self = CStatPanelController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x3b);
    *(s32 *) (params + 0x10) = 0;
    *(u16 *) (self + 0x10)   = 0x3b;
    ((VA *) self)->f3(*(void **) (arg1 + 4));
    return self;
}
