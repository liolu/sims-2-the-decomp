/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes controller 61 parameters: wanted outfit +0x10 = 0, +0x14 = -1, whirlwind effect on (+0x18 = 1). */
void *CClothingControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x3D);
    M2C_FIELD(params, s32 *, 0x10) = 0;
    M2C_FIELD(params, s32 *, 0x14) = -1;
    M2C_FIELD(params, s8 *, 0x18)  = 1;
    M2C_FIELD(params, s8 *, 0x19)  = 0;
    return params;
}
