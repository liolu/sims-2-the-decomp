/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the idle controller (type 1): copies per-character animations (+0x10), enabled (+0x11), loops left
 * (+0x14) and interval between gestures (+0x18). */
void CIdleController_SetParams(s32 arg0, s32 params) {
    ControllerParams_Copy(arg0 + 0x18, params);
    M2C_FIELD(arg0, u8 *, 0x29)  = (u8) M2C_FIELD(params, u8 *, 0x11);
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) M2C_FIELD(params, s32 *, 0x14);
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) M2C_FIELD(params, s32 *, 0x18);
    M2C_FIELD(arg0, u8 *, 0x28)  = (u8) M2C_FIELD(params, u8 *, 0x10);
}
