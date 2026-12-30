/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Copies the common parameters and keeps at +0x28 the actor of the satellite dish to destroy (parameter +0x10). */
void CDestroySatDishController_SetParams(s32 controller, s32 params) {
    ControllerParams_Copy(controller + 0x18, params);
    M2C_FIELD(controller, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
}
