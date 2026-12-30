#include "globals.h"
#include "m2c.h"

/* Complete destructor of std::type_info: puts the StdTypeInfo_vtable virtual table back into self, without freeing
 * the memory. */
void StdTypeInfo_Dtor(M2C_UNK **self) {
    *self = &StdTypeInfo_vtable;
}
