#include "m2c.h"

/* Returns the address of the decorative object controller parameters, stored at +0x18. */
s32 CDecorativeController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
