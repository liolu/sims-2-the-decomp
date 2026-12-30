#include "game.h"
#include "m2c.h"

/* Copies the shape settings from a collision image: solid (+0x12), id (+0x10), kind (+0x14) and sound event
 * (+0x15). */
u8 CShape_SetParams(CShape *self, void *params) {
    self->solid = (u8) M2C_FIELD(params, u8 *, 0x10);
    self->id    = (s16) M2C_FIELD(params, s32 *, 0x14);
    self->kind  = (u8) M2C_FIELD(params, u8 *, 0x11);
    self->sound = (u8) M2C_FIELD(params, u8 *, 0x12);
    return (u8) self->solid;
}
