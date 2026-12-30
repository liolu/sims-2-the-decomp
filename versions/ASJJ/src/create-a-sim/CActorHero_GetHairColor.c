#include "game.h"
#include "m2c.h"

/* Returns the hair color of the player Sim (+0x236). */
u16 CActorHero_GetHairColor(CActorHero *self) {
    return self->hairColor;
}
