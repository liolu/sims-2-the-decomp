#include "game.h"
#include "m2c.h"

/* Returns the temporary tan of the player Sim (+0x234). 0xFFFF means none. */
u16 CActorHero_GetTemporaryTan(CActorHero *self) {
    return self->temporaryTan;
}
