/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK CActorHero_LoadPartPalette(void *, M2C_UNK, s32);

/* Changes the hair color of the player Sim (+0x236) and reloads its palette from file 0x607; arg2 forces the
 * update. */
void CActorHero_SetHairColor(CActorHero *self, u16 color, s32 arg2) {
    if ((arg2 == 0) && (self->hairColor == color)) {
        return;
    }
    self->hairColor = color;
    CActorHero_LoadPartPalette(self, 0, 0x607);
}
