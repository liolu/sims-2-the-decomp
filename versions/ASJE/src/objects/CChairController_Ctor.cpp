/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CChairController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the seat, bed and toilet controller (type 0xE): no field of its own, it only answers use
 * messages. */
extern "C" void *CChairController_Ctor(void *self, void *initData) {
    u8 *params;
    CController_Ctor(self, initData, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CChairController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0xE);
    *(s16 *) ((u8 *) self + 0x10) = 0xE;
    ((VE *) self)->f3(*(s32 *) ((u8 *) initData + 4));
    return self;
}
