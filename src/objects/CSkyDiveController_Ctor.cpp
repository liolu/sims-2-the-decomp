/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void CController_Ctor(void *a, void *b, void *c);
void ControllerParams_Ctor(void *a);
void ControllerParams_SetType(void *a, s32 b);
extern u8 CSkyDiveController_vtable;
}

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *a);
};

/* Constructs controller 53 (skydiving machine): type 0x35, copies the parameters, no flight in progress (+0x2C =
 * 0). */
extern "C" void *CSkyDiveController_Ctor(void *self, void *createInfo) {
    u8 *params = (u8 *) self + 0x18;
    CController_Ctor(self, createInfo, params);
    params          = (u8 *) self + 0x18;
    *(void **) self = (void *) &CSkyDiveController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x35);
    *(u16 *) ((u8 *) self + 0x10) = 0x35;
    ((VA *) self)->f3(*(void **) ((u8 *) createInfo + 4));
    *(u8 *) ((u8 *) self + 0x2C) = 0;
    return self;
}
