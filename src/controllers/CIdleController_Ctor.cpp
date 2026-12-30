/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CIdleController_vtable;
}
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the idle controller with random small gestures (type 1): enabled, per-character animations, one
 * gesture every 9 loops. */
extern "C" void *CIdleController_Ctor(void *self, void *arg1) {
    u8 *params;
    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CIdleController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 1);
    *(s8 *) (params + 0x11)       = 1;
    *(s32 *) (params + 0x18)      = 9;
    *(s32 *) (params + 0x14)      = *(s32 *) (params + 0x18);
    *(s8 *) (params + 0x10)       = 1;
    *(s16 *) ((u8 *) self + 0x10) = 1;
    ((VC *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    return self;
}
