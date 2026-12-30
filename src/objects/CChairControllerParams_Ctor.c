/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(s32, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CChairController parameters: only sets type 0xE. */
s32 CChairControllerParams_Ctor(s32 arg0) {
    ControllerParams_Ctor();
    ControllerParams_SetType(arg0, 0xE);
    return arg0;
}
