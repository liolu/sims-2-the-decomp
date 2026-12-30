#include "m2c.h"

/* Returns field +8 of the object, probably the callback of the controller parameters. No known caller. */
s32 ControllerParams_GetCallback(void *params) {
    return M2C_FIELD(params, s32 *, 8);
}
