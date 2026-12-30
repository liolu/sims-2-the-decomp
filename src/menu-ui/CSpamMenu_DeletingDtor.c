/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CSpamMenu_vtable;

/* Deleting destructor of CSpamMenu: restores the vtables, then frees the menu. */
M2C_UNK **CSpamMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CSpamMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
