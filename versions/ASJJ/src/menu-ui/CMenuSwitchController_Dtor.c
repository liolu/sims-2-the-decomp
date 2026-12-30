/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK CMenuSwitchController_vtable;
M2C_UNK ControllerParams_Dtor();
M2C_UNK CController_BaseDtor();

/* Destructor of the controller that opens one or two menus (type 0x37): destroys its parameters (+0x18) then the
 * base part. */
M2C_UNK **CMenuSwitchController_Dtor(M2C_UNK **controller) {
    *controller = &CMenuSwitchController_vtable;
    ControllerParams_Dtor((u8 *) controller + 0x18);
    CController_BaseDtor(controller);
    return controller;
}
