#include "m2c.h"

/* Returns the address of the pocketable object controller parameters, stored at +0x18. */
s32 CPocketableObjectController_GetParams(s32 self) {
    return self + 0x18;
}
