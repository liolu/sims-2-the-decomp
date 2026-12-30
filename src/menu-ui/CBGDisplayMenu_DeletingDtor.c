/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CBGDisplayMenu_vtable;

/* Still picture menu destructor: restores the virtual tables, then frees the object memory. */
M2C_UNK **CBGDisplayMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CBGDisplayMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
