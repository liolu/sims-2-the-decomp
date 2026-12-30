/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CLookAtController parameters: type 4 and null actor to look at (+0x10). */
void *CLookAtControllerParams_Ctor(void *arg0) {
    ControllerParams_Ctor();
    ControllerParams_SetType(arg0, 4);
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    return arg0;
}
