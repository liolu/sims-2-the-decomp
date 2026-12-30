#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the look-at controller (type 4). */
s32 CLookAtController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
