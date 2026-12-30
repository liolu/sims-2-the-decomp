/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the social meeting controller (type 0xD): copies the meeting object (+0x10, 0 for the passive NPC)
 * and value +0x14, of unknown role. */
void CSocialController_SetParams(s32 self, s32 params) {
    ControllerParams_Copy(self + 0x18, params);
    M2C_FIELD(self, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
    M2C_FIELD(self, s32 *, 0x2C) = (s32) M2C_FIELD(params, s32 *, 0x14);
}
