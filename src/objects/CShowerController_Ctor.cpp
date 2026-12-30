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
extern u8 CShowerController_vtable;
extern u8 gState;

/* Constructor of controller 37: shower free (+0x2C = 0) and the current outfit of the Sim (State+0x12) saved at
 * +0x2D. */
extern "C" void *CShowerController_Ctor(void *memory, void *initData) {
    void *self;
    void *setup;
    void *params;
    self  = memory;
    setup = initData;
    CController_Ctor(self, (s32) setup, (u8 *) self + 0x18);
    params          = (u8 *) self + 0x18;
    *(void **) self = &CShowerController_vtable;
    ControllerParams_Ctor(params, &CShowerController_vtable);
    ControllerParams_SetType(params, 0x25);

    *(u16 *) ((u8 *) self + 0x10) = 0x25;
    ((VA *) self)->f3(*(s32 *) ((u8 *) setup + 4));
    *(u8 *) ((u8 *) self + 0x2c) = 0;
    *(u8 *) ((u8 *) self + 0x2d) = (*(u8 **) &gState)[0x12];
    return self;
}
