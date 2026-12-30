/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CActorHero_GetPartBaseNode(s32);
void CActorHero_SetPartNode(s32, s32, s32);

/* Shows variant topVariant of the top model (part 1) of the displayed Sim, adding it to the base node of that
 * part. */
void CCreateASim_SetTopVariant(CCreateASim *self, s32 topVariant) {
    s32 baseNode;
    u32 gender;
    baseNode   = CActorHero_GetPartBaseNode(1);
    gender     = self->gender;
    topVariant = topVariant + baseNode;
    CActorHero_SetPartNode(*(s32 *) ((u8 *) self + (gender << 2) + 0x48), 1, (u8) topVariant);
}
