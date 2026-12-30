#include "classes.h"
#include "m2c.h"

M2C_UNK CActorHero_SetSkinTone(s32, M2C_UNK, M2C_UNK);

/* Changes the skin tone of the displayed Sim; skinTone = tone 0 to 3 offered on the first page. */
M2C_UNK CCreateASim_SetSkinTone(CCreateASim *self, M2C_UNK skinTone) {
    return CActorHero_SetSkinTone(*(s32 *) ((u8 *) self + self->gender * 4 + 0x48), skinTone, 0);
}
