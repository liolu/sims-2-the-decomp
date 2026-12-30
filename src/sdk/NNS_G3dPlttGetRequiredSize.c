#include "m2c.h"

typedef struct Func020EE3F0Obj {
    u8 unk_00[0x30];
    u16 unk_30;
} Func020EE3F0Obj;

/* Returns the size in bytes of the palette of a texture resource: field +0x30 multiplied by 8. */
s32 NNS_G3dPlttGetRequiredSize(void *resTex) {
    Func020EE3F0Obj *obj = resTex;
    return obj->unk_30 * 8;
}
