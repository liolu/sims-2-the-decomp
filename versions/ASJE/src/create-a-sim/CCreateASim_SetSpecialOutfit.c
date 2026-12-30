/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CActorHero_SetSpecialOutfit(s32, s32);

/* Makes the displayed Sim wear special outfit specialOutfit (1 or 2), or removes it with 0. */
s32 CCreateASim_SetSpecialOutfit(CCreateASim *self, s32 specialOutfit) {
    return CActorHero_SetSpecialOutfit(*(s32 *) ((u8 *) self + (self->gender << 2) + 0x48), specialOutfit);
}
