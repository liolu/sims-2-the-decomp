/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CGhostController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the ghost controller (type 0x2B): no fridge targeted (+0x40) and no disturbance in progress
 * (+0x54). */
extern "C" void *CGhostController_Ctor(void *self, void *arg1) {
    u8 *ownParams;
    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    ownParams          = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CGhostController_vtable;
    ControllerParams_Ctor(ownParams);
    ControllerParams_SetType(ownParams, 0x2B);
    *(s8 *) (ownParams + 0x10)    = 1;
    *(s32 *) (ownParams + 0x18)   = 9;
    *(s32 *) (ownParams + 0x14)   = *(s32 *) (ownParams + 0x18);
    *(s32 *) ((u8 *) self + 0x48) = 0;
    *(s32 *) ((u8 *) self + 0x4C) = 0;
    *(s32 *) ((u8 *) self + 0x50) = 0;
    *(s16 *) ((u8 *) self + 0x10) = 0x2B;
    ((VE *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    *(s8 *) ((u8 *) self + 0x34)  = 0;
    *(s8 *) ((u8 *) self + 0x35)  = 0;
    *(s32 *) ((u8 *) self + 0x38) = 0;
    *(s8 *) ((u8 *) self + 0x54)  = 0;
    *(s32 *) ((u8 *) self + 0x40) = 0;
    return self;
}
