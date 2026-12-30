/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CWaitForController parameters: duration 100 frames (+0x1C, 0 = endless), animation 0 (+0x30),
 * no variants (+0x32, +0x34), exit key (+0x2C), sounds -1 (+0x3C to +0x44). */
void *CWaitForControllerParams_Ctor(void *arg0) {
    volatile s32 tmp[2];
    ControllerParams_Ctor();
    ControllerParams_SetType(arg0, 8);
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s8 *, 0x1E)  = -1;
    tmp[0]                       = 0;
    tmp[1]                       = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = -1;
    M2C_FIELD(arg0, s32 *, 0x28) = 1;
    M2C_FIELD(arg0, s16 *, 0x1C) = 0x64;
    M2C_FIELD(arg0, s16 *, 0x30) = 0;
    M2C_FIELD(arg0, s16 *, 0x32) = 0x135;
    M2C_FIELD(arg0, s16 *, 0x34) = 0x135;
    M2C_FIELD(arg0, s8 *, 0x36)  = 0x1E;
    M2C_FIELD(arg0, s8 *, 0x37)  = 0;
    M2C_FIELD(arg0, s8 *, 0x38)  = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = -1;
    M2C_FIELD(arg0, s32 *, 0x40) = -1;
    M2C_FIELD(arg0, s32 *, 0x44) = -1;
    return arg0;
}
