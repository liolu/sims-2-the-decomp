/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0200FAB0Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
} Func0200FAB0Obj;

M2C_UNK CActorHero_WearSpecialOutfitMale();
M2C_UNK CActorHero_WearSpecialOutfitFemale();

/* Makes the player Sim wear a special outfit, picking the female (id 0x39) or male version. */
void CActorHero_SetSpecialOutfit(void *self, s32 specialOutfit) {
    Func0200FAB0Obj *obj = self;

    if (obj->unk_0A == 0x39) {
        CActorHero_WearSpecialOutfitFemale(obj, specialOutfit);
        return;
    }
    CActorHero_WearSpecialOutfitMale(obj, specialOutfit);
}
