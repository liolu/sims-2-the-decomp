#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the money controller (type 0x4A). */
s32 CMoneyController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
