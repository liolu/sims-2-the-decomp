#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the controller that opens one or two menus (type 0x37). */
s32 CMenuSwitchController_GetParams(s32 controller) {
    return controller + 0x18;
}
