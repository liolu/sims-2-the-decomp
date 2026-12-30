#include "game.h"
#include "m2c.h"

/* Returns the texture file of the player Sim's top clothes (+0x222). */
u16 CActorHero_GetTopTexture(CActorHero *self) {
    return self->topTexture;
}
