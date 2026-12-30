/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Tbl {
    u16 a[4];
} Tbl;

typedef struct Obj {
    u8 pad[0x228];
    u16 f228;
} Obj;

extern Tbl data_0212fa84;
void CActorHero_LoadPartPalette(Obj *, s32, u16);

/* Changes the first color of the bottom clothes (+0x228) and reloads palette 4; force forces the update. */
void CActorHero_SetBottomColorA(Obj *self, u32 color, s32 force) {
    Tbl palettes;
    if (force == 0 && self->f228 == color) {
        return;
    }
    self->f228                  = color;
    palettes                    = data_0212fa84;
    *(volatile u16 *) 0x4000280 = 0;
    *(volatile u32 *) 0x4000290 = color;
    *(volatile u64 *) 0x4000298 = 5;
    while (*(volatile u16 *) 0x4000280 & 0x8000) {
    }
    CActorHero_LoadPartPalette(self, 4, palettes.a[*(volatile s32 *) 0x40002a0]);
}
