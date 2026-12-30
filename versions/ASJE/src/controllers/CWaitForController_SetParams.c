#include "m2c.h"

M2C_UNK CWaitForControllerParams_Copy(s32);

/* Configures the wait controller (types 8 and 9): delegates the copy of the wait parameters to
 * CWaitForControllerParams_Copy. */
void CWaitForController_SetParams(s32 arg0) {
    CWaitForControllerParams_Copy(arg0 + 0x18);
}
