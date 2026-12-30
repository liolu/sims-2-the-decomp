#include "game.h"
#include "m2c.h"

/* Returns the first color of the player Sim's top clothes (+0x226). */
u16 CActorHero_GetTopColorA(CActorHero *self) {
    return self->topColorA;
}
