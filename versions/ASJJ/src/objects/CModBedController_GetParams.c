#include "m2c.h"

/* Returns the address of the Mod Bed and tanning bed controller parameters, stored at +0x18. */
s32 CModBedController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
