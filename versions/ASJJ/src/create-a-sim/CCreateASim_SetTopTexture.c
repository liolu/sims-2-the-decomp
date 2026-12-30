#include "classes.h"
#include "m2c.h"

M2C_UNK CActorHero_SetTopTexture(s32, M2C_UNK, M2C_UNK);

/* Changes the top clothes texture of the displayed Sim; file = texture file number. */
M2C_UNK CCreateASim_SetTopTexture(CCreateASim *self, M2C_UNK file) {
    return CActorHero_SetTopTexture(*(s32 *) ((u8 *) self + self->gender * 4 + 0x48), file, 0);
}
