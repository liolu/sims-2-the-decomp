/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CPlacementMenu_vtable;

/* Destroys the furniture placement menu and frees its memory. */
M2C_UNK **CPlacementMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CPlacementMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
