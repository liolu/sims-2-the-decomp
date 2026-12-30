/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CMenuSwitchController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the controller that opens one or two menus (type 0x37): first menu 0xC (GPMenu::CCore) on screen
 * 1, second menu 0x32 = none. */
extern "C" void *CMenuSwitchController_Ctor(void *self, void *params) {
    u8 *ownParams;
    CController_Ctor(self, params, (u8 *) self + 0x18);
    ownParams          = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CMenuSwitchController_vtable;
    ControllerParams_Ctor(ownParams);
    ControllerParams_SetType(ownParams, 0x37);
    *(s32 *) (ownParams + 0x10)   = 0xC;
    *(s32 *) (ownParams + 0x14)   = 1;
    *(s32 *) (ownParams + 0x18)   = 0;
    *(s32 *) (ownParams + 0x1C)   = 0;
    *(s32 *) (ownParams + 0x20)   = 0;
    *(s32 *) (ownParams + 0x24)   = 0x32;
    *(s32 *) (ownParams + 0x28)   = 0;
    *(s32 *) (ownParams + 0x2C)   = 0;
    *(s32 *) (ownParams + 0x30)   = 0;
    *(s32 *) (ownParams + 0x34)   = 0;
    *(s16 *) ((u8 *) self + 0x10) = 0x37;
    ((VE *) self)->f3(*(s32 *) ((u8 *) params + 4));
    return self;
}
