/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void *Sound_Play(s32);
void CGiveGiftMenu_SelectPocket(void *, u16);

/* When a slot is touched, plays sound 0x161 and selects the matching pocket item (+0xA) in the gift menu at +0x90. */
void CActorGiftPocket_OnTouchStart(CActorGiftPocket *self) {
    Sound_Play(0x161);
    CGiveGiftMenu_SelectPocket((void *) self->scale.x, self->id);
}
