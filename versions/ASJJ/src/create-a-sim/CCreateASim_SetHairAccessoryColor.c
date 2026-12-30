#include "classes.h"
#include "m2c.h"

M2C_UNK CActorHero_SetHairAccessoryColor(s32, M2C_UNK, M2C_UNK);

/* Changes the secondary hair color (hairAccessoryColor, 0xFFFF = none) of the displayed Sim, the one of the gender
 * chosen at +0x76. */
M2C_UNK CCreateASim_SetHairAccessoryColor(CCreateASim *self, M2C_UNK hairAccessoryColor) {
    return CActorHero_SetHairAccessoryColor(*(s32 *) ((u8 *) self + self->gender * 4 + 0x48), hairAccessoryColor, 0);
}
