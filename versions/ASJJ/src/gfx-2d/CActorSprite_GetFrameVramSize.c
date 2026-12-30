/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Ent {
    u32 lo : 18;
    u32 size : 2;
    u32 shape : 2;
    u32 hi : 10;
} Ent;

typedef struct Bank {
    u8 pad0[10];
    u8 na;
    u8 nb;
    u16 offs[1];
} Bank;

typedef struct Res {
    u8 pad0[2];
    u16 id;
} Res;

typedef struct Obj {
    u8 pad0[0x10];
    u32 lo : 13;
    u32 dbl : 1;
    u32 hi : 18;
    u8 pad14[7];
    u8 idx;
    u8 pad1c[4];
    Res *res;
} Obj;

Bank *RomBin_Get(u16);
extern u8 data_0211dfa0[][4];

/* Computes the video memory needed for the frame of the sprite resource. */
s32 CActorSprite_GetFrameVramSize(Obj *self) {
    Bank *bank;
    u8 *cell;
    s32 cellCount;
    s32 tileCount;
    u8 *src;
    u8 *d;
    Ent tmp;

    bank      = RomBin_Get(self->res->id);
    cell      = (u8 *) bank->offs + bank->offs[self->idx];
    src       = (u8 *) (cell + 10 + bank->nb * 6 + bank->na * 2);
    tileCount = 0;
    cellCount = cell[0] & 0x1f;
    if (cellCount != 0) {
        d = (u8 *) &tmp;
        for (; cellCount != 0; cellCount--) {
            d[0] = src[0];
            d[1] = src[1];
            d[2] = src[2];
            d[3] = src[3];
            src += 4;
            tileCount += data_0211dfa0[tmp.shape][tmp.size] << self->dbl;
        }
    }
    if (self->dbl == 1) {
        return tileCount << 5;
    }
    return ((tileCount + 1) & ~1) << 6;
}
