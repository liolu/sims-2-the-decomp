/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CNotGoonCommanderController parameters: +0x10 set to 1 and values +0x14 and +0x18 to 9; their
 * exact role is unknown. */
void *CNotGoonCommanderControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x4B);
    M2C_FIELD(params, s8 *, 0x10)  = 1;
    M2C_FIELD(params, s32 *, 0x18) = 9;
    M2C_FIELD(params, s32 *, 0x14) = (s32) M2C_FIELD(params, s32 *, 0x18);
    return params;
}
