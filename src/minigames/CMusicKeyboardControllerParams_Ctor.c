/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(s32, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Prepares the music keyboard controller parameters: type 22 (0x16), no field of its own. */
s32 CMusicKeyboardControllerParams_Ctor(s32 params) {
    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x16);
    return params;
}
