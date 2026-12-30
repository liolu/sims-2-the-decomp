/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CPocketableDoNothing_vtable;

/* Destroys a pocket item with no use (CPocketableDoNothing) and frees its memory. */
M2C_UNK **CPocketableDoNothing_DeletingDtor(M2C_UNK **self) {
    *self = &CPocketableDoNothing_vtable;
    *self = &IPocketable_vtable;
    Mem_Delete(self);
    return self;
}
