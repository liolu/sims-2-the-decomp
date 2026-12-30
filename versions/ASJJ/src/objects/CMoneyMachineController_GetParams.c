#include "m2c.h"

/* Returns the address of the money machine controller parameters, stored at +0x18. */
s32 CMoneyMachineController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
