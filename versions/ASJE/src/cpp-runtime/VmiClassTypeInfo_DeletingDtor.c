/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK ClassTypeInfo_BaseDtor();
extern M2C_UNK VmiClassTypeInfo_vtable;

/* Deleting destructor of the multiple or virtual inheritance type description (VmiClassTypeInfo_vtable). */
M2C_UNK **VmiClassTypeInfo_DeletingDtor(M2C_UNK **self) {
    *self = &VmiClassTypeInfo_vtable;
    ClassTypeInfo_BaseDtor();
    Mem_Delete(self);
    return self;
}
