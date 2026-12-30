#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the held-object animation controller (type 0x23). */
s32 CAttachedObjAnimController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
