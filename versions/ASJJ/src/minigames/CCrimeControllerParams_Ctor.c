/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Prepares the parameters of controller 50 (anti-goon minigame); the linked menu block (+0x10) is set to 0. */
void *CCrimeControllerParams_Ctor(void *block) {
    ControllerParams_Ctor();
    ControllerParams_SetType(block, 0x32);
    M2C_FIELD(block, s32 *, 0x10) = 0;
    return block;
}
