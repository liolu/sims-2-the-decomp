/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK Mem_Delete();

/* Deleting destructor of std::type_info: puts back the StdTypeInfo_vtable virtual table, then frees the object
 * with Mem_Delete. */
M2C_UNK **StdTypeInfo_DeletingDtor(M2C_UNK **self) {
    *self = &StdTypeInfo_vtable;
    Mem_Delete();
    return self;
}
