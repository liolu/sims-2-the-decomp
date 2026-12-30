/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

/* Sets the display priority of the sprite, 0 to 3, in bits 10 and 11 of +0x14. */
void CActorSprite_SetPriority(CActorSprite *self, s32 priority) {
    self->velocity.y = (self->velocity.y & ~0xC00) | ((priority & 3) << 0xA);
}
