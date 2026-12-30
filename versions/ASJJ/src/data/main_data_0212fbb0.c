/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fbc4[];
extern u8 data_0212fbd0[];
extern u8 data_0212fbe0[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_0212fbb0[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_0212fbd0};
u32 data_0212fbb8[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_0212fbe0, (u32) &data_0212fbc4};
