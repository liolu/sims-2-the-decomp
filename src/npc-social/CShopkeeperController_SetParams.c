#include "m2c.h"

M2C_UNK ControllerParams_Copy(s32);

/* Configures the shopkeeper controller (type 0x1D): copies only the base parameters, with no setting specific to
 * the class. */
void CShopkeeperController_SetParams(s32 controller) {
    ControllerParams_Copy(controller + 0x18);
}
