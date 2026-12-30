/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK SpriteGroup_AddFromTable(void *, M2C_UNK *, M2C_UNK);
M2C_UNK SpriteGroup_Ctor(void *, M2C_UNK);
extern M2C_UNK data_ov003_0214f7b0;
extern M2C_UNK CCreateASimMenu_vtable;
extern M2C_UNK CCreateASim_Confirm_vtable;

/* Constructor of the confirmation page: loads eight sprites, aspiration 0 selected and a 30-frame closing delay at
 * +0x12. */
void *CCreateASim_Confirm_Ctor(CCreateASim_Confirm *self, s32 menu) {
    void *acceptSprite;
    void *cancelSprite;

    self->vtable = &CCreateASimMenu_vtable;
    self->menu   = menu;
    SpriteGroup_Ctor((u8 *) &self->sprites, 0x20);
    self->vtable      = &CCreateASim_Confirm_vtable;
    self->aspiration  = 0;
    self->choice      = 0;
    self->closeTimer  = 0x1E;
    self->titleDrawn  = 0;
    self->needsRedraw = 1;
    SpriteGroup_AddFromTable((u8 *) &self->sprites, &data_ov003_0214f7b0, 8);
    acceptSprite                      = M2C_FIELD(self->sprites, void **, 0x18);
    M2C_FIELD(acceptSprite, s32 *, 4) = (s32) (M2C_FIELD(acceptSprite, s32 *, 4) & ~1);
    cancelSprite                      = M2C_FIELD(self->sprites, void **, 0x1C);
    M2C_FIELD(cancelSprite, s32 *, 4) = (s32) (M2C_FIELD(cancelSprite, s32 *, 4) & ~1);
    return self;
}
