#include "m2c.h"

M2C_UNK CUseObjectControllerParams_Copy(s32);

/* Copies the whole received use parameter block (0x58 bytes) into the controller, starting at +0x18. */
void CUseObjectController_SetParams(s32 self) {
    CUseObjectControllerParams_Copy(self + 0x18);
}
