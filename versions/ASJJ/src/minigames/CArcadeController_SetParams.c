/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets up the arcade machine controller (type 0x31): copies the machine game number (+0x10), an index into
 * gArcadeModes (12 bytes per game). */
void CArcadeController_SetParams(s32 controller, s32 params) {
    ControllerParams_Copy(controller + 0x18, params);
    M2C_FIELD(controller, u8 *, 0x28) = (u8) M2C_FIELD(params, u8 *, 0x10);
}
