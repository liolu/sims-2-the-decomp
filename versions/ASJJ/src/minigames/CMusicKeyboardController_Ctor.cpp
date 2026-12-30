/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CMusicKeyboardController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the music keyboard controller: type 22 (0x16), then copies the parameters received through
 * SetParams. */
extern "C" void *CMusicKeyboardController_Ctor(void *self, void *actor) {
    u8 *params;
    CController_Ctor(self, actor, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CMusicKeyboardController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x16);
    *(s16 *) ((u8 *) self + 0x10) = 0x16;
    ((VE *) self)->f3(*(s32 *) ((u8 *) actor + 4));
    return self;
}
