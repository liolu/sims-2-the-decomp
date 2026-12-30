/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Copies the common parameters, the fridge actor (+0x10, stored at +0x28) and the meal or drink mode (+0x14,
 * stored at +0x2C). */
void CUseFridgeController_SetParams(s32 selfAddr, s32 params) {
    ControllerParams_Copy(selfAddr + 0x18, params);
    M2C_FIELD(selfAddr, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
    M2C_FIELD(selfAddr, u8 *, 0x2C)  = (u8) M2C_FIELD(params, u8 *, 0x14);
}
