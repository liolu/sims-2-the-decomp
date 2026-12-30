#include "classes.h"
#include "m2c.h"

M2C_UNK CActorHero_SetBottomTexture(s32, M2C_UNK, M2C_UNK);

/* Changes the bottom clothes texture of the displayed Sim; file = texture file number. */
M2C_UNK CCreateASim_SetBottomTexture(CCreateASim *self, M2C_UNK file) {
    return CActorHero_SetBottomTexture(*(s32 *) ((u8 *) self + self->gender * 4 + 0x48), file, 0);
}
