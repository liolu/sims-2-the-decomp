/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
M2C_UNK SpriteGroup_Ctor(void *, M2C_UNK);
M2C_UNK CMenu_Ctor(void *, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK Keyboard_Ctor(void *);
extern M2C_UNK data_02131498;
extern M2C_UNK CMusicSaveMenu_vtable;
extern M2C_UNK data_02134aac;

/* Constructor of the song saving screen (menu 19): soundKind = 0 song or 1 ringtone, arg2 = mixer session kept at
 * +0x104. */
void *CMusicSaveMenu_Ctor(CMusicSaveMenu *self, M2C_UNK soundKind, s32 arg2, s32 arg3) {
    CMenu_Ctor(self, 0x13, soundKind, arg2, arg3);
    self->vblankVtable = &data_02131498;
    self->vtable       = &CMusicSaveMenu_vtable;
    self->vblankVtable = &data_02134aac;
    self->saveSlot     = 0xFF;
    Keyboard_Ctor((u8 *) self + 0x2C);
    SpriteGroup_Ctor((u8 *) self + 0x104, 0x20);
    self->buttons                 = 0;
    self->icons                   = 0;
    M2C_FIELD(self, s32 *, 0x114) = arg2;
    return self;
}
