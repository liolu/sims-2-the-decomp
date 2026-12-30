/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ControllerParams_Dtor();

/* CAnimationController parameters destructor: only calls the base destructor and returns the address it received. */
s32 CAnimationControllerParams_Dtor(s32 params) {
    ControllerParams_Dtor();
    return params;
}
