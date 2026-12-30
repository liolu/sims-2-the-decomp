/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes controller 21 parameters (pocketable object); field +0x10, the object id, is set to 0. */
void *CPocketableObjectControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x15);
    M2C_FIELD(params, s32 *, 0x10) = 0;
    return params;
}
