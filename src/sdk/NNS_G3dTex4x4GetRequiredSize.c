#include "m2c.h"

typedef struct Func020EE524Obj {
    u8 unk_00[0x1C];
    u16 unk_1C;
} Func020EE524Obj;

/* Returns the size in bytes of the 4x4 compressed textures of a resource: field +0x1C multiplied by 8. */
s32 NNS_G3dTex4x4GetRequiredSize(void *resTex) {
    Func020EE524Obj *obj = resTex;
    return obj->unk_1C * 8;
}
