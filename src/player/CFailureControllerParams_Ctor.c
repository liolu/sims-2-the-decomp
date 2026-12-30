/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes controller 51 parameters: failure cause (+0x10), destination (+0x14) and flag +0x18 set to 0. */
void *CFailureControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x33);
    M2C_FIELD(params, s32 *, 0x10) = 0;
    M2C_FIELD(params, s32 *, 0x14) = 0;
    M2C_FIELD(params, s8 *, 0x18)  = 0;
    return params;
}
