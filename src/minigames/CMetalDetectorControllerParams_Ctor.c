/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(s32, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Prepares the parameters of controller 18 (metal detector), used by the CToolDetector tool: no field of its own. */
s32 CMetalDetectorControllerParams_Ctor(s32 block) {
    ControllerParams_Ctor();
    ControllerParams_SetType(block, 0x12);
    return block;
}
