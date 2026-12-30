/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the high five controller (type 0xB): copies the partner actor (+0x10) into the controller (+0x28). */
void CHighFiveController_SetParams(s32 self, s32 params) {
    ControllerParams_Copy(self + 0x18, params);
    M2C_FIELD(self, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
}
