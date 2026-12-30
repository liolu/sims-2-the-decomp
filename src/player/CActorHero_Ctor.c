/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK CActorCharacter_CtorForHero();
M2C_UNK CActorHero_InitDefaultLook(M2C_UNK, void *);
M2C_UNK ModelAnim_LoadVisibility(void *);

typedef struct Func0200fbbcObj {
    void *unk_00;
    u8 unk_04[0x148];
    u8 unk_14C[0xD4];
    u8 unk_220[0x18];
    s32 unk_238;
} Func0200fbbcObj;

/* Constructs the player Sim CActorHero: builds the character, then initializes the appearance (+0x220) and the
 * delay at +0x238. */
void *CActorHero_Ctor(void *self, M2C_UNK arg1) {
    Func0200fbbcObj *hero = self;

    CActorCharacter_CtorForHero();
    hero->unk_00  = &CActorHero_vtable;
    hero->unk_238 = 0x80000000;
    CActorHero_InitDefaultLook(arg1, hero->unk_220);
    ModelAnim_LoadVisibility(hero->unk_14C);
    return self;
}
