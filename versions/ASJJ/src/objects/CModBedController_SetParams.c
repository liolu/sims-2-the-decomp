#include "m2c.h"

M2C_UNK ControllerParams_Copy(s32);

/* Copies the common parameters (animation, data, end callback, type) into the Mod Bed and tanning bed controller
 * (+0x18). */
void CModBedController_SetParams(s32 arg0) {
    ControllerParams_Copy(arg0 + 0x18);
}
