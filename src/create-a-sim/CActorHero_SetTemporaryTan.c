/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK CActorHero_LoadPartPalette(void *, M2C_UNK, s32);

/* Applies a temporary tan (+0x234, 0xFFFF = none) that replaces the normal tone, using the palettes of files 0x796
 * to 0x798. */
void CActorHero_SetTemporaryTan(CActorHero *self, u16 tan, s32 force) {
    s32 fileId;

    if ((force == 0) && (self->temporaryTan == tan)) {
        return;
    }
    self->temporaryTan = tan;
    if (tan == 0xFFFF) {
        return;
    }
    fileId = 0x796;
    if ((u32) tan >= 8U) {
        fileId = 0x798;
    } else if ((u32) tan > 3U) {
        fileId = 0x797;
    }
    CActorHero_LoadPartPalette(self, 2, fileId);
}
