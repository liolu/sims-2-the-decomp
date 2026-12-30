#include "m2c.h"
extern u8 ClassTypeInfo_Dtor[];
extern u8 ClassTypeInfo_DeletingDtor[];
u32 ClassTypeInfo_vtable[2] = {(u32) &ClassTypeInfo_Dtor, (u32) &ClassTypeInfo_DeletingDtor};
