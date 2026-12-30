#include "m2c.h"

/* Returns the address of the skydiving machine controller parameters, stored at +0x18. */
s32 CSkyDiveController_GetParams(s32 self) {
    return self + 0x18;
}
