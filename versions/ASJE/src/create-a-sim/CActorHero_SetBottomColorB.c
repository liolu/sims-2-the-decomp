/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
#include "nds_regs.h"
typedef struct {
    u16 a, b, c, d;
} H4;
M2C_UNK CActorHero_LoadPartPalette(void *, M2C_UNK, u16);
extern u16 data_0212fa7c[];

/* Changes the second color of the bottom clothes (+0x22A) and reloads palette 5; arg2 forces the update. */
void CActorHero_SetBottomColorB(CActorHero *self, u16 color, s32 arg2) {
    H4 palettes;
    volatile s32 *divDenom;
    if ((arg2 == 0) && (self->bottomColorB == color)) {
        return;
    }
    self->bottomColorB = color;
    if (color == 0xFFFF) {
        return;
    }
    palettes                        = *(H4 *) data_0212fa7c;
    *(volatile u16 *) REG_DIVCNT    = 0;
    *(volatile s32 *) REG_DIV_NUMER = (s32) color;
    divDenom                        = (volatile s32 *) REG_DIV_DENOM;
    divDenom[0]                     = 8;
    divDenom[1]                     = 0;
    while (*(volatile u16 *) REG_DIVCNT & 0x8000) {
    }
    CActorHero_LoadPartPalette(self, 5, ((u16 *) &palettes)[*(volatile s32 *) REG_DIV_RESULT]);
}
