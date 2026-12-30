#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the attach-object controller (type 0x22). */
s32 CAttachObjectController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
