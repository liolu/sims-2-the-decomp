#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the follow controller (type 2). */
s32 CFollowController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
