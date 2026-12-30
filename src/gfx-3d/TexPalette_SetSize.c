#include "m2c.h"

typedef struct Func020BC4A0Obj {
    u8 unk_00[0x4];
    s16 unk_04;
} Func020BC4A0Obj;

/* Sets the size in bytes of a texture image's palette (field +4). */
void TexPalette_SetSize(void *arg0, s16 byteCount) {
    Func020BC4A0Obj *pal = arg0;

    pal->unk_04 = byteCount;
}
