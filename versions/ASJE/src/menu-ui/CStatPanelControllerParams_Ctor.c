/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Prepares the parameters of controller 59 (wall panel); field +0x10, the menu to open, is set to 0. */
void *CStatPanelControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x3B);
    M2C_FIELD(params, s32 *, 0x10) = 0;
    return params;
}
