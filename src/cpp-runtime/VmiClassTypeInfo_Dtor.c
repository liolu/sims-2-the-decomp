/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK ClassTypeInfo_BaseDtor();

/* Destructor of the multiple or virtual inheritance type description (VmiClassTypeInfo_vtable), without freeing
 * the memory. */
M2C_UNK **VmiClassTypeInfo_Dtor(M2C_UNK **self) {
    *self = &VmiClassTypeInfo_vtable;
    ClassTypeInfo_BaseDtor();
    return self;
}
