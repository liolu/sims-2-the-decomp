#include "m2c.h"
extern u8 StdTypeInfo_Dtor[];
extern u8 StdTypeInfo_DeletingDtor[];
u32 StdTypeInfo_vtable[2] = {(u32) &StdTypeInfo_Dtor, (u32) &StdTypeInfo_DeletingDtor};
