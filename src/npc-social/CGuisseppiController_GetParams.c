#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the hotel NPC behaviour controller (type 0xC). */
s32 CGuisseppiController_GetParams(s32 controller) {
    return controller + 0x18;
}
