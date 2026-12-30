#include "classes.h"
#include "m2c.h"

M2C_UNK CActorHero_SetBottomColorA(s32, M2C_UNK, M2C_UNK);

/* Changes the first bottom clothes color of the displayed Sim; color = color number. */
M2C_UNK CCreateASim_SetBottomColorA(CCreateASim *self, M2C_UNK color) {
    return CActorHero_SetBottomColorA(*(s32 *) ((u8 *) self + self->gender * 4 + 0x48), color, 0);
}
