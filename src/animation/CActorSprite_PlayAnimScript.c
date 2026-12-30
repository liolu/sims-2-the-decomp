/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorSprite_RunAnimScript();

/* Starts a sprite animation script by file number scriptId (0xFFFF = none) from index startIndex. */
void *CActorSprite_PlayAnimScript(CActorSprite *self, s16 scriptId, s32 startIndex) {
    s32 temp_r0;
    s32 temp_r0_2;
    void *temp_r0_3;

    self->scriptId    = scriptId;
    self->scriptStart = 0;
    self->scriptPos   = 0;
    if (scriptId == 0xFFFF) {
        return self;
    }
    self->scriptStart = (s32) (self->scriptStart + startIndex);
    self->scriptPos   = (s32) (self->scriptPos + startIndex);
    CActorSprite_RunAnimScript(self);
    temp_r0_3 = (u8 *) &self->velocity.z;
    if (M2C_FIELD(temp_r0_3, u8 *, 2) == M2C_FIELD(temp_r0_3, u8 *, 3)) {
        temp_r0_2 = self->flags & 0x80;
        if (temp_r0_2 == 0) {
            return (void *) temp_r0_2;
        }
    }
    temp_r0     = self->flags | 0x80;
    self->flags = temp_r0;
    return (void *) temp_r0;
}
