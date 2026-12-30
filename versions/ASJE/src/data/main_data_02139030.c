/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 StdTypeInfo_DeletingDtor[];
extern u8 StdTypeInfo_Dtor[];

u32 StdTypeInfo_vtable[2] = {(u32) &StdTypeInfo_Dtor, (u32) &StdTypeInfo_DeletingDtor};
