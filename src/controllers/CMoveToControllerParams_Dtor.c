/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_Dtor();

/* Destructor of the CMoveToController parameters: only calls the base destructor and returns the received address. */
s32 CMoveToControllerParams_Dtor(s32 arg0) {
    ControllerParams_Dtor();
    return arg0;
}
