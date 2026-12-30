/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_Dtor();

/* Destructor of the CRebootAIController parameters: only calls the base destructor and returns the address
 * received. */
s32 CRebootAIControllerParams_Dtor(s32 params) {
    ControllerParams_Dtor();
    return params;
}
