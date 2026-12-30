#include "m2c.h"

typedef struct Func020EE550Obj {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s8 unk_24;
    /* 0x25 */ s8 unk_25;
} Func020EE550Obj;

/* Installs a callback on a 3D render object: pointer +0x20, targeted SBC command +0x24, call timing +0x25. */
void NNS_G3dRenderObjSetCallBack(void *renderObj, s32 callback, s32 arg2, s8 command, s32 timing) {
    Func020EE550Obj *obj = renderObj;

    obj->unk_20 = callback;
    obj->unk_24 = command;
    obj->unk_25 = (s8) timing;
}
