/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02085cf8Fx {
    s32 v;
} Func02085cf8Fx;

typedef struct Func02085cf8Obj {
    u16 unk_00;
    u8 unk_02[0x2];
    Func02085cf8Fx unk_04;
    Func02085cf8Fx unk_08;
    Func02085cf8Fx unk_0C;
} Func02085cf8Obj;

static inline s32 Func02085cf8Get(Func02085cf8Fx b) {
    return b.v;
}

/* Copies one room lighting light (u16 color, then a direction of three Fx32) from srcLight to dstLight. */
void RoomLight_CopyLight(u8 *dstLight, u8 *srcLight) {
    Func02085cf8Obj *dst = (Func02085cf8Obj *) dstLight;
    Func02085cf8Obj *src = (Func02085cf8Obj *) srcLight;

    dst->unk_00   = src->unk_00;
    dst->unk_04.v = Func02085cf8Get(src->unk_04);
    dst->unk_08.v = Func02085cf8Get(src->unk_08);
    dst->unk_0C.v = Func02085cf8Get(src->unk_0C);
}
