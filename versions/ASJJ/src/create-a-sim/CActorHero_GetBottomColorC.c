#include "game.h"
#include "m2c.h"

/* Returns the third color of the player Sim's bottom clothes (+0x22E). */
u16 CActorHero_GetBottomColorC(CActorHero *self) {
    return self->bottomColorC;
}
