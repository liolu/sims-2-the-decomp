/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CIdleController parameters: enabled (+0x11), per-character animations (+0x10) and 9 loops
 * between gestures (+0x14, +0x18). */
void *CIdleControllerParams_Ctor(void *arg0) {
    ControllerParams_Ctor();
    ControllerParams_SetType(arg0, 1);
    M2C_FIELD(arg0, s8 *, 0x11)  = 1;
    M2C_FIELD(arg0, s32 *, 0x18) = 9;
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(arg0, s8 *, 0x10)  = 1;
    return arg0;
}
