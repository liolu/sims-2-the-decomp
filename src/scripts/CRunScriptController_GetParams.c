#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the room script controller (type 0x30). */
s32 CRunScriptController_GetParams(s32 controllerAddr) {
    return controllerAddr + 0x18;
}
