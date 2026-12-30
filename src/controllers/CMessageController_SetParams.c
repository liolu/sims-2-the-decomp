/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the message controller (type 0x21): copies the recipient actor (+0x10), the message number (+0x14,
 * u16) and its argument (+0x18). */
void CMessageController_SetParams(s32 arg0, s32 params) {
    ControllerParams_Copy(arg0 + 0x18, params);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
    M2C_FIELD(arg0, u16 *, 0x2C) = (u16) M2C_FIELD(params, u16 *, 0x14);
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) M2C_FIELD(params, s32 *, 0x18);
}
