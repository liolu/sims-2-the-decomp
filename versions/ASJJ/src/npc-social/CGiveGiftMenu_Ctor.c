/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 CGiveGiftMenu_vtable[];
void CMenu_Ctor(void *, s32, s32, s32, s32);

/* Builds the gift menu (menu 0xD): character = character who receives; six empty slots and no selection (+0x4C =
 * -1). */
u8 *CGiveGiftMenu_Ctor(CGiveGiftMenu *self, s32 character) {
    s32 i;
    s32 z;

    CMenu_Ctor(self, 0xD, character, 0, 0);
    self->vtable         = CGiveGiftMenu_vtable;
    self->frameSprite    = 0;
    self->exitButton     = 0;
    self->giveButton     = 0;
    self->selectedPocket = -1;
    for (i = 0; i < 6; i++) {
        ((s32 *) ((u8 *) self + 0x34))[i] = 0;
    }
    return ((u8 *) self);
}
