/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the look-at controller (type 4): copies the actor to look at (+0x10) into the controller (+0x28). */
void CLookAtController_SetParams(s32 arg0, s32 params) {
    ControllerParams_Copy(arg0 + 0x18, params);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
}
