/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CActorFlagController parameters: null actor (+0x10), empty mask (+0x14), set mode (+0x18 =
 * 1). */
void *CActorFlagControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x36);
    M2C_FIELD(params, s32 *, 0x10) = 0;
    M2C_FIELD(params, s32 *, 0x14) = 0;
    M2C_FIELD(params, s8 *, 0x18)  = 1;
    return params;
}
