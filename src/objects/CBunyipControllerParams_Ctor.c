/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(s32, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Prepares the pet bunyip controller parameters: type 57 (0x39), no field of its own. */
s32 CBunyipControllerParams_Ctor(s32 arg0) {
    ControllerParams_Ctor();
    ControllerParams_SetType(arg0, 0x39);
    return arg0;
}
