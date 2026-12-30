/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets the GPMenu::CCore state controller (type 0x26): copies the state value (+0x10, -1 = change nothing),
 * refresh flag (+0x14) and actor (+0x18). */
void CCoreStateController_SetParams(s32 controller, s32 params) {
    ControllerParams_Copy(controller + 0x18, params);
    M2C_FIELD(controller, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
    M2C_FIELD(controller, u8 *, 0x2C)  = (u8) M2C_FIELD(params, u8 *, 0x14);
    M2C_FIELD(controller, s32 *, 0x30) = (s32) M2C_FIELD(params, s32 *, 0x18);
}
