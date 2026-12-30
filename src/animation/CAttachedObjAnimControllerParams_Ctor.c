/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CAttachedObjAnimController parameters: both hands (+0x10 = 2), animation 0 (+0x12), restart
 * (+0x15), no wait for the end (+0x16). */
void *CAttachedObjAnimControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x23);
    M2C_FIELD(params, s8 *, 0x10)  = 2;
    M2C_FIELD(params, s16 *, 0x12) = 0;
    M2C_FIELD(params, s8 *, 0x14)  = 0;
    M2C_FIELD(params, s8 *, 0x15)  = 1;
    M2C_FIELD(params, s8 *, 0x16)  = 0;
    return params;
}
