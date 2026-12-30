#include "m2c.h"

M2C_UNK ControllerParams_Copy(s32);

/* Copies the common parameters (animation, data, end callback and type) into the Zoltron machine controller
 * (+0x18). */
void CZoltronController_SetParams(s32 self) {
    ControllerParams_Copy(self + 0x18);
}
