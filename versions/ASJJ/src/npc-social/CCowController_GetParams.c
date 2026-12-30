#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the cow and bull controller (type 0x2A). */
s32 CCowController_GetParams(s32 controller) {
    return controller + 0x18;
}
