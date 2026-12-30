/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes controller 32 parameters: null fridge actor (+0x10), mode (+0x14) = 2; 0 = meal, 1 = drink. */
void *CUseFridgeControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x20);
    M2C_FIELD(params, s32 *, 0x10) = 0;
    M2C_FIELD(params, s8 *, 0x14)  = 2;
    return params;
}
