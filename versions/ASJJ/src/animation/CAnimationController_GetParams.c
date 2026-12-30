#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the play-animation controller (type 3). */
s32 CAnimationController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
