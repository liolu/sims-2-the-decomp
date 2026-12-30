/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CMoneyController parameters: zero amount (+0x10). A negative value counts as an expense. */
void *CMoneyControllerParams_Ctor(void *arg0) {
    ControllerParams_Ctor();
    ControllerParams_SetType(arg0, 0x4A);
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    return arg0;
}
