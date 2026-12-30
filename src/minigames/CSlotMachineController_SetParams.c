#include "m2c.h"

M2C_UNK ControllerParams_Copy(s32);

/* Copies the common parameters (animation, data, end callback and type) into the slot machine controller (+0x18). */
void CSlotMachineController_SetParams(s32 controller) {
    ControllerParams_Copy(controller + 0x18);
}
