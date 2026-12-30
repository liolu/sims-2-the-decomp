/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
#include "nds_regs.h"
typedef struct {
    u16 a, b, c, d;
} H4;
M2C_UNK CActorHero_LoadPartPalette(void *, M2C_UNK, u16);
extern u16 data_0212f6c4[];

/* Changes the secondary color of the Hair page (+0x230) and reloads palette 8; arg2 forces the update. */
void CActorHero_SetHairAccessoryColor(CActorHero *self, u16 color, s32 arg2) {
    H4 palettes;
    volatile s32 *divDenom;
    if ((arg2 == 0) && (self->hairAccessoryColor == color)) {
        return;
    }
    self->hairAccessoryColor = color;
    if (color == 0xFFFF) {
        return;
    }
    palettes                        = *(H4 *) data_0212f6c4;
    *(volatile u16 *) REG_DIVCNT    = 0;
    *(volatile s32 *) REG_DIV_NUMER = (s32) color;
    divDenom                        = (volatile s32 *) REG_DIV_DENOM;
    divDenom[0]                     = 5;
    divDenom[1]                     = 0;
    while (*(volatile u16 *) REG_DIVCNT & 0x8000) {
    }
    CActorHero_LoadPartPalette(self, 8, ((u16 *) &palettes)[*(volatile s32 *) REG_DIV_RESULT]);
}
