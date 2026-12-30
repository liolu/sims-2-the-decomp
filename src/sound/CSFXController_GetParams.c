#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the sound or music controller (type 0x2D). */
s32 CSFXController_GetParams(s32 controllerAddr) {
    return controllerAddr + 0x18;
}
