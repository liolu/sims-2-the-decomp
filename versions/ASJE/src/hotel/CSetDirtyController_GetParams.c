#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the dirty/clean controller (type 0x3E). */
s32 CSetDirtyController_GetParams(s32 controllerAddr) {
    return controllerAddr + 0x18;
}
