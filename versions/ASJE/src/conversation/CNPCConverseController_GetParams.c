#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the NPC chat controller (type 0x17). */
s32 CNPCConverseController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
