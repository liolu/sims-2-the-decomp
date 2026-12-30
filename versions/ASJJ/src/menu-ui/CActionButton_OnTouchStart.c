/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorSprite_PlayAnimScript(void *, s32, M2C_UNK);

/* Start of press on an action button: plays the sprite animation 0x1669 (button pushed down). */
void CActionButton_OnTouchStart(CActionButton *self) {
    CActorSprite_PlayAnimScript(self, 0x1669, 0);
    self->flags = self->flags | 0x10;
}
