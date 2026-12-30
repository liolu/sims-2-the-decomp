/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CActorHero_GetPartBaseNode(s32);
void CActorHero_SetPartNode(s32, s32, s32);

/* Shows variant bottomVariant of the bottom model (part 2) of the displayed Sim, adding it to the base node of
 * that part. */
void CCreateASim_SetBottomVariant(CCreateASim *self, s32 bottomVariant) {
    s32 baseNode;
    u32 gender;
    baseNode      = CActorHero_GetPartBaseNode(2);
    gender        = self->gender;
    bottomVariant = bottomVariant + baseNode;
    CActorHero_SetPartNode(*(s32 *) ((u8 *) self + (gender << 2) + 0x48), 2, (u8) bottomVariant);
}
