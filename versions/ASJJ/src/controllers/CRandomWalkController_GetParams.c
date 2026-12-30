#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the random stroll controller (type 0xA). */
s32 CRandomWalkController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
