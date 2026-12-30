/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 ClassTypeInfo_DeletingDtor[];
extern u8 ClassTypeInfo_Dtor[];

u32 ClassTypeInfo_vtable[2] = {(u32) &ClassTypeInfo_Dtor, (u32) &ClassTypeInfo_DeletingDtor};
