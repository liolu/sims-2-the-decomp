#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the controller that creates an object in the world or the room
 * (type 0x29). */
s32 CCreateController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
