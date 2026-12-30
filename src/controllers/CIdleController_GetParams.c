#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the idle controller (type 1). */
s32 CIdleController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
