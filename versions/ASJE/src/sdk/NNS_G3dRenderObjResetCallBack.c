#include "m2c.h"

/* Removes the callback of a 3D render object: zeroes the pointer +0x20, the command +0x24 and the timing +0x25. */
void NNS_G3dRenderObjResetCallBack(void *renderObj) {
    M2C_FIELD(renderObj, s32 *, 0x20) = 0;
    M2C_FIELD(renderObj, s8 *, 0x24)  = 0;
    M2C_FIELD(renderObj, s8 *, 0x25)  = 0;
}
