/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CSocialController parameters: null meeting object (+0x10) and null value +0x14. */
void *CSocialControllerParams_Ctor(void *memory) {
    ControllerParams_Ctor();
    ControllerParams_SetType(memory, 0xD);
    M2C_FIELD(memory, s32 *, 0x10) = 0;
    M2C_FIELD(memory, s32 *, 0x14) = 0;
    return memory;
}
