#include "m2c.h"

M2C_UNK ControllerParams_Copy(s32);

/* Sets up the seat, bed and toilet (type 0xE) controller: copies only the base parameters. */
void CChairController_SetParams(s32 arg0) {
    ControllerParams_Copy(arg0 + 0x18);
}
