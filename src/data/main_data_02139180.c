#include "m2c.h"
extern u8 VmiClassTypeInfo_Dtor[];
extern u8 VmiClassTypeInfo_DeletingDtor[];
u32 VmiClassTypeInfo_vtable[2] = {(u32) &VmiClassTypeInfo_Dtor, (u32) &VmiClassTypeInfo_DeletingDtor};
