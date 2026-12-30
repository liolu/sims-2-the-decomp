/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets up the held-object animation controller (type 0x23): copies hand (+0x10: 0, 1, or 2 = both), animation
 * (+0x12), loop (+0x14), restart (+0x15) and wait for the end (+0x16). */
void CAttachedObjAnimController_SetParams(s32 arg0, s32 params) {
    ControllerParams_Copy(arg0 + 0x18, params);
    M2C_FIELD(arg0, u8 *, 0x28)  = (u8) M2C_FIELD(params, u8 *, 0x10);
    M2C_FIELD(arg0, u16 *, 0x2A) = (u16) M2C_FIELD(params, u16 *, 0x12);
    M2C_FIELD(arg0, u8 *, 0x2C)  = (u8) M2C_FIELD(params, u8 *, 0x14);
    M2C_FIELD(arg0, u8 *, 0x2D)  = (u8) M2C_FIELD(params, u8 *, 0x15);
    M2C_FIELD(arg0, u8 *, 0x2E)  = (u8) M2C_FIELD(params, u8 *, 0x16);
}
