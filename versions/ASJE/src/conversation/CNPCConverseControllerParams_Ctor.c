/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CNPCConverseController parameters: null partner (+0x10). */
void *CNPCConverseControllerParams_Ctor(void *arg0) {
    ControllerParams_Ctor();
    ControllerParams_SetType(arg0, 0x17);
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    return arg0;
}
