#include "m2c.h"

typedef struct Func020BC508Obj {
    s32 unk_00;
    u16 unk_04;
    u16 unk_06;
    u8 unk_08;
} Func020BC508Obj;

/* Destructor of an image palette: resets all fields to empty without freeing any file. */
void TexPalette_Dtor(void *arg0) {
    Func020BC508Obj *pal = arg0;

    pal->unk_00 = 0;
    pal->unk_04 = 0;
    pal->unk_06 = 0xFFFF;
    pal->unk_08 = 0;
}
