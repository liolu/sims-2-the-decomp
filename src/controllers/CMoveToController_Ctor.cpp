/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK CMoveToControllerParams_Ctor(void *);
extern M2C_UNK CMoveToController_vtable;
}
struct VB {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the controller that moves in a straight line to a point (type 6): zero velocity at first, then
 * reads the received parameters. */
extern "C" void *CMoveToController_Ctor(void *self, void *arg1) {
    u8 *obj;
    obj = (u8 *) self;
    CController_Ctor(self, arg1, obj + 0x18);
    *(M2C_UNK **) self = (M2C_UNK *) &CMoveToController_vtable;
    CMoveToControllerParams_Ctor(obj + 0x18);
    *(s32 *) ((u8 *) self + 0x44) = 0;
    *(s32 *) ((u8 *) self + 0x48) = 0;
    *(s32 *) ((u8 *) self + 0x4C) = 0;
    *(s16 *) ((u8 *) self + 0x10) = 6;
    ((VB *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    return self;
}
