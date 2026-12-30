/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CMenu_Ctor(void *, M2C_UNK, s32, s32, s32);
extern M2C_UNK CWirelessLobby_vtable;

/* Builds the wireless lobby (menu 0x1E). startStep is the starting step (+0x24); a zero keepState resets
 * everything on open (+0x31); slot is kept at +0x38. */
void *CWirelessLobby_Ctor(CWirelessLobby *self, s32 startStep, s32 keepState, s32 slot) {
    void *spritePtr;

    CMenu_Ctor(self, 0x1E, startStep, keepState, slot);
    self->vtable         = &CWirelessLobby_vtable;
    self->linkLevel      = 0;
    self->linkIconSprite = 0;
    spritePtr            = (u8 *) &self->unk_4C;
    do {
        M2C_FIELD(spritePtr, s32 *, 0) = 0;
        M2C_FIELD(spritePtr, s32 *, 4) = 0;
        spritePtr += 8;
    } while (spritePtr != ((u8 *) self + 0x8C));
    if (keepState == 0) {
        self->resetOnStart = 1;
    } else {
        self->resetOnStart = 0;
    }
    self->step              = startStep;
    self->saveSlot          = slot;
    self->backPressedSprite = 0;
    self->backSprite        = 0;
    return self;
}
