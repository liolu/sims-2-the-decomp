#include "m2c.h"

/* Returns the address of the shower controller parameters, stored at +0x18. */
s32 CShowerController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
