/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK CActorCharacter_CtorForHero();
M2C_UNK CActorHero_InitDefaultLook(M2C_UNK, void *);
M2C_UNK ModelAnim_LoadVisibility(void *);
extern M2C_UNK CActorHero_vtable;

/* Constructs the player Sim CActorHero: builds the character, then initializes the appearance (+0x220) and the
 * delay at +0x238. */
void *CActorHero_Ctor(CActorHero *self, M2C_UNK arg1) {
    CActorCharacter_CtorForHero();
    self->vtable  = &CActorHero_vtable;
    self->unk_238 = 0x80000000;
    CActorHero_InitDefaultLook(arg1, (u8 *) &self->faceTexture);
    ModelAnim_LoadVisibility((u8 *) &self->model);
    return self;
}
