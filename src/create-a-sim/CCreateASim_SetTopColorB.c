#include "classes.h"
#include "m2c.h"

M2C_UNK CActorHero_SetTopColorB(s32, M2C_UNK, M2C_UNK);

/* Changes the second top clothes color of the displayed Sim; color = color, 0xFFFF = none. */
M2C_UNK CCreateASim_SetTopColorB(CCreateASim *self, M2C_UNK color) {
    return CActorHero_SetTopColorB(*(s32 *) ((u8 *) self + self->gender * 4 + 0x48), color, 0);
}
