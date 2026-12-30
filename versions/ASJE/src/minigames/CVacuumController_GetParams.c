#include "m2c.h"

/* Returns the address of the vacuum controller's parameters, stored at +0x18. */
s32 CVacuumController_GetParams(s32 controller) {
    return controller + 0x18;
}
