/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets up the dirty/clean controller: copies the object (+0x10, 0 = itself), the id of its clean version (+0x14)
 * and the wanted state (+0x16: 1 = dirty). */
void CSetDirtyController_SetParams(s32 controller, s32 params) {
    ControllerParams_Copy(controller + 0x18, params);
    M2C_FIELD(controller, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
    M2C_FIELD(controller, u16 *, 0x2C) = (u16) M2C_FIELD(params, u16 *, 0x14);
    M2C_FIELD(controller, u8 *, 0x2E)  = (u8) M2C_FIELD(params, u8 *, 0x16);
}
