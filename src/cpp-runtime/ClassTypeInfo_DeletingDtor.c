/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK StdTypeInfo_BaseDtor();

/* Deleting destructor of the type description of a class without parent (ClassTypeInfo_vtable). */
M2C_UNK **ClassTypeInfo_DeletingDtor(M2C_UNK **self) {
    *self = &ClassTypeInfo_vtable;
    StdTypeInfo_BaseDtor();
    Mem_Delete(self);
    return self;
}
