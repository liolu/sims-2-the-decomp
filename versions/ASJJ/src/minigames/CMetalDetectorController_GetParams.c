#include "m2c.h"

/* Returns the address of the metal detector controller parameters, stored at +0x18. */
s32 CMetalDetectorController_GetParams(s32 controller) {
    return controller + 0x18;
}
