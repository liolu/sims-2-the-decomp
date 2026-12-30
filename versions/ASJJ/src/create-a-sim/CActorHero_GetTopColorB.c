#include "game.h"
#include "m2c.h"

/* Returns the second color of the player Sim's top clothes (+0x22C). */
u16 CActorHero_GetTopColorB(CActorHero *self) {
    return self->topColorB;
}
