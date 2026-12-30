#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the controller that sets the GPMenu::CCore main menu state
 * (type 0x26). */
s32 CCoreStateController_GetParams(s32 controller) {
    return controller + 0x18;
}
