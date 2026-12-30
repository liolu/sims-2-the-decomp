#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the arcade machine controller (type 0x31). */
s32 CArcadeController_GetParams(s32 controller) {
    return controller + 0x18;
}
