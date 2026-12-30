/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK SpriteGroup_AddFromTable(void *, M2C_UNK *, M2C_UNK);
M2C_UNK SpriteGroup_Ctor(void *, M2C_UNK);
M2C_UNK CCreateASim_Face_LoadPalettes(void *);
M2C_UNK CCreateASim_Face_UpdateSelection(void *, M2C_UNK);
extern M2C_UNK data_ov003_0214f3c8;
extern M2C_UNK data_ov003_0214f454;
extern M2C_UNK CCreateASimMenu_vtable;
extern M2C_UNK CCreateASim_Face_vtable;

/* Constructor of the face page: loads ten sprites according to the gender and their skin palettes, then puts the
 * frame on the current face. */
void *CCreateASim_Face_Ctor(CCreateASim_Face *self, void *menu) {
    M2C_UNK *spriteTable;

    self->vtable = &CCreateASimMenu_vtable;
    self->menu   = menu;
    SpriteGroup_Ctor((u8 *) &self->sprites, 0x20);
    self->vtable       = &CCreateASim_Face_vtable;
    self->selectedFace = 0;
    spriteTable        = &data_ov003_0214f454;
    if (M2C_FIELD(self->menu, u16 *, 0x76) == 0) {
        spriteTable = &data_ov003_0214f3c8;
    }
    SpriteGroup_AddFromTable((u8 *) &self->sprites, spriteTable, 0xA);
    CCreateASim_Face_LoadPalettes(self);
    CCreateASim_Face_UpdateSelection(self, 1);
    return self;
}
