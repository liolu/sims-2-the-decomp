/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CScriptController parameters: zero position (+0x10), animation 3 (+0x20), mode (+0x22) and
 * end script (+0x23) set to 0. */
void *CScriptControllerParams_Ctor(void *paramsPtr) {
    ControllerParams_Ctor();
    M2C_FIELD(paramsPtr, s32 *, 0x10) = 0;
    M2C_FIELD(paramsPtr, s32 *, 0x14) = 0;
    M2C_FIELD(paramsPtr, s32 *, 0x18) = 0;
    ControllerParams_SetType(paramsPtr, 0x18);
    M2C_FIELD(paramsPtr, s32 *, 0x1C) = 0;
    M2C_FIELD(paramsPtr, s8 *, 0x22)  = 0;
    M2C_FIELD(paramsPtr, s8 *, 0x23)  = 0;
    M2C_FIELD(paramsPtr, s16 *, 0x20) = 3;
    return paramsPtr;
}
