/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CDestroySatDishController_vtable;
}
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of controller 63 (satellite dish destruction): type 0x3F, scene step +0x2C set to 0. */
extern "C" void *CDestroySatDishController_Ctor(void *self, void *params) {
    void *ownParams;
    CController_Ctor(self, params, (u8 *) self + 0x18);
    ownParams          = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CDestroySatDishController_vtable;
    ControllerParams_Ctor(ownParams);
    ControllerParams_SetType(ownParams, 0x3f);
    *(s32 *) ((u8 *) ownParams + 0x10) = 0;
    *(s16 *) ((u8 *) self + 0x10)      = 0x3f;
    ((VC *) self)->f3(*(s32 *) ((u8 *) params + 4));
    *(s8 *) ((u8 *) self + 0x2c) = 0;
    return self;
}
