/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CSetDirtyController parameters: null object (+0x10), id 0x14B = none (+0x14), clean state
 * (+0x16 = 0). */
void *CSetDirtyControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x3E);
    M2C_FIELD(params, s32 *, 0x10) = 0;
    M2C_FIELD(params, s16 *, 0x14) = 0x14B;
    M2C_FIELD(params, s8 *, 0x16)  = 0;
    return params;
}
