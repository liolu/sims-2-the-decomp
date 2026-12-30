#include "m2c.h"

typedef struct Func020b3d90Obj {
    u8 unk_000[0x300];
    s8 unk_300;
    s8 unk_301;
} Func020b3d90Obj;

/* Constructor of a saved painting (0x302 bytes, 6 in gPaintings): zeroes the flags at +0x300 and the palette at
 * +0x301. */
void Painting_CtorEmpty(void *painting) {
    Func020b3d90Obj *obj = painting;

    obj->unk_300 = 0;
    obj->unk_301 = 0;
}
