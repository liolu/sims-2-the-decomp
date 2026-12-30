#include "m2c.h"
extern u8 SiClassTypeInfo_Dtor[];
extern u8 SiClassTypeInfo_DeletingDtor[];
u32 SiClassTypeInfo_vtable[2] = {(u32) &SiClassTypeInfo_Dtor, (u32) &SiClassTypeInfo_DeletingDtor};
