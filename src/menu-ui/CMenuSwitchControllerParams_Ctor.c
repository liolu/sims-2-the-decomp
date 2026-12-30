/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CMenuSwitchController parameters: menu 0xC on screen 1 (+0x10) and second menu 0x32 = none
 * (+0x24). */
void *CMenuSwitchControllerParams_Ctor(void *params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x37);
    M2C_FIELD(params, s32 *, 0x10) = 0xC;
    M2C_FIELD(params, s32 *, 0x14) = 1;
    M2C_FIELD(params, s32 *, 0x18) = 0;
    M2C_FIELD(params, s32 *, 0x1C) = 0;
    M2C_FIELD(params, s32 *, 0x20) = 0;
    M2C_FIELD(params, s32 *, 0x24) = 0x32;
    M2C_FIELD(params, s32 *, 0x28) = 0;
    M2C_FIELD(params, s32 *, 0x2C) = 0;
    M2C_FIELD(params, s32 *, 0x30) = 0;
    M2C_FIELD(params, s32 *, 0x34) = 0;
    return params;
}
