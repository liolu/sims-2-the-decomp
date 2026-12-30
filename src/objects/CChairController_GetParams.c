#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the seat, bed and toilet (type 0xE) controller. */
s32 CChairController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
