#include "game.h"
#include "m2c.h"

/* Returns the secondary color of the Hair page (+0x230), probably the one of the accessory. */
u16 CActorHero_GetHairAccessoryColor(CActorHero *self) {
    return self->hairAccessoryColor;
}
