#include "m2c.h"

typedef struct Func020EE530Obj {
    u8 unk_00[0xC];
    u16 unk_0C;
} Func020EE530Obj;

/* Returns the size in bytes of the normal textures of a resource: field +0x0C multiplied by 8. */
s32 NNS_G3dTexGetRequiredSize(void *resTex) {
    Func020EE530Obj *obj = resTex;
    return obj->unk_0C * 8;
}
