/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 VmiClassTypeInfo_DeletingDtor[];
extern u8 VmiClassTypeInfo_Dtor[];

u32 VmiClassTypeInfo_vtable[2] = {(u32) &VmiClassTypeInfo_Dtor, (u32) &VmiClassTypeInfo_DeletingDtor};
