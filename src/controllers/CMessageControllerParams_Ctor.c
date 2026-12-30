/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CMessageController parameters: null recipient (+0x10), message 0x60 (+0x14) and null argument
 * (+0x18). */
void *CMessageControllerParams_Ctor(void *arg0) {
    ControllerParams_Ctor();
    ControllerParams_SetType(arg0, 0x21);
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s16 *, 0x14) = 0x60;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    return arg0;
}
