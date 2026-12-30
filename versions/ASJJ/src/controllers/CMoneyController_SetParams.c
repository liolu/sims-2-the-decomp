/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the money controller (type 0x4A): copies the amount in simoleons (+0x10, negative = expense) into the
 * controller (+0x28). */
void CMoneyController_SetParams(s32 arg0, s32 params) {
    ControllerParams_Copy(arg0 + 0x18, params);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
}
