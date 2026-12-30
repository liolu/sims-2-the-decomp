#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the gradual look-at controller (type 0x10). */
s32 CGradualLookAtController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
