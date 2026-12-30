/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(s32, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes the parameters of controller 19 (vacuum), used by the CToolVacuum tool: no field of its own. */
s32 CVacuumControllerParams_Ctor(s32 params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x13);
    return params;
}
