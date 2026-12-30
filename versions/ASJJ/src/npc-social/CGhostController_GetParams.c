#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the ghost controller (type 0x2B). */
s32 CGhostController_GetParams(s32 controller) {
    return controller + 0x18;
}
