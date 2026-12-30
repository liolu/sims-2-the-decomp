#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the enemy controller (type 0x2F). */
s32 CGoonController_GetParams(s32 controller) {
    return controller + 0x18;
}
