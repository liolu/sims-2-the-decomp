/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
M2C_UNK CActorSprite_RunAnimScript(void *);

/* Changes the sprite resource (resource) and starts animation script scriptId from startIndex startIndex. */
s32 CActorSprite_SetAnimation(CActorSprite *self, s32 resource, s16 scriptId, s32 startIndex) {
    s32 temp_r0;
    s32 temp_r0_2;
    void *temp_r0_3;
    self->scriptId    = scriptId;
    self->scriptStart = startIndex;
    self->scriptPos   = startIndex;
    if ((s32) self->resource != resource) {
        M2C_FIELD(((CActor *) self), s32 *, 0x20) = resource;
        M2C_FIELD(self, u8 *, 0x1A)               = 0xFF;
        M2C_FIELD(self, u8 *, 0x1B)               = 0xFF;
    }
    CActorSprite_RunAnimScript(self);
    temp_r0_3 = (u8 *) &self->velocity.z;
    if (M2C_FIELD(temp_r0_3, u8 *, 2) == M2C_FIELD(temp_r0_3, u8 *, 3)) {
        temp_r0_2 = self->flags & 0x80;
        if (temp_r0_2 == 0) {
            return temp_r0_2;
        }
    }
    temp_r0     = self->flags | 0x80;
    self->flags = temp_r0;
    return temp_r0;
}
