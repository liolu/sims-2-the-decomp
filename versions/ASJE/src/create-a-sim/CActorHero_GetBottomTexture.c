#include "game.h"
#include "m2c.h"

/* Returns the texture file of the player Sim's bottom clothes (+0x224). */
u16 CActorHero_GetBottomTexture(CActorHero *self) {
    return self->bottomTexture;
}
