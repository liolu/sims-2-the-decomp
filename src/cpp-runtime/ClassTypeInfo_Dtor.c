/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK StdTypeInfo_BaseDtor();

/* Destructor of the type description of a class without parent (ClassTypeInfo_vtable), without freeing the memory. */
M2C_UNK **ClassTypeInfo_Dtor(M2C_UNK **self) {
    *self = &ClassTypeInfo_vtable;
    StdTypeInfo_BaseDtor();
    return self;
}
