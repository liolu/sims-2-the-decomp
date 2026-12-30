#include "m2c.h"

typedef struct Func020BC4A8Obj {
    s32 unk_00;
    s16 unk_04;
} Func020BC4A8Obj;

/* Gives the palette the color pointer colors and its byteCount byteCount in bytes; always returns 1. */
s32 TexPalette_SetData(void *arg0, s32 colors, s16 byteCount) {
    Func020BC4A8Obj *pal = (Func020BC4A8Obj *) arg0;

    pal->unk_00 = colors;
    pal->unk_04 = byteCount;
    return 1;
}
