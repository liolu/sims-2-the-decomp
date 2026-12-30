/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern void CActorHero_LoadPartPalette(void *, s32, u16);
extern u8 data_0212fbc4;
typedef struct {
    u16 a, b, c, d;
} H4;

/* Changes the first color of the top clothes (+0x226) and reloads palette 3; arg2 forces the update. */
void CActorHero_SetTopColorA(CActorHero *self, u16 color, s32 arg2) {
    H4 palettes;
    volatile u16 *divCnt;
    volatile s32 *divNumer;
    volatile s32 *divDenom;
    volatile s32 *divRem;

    if ((arg2 == 0) && (self->topColorA == color)) {
        return;
    }
    self->topColorA = color;
    palettes        = *(H4 *) &data_0212fbc4;
    divCnt          = (volatile u16 *) 0x4000280;
    divNumer        = (volatile s32 *) 0x4000290;
    divDenom        = (volatile s32 *) 0x4000298;
    divRem          = (volatile s32 *) 0x40002a0;
    *divCnt         = 0;
    *divNumer       = color;
    divDenom[0]     = 5;
    divDenom[1]     = 0;
    while (*divCnt & 0x8000) {
    }
    CActorHero_LoadPartPalette(self, 3, ((u16 *) &palettes)[*divRem]);
}
