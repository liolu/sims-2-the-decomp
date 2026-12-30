/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK CActorHero_WearSpecialOutfitMale();
M2C_UNK CActorHero_WearSpecialOutfitFemale();

/* Makes the player Sim wear a special outfit, picking the female (id 0x39) or male version. */
void CActorHero_SetSpecialOutfit(CActorHero *self, s32 specialOutfit) {
    if (self->id == 0x39) {
        CActorHero_WearSpecialOutfitFemale(self, specialOutfit);
        return;
    }
    CActorHero_WearSpecialOutfitMale(self, specialOutfit);
}
