/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK View3D_Dtor(s32);

/* Camera destructor: destroys its internal 3D view at +0x88 and returns the object. */
s32 Camera_Dtor(s32 arg0) {
    View3D_Dtor(arg0 + 0x88);
    return arg0;
}
