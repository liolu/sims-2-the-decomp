/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(s32, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes the television controller parameters: type 64 (0x40), no fields of its own. */
s32 CTVControllerParams_Ctor(s32 params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x40);
    return params;
}
