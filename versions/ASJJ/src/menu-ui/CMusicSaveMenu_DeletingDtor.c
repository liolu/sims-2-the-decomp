/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK SpriteGroup_Dtor(void *);
M2C_UNK Keyboard_Dtor(void *);
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CMusicSaveMenu_vtable;
extern M2C_UNK data_02134aac;

/* Destructor of the song saving screen, then frees its memory. */
void *CMusicSaveMenu_DeletingDtor(CMusicSaveMenu *menu) {
    menu->vtable       = &CMusicSaveMenu_vtable;
    menu->vblankVtable = &data_02134aac;
    SpriteGroup_Dtor((u8 *) menu + 0x104);
    Keyboard_Dtor((u8 *) menu + 0x2C);
    menu->vtable = &CMenu_vtable;
    Mem_Delete(menu);
    return menu;
}
