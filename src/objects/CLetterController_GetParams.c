#include "m2c.h"

/* Returns the address of the letter controller parameters, stored at +0x18. */
s32 CLetterController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
