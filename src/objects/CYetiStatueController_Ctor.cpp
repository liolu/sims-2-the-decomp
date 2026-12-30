/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CYetiStatueController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructs the yeti statue controller: type 72 (0x48), then copies the received parameters through SetParams. */
extern "C" void *CYetiStatueController_Ctor(void *self, void *createInfo) {
    u8 *params;
    CController_Ctor(self, createInfo, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CYetiStatueController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x48);
    *(s16 *) ((u8 *) self + 0x10) = 0x48;
    ((VE *) self)->f3(*(s32 *) ((u8 *) createInfo + 4));
    return self;
}
