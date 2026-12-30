#include "m2c.h"

/* Returns the address of the water gun controller's parameters, stored at +0x18. */
s32 CWatergunController_GetParams(s32 controller) {
    return controller + 0x18;
}
