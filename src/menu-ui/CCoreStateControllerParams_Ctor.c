/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CCoreStateController parameters: state 0 (+0x10), no refresh (+0x14), no actor (+0x18). */
void *CCoreStateControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x26);
    M2C_FIELD(params, s32 *, 0x10) = 0;
    M2C_FIELD(params, s8 *, 0x14)  = 0;
    M2C_FIELD(params, s32 *, 0x18) = 0;
    return params;
}
