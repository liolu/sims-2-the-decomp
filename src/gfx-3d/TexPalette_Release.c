#include "m2c.h"

typedef struct Func020BC480Obj {
    s32 unk_00;
    u16 unk_04;
    u16 unk_06;
    u8 unk_08;
} Func020BC480Obj;

/* Empties the palette of a texture image: null pointer and size, file 0xFFFF, not loaded. */
void TexPalette_Release(void *arg0) {
    Func020BC480Obj *pal = arg0;

    pal->unk_00 = 0;
    pal->unk_04 = 0;
    pal->unk_06 = 0xFFFF;
    pal->unk_08 = 0;
}
