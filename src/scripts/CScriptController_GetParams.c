#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the script controller (type 0x18). */
s32 CScriptController_GetParams(s32 controllerAddr) {
    return controllerAddr + 0x18;
}
