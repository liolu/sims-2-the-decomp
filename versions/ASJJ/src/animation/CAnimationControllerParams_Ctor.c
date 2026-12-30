/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CAnimationController parameters: animation 0x135 = none (+0x30), sound -1 = none (+0x10),
 * start delay (+0x18), loop (+0x33), send message 4 at the end (+0x35). */
void *CAnimationControllerParams_Ctor(void *params) {
    volatile s32 tmp[2];
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 3);
    M2C_FIELD(params, s16 *, 0x30) = 0x135;
    M2C_FIELD(params, s8 *, 0x32)  = 0;
    M2C_FIELD(params, s8 *, 0x33)  = 0;
    M2C_FIELD(params, s8 *, 0x34)  = 0;
    M2C_FIELD(params, s8 *, 0x35)  = 0;
    M2C_FIELD(params, s32 *, 0x1C) = 0;
    M2C_FIELD(params, s32 *, 0x10) = -1;
    M2C_FIELD(params, s32 *, 0x14) = 0;
    M2C_FIELD(params, s32 *, 0x18) = 0;
    M2C_FIELD(params, s8 *, 0x3A)  = 0;
    M2C_FIELD(params, s32 *, 0x20) = 0;
    M2C_FIELD(params, s8 *, 0x36)  = 0;
    M2C_FIELD(params, s8 *, 0x37)  = 0;
    M2C_FIELD(params, s8 *, 0x38)  = 0;
    M2C_FIELD(params, s32 *, 0x24) = -1;
    M2C_FIELD(params, s32 *, 0x28) = 1;
    tmp[0]                         = 0;
    tmp[1]                         = 0;
    M2C_FIELD(params, s32 *, 0x2C) = 0;
    M2C_FIELD(params, s8 *, 0x39)  = 0;
    return params;
}
