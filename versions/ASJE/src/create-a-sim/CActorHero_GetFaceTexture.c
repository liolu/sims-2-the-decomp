#include "game.h"
#include "m2c.h"

/* Returns the face texture file of the player Sim (+0x220). */
u16 CActorHero_GetFaceTexture(CActorHero *self) {
    return self->faceTexture;
}
