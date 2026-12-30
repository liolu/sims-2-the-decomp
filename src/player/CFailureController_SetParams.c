/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Copies the failure cause (+0x10 to +0x28), the destination (+0x14 to +0x2C) and the probable respawn flag (+0x18
 * to +0x30). */
void CFailureController_SetParams(s32 selfAddr, s32 srcAddr) {
    ControllerParams_Copy(selfAddr + 0x18, srcAddr);
    M2C_FIELD(selfAddr, s32 *, 0x28) = (s32) M2C_FIELD(srcAddr, s32 *, 0x10);
    M2C_FIELD(selfAddr, s32 *, 0x2C) = (s32) M2C_FIELD(srcAddr, s32 *, 0x14);
    M2C_FIELD(selfAddr, u8 *, 0x30)  = (u8) M2C_FIELD(srcAddr, u8 *, 0x18);
}
