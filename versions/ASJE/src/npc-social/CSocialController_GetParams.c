#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the social meeting controller (type 0xD). */
s32 CSocialController_GetParams(s32 controller) {
    return controller + 0x18;
}
