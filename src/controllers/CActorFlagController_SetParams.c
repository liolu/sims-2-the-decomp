/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets up the actor-flag controller (type 0x36): copies the actor (+0x10), the flag mask (+0x14) and the direction
 * (+0x18: 1 = set, 0 = clear). */
void CActorFlagController_SetParams(s32 arg0, s32 params) {
    ControllerParams_Copy(arg0 + 0x18, params);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) M2C_FIELD(params, s32 *, 0x14);
    M2C_FIELD(arg0, u8 *, 0x30)  = (u8) M2C_FIELD(params, u8 *, 0x18);
}
