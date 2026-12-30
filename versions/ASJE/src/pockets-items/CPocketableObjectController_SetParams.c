/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Copies the common parameters and stores at +0x28 the id of the object to pocket (parameter +0x10). */
void CPocketableObjectController_SetParams(s32 selfAddr, s32 params) {
    ControllerParams_Copy(selfAddr + 0x18, params);
    M2C_FIELD(selfAddr, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
}
