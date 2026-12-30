/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK ClassTypeInfo_BaseDtor();

/* Destructor of the single inheritance type description (SiClassTypeInfo_vtable), without freeing the memory. */
M2C_UNK **SiClassTypeInfo_Dtor(M2C_UNK **self) {
    *self = &SiClassTypeInfo_vtable;
    ClassTypeInfo_BaseDtor();
    return self;
}
