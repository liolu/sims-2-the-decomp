#include "classes.h"
#include "m2c.h"

M2C_UNK CActorHero_SetHairColor(s32, M2C_UNK, M2C_UNK);

/* Changes the hair color of the displayed Sim; color = color 0 to 7 on the hair page. */
M2C_UNK CCreateASim_SetHairColor(CCreateASim *self, M2C_UNK color) {
    return CActorHero_SetHairColor(*(s32 *) ((u8 *) self + self->gender * 4 + 0x48), color, 0);
}
