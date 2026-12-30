/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_Dtor();

/* Destructor of the CRunScriptController parameters: only calls the base destructor and returns the received
 * address. */
s32 CRunScriptControllerParams_Dtor(s32 paramsAddr) {
    ControllerParams_Dtor();
    return paramsAddr;
}
