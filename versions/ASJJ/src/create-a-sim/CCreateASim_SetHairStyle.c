/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CActorHero_GetPartBaseNode(s32);
void CActorHero_SetPartNode(s32, s32, s32);
void CActorHero_LoadHairTexture(s32);

/* Shows hairstyle hairStyle (model part 0) of the displayed Sim, then loads the matching hair texture. */
void CCreateASim_SetHairStyle(CCreateASim *self, s32 hairStyle) {
    s32 baseNode;
    u32 gender;
    baseNode  = CActorHero_GetPartBaseNode(0);
    gender    = self->gender;
    hairStyle = hairStyle + baseNode;
    CActorHero_SetPartNode(*(s32 *) ((u8 *) self + (gender << 2) + 0x48), 0, (u8) hairStyle);
    gender = self->gender;
    CActorHero_LoadHairTexture(*(s32 *) ((u8 *) self + (gender << 2) + 0x48));
}
