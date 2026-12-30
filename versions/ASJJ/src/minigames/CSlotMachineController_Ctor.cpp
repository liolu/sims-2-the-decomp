/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CSlotMachineController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the slot machine controller: type 44 (0x2C), then copies the received parameters through
 * SetParams. */
extern "C" void *CSlotMachineController_Ctor(void *self, void *params) {
    u8 *ownParams;
    CController_Ctor(self, params, (u8 *) self + 0x18);
    ownParams          = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CSlotMachineController_vtable;
    ControllerParams_Ctor(ownParams);
    ControllerParams_SetType(ownParams, 0x2C);
    *(s16 *) ((u8 *) self + 0x10) = 0x2C;
    ((VE *) self)->f3(*(s32 *) ((u8 *) params + 4));
    return self;
}
