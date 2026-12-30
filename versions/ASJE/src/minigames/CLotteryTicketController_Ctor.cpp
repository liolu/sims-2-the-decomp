/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CLotteryTicketController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the scratch ticket controller: type 68 (0x44), then copies the parameters received through
 * SetParams. */
extern "C" void *CLotteryTicketController_Ctor(void *self, void *arg1) {
    u8 *params;
    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CLotteryTicketController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x44);
    *(s16 *) ((u8 *) self + 0x10) = 0x44;
    ((VE *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    return self;
}
