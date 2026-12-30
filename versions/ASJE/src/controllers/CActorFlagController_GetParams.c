#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the actor-flag controller (type 0x36). */
s32 CActorFlagController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
