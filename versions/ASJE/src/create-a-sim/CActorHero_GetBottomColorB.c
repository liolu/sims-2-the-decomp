#include "game.h"
#include "m2c.h"

/* Returns the second color of the player Sim's bottom clothes (+0x22A). */
u16 CActorHero_GetBottomColorB(CActorHero *self) {
    return self->bottomColorB;
}
