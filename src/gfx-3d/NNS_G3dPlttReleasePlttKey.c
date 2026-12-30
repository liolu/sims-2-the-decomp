#include "m2c.h"

typedef struct Func020ee35cObj {
    u8 unk_00[0x2C];
    s32 unk_2C;
    u8 unk_30[0x2];
    u16 unk_32;
} Func020ee35cObj;

/* Detaches the palette key from the resource and returns it. */
s32 NNS_G3dPlttReleasePlttKey(void *resTex) {
    Func020ee35cObj *obj = resTex;
    s32 plttKey;

    obj->unk_32 = (u16) (obj->unk_32 & ~1);
    plttKey     = obj->unk_2C;
    obj->unk_2C = 0;
    return plttKey;
}
