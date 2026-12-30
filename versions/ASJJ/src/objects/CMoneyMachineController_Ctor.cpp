/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void CController_Ctor(void *a, void *b, void *c);
void ControllerParams_Ctor(void *a);
void ControllerParams_SetType(void *a, s32 b);
extern u8 CMoneyMachineController_vtable;
}

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *a);
};

/* Constructor of controller 67 (money machine): type 0x43, copies the parameters, "caught" flag +0x2D cleared. */
extern "C" void *CMoneyMachineController_Ctor(void *self, void *initData) {
    u8 *params = (u8 *) self + 0x18;
    CController_Ctor(self, initData, params);
    params          = (u8 *) self + 0x18;
    *(void **) self = (void *) &CMoneyMachineController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x43);
    *(u16 *) ((u8 *) self + 0x10) = 0x43;
    ((VA *) self)->f3(*(void **) ((u8 *) initData + 4));
    *(u8 *) ((u8 *) self + 0x2D) = 0;
    return self;
}
