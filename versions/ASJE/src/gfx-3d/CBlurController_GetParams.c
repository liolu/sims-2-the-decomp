#include "m2c.h"

/* Returns the address of the blur controller's parameters, stored at +0x18. */
s32 CBlurController_GetParams(s32 controllerAddr) {
    return controllerAddr + 0x18;
}
