#include "m2c.h"

/* Sets the controller type (+0xC) that these parameters will be used to create. */
void ControllerParams_SetType(void *params, s32 ctrlType) {
    M2C_FIELD(params, s32 *, 0xC) = ctrlType;
}
