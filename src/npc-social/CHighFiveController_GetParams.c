#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the high five controller (type 0xB). */
s32 CHighFiveController_GetParams(s32 controller) {
    return controller + 0x18;
}
