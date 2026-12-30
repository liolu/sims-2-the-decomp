/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(s32, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Prepares the Mod Bed and tanning bed controller parameters: type 46 (0x2E), no field of its own. */
s32 CModBedControllerParams_Ctor(s32 arg0) {
    ControllerParams_Ctor();
    ControllerParams_SetType(arg0, 0x2E);
    return arg0;
}
