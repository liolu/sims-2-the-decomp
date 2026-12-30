#include "globals.h"
#include "m2c.h"

/* Base destructor of std::type_info: puts the StdTypeInfo_vtable virtual table back into the object self. */
void StdTypeInfo_BaseDtor(M2C_UNK **self) {
    *self = &StdTypeInfo_vtable;
}
