#include "m2c.h"

typedef struct Func020EE3E8Obj {
    u8 unk_00[0x2C];
    s32 unk_2C;
} Func020EE3E8Obj;

/* Stores in the texture resource resTex (field +0x2C) the VRAM key plttKey where its palette will be loaded. */
void NNS_G3dPlttSetPlttKey(void *resTex, s32 plttKey) {
    Func020EE3E8Obj *obj = resTex;
    obj->unk_2C          = plttKey;
}
