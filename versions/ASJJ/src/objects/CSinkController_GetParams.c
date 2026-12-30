#include "m2c.h"

/* Returns the address of the sink controller parameters, stored at +0x18. */
s32 CSinkController_GetParams(s32 self) {
    return self + 0x18;
}
