/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CRunScriptController parameters: group (+0x10) and script (+0x11) set to 0. */
void *CRunScriptControllerParams_Ctor(void *paramsPtr) {
    ControllerParams_Ctor();
    ControllerParams_SetType(paramsPtr, 0x30);
    M2C_FIELD(paramsPtr, s8 *, 0x10) = 0;
    M2C_FIELD(paramsPtr, s8 *, 0x11) = 0;
    return paramsPtr;
}
