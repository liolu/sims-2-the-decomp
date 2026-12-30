/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets up the room script controller (type 0x30): copies the actor group to spawn (+0x10) and the script to run
 * (+0x11). */
void CRunScriptController_SetParams(s32 controllerAddr, s32 params) {
    ControllerParams_Copy(controllerAddr + 0x18, params);
    M2C_FIELD(controllerAddr, u8 *, 0x28) = (u8) M2C_FIELD(params, u8 *, 0x10);
    M2C_FIELD(controllerAddr, u8 *, 0x29) = (u8) M2C_FIELD(params, u8 *, 0x11);
}
