#include "game.h"
#include "m2c.h"

/* Returns the skin tone chosen for the player Sim (+0x232). */
u16 CActorHero_GetSkinTone(CActorHero *self) {
    return self->skinTone;
}
