#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the general NPC controller (type 5). */
s32 CNPCController_GetParams(s32 controller) {
    return controller + 0x18;
}
