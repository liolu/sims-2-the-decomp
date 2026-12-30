/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetFrame(void *, u8);
M2C_UNK CActorSprite_SetResource(void *, s32);

/* Changes the pressed state of the button to pressed and shows the matching resource among the two at +0x90. */
void CActorStylusPushbutton_SetPressed(CActorStylusPushbutton *self, s32 pressed) {
    self->velocity.y = (s32) ((self->velocity.y & ~0xF000) | (((self->scale.y + pressed) & 0xF) << 0xC));
    CActorSprite_SetResource(self, self->scale.x + (pressed * 8));
    CActorSprite_SetFrame(self, (u8) self->scale.z);
}
