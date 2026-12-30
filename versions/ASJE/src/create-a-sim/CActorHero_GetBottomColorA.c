#include "game.h"
#include "m2c.h"

/* Returns the first color of the player Sim's bottom clothes (+0x228). */
u16 CActorHero_GetBottomColorA(CActorHero *self) {
    return self->bottomColorA;
}
