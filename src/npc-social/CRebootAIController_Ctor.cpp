/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CRebootAIController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the controller that restarts the behaviour of a character (type 0x49): no field of its own, it
 * acts on its first update. */
extern "C" void *CRebootAIController_Ctor(void *self, void *owner) {
    u8 *params;
    CController_Ctor(self, owner, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CRebootAIController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x49);
    *(s16 *) ((u8 *) self + 0x10) = 0x49;
    ((VE *) self)->f3(*(s32 *) ((u8 *) owner + 4));
    return self;
}
