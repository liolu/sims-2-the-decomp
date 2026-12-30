#include "game.h"
#include "m2c.h"

/* Returns the special outfit worn by the player Sim (+0x240): 0 none, 1 or 2. */
u8 CActorHero_GetSpecialOutfit(CActorHero *self) {
    return self->unk_240;
}
