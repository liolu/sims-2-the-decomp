#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the straight-line move controller (type 6). */
s32 CMoveToController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
