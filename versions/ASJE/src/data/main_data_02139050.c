/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 SiClassTypeInfo_DeletingDtor[];
extern u8 SiClassTypeInfo_Dtor[];

u32 SiClassTypeInfo_vtable[2] = {(u32) &SiClassTypeInfo_Dtor, (u32) &SiClassTypeInfo_DeletingDtor};
