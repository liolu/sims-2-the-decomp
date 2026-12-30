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
extern u8 CFailureController_vtable;

/* Constructs controller 51 (player failure): type 0x33, cause, destination and flag +0x30 set to 0 before the
 * parameters are copied. */
extern "C" void *CFailureController_Ctor(void *arg0, void *createInfo) {
    void *self;
    void *a1;
    void *params;
    self = arg0;
    a1   = createInfo;
    CController_Ctor(self, (s32) a1, (u8 *) self + 0x18);
    params          = (u8 *) self + 0x18;
    *(void **) self = &CFailureController_vtable;
    ControllerParams_Ctor(params, &CFailureController_vtable);
    ControllerParams_SetType(params, 0x33);
    *(s32 *) ((u8 *) params + 0x10) = 0;
    *(s32 *) ((u8 *) params + 0x14) = 0;
    *(s8 *) ((u8 *) params + 0x18)  = 0;
    *(u16 *) ((u8 *) self + 0x10)   = 0x33;
    ((VA *) self)->f3(*(s32 *) ((u8 *) a1 + 4));
    return self;
}
