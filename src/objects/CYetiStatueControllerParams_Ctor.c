/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(s32, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes the yeti statue controller parameters: type 72 (0x48), no fields of its own. */
s32 CYetiStatueControllerParams_Ctor(s32 params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x48);
    return params;
}
