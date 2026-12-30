/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Coord02015484 {
    s32 value;
} Coord02015484;

typedef struct Vec2_02015484 {
    s32 x;
    s32 y;
} Vec2_02015484;

typedef struct Unk02015484 {
    u8 unk0[0x30];
    Coord02015484 x;
    Coord02015484 y;
    s32 velX;
    s32 velY;
    s16 z;
    u16 timer;
} Unk02015484;

void CActorSprite_SetScale(Unk02015484 *, Coord02015484, Coord02015484, s32);

/* Advances the gradual scale change of a sprite by one frame and applies the new value. */
void CActorSprite_UpdateScaleTween(Unk02015484 *self) {
    volatile Vec2_02015484 vel;
    s32 step;
    self->timer--;
    step  = self->velX;
    vel.x = step;
    self->x.value += step;
    step  = self->velY;
    vel.y = step;
    self->y.value += step;
    CActorSprite_SetScale(self, self->x, self->y, self->z);
}
