/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK IPocketable_vtable;

/* Destroys the IPocketable interface: restores its vtable, then frees the memory. */
M2C_UNK **IPocketable_DeletingDtor(M2C_UNK **self) {
    *self = &IPocketable_vtable;
    Mem_Delete();
    return self;
}
