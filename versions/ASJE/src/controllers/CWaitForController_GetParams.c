#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the wait controller (types 8 and 9). */
s32 CWaitForController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
