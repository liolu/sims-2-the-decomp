/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CSetDirtyController_vtable;
}
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the controller that dirties or cleans an object (type 0x3E): null object, id 0x14B = none and
 * clean state. */
extern "C" void *CSetDirtyController_Ctor(void *self, void *owner) {
    void *params;
    CController_Ctor(self, owner, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CSetDirtyController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x3e);
    *(s32 *) ((u8 *) params + 0x10) = 0;
    *(s16 *) ((u8 *) params + 0x14) = 0x14b;
    *(s8 *) ((u8 *) params + 0x16)  = 0;
    *(s16 *) ((u8 *) self + 0x10)   = 0x3e;
    ((VC *) self)->f3(*(s32 *) ((u8 *) owner + 4));
    return self;
}
