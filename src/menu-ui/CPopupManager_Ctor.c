/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);
M2C_UNK IVBlankProcess_Ctor(void *, M2C_UNK, M2C_UNK);
extern M2C_UNK CPopupManager_vtable;
extern void *gGame;

/* Constructor of the global game object (gGame): messages, current and pending menus of both screens. */
void *CPopupManager_Ctor(CPopupManager *self) {
    IVBlankProcess_Ctor(self, 1, 1);
    self->unk_0         = &CPopupManager_vtable;
    self->popupState    = -1;
    self->unk_18        = 0;
    self->unk_19        = 0;
    self->popupCallback = 0;
    self->unk_2C        = 0;
    gGame               = self;
    Mem_Set((u8 *) &self->menuTop, 0, 8);
    Mem_Set(self->previousMenus, 0, 0x40);
    Mem_Set(self->requestTop, 0, 0x40);
    M2C_FIELD(self, s32 *, 0xDF0) = 0x32;
    M2C_FIELD(self, s32 *, 0xE10) = 0x32;
    self->frameCount              = 0;
    M2C_FIELD(self, s8 *, 0xE41)  = 0;
    M2C_FIELD(self, s8 *, 0xE42)  = 0;
    self->pendingPopupText        = -1;
    self->pendingPopupTitle       = -1;
    M2C_FIELD(self, s8 *, 0xE40)  = 0;
    self->menuOverlay             = -1;
    return self;
}
