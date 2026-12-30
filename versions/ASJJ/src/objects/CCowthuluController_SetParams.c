#include "m2c.h"

M2C_UNK ControllerParams_Copy(s32);

/* Copies the common parameters (animation, data, end callback, type) into the Cowthulu controller (+0x18). */
void CCowthuluController_SetParams(s32 arg0) {
    ControllerParams_Copy(arg0 + 0x18);
}
