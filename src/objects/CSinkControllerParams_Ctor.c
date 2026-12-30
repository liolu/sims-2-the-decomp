/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(s32, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes the sink controller parameters: type 36 (0x24), no fields of its own. */
s32 CSinkControllerParams_Ctor(s32 params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x24);
    return params;
}
