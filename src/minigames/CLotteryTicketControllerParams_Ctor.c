/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(s32, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Prepares the scratch ticket controller parameters: type 68 (0x44), no field of its own. */
s32 CLotteryTicketControllerParams_Ctor(s32 block) {
    ControllerParams_Ctor();
    ControllerParams_SetType(block, 0x44);
    return block;
}
