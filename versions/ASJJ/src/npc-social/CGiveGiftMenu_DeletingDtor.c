/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CGiveGiftMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Deleting destructor of the gift menu CGiveGiftMenu: restores the CMenu vtable, then frees the memory. */
M2C_UNK **CGiveGiftMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CGiveGiftMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
