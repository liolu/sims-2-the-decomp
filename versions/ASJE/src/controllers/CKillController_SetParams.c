/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the actor removal controller (type 0x1E): copies the actor to remove (+0x10, 0 = itself) and the flag
 * to remove it from the room table (+0x14). */
void CKillController_SetParams(s32 arg0, s32 params) {
    ControllerParams_Copy(arg0 + 0x18, params);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
    M2C_FIELD(arg0, u8 *, 0x2C)  = (u8) M2C_FIELD(params, u8 *, 0x14);
}
