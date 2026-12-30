/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CActorSprite_SetResource(void *, s32);
void CActorSprite_SetFrame(void *, u8);

/* Changes the look of the quit button: pressed = 0 released or 1 pressed, picks the image from table +0x90 and the
 * palette +0x94. */
void CExitButton_SetPressed(CExitButton *self, s32 pressed) {
    s32 t            = self->velocity.y;
    s32 u            = self->scale.y;
    t                = (t & ~0xF000) | ((u & 0xF) << 0xC);
    self->velocity.y = t;
    CActorSprite_SetResource(self, self->scale.x + pressed * 8);
    CActorSprite_SetFrame(self, (u8) * (s32 *) &self->scale.z);
}
