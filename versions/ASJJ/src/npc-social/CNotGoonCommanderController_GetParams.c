#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the allied Xizzle controller (type 0x4B). */
s32 CNotGoonCommanderController_GetParams(s32 controller) {
    return controller + 0x18;
}
