/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets up the cow and bull controller (type 0x2A): copies flag +0x10 and the two values +0x14 and +0x18 and clears
 * +0x36; their role in this class is unknown. */
void CCowController_SetParams(s32 controller, s32 params) {
    ControllerParams_Copy(controller + 0x18, params);
    M2C_FIELD(controller, u8 *, 0x28)  = (u8) M2C_FIELD(params, u8 *, 0x10);
    M2C_FIELD(controller, s32 *, 0x2C) = (s32) M2C_FIELD(params, s32 *, 0x14);
    M2C_FIELD(controller, s32 *, 0x30) = (s32) M2C_FIELD(params, s32 *, 0x18);
    M2C_FIELD(controller, s8 *, 0x36)  = 0;
}
