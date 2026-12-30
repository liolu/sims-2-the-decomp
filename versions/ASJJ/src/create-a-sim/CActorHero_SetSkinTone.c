/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK CActorHero_LoadPartPalette(void *, M2C_UNK, s32);

/* Changes the skin tone of the player Sim (+0x232) and reloads its palette from file 0x796; arg2 forces the
 * update. */
void CActorHero_SetSkinTone(CActorHero *self, u16 tone, s32 arg2) {
    if ((arg2 == 0) && (self->skinTone == tone)) {
        return;
    }
    self->skinTone = tone;
    CActorHero_LoadPartPalette(self, 1, 0x796);
}
