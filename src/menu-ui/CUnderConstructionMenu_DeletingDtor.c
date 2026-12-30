/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CUnderConstructionMenu_vtable;

/* Deleting destructor of the "under construction" screen: restores the vtables, then frees the object. */
M2C_UNK **CUnderConstructionMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CUnderConstructionMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
