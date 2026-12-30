/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorSprite_RunAnimScript(void *);
void *RomBin_Get(u16);

/* Advances the sprite animation counter and moves to the next image or command when the duration expires. */
void *CActorSprite_UpdateAnim(CActorSprite *self) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    u16 frameCount;
    u8 ticksLeft;
    void *frameInfo;
    void *temp_r0_6;
    void *temp_r0_7;

    if (!(self->flags & 0x10)) {
        return self;
    }
    ticksLeft = M2C_FIELD(self, u8 *, 0x18);
    if (ticksLeft == 0) {
        return self;
    }
    M2C_FIELD(self, u8 *, 0x18) = (u8) (ticksLeft - 1);
    if (M2C_FIELD(self, u8 *, 0x18) != 0) {
        return self;
    }
    if (self->scriptId == 0xFFFF) {
        M2C_FIELD(self, u8 *, 0x1B) = (u8) (M2C_FIELD(self, u8 *, 0x1B) + 1);
        frameInfo                   = RomBin_Get(M2C_FIELD(self->resource, u16 *, 2));
        if ((s32) M2C_FIELD(self, u8 *, 0x1B) >= (s32) M2C_FIELD(frameInfo, u16 *, 6)) {
            M2C_FIELD(self, u8 *, 0x1B) = 0U;
            self->flags                 = self->flags | 0x400000;
        }
        frameCount = M2C_FIELD(frameInfo, u16 *, 6);
        if (((frameCount - 1) == M2C_FIELD(self, u8 *, 0x1B)) || (frameCount == 1)) {
            self->flags = self->flags | 0x400000;
        }
        M2C_FIELD(self, u8 *, 0x18) = (u8) M2C_FIELD(self, u8 *, 0x19);
        temp_r0_6                   = (u8 *) &self->velocity.z;
        if (M2C_FIELD(temp_r0_6, u8 *, 2) == M2C_FIELD(temp_r0_6, u8 *, 3)) {
            temp_r0_4 = self->flags & 0x80;
            if (temp_r0_4 == 0) {
                return (void *) temp_r0_4;
            }
        }
        temp_r0_3   = self->flags | 0x80;
        self->flags = temp_r0_3;
        return (void *) temp_r0_3;
    }
    if (self->flags & 0x400000) {
        return self;
    }
    self->scriptPos = (s32) (self->scriptPos + 1);
    CActorSprite_RunAnimScript(self);
    temp_r0_7 = (u8 *) &self->velocity.z;
    if (M2C_FIELD(temp_r0_7, u8 *, 2) == M2C_FIELD(temp_r0_7, u8 *, 3)) {
        temp_r0_2 = self->flags & 0x80;
        if (temp_r0_2 == 0) {
            return (void *) temp_r0_2;
        }
    }
    temp_r0     = self->flags | 0x80;
    self->flags = temp_r0;
    return (void *) temp_r0;
}
