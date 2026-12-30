/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK StdTypeInfo_BaseDtor();

/* Base destructor of the class type description (ClassTypeInfo_vtable), called by the variants with inheritance. */
M2C_UNK **ClassTypeInfo_BaseDtor(M2C_UNK **self) {
    *self = &ClassTypeInfo_vtable;
    StdTypeInfo_BaseDtor();
    return self;
}
