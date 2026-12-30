#include "classes.h"
#include "m2c.h"

M2C_UNK CActorHero_SetFaceTexture(s32, M2C_UNK, M2C_UNK);

/* Changes the face texture of the displayed Sim; file = file number read from the table of nine faces. */
M2C_UNK CCreateASim_SetFaceTexture(CCreateASim *self, M2C_UNK file) {
    return CActorHero_SetFaceTexture(*(s32 *) ((u8 *) self + self->gender * 4 + 0x48), file, 0);
}
