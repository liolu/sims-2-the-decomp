/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CFlameController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the flame controller: type 28 (0x1C), then copies the received parameters with SetParams. */
extern "C" void *CFlameController_Ctor(void *self, void *initData) {
    u8 *params;
    CController_Ctor(self, initData, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CFlameController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x1C);
    *(s16 *) ((u8 *) self + 0x10) = 0x1C;
    ((VE *) self)->f3(*(s32 *) ((u8 *) initData + 4));
    return self;
}
