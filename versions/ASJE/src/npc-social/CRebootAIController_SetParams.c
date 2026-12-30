#include "m2c.h"

M2C_UNK ControllerParams_Copy(s32);

/* Configures the behaviour restart controller (type 0x49): copies only the base parameters, with no setting of its
 * own. */
void CRebootAIController_SetParams(s32 controller) {
    ControllerParams_Copy(controller + 0x18);
}
