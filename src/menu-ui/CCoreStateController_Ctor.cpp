/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(int);
};
extern "C" {
void CController_Ctor(...);
void ControllerParams_SetType(...);
void ControllerParams_Ctor(...);
extern M2C_UNK CCoreStateController_vtable;

/* Constructor of the controller that sets the state of the GPMenu::CCore main menu (type 0x26): state 0 and no
 * refresh by default. */
void *CCoreStateController_Ctor(void *self, void *params) {
    u8 *bytes;
    u8 *ownParams;
    bytes = (u8 *) self;
    CController_Ctor(self, params, bytes + 0x18);
    ownParams                               = bytes + 0x18;
    ((CCoreStateController *) self)->vtable = &CCoreStateController_vtable;
    ControllerParams_Ctor(ownParams);
    ControllerParams_SetType(ownParams, 0x26);
    M2C_FIELD(ownParams, s32 *, 0x10)     = 0;
    M2C_FIELD(ownParams, s8 *, 0x14)      = 0;
    M2C_FIELD(ownParams, s32 *, 0x18)     = 0;
    ((CCoreStateController *) self)->type = 0x26;
    ((VA *) bytes)->f3(M2C_FIELD(params, s32 *, 4));
    return self;
}
}
