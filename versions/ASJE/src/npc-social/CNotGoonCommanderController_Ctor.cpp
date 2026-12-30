/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CNotGoonCommanderController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the controller of the allied Emperor Xizzle, NPC 0x38 (type 0x4B): no victim (+0x34), no target
 * object (+0x44) and zero action delay (+0x48). */
extern "C" void *CNotGoonCommanderController_Ctor(void *self, void *owner) {
    u8 *params;
    CController_Ctor(self, owner, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CNotGoonCommanderController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x4B);
    *(s8 *) (params + 0x10)       = 1;
    *(s32 *) (params + 0x18)      = 9;
    *(s32 *) (params + 0x14)      = *(s32 *) (params + 0x18);
    *(s16 *) ((u8 *) self + 0x10) = 0x4B;
    ((VE *) self)->f3(*(s32 *) ((u8 *) owner + 4));
    *(s8 *) ((u8 *) self + 0x38)  = 0;
    *(s8 *) ((u8 *) self + 0x39)  = 0;
    *(s32 *) ((u8 *) self + 0x3C) = 0;
    *(s32 *) ((u8 *) self + 0x44) = 0;
    *(s16 *) ((u8 *) self + 0x48) = 0;
    *(s32 *) ((u8 *) self + 0x34) = 0;
    return self;
}
