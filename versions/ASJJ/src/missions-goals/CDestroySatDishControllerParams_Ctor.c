/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes the parameters of controller 63; the target +0x10 is null, the growth potion then stores the
 * satellite dish (object 0x28) in it. */
void *CDestroySatDishControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x3F);
    M2C_FIELD(params, s32 *, 0x10) = 0;
    return params;
}
