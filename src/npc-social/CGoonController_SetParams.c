#include "m2c.h"

M2C_UNK ControllerParams_Copy(s32);

/* Configures the enemy controller (type 0x2F): copies only the base parameters, with no setting specific to the
 * class. */
void CGoonController_SetParams(s32 controller) {
    ControllerParams_Copy(controller + 0x18);
}
