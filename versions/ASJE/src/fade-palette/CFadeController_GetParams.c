#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the actor transparency fade controller (type 0x46). */
s32 CFadeController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
