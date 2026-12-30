/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CUseFridgeController_vtable;
}
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructs controller 32 (fridge use): no fridge and default mode 2 before the parameters are copied. */
extern "C" void *CUseFridgeController_Ctor(void *self, void *createInfo) {
    void *params;
    CController_Ctor(self, createInfo, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CUseFridgeController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x20);
    *(s32 *) ((u8 *) params + 0x10) = 0;
    *(s8 *) ((u8 *) params + 0x14)  = 2;
    *(s16 *) ((u8 *) self + 0x10)   = 0x20;
    ((VC *) self)->f3(*(s32 *) ((u8 *) createInfo + 4));
    return self;
}
