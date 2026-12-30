/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CMessageController_vtable;
}
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the controller that sends a message to an actor (type 0x21): no recipient and message 0x60 by
 * default. */
extern "C" void *CMessageController_Ctor(void *self, void *arg1) {
    void *params;
    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CMessageController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x21);
    *(s32 *) ((u8 *) params + 0x10) = 0;
    *(s16 *) ((u8 *) params + 0x14) = 0x60;
    *(s32 *) ((u8 *) params + 0x18) = 0;
    *(s16 *) ((u8 *) self + 0x10)   = 0x21;
    ((VC *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    return self;
}
