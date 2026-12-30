#include "m2c.h"

typedef struct Func020EE53CObj {
    u8 unk_00[0x20];
    s32 unk_20;
    s8 unk_24;
    s8 unk_25;
} Func020EE53CObj;

/* Removes the callback of a 3D render object: zeroes the pointer +0x20, the command +0x24 and the timing +0x25. */
void NNS_G3dRenderObjResetCallBack(void *renderObj) {
    Func020EE53CObj *obj = renderObj;

    obj->unk_20 = 0;
    obj->unk_24 = 0;
    obj->unk_25 = 0;
}
