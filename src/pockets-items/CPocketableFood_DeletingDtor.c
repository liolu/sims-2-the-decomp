/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CPocketableFood_vtable;

/* Destroys a pocket food item (CPocketableFood) and frees its memory. */
M2C_UNK **CPocketableFood_DeletingDtor(M2C_UNK **self) {
    *self = &CPocketableFood_vtable;
    *self = &IPocketable_vtable;
    Mem_Delete(self);
    return self;
}
