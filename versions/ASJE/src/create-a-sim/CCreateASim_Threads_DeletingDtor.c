/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK SpriteGroup_Dtor(void *);
M2C_UNK CCreateASim_Threads_ApplyItem(void *, u8);
extern M2C_UNK CCreateASimMenu_vtable;
extern M2C_UNK CCreateASim_Threads_vtable;

/* Deleting destructor of the clothing page: restores the last chosen category among 0 to 3 if needed, destroys the
 * sprites and frees the memory. */
void *CCreateASim_Threads_DeletingDtor(CCreateASim_Threads *self) {
    u8 category;
    void *menu3;
    void *menu;
    void *menu2;

    self->vtable = &CCreateASim_Threads_vtable;
    menu         = self->menu;
    if ((M2C_FIELD(menu, u8 *, 0x40) != 0xFE) && (M2C_FIELD(menu, u16 *, 0x74) != 7)) {
        if (self->unk_21 == 1) {
            self->unk_21 = 0U;
        }
        menu2    = self->menu;
        category = self->unk_21;
        if (category != M2C_FIELD(menu2, u8 *, 0x40)) {
            M2C_FIELD(menu2, u8 *, 0x40) = category;
            self->category               = (u16) self->unk_21;
            menu3                        = self->menu;
            CCreateASim_Threads_ApplyItem(
                self, M2C_FIELD(((M2C_FIELD(menu3, u16 *, 0x76) * 0xC) + (s32) menu3 + (self->category * 2)), u8 *, 0x29));
        }
    }
    self->vtable = &CCreateASimMenu_vtable;
    SpriteGroup_Dtor((u8 *) &self->sprites);
    Mem_Delete(self);
    return self;
}
