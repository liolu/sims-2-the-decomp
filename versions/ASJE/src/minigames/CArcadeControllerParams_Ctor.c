/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CArcadeController parameters: type 0x31 and game number 0xA (+0x10), to be replaced by the
 * caller. */
void *CArcadeControllerParams_Ctor(void *block) {
    ControllerParams_Ctor();
    ControllerParams_SetType(block, 0x31);
    M2C_FIELD(block, s8 *, 0x10) = 0xA;
    return block;
}
