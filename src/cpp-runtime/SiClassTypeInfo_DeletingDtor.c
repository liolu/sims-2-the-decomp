/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK ClassTypeInfo_BaseDtor();

/* Deleting destructor of the single inheritance type description (SiClassTypeInfo_vtable). */
M2C_UNK **SiClassTypeInfo_DeletingDtor(M2C_UNK **self) {
    *self = &SiClassTypeInfo_vtable;
    ClassTypeInfo_BaseDtor();
    Mem_Delete(self);
    return self;
}
