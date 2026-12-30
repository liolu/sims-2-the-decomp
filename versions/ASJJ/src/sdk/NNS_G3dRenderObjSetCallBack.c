#include "m2c.h"

/* Installs a callback on a 3D render object: pointer +0x20, targeted SBC command +0x24, call timing +0x25. */
void NNS_G3dRenderObjSetCallBack(void *renderObj, s32 callback, s32 arg2, s8 command, s32 timing) {
    M2C_FIELD(renderObj, s32 *, 0x20) = callback;
    M2C_FIELD(renderObj, s8 *, 0x24)  = command;
    M2C_FIELD(renderObj, s8 *, 0x25)  = (s8) timing;
}
