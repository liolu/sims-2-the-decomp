/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

extern M2C_UNK CMenu_vtable;

/* Common menu constructor: menu number at +4, three parameters at +8, +0xC and +0x10. */
void CMenu_Ctor(CMenu *self, s32 menuId, s32 param1, s32 param2, s32 param3) {
    self->vtable = &CMenu_vtable;
    self->menuId = menuId;
    self->unk_8  = param1;
    self->unk_C  = param2;
    self->unk_10 = param3;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
}
