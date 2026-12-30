#include "classes.h"
#include "m2c.h"

M2C_UNK CActorHero_SetTemporaryTan(s32, M2C_UNK, M2C_UNK);

/* Applies temporary tan temporaryTan (4 to 11 on the tan page) to the displayed Sim, or removes it with 0xFFFF. */
M2C_UNK CCreateASim_SetTemporaryTan(CCreateASim *self, M2C_UNK temporaryTan) {
    return CActorHero_SetTemporaryTan(*(s32 *) ((u8 *) self + self->gender * 4 + 0x48), temporaryTan, 0);
}
