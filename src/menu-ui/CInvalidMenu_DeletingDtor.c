/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CInvalidMenu_vtable;

/* Destructor of the empty menu CInvalidMenu that also frees the object. */
M2C_UNK **CInvalidMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CInvalidMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
